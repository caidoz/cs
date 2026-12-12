// Included after network globals. Analytics never mutates robin or save revisions.
namespace Funnel {
struct State {long long user=0;int day=0;uint64_t seen=0,acked=0,daily=0,dailyAcked=0;};
static State state;static uint64_t beforeLogin=0;
static bool busy=false,unsupported=false,force=false;
static double nextAt=0,lastAttempt=-1000;static int failures=0;
static double clock(){static const auto start=std::chrono::steady_clock::now();return std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();}
static bool enabled(){
 if(!UsingServer())return false;
#ifdef GAMEDEBUG
 // Debug, native fixtures and VS online test accounts must not pollute production KPIs.
 const char* qa=getenv("CS_QA_FUNNEL");const char* path=getenv("CS_QA_ACCOUNT_PATH");
 if(!qa||std::string(qa)!="1"||!path||std::string(path).find("/output/")==std::string::npos)return false;
 const std::string url=NetServerUrl();if(url.find("http://127.0.0.1:")!=0)return false;
#endif
 return true;
}
static int day(){return int((time(nullptr)+32400)/86400);}
static std::string filename(){return "funnel-v1-"+std::to_string(state.user)+".dat";}
static void persist(){if(state.user<=0)return;char text[240];std::snprintf(text,sizeof(text),"F1 %lld %d %016llx %016llx %016llx %016llx\n",state.user,state.day,(unsigned long long)state.seen,(unsigned long long)state.acked,(unsigned long long)state.daily,(unsigned long long)state.dailyAcked);ServerWriteFile(filename().c_str(),text);}
static bool bind(){
 if(!enabled()||gNetUserId<=0||sLocalLogin||sToken.empty())return false;
 if(state.user!=gNetUserId){
  persist();state=State();state.user=gNetUserId;std::string text;
  if(ServerReadFile(filename().c_str(),text)&&text.size()<240){
   long long owner=0;int stamp=0;unsigned long long seen=0,acked=0,daily=0,dailyAcked=0;
   if(std::sscanf(text.c_str(),"F1 %lld %d %llx %llx %llx %llx",&owner,&stamp,&seen,&acked,&daily,&dailyAcked)==6&&owner==state.user){
    const uint64_t allowed=(uint64_t(1)<<Count)-1;state.day=stamp;state.seen=seen&allowed;state.acked=acked&state.seen;state.daily=daily&state.seen;state.dailyAcked=dailyAcked&state.daily;
   }
  }
  // Pre-auth only login/consent observations; never move another account's gameplay.
  unsupported=false;failures=0;nextAt=0;
 }
 if(state.day!=day()){state.day=day();state.daily=state.dailyAcked=0;persist();}
 if(beforeLogin){state.seen|=beforeLogin;state.daily|=beforeLogin;beforeLogin=0;persist();}
 return true;
}
void Mark(Event event){
 if(event<0||event>=Count||!enabled())return;
 const uint64_t bit=uint64_t(1)<<event;
 if(!bind()){if(event==LoginBegin||event==TermsAccepted)beforeLogin|=bit;return;}
 if((state.seen&bit)&&(state.daily&bit))return;
 state.seen|=bit;state.daily|=bit;persist();
}
void Tick(){
 if(!bind()||busy||unsupported||Mailbox::maintenance())return;
 const bool dirty=(state.seen&~state.acked)||(state.daily&~state.dailyAcked);
 const double now=clock();if(!dirty||now<nextAt||now-lastAttempt<(force?10:60))return;force=false;
 auto* req=new(std::nothrow) network::HttpRequest();if(!req){nextAt=now+60;return;}
 const long long user=state.user;const auto sentSeen=state.seen,sentDaily=state.daily;const int sentDay=state.day;const std::string token=sToken;
 char body[128];std::snprintf(body,sizeof(body),"{\"v\":1,\"first\":\"%016llx\",\"daily\":\"%016llx\"}",(unsigned long long)sentSeen,(unsigned long long)sentDaily);
 req->setUrl(std::string(NetServerUrl())+"/v1/funnel");req->setRequestType(network::HttpRequest::Type::POST);req->setHeaders({"Content-Type: application/json","Authorization: Bearer "+token});req->setRequestData(body,std::strlen(body));
 busy=true;lastAttempt=now;
 req->setResponseCallback([user,token,sentSeen,sentDaily,sentDay](network::HttpClient*,network::HttpResponse* response){
  busy=false;if(state.user!=user||gNetUserId!=user||sToken!=token)return;
  const int code=response?response->getResponseCode():0;
  bool acknowledged=false;
  if(response&&response->isSucceed()&&code==200){const auto* data=response->getResponseData();rapidjson::Document d;if(data&&!d.Parse(data->data(),data->size()).HasParseError()&&d.IsObject()&&d.HasMember("v")&&d["v"].IsInt()&&d["v"].GetInt()==1){
   char first[17],daily[17];std::snprintf(first,sizeof(first),"%016llx",(unsigned long long)sentSeen);std::snprintf(daily,sizeof(daily),"%016llx",(unsigned long long)sentDaily);
   acknowledged=d.HasMember("first")&&d["first"].IsString()&&std::string(d["first"].GetString())==first&&d.HasMember("daily")&&d["daily"].IsString()&&std::string(d["daily"].GetString())==daily;
  }}
  if(acknowledged){state.acked|=sentSeen;if(state.day==sentDay)state.dailyAcked|=sentDaily;persist();failures=0;nextAt=clock()+60;}
  else if(code==404||code==405){unsupported=true;} // Old server: no per-frame retry storm.
  else {failures=std::min(4,failures+1);nextAt=clock()+std::min(900,60*(1<<failures));}
 });network::HttpClient::getInstance()->send(req);req->release();
}
void Flush(){force=true;Tick();}
}

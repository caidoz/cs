// Included by Func_Net.cpp after the save scheduler, so claiming can flush all
// local progress before asking the server to mutate the authoritative account.
#include "FeatureAvailability.inc"
namespace Mailbox {
std::vector<Letter> letters;std::vector<Reward> reveal;Service service;std::string notice;
bool opened=false,working=false,loaded=false;int selected=-1;
static long long wallOffset=0;
static double statusAt=-1000,mailAt=-1000;
static int operation=0; // 1 status, 2 list, 3 read, 4 claim
static std::string pendingClaim,pendingRead;
static long long owner=0;
static bool wantList=false;
static bool reconciling=false;
static std::string uncertainClaim;
double clock(){static const auto birth=std::chrono::steady_clock::now();return std::chrono::duration<double>(std::chrono::steady_clock::now()-birth).count();}
long long now(){return (long long)time(nullptr)+wallOffset;}
bool maintenance(){return service.enabled&&now()>=service.starts&&(!service.ends||now()<service.ends);}
bool modal(){return opened||maintenance()||!pendingClaim.empty()||reconciling;}
bool claimable(){for(const auto& m:letters)if(!m.claimed&&m.expires>now()&&!m.rewards.empty())return true;return false;}
bool unread(){for(const auto& m:letters)if(!m.read&&!m.claimed&&m.expires>now())return true;return false;}
bool claimPending(){return !pendingClaim.empty()||operation==4||reconciling;}
bool claimInFlight(){return operation==4||reconciling;}
bool statusBusy(){return operation==1;}
std::string str(const rapidjson::Value& v,const char* key){return v.IsObject()&&v.HasMember(key)&&v[key].IsString()?v[key].GetString():"";}
long long num(const rapidjson::Value& v,const char* key){return v.IsObject()&&v.HasMember(key)&&v[key].IsInt64()?v[key].GetInt64():0;}
bool boolean(const rapidjson::Value& v,const char* key){return v.IsObject()&&v.HasMember(key)&&v[key].IsBool()&&v[key].GetBool();}
bool parse(const std::string& text,bool mail){
 rapidjson::Document d;d.Parse<0>(text.c_str());if(d.HasParseError()||!d.IsObject())return false;
 if(num(d,"now")>0)wallOffset=num(d,"now")-(long long)time(nullptr);
 if(!mail)FeatureAvailability::acceptStatus(text);
 if(d.HasMember("maintenance")&&d["maintenance"].IsObject()){const auto& m=d["maintenance"];service.title=str(m,"title");service.message=str(m,"message");service.starts=num(m,"starts_at");service.ends=num(m,"ends_at");service.enabled=boolean(m,"enabled");
  IapSetVerificationReady(!maintenance()&&d.HasMember("billing")&&d["billing"].IsObject()&&boolean(d["billing"],"android"));}
 if(mail){
  if(!d.HasMember("mail")||!d["mail"].IsArray())return false;
  std::vector<Letter> list;
  for(const auto& m:d["mail"].GetArray()){
   Letter l;l.key=str(m,"key");l.title=str(m,"title");l.body=str(m,"body");l.sender=str(m,"sender");l.issued=num(m,"issued_at");l.expires=num(m,"expires_at");l.read=num(m,"read_at");l.claimed=num(m,"claimed_at");
   if(l.key.empty()||l.key.size()>96||l.title.size()>160||l.body.size()>8192||!m.HasMember("rewards")||!m["rewards"].IsArray()||m["rewards"].Size()>4)return false;
   for(const auto& r:m["rewards"].GetArray()){Reward g;g.kind=str(r,"kind");g.amount=num(r,"amount");if((g.kind!="gold"&&g.kind!="coin"&&g.kind!="heart"&&g.kind!="hammer")||g.amount<=0||g.amount>(g.kind=="gold"?GOLD_MAX:LLONG_MAX))return false;for(const auto& existing:l.rewards)if(existing.kind==g.kind)return false;l.rewards.push_back(g);}
   if(!UsingServer()){const int receipt=sLocalMailReceipts[l.key];if(receipt&1)l.read=1;if(receipt&2)l.claimed=1;}
   if(l.expires>now()||l.claimed)list.push_back(l);if(list.size()>=200)break;
  }
  std::string key=selected>=0&&selected<(int)letters.size()?letters[selected].key:"";
  letters.swap(list);selected=-1;for(int i=0;i<(int)letters.size();++i)if(letters[i].key==key)selected=i;
  // A lost claim acknowledgement is settled by the authoritative load/list.
  // Reconstruct only its presentation; the account snapshot already granted it.
  if(!uncertainClaim.empty()){
   for(const auto& l:letters)if(l.key==uncertainClaim&&l.claimed){reveal=l.rewards;break;}
   uncertainClaim.clear();
  }
  loaded=true;
 }
 return true;
}
void refresh(){wantList=true;notice.clear();}
void open(){opened=true;selected=-1;refresh();NetFlush();}
void read(int i){if(i<0||i>=(int)letters.size())return;selected=i;if(!letters[i].read)pendingRead=letters[i].key;}
void claim(int i){if(i<0||i>=(int)letters.size()||working||!pendingClaim.empty()||maintenance())return;const auto& l=letters[i];if(l.claimed||l.expires<=now())return;pendingClaim=l.key;notice=u8"진행 상황을 저장한 뒤 보상을 수령합니다.";working=true;NetFlush();}
void retryStatus(){statusAt=-1000;}
void acceptStatus(const std::string& text){parse(text,false);}
std::string requestBody(const char* action,const std::string& key){rapidjson::StringBuffer b;rapidjson::Writer<rapidjson::StringBuffer> w(b);w.StartObject();w.Key("key");w.String(key.c_str());w.Key("action");w.String(action);w.Key("revision");w.Int64(gNetRevision);w.EndObject();return b.GetString();}
void request(int op,const std::string& body=""){
 operation=op;if(op!=1)working=true;
 auto req=new(std::nothrow) network::HttpRequest();if(!req){operation=0;working=false;notice=u8"요청을 시작하지 못했습니다.";return;}
 std::string url=NetServerUrl();url+=op==1?"/v1/status":"/v1/mail";req->setUrl(url);
 req->setRequestType(op>=3?network::HttpRequest::Type::POST:network::HttpRequest::Type::GET);
 if(op>=3)req->setRequestData(body.c_str(),body.size());
 std::vector<std::string> headers;headers.push_back("Content-Type: application/json; charset=utf-8");if(op!=1&&!sToken.empty())headers.push_back("Authorization: Bearer "+sToken);req->setHeaders(headers);
 const std::string key=op==4?pendingClaim:pendingRead;const long long user=gNetUserId;
 req->setResponseCallback([op,key,user](network::HttpClient*,network::HttpResponse* response){
  operation=0;if(op!=1)working=false;
  if(op!=1&&user!=gNetUserId)return;
  const int code=response?(int)response->getResponseCode():0;std::string text;if(response&&response->getResponseData())text.assign(response->getResponseData()->begin(),response->getResponseData()->end());
  if(code==503){parse(text,false);statusAt=-1000;}
  if(op==1){IapSetVerificationReady(false);if(code==200)parse(text,false);return;}
  if(op==2){if(code!=200||!parse(text,true))notice=u8"우편을 불러오지 못했습니다. 새로고침해 주세요.";else notice.clear();return;}
  if(op==3){pendingRead.clear();if(code==200)for(auto& m:letters)if(m.key==key)m.read=now();return;}
  // The server returns the current account even for an already-claimed retry.
  // Applying that snapshot (never adding attachments here) makes retries safe.
  if(code==200){rapidjson::Document d;d.Parse<0>(text.c_str());const std::string dump=d.HasParseError()?"":str(d,"dump");NetTableMap tables;long long uid=0,rev=0;
   if(!dump.empty()&&NetParseDump(dump,tables,&uid,&rev)&&uid==gNetUserId){NetApplyDump(tables);gNetRevision=rev;NetSetServerTime((long)NetPeekMeta(dump,"#now"));ServerWriteFile(SERVERDBFILE,dump);sCacheUnsent=false;sDirty=false;for(auto& m:letters)if(m.key==key&&!m.claimed){reveal=m.rewards;m.claimed=m.read=now();}pendingClaim.clear();notice=u8"보상을 수령했습니다.";wantList=true;return;}
  }
  pendingClaim.clear();
  if(code==409){notice=u8"다른 기기의 변경 사항을 확인합니다. 잠시 후 다시 수령해 주세요.";reconciling=true;working=true;sNeedReload=true;sReloadWait=0;sReloadTry=0;}
  else if(code==410){notice=u8"수령 기한이 지났습니다.";wantList=true;}
  else if(code==422)notice=u8"보유 한도를 초과합니다. 재화를 사용한 뒤 다시 수령해 주세요.";
  else {notice=u8"수령 결과를 서버에서 다시 확인하고 있습니다.";uncertainClaim=key;reconciling=true;working=true;sNeedReload=true;sReloadWait=0;sReloadTry=0;if(code==401||code==403){sNeedRelogin=true;sSaveWait=0;}}
 });
 network::HttpClient::getInstance()->send(req);req->release();
}
bool localData(){
#ifdef GAMEDEBUG
 const char* path=getenv("CS_MAILBOX_DEV_PATH");if(path&&*path){std::string text;FILE* f=fopen(path,"rb");if(!f)return false;char b[4096];size_t n;while((n=fread(b,1,sizeof(b),f))>0&&text.size()<65536)text.append(b,n);fclose(f);return parse(text,true);}
#endif
 letters.clear();loaded=true;return true;
}
void localClaim(const std::string& key){
 auto it=std::find_if(letters.begin(),letters.end(),[&](const Letter& l){return l.key==key;});if(it==letters.end()||it->expires<=now()){notice=u8"수령할 우편이 없습니다.";return;}
 if(sLocalMailReceipts[key]&2){it->claimed=1;notice=u8"이미 수령한 보상입니다.";return;}
 const long long gold=robin.gold,coin=robin.coin,heart=robin.heart,hammer=robin.hammer;const int receipt=sLocalMailReceipts[key];
 for(const auto& g:it->rewards){const long long value=g.kind=="gold"?robin.gold:g.kind=="coin"?robin.coin:g.kind=="heart"?robin.heart:robin.hammer;const long long cap=g.kind=="gold"?GOLD_MAX:LLONG_MAX;if(value<0||g.amount>cap||value>cap-g.amount){notice=u8"보유 한도를 초과합니다.";return;}}
 for(const auto& g:it->rewards){if(g.kind=="gold")robin.gold+=g.amount;else if(g.kind=="coin")robin.coin+=g.amount;else if(g.kind=="heart")robin.heart+=g.amount;else robin.hammer+=g.amount;}
 sLocalMailReceipts[key]=3;std::string dump;NetBuildDump(dump);
 if(ServerSave(dump)==NETRESULT_OK){it->read=it->claimed=now();reveal=it->rewards;notice=u8"보상을 수령했습니다.";sDirty=false;}
 else {robin.gold=gold;robin.coin=coin;robin.heart=heart;robin.hammer=hammer;sLocalMailReceipts[key]=receipt;notice=u8"저장하지 못했습니다. 보상은 수령되지 않았습니다.";}
}
void tick(){
 if(owner!=gNetUserId){owner=gNetUserId;letters.clear();selected=-1;loaded=false;mailAt=-1000;pendingRead.clear();pendingClaim.clear();reconciling=false;uncertainClaim.clear();}
 if(operation)return;
 if(clock()-statusAt>=30){statusAt=clock();if(UsingServer())request(1);else localData();return;}
 if(maintenance())return;
 if(reconciling){
  if(!NetIsBusy()&&!sNeedReload&&!sNeedRelogin){if(sLastReq==NETREQ_LOAD&&sLastResult==NETRESULT_OK){reconciling=false;working=false;wantList=true;notice=u8"계정 상태를 확인했습니다. 우편의 수령 상태를 확인해 주세요.";}else{sNeedReload=true;sReloadWait=NETRELOAD_WAIT;sReloadTry=0;}}
  return;
 }
 if(!pendingClaim.empty()){
  if(NetIsBusy()||sDirty||sNeedReload||sNeedRelogin){NetFlush();if(sSaveWait>0){pendingClaim.clear();working=false;notice=u8"진행 상황을 저장하지 못했습니다. 연결 후 다시 수령해 주세요.";}return;}
  if(UsingServer()){request(4,requestBody("claim",pendingClaim));return;}
  localClaim(pendingClaim);pendingClaim.clear();working=false;return;
 }
 if(!pendingRead.empty()){
  if(UsingServer()){if(sToken.empty()){pendingRead.clear();return;}request(3,requestBody("read",pendingRead));return;}
  sLocalMailReceipts[pendingRead]|=1;for(auto& m:letters)if(m.key==pendingRead)m.read=now();pendingRead.clear();NetMarkDirty();return;
 }
 if((wantList||(gNetUserId>0&&clock()-mailAt>=60))&&!NetIsBusy()){
  if(UsingServer()&&(sToken.empty()||sLocalLogin)){if(opened)notice=u8"서버 연결 후 우편을 확인할 수 있습니다.";wantList=false;mailAt=clock();return;}
  wantList=false;mailAt=clock();if(UsingServer())request(2);else if(!localData())notice=u8"개발 우편 데이터를 읽지 못했습니다.";
 }
}
}

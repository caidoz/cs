#include "SocialHub.h"
namespace SocialHub {
std::vector<Person> people,members;std::vector<Gift> gifts;std::vector<Guild> guilds;std::vector<Help> help;Guild guild;
bool busy=false;int result=0,sent=0,received=0,friendCount=0,pendingFriends=0,pendingGifts=0;
long long next=0,giftsNext=0,nextHelp=0,serverNow=0;std::string code,notice,lastAction;
static long long owner=-1,pendingClaim=0;static bool reconcile=false,wantStatus=false;static unsigned generation=0;static double lastPoll=-1000;
static double clock(){return Mailbox::clock();}
static double serverReceivedAt=0;
long long currentServerTime(){return serverNow>0?serverNow+(long long)std::max(0.,clock()-serverReceivedAt):0;}
static std::string str(const rapidjson::Value& v,const char* key){return v.IsObject()&&v.HasMember(key)&&v[key].IsString()?v[key].GetString():"";}
static long long num(const rapidjson::Value& v,const char* key){return v.IsObject()&&v.HasMember(key)&&v[key].IsInt64()?v[key].GetInt64():0;}
static bool flag(const rapidjson::Value& v,const char* key){return v.IsObject()&&v.HasMember(key)&&v[key].IsBool()&&v[key].GetBool();}
bool online(){return UsingServer()&&!sLocalLogin&&!sToken.empty();}
bool holding(){return pendingClaim>0||reconcile;}
bool unread(){return pendingFriends>0||(pendingGifts>0&&received<10);}
static Person person(const rapidjson::Value& v){Person p;p.id=num(v,"id");p.name=str(v,"name");p.code=str(v,"code");p.status=str(v,"status");p.picture=str(v,"picture");p.castle=(int)num(v,"castle");p.level=(int)num(v,"level");p.rank=(int)num(v,"rank");p.sent=flag(v,"sent");p.leader=flag(v,"leader");return p;}
static Guild group(const rapidjson::Value& v){Guild g;g.id=num(v,"id");g.name=str(v,"name");g.leader=num(v,"leader");g.score=num(v,"score");g.members=(int)num(v,"members");return g;}
static void parse(const rapidjson::Value& d){
 if(d.HasMember("now")){serverNow=num(d,"now");serverReceivedAt=clock();}if(d.HasMember("code"))code=str(d,"code");
 if(d.HasMember("sent"))sent=(int)num(d,"sent");if(d.HasMember("received"))received=(int)num(d,"received");if(d.HasMember("friend_count"))friendCount=(int)num(d,"friend_count");
 if(d.HasMember("pending_friends"))pendingFriends=(int)num(d,"pending_friends");if(d.HasMember("pending_gifts"))pendingGifts=(int)num(d,"pending_gifts");
 next=num(d,"next");giftsNext=num(d,"gifts_next");if(d.HasMember("next_help"))nextHelp=num(d,"next_help");
 if(d.HasMember("people")&&d["people"].IsArray()){people.clear();for(const auto& v:d["people"].GetArray())if(v.IsObject()&&people.size()<50){const auto p=person(v);if(p.id>0&&p.name.size()<=96)people.push_back(p);}}
 if(d.HasMember("members")&&d["members"].IsArray()){members.clear();for(const auto& v:d["members"].GetArray())if(v.IsObject()&&members.size()<50)members.push_back(person(v));}
 if(d.HasMember("guild"))guild=d["guild"].IsObject()?group(d["guild"]):Guild();
 if(d.HasMember("guilds")&&d["guilds"].IsArray()){guilds.clear();for(const auto& v:d["guilds"].GetArray())if(v.IsObject()&&guilds.size()<50)guilds.push_back(group(v));}
 if(d.HasMember("gifts")&&d["gifts"].IsArray()){gifts.clear();for(const auto& v:d["gifts"].GetArray())if(v.IsObject()&&gifts.size()<20){Gift g;g.id=num(v,"id");g.sender=num(v,"sender");g.name=str(v,"name");g.gold=(int)num(v,"gold");g.energy=(int)num(v,"energy");g.claimed=num(v,"claimed");if(g.id>0&&g.gold>=0&&g.gold<=50&&g.energy==1)gifts.push_back(g);}}
 if(d.HasMember("help")&&d["help"].IsArray()){help.clear();for(const auto& v:d["help"].GetArray())if(v.IsObject()&&help.size()<50){Help h;h.id=num(v,"id");h.user=num(v,"user");h.name=str(v,"name");h.expires=num(v,"expires");h.given=(int)num(v,"given");h.helped=flag(v,"helped");help.push_back(h);}}
}
static std::string errorText(const std::string& e){
 if(e=="need_nickname")return u8"먼저 성주의 이름을 등록해 주세요.";
 if(e=="send_limit")return u8"오늘의 도움 보내기 10회를 모두 사용했습니다.";
 if(e=="receive_limit")return u8"오늘은 도움을 10회 받았습니다. 내일 다시 받아 주세요.";
 if(e=="guild_full")return u8"성단 정원 50명이 찼습니다.";
 if(e=="already_in_guild")return u8"이미 다른 성단에 가입되어 있습니다.";
 if(e=="name_taken")return u8"이미 사용 중인 성단 이름입니다.";
 if(e=="invalid_name")return u8"성단 이름은 닉네임과 같은 규칙으로 2~12자를 입력해 주세요.";
 if(e=="help_cooldown")return u8"성단 도움은 8시간마다 요청할 수 있습니다.";
 if(e=="help_full")return u8"이미 다섯 명이 도와준 요청입니다.";
 if(e=="blocked")return u8"차단한 상대와는 교류할 수 없습니다.";
 if(e=="leader_only")return u8"성단장만 사용할 수 있는 기능입니다.";
 if(e=="capacity")return u8"골드 보유 한도를 확인한 뒤 다시 받아 주세요.";
 if(e=="request_limit")return u8"친구 요청이 많습니다. 나중에 다시 보내 주세요.";
 if(e=="not_friends")return u8"친구가 된 뒤 도움을 보낼 수 있습니다.";
 if(e=="expired")return u8"도움의 유효 시간이 지났습니다.";
 if(e=="not_found"||e=="not_in_guild")return u8"목록이 변경되었습니다. 새로고침해 주세요.";
 return u8"서버에 연결하지 못했습니다. 잠시 후 다시 시도해 주세요.";
}
void cancel(){if(holding())return;++generation;busy=false;result=0;wantStatus=false;}
void refresh(){wantStatus=true;notice.clear();}
bool request(const std::string& action,long long target,long long id,const std::string& text,const std::string& scope,long long cursor){
 if(!FeatureAvailability::social()){notice=u8"친구 메뉴는 추후 오픈 예정입니다.";return false;}
 if(busy||!online()){if(!online())notice=u8"온라인 연결 후 친구와 성단을 이용할 수 있습니다.";return false;}
 rapidjson::StringBuffer b;rapidjson::Writer<rapidjson::StringBuffer>w(b);w.StartObject();w.Key("action");w.String(action.c_str());w.Key("target");w.Int64(target);w.Key("id");w.Int64(id);w.Key("text");w.String(text.c_str());w.Key("scope");w.String(scope.c_str());w.Key("cursor");w.Int64(cursor);w.Key("revision");w.Int64(gNetRevision);w.EndObject();
 auto* req=new(std::nothrow)network::HttpRequest();if(!req)return false;
 const long long user=gNetUserId;const std::string token=sToken;const unsigned gen=generation;
 req->setUrl(std::string(NetServerUrl())+"/v1/social");req->setRequestType(network::HttpRequest::Type::POST);req->setHeaders({"Content-Type: application/json; charset=utf-8","Authorization: Bearer "+token});req->setRequestData(b.GetString(),b.GetSize());busy=true;result=0;
 req->setResponseCallback([user,token,gen,action](network::HttpClient*,network::HttpResponse* response){
  if(gen!=generation)return;busy=false;if(user!=gNetUserId||token!=sToken){if(action=="claim"){pendingClaim=0;reconcile=true;sNeedReload=true;sReloadWait=0;sReloadTry=0;}else wantStatus=true;return;}lastAction=action;
  const int http=response?(int)response->getResponseCode():0;rapidjson::Document d;const auto* bytes=response?response->getResponseData():nullptr;
  const bool valid=bytes&&!d.Parse(bytes->data(),bytes->size()).HasParseError()&&d.IsObject();
  if(valid&&str(d,"error")=="feature_closed"){
   FeatureAvailability::acceptStatus(std::string(bytes->begin(),bytes->end()));pendingClaim=0;
   if(action=="claim"){reconcile=true;sNeedReload=true;sReloadWait=0;sReloadTry=0;}
   result=-1;notice=u8"친구 메뉴는 추후 오픈 예정입니다.";return;
  }
  if(action=="claim"){
   if(http==200&&valid){NetTableMap tables;long long uid=0,rev=0;const auto dump=str(d,"dump");
    if(!dump.empty()&&NetParseDump(dump,tables,&uid,&rev)&&uid==user&&rev>=gNetRevision&&!sDirty&&ServerWriteFile(SERVERDBFILE,dump)){
     NetApplyDump(tables);gNetRevision=rev;NetSetServerTime((long)NetPeekMeta(dump,"#now"));sCacheUnsent=false;sDirty=false;pendingClaim=0;notice=u8"도움을 받았습니다.";result=1;wantStatus=true;return;
    }
   }
   const auto reason=valid?str(d,"error"):"";pendingClaim=0;
   if(http==409&&(reason=="capacity"||reason=="receive_limit"||reason=="expired"||reason=="blocked")){notice=errorText(reason);result=-1;return;}
   reconcile=true;sNeedReload=true;sReloadWait=0;sReloadTry=0;if(http==401||http==403){sNeedRelogin=true;sSaveWait=0;}notice=u8"수령 결과를 서버에서 확인하고 있습니다.";return;
  }
  if(http!=200||!valid){notice=errorText(valid?str(d,"error"):"");result=-1;return;}
  parse(d);notice=action=="summary"?notice:u8"목록을 확인했습니다.";result=1;
 });network::HttpClient::getInstance()->send(req);req->release();return true;
}
bool claim(long long id){
 if(!FeatureAvailability::social())return false;
 if(id<=0||holding()||busy||!online()||IapIsBusy())return false;
 SaveGame();if(!NetCheckpoint()){notice=u8"진행 상황을 저장하지 못했습니다. 다시 시도해 주세요.";return false;}
 pendingClaim=id;NetFlush();notice=u8"진행 상황을 저장하고 도움을 받습니다.";return true;
}
void tick(){
 if(owner!=gNetUserId){owner=gNetUserId;++generation;busy=false;result=0;pendingClaim=0;reconcile=false;wantStatus=SocialHubIsOpen();people.clear();members.clear();gifts.clear();guilds.clear();help.clear();guild=Guild();code.clear();notice.clear();sent=received=friendCount=pendingFriends=pendingGifts=0;serverNow=nextHelp=0;serverReceivedAt=clock();lastPoll=-1000;}
 if(busy)return;
 if(reconcile){if(!NetIsBusy()&&!sNeedReload&&!sNeedRelogin){if(sLastReq==NETREQ_LOAD&&sLastResult==NETRESULT_OK){reconcile=false;wantStatus=true;notice=u8"계정의 수령 상태를 확인했습니다.";}else{sNeedReload=true;sReloadWait=NETRELOAD_WAIT;sReloadTry=0;}}return;}
 if(!FeatureAvailability::social()){pendingClaim=0;wantStatus=false;return;}
 if(pendingClaim>0){if(NetIsBusy()||sDirty||sNeedReload||sNeedRelogin||IapIsBusy()){NetFlush();if(sSaveWait>0){pendingClaim=0;notice=u8"저장 연결 후 다시 받아 주세요.";}return;}request("claim",0,pendingClaim);return;}
 if(wantStatus&&online()){wantStatus=false;request("status");lastPoll=clock();return;}
 if(!SocialHubIsOpen()&&online()&&clock()-lastPoll>60){lastPoll=clock();request("summary");}
}
}

// Authenticated transport. Never applies another account's save to the player.
#include "AsyncSiege.h"
namespace AsyncSiege {
static bool walletRequest=false;
static std::string encounterKey;
static long long encounterOwner=0;
bool walletInFlight(){return walletRequest;}
static std::string encounterJournal(){return "siege-encounter-"+std::to_string(gNetUserId)+".txt";}
void completeEncounter(){encounterKey.clear();ServerWriteFile(encounterJournal().c_str(),"");}
bool beginEncounterRequest(bool forced){
 if(encounterOwner!=gNetUserId){encounterOwner=gNetUserId;encounterKey.clear();}
 if(!FeatureAvailability::pvp()){
  if(encounterKey.empty())ServerReadFile(encounterJournal().c_str(),encounterKey);
  if(encounterKey.size()!=32){encounterKey.clear();notice=u8"공성전은 추후 오픈 예정입니다.";return false;}
 }
 if(encounterKey.empty()){
  ServerReadFile(encounterJournal().c_str(),encounterKey);
  if(encounterKey.size()!=32){
   // Separate from gameplay RNG: requesting an opponent cannot change drops.
   static unsigned serial=0;char key[33];const auto clock=std::chrono::steady_clock::now().time_since_epoch().count();
   std::snprintf(key,sizeof(key),"%016llx%08x%08x",(unsigned long long)clock,(unsigned)gNetUserId,++serial);encounterKey=key;
   if(!ServerWriteFile(encounterJournal().c_str(),encounterKey)){encounterKey.clear();return false;}
  }
 }
 return request(forced?"spin":"encounter");
}
static bool applyAccount(const rapidjson::Value& d){
 if(!d.HasMember("dump")||!d["dump"].IsString())return false;
 const std::string dump=d["dump"].GetString();NetTableMap tables;long long uid=0,rev=0;
 if(!NetParseDump(dump,tables,&uid,&rev)||uid!=gNetUserId)return false;
 NetApplyDump(tables);gNetRevision=rev;NetSetServerTime((long)NetPeekMeta(dump,"#now"));
 ServerWriteFile(SERVERDBFILE,dump);sCacheUnsent=false;sDirty=false;return true;
}
bool busy=false,registered=false;
bool blockedList=false;
bool practiceAvailable=false;
int result=0;
int opponentCastle=0;
std::string notice,battle,snapshot,opponentName,opponentPicture,pendingBattle;
long long pendingOpponent=0;
std::vector<Opponent> opponents;
static bool publishing=false;
static bool refreshPending=false;
bool preparing(){return publishing||refreshPending;}
static unsigned generation=0;
static int retryFrames=0;
static long long reportUser=0;
static long long loadedReportUser=-1;
static bool reportDurable=false;
static std::string reportBattle,reportResult;
static std::vector<int> damageChoices;
static std::string damageBattle;
long long entryFee=0,quotedLoot=0;
bool settlementPending(){return !reportBattle.empty()&&damageChoices.empty();}
int damageCardCount(){return (int)damageChoices.size();}
bool chooseDamage(int index){return index>=0&&index<(int)damageChoices.size()&&request("damage",index);}
static std::string journal(){return "async-siege-result-"+std::to_string(reportUser)+".json";}
static std::string field(const rapidjson::Value& v,const char* key){return v.IsObject()&&v.HasMember(key)&&v[key].IsString()?v[key].GetString():"";}
static long long number(const rapidjson::Value& v,const char* key){return v.IsObject()&&v.HasMember(key)&&v[key].IsInt64()?v[key].GetInt64():0;}
static bool writeReport(){
 rapidjson::StringBuffer b;rapidjson::Writer<rapidjson::StringBuffer>w(b);w.StartObject();w.Key("user");w.Int64(reportUser);w.Key("battle");w.String(reportBattle.c_str());w.Key("result");w.String(reportResult.c_str());w.EndObject();return ServerWriteFile(journal().c_str(),b.GetString());
}
static void readReport(){
 if(loadedReportUser==gNetUserId)return;loadedReportUser=gNetUserId;
 if(reportUser!=gNetUserId){reportBattle.clear();reportResult.clear();damageChoices.clear();damageBattle.clear();entryFee=quotedLoot=0;reportUser=gNetUserId;reportDurable=false;}
 if(!reportBattle.empty())return;std::string raw;if(!ServerReadFile(journal().c_str(),raw)||raw.size()>1024)return;
 rapidjson::Document d;if(d.Parse(raw.c_str()).HasParseError()||!d.IsObject())return;
 reportUser=number(d,"user");reportBattle=field(d,"battle");reportResult=field(d,"result");
 if(reportBattle.size()!=32||(reportResult!="win"&&reportResult!="loss"&&reportResult!="abandon")){reportBattle.clear();reportResult.clear();}else reportDurable=true;
}
void cancelStart(){++generation;publishing=false;refreshPending=false;}
bool request(const char* operation,long long opponent){
 const std::string releaseAction=operation?operation:"";
 const bool recoveringEncounter=(releaseAction=="encounter"||releaseAction=="spin")&&encounterKey.size()==32;
 const bool recoveringBattle=releaseAction=="start"&&!pendingBattle.empty()&&pendingOpponent==opponent;
 if(!FeatureAvailability::pvp()&&!recoveringEncounter&&!recoveringBattle&&(releaseAction=="publish"||releaseAction=="list"||releaseAction=="start"||releaseAction=="encounter"||releaseAction=="spin")){
  practiceAvailable=false;notice=u8"공성전은 추후 오픈 예정입니다.";result=-1;return false;
 }
 if(busy)return false;
 if(std::string(operation)=="encounter"||std::string(operation)=="spin"){readReport();if(!reportBattle.empty()){NetFlush();return false;}}
 const bool monetary=std::string(operation)=="encounter"||std::string(operation)=="spin"||std::string(operation)=="finish";
 if(monetary&&(sDirty||sReq!=NETREQ_NONE||Mailbox::claimInFlight())){NetFlush();return false;}
 result=0;
 if(!UsingServer()||sLocalLogin||sToken.empty()){practiceAvailable=true;notice=u8"서버에 연결할 수 없어 연습 대전을 이용합니다.";result=-1;return false;}
 if(std::string(operation)=="start"){readReport();if(!reportBattle.empty()){notice=u8"이전 대전 결과를 먼저 전송하고 있습니다.";return false;}}
 rapidjson::StringBuffer b;rapidjson::Writer<rapidjson::StringBuffer>w(b);w.StartObject();w.Key("action");w.String(operation);
 const std::string action=operation,token=sToken;const long long user=gNetUserId;const unsigned current=generation;
 if(action=="encounter"||action=="spin"){w.Key("request");w.String(encounterKey.c_str());w.Key("revision");w.Int64(gNetRevision);w.Key("defense_version");w.Int(2);}
 if(action=="publish"){
  if(sDirty||sReq!=NETREQ_NONE)return false;
  const auto profile=MergeRouletteAsyncDefenseProfile();rapidjson::Document d;
  if(profile.empty()||d.Parse(profile.c_str()).HasParseError()){notice=u8"로비에서 장비를 확인한 후 다시 등록해 주세요.";result=-1;return false;}
  w.Key("profile");d.Accept(w);
 }else if(action=="start"||action=="block"||action=="unblock"||action=="report"){w.Key("opponent");w.Int64(opponent);}
 else if(action=="finish"){w.Key("battle");w.String(reportBattle.c_str());w.Key("result");w.String(reportResult.c_str());}
 else if(action=="damage"){w.Key("battle");w.String(damageBattle.c_str());w.Key("choice");w.Int((int)opponent);}
 w.EndObject();const std::string body=b.GetString(),sentBattle=reportBattle,sentResult=reportResult;
 auto* req=new(std::nothrow)network::HttpRequest();if(!req){result=-1;return false;}
 req->setUrl(std::string(NetServerUrl())+"/v1/async-siege");req->setRequestType(network::HttpRequest::Type::POST);
 req->setHeaders({"Content-Type: application/json; charset=utf-8","Authorization: Bearer "+token});req->setRequestData(body.data(),body.size());busy=true;walletRequest=monetary;
 req->setResponseCallback([user,token,current,action,sentBattle,sentResult,opponent](network::HttpClient*,network::HttpResponse* response){
  busy=false;walletRequest=false;if(user!=gNetUserId||token!=sToken)return;
  if(current!=generation&&action!="start")return;
  if(!response||!response->isSucceed()){
   const auto* featureBody=response?response->getResponseData():nullptr;rapidjson::Document releaseError;
   if(featureBody&&!releaseError.Parse(featureBody->data(),featureBody->size()).HasParseError()&&field(releaseError,"error")=="feature_closed"){
    FeatureAvailability::acceptStatus(std::string(featureBody->begin(),featureBody->end()));
    if(action=="spin"||action=="encounter")completeEncounter();
    practiceAvailable=false;result=4;notice=u8"공성전은 추후 오픈 예정입니다.";return;
   }
   if(action=="spin"||action=="encounter"){
    const auto* body=response?response->getResponseData():nullptr;rapidjson::Document error;
    if(body&&!error.Parse(body->data(),body->size()).HasParseError()&&field(error,"error")=="stale_profile"){sNeedReload=true;sReloadWait=0;sReloadTry=0;}
    if(response&&(response->getResponseCode()==401||response->getResponseCode()==403)){sNeedRelogin=true;sSaveWait=0;}
    result=-2;notice=u8"출정 결과를 확인하고 있습니다. 다시 연결합니다.";retryFrames=300;return;
   }
   if(action=="publish"||action=="list")practiceAvailable=true;
   result=-1;notice=u8"서버에 연결하지 못했습니다. 잠시 후 다시 시도해 주세요.";
   if(response){const auto* bytes=response->getResponseData();rapidjson::Document error;
    if(bytes&&!error.Parse(bytes->data(),bytes->size()).HasParseError()&&error.IsObject()){
     const auto reason=field(error,"error");
     if(reason=="invalid_snapshot")notice=u8"저장된 보유 장비와 진형이 다릅니다. 다시 접속해 주세요.";
     else if(reason=="stale_profile")notice=u8"성장 기록을 저장한 뒤 다시 등록해 주세요.";
     else if(reason=="mode_locked")notice=u8"아직 공성전이 열리지 않았습니다.";
     else if(reason=="need_nickname")notice=u8"먼저 성주의 이름을 등록해 주세요.";
     else if(reason=="active_battle")notice=u8"중단된 대전을 재시작하거나 포기해 주세요.";
     CCLOG("Async siege %s HTTP %ld reason=%s",action.c_str(),response->getResponseCode(),reason.c_str());
    }
   }retryFrames=600;return;
  }
  const auto* bytes=response->getResponseData();rapidjson::Document d;
  if(!bytes||d.Parse(bytes->data(),bytes->size()).HasParseError()||!d.IsObject()){result=(action=="spin"||action=="encounter")?-2:-1;retryFrames=300;return;}
  if(action=="spin"||action=="encounter"){
   if(!d.HasMember("encounter")||!d["encounter"].IsObject()||!applyAccount(d)){result=-2;return;}
   const auto& e=d["encounter"];const auto decision=field(e,"decision");
   entryFee=number(e,"fee");quotedLoot=number(e,"quoted_loot");
   if(decision=="normal"||decision=="insufficient"){result=4;return;}
   if(decision=="practice"){practiceAvailable=true;notice=u8"연습 대전 · 상대 없음 · 출정비와 보상 없음";result=3;return;}
   if(decision!="online"||!e.HasMember("opponent")){result=-2;return;}
   const auto& o=e["opponent"];battle=field(e,"battle");opponentName=field(o,"name");opponentPicture=field(o,"picture");opponentCastle=(int)number(o,"castle");
   if(!o.IsObject()||!o.HasMember("snapshot")||battle.size()!=32){result=-2;return;}
   rapidjson::StringBuffer raw;rapidjson::Writer<rapidjson::StringBuffer>w(raw);o["snapshot"].Accept(w);snapshot=raw.GetString();
   pendingBattle=battle;pendingOpponent=number(o,"id");practiceAvailable=false;result=2;return;
  }
  if(action=="report"||action=="block"||action=="unblock"){
   if(action=="block"||action=="unblock")opponents.erase(std::remove_if(opponents.begin(),opponents.end(),[opponent](const Opponent& o){return o.id==opponent;}),opponents.end());
   notice=action=="report"?u8"닉네임 신고를 접수했습니다.":action=="block"?u8"차단한 상대는 대전 목록에 표시되지 않습니다.":u8"차단을 해제했습니다.";result=1;return;
  }
  if(action=="finish"){
   if(d.HasMember("dump")&&!applyAccount(d)){retryFrames=600;return;}
   if(d.HasMember("damage_choices")&&d["damage_choices"].IsArray()){
    damageChoices.clear();for(const auto& c:d["damage_choices"].GetArray())if(c.IsInt())damageChoices.push_back(c.GetInt());damageBattle=sentBattle;
   }
   if(d.HasMember("gold"))notice=(d.HasMember("shielded")&&d["shielded"].IsBool()&&d["shielded"].GetBool()?u8"방패 위로금 +":u8"약탈 골드 +")+std::to_string(number(d,"gold"));
   if(damageChoices.empty()&&sentBattle==reportBattle&&sentResult==reportResult){reportBattle.clear();reportResult.clear();if(!writeReport()){reportBattle=sentBattle;reportResult=sentResult;}}
   if(battle==sentBattle)battle.clear();if(pendingBattle==sentBattle){pendingBattle.clear();pendingOpponent=0;}result=1;return;
  }
  if(action=="damage"){damageChoices.clear();damageBattle.clear();reportBattle.clear();reportResult.clear();writeReport();notice=u8"상대 구조물 파손 완료";result=1;return;}
  if(action=="start"){
   entryFee=number(d,"fee");quotedLoot=number(d,"quoted_loot");
   if(!d.HasMember("opponent")||!d["opponent"].IsObject()||!d["opponent"].HasMember("snapshot")){result=-1;return;}
   battle=field(d,"battle");opponentName=field(d["opponent"],"name");opponentPicture=field(d["opponent"],"picture");
   rapidjson::StringBuffer b;rapidjson::Writer<rapidjson::StringBuffer>w(b);d["opponent"]["snapshot"].Accept(w);snapshot=b.GetString();
   if(battle.size()!=32||snapshot.size()>65536){result=-1;return;}
   pendingBattle=battle;pendingOpponent=number(d["opponent"],"id");
   if(current!=generation){finish("abandon");return;}result=2;return;
  }
  if(d.HasMember("registered")&&d["registered"].IsBool())registered=d["registered"].GetBool();
  if(action=="list"||action=="blocked"){
   blockedList=action=="blocked";opponents.clear();if(!blockedList){pendingBattle.clear();pendingOpponent=0;}
   if(d.HasMember("opponents")&&d["opponents"].IsArray())for(const auto& v:d["opponents"].GetArray())if(v.IsObject()){
    Opponent o;o.id=number(v,"id");o.name=field(v,"name");o.castle=(int)number(v,"castle");o.grid=(int)number(v,"grid");o.version=(int)number(v,"version");o.updated=number(v,"updated");
    if(o.id>0&&o.id!=user&&o.name.size()<=64&&o.castle>=0&&o.castle<19&&o.grid>=16&&o.grid<=36&&opponents.size()<20)opponents.push_back(o);
   }
   if(d.HasMember("pending")&&d["pending"].IsObject()){pendingBattle=field(d["pending"],"battle");pendingOpponent=number(d["pending"],"opponent");}
   notice=blockedList?u8"차단 목록":u8"현재 장비와 동료의 방어 진형을 등록했습니다.";
  }else {notice=registered?u8"현재 장비와 동료의 방어 진형을 등록했습니다.":u8"방어 진형 등록을 해제했습니다.";if(action=="publish")refreshPending=true;}
  result=1;
 });network::HttpClient::getInstance()->send(req);req->release();return true;
}
void publish(){if(!FeatureAvailability::pvp())return;if(busy||publishing)return;result=0;SaveGame();if(!NetCheckpoint()){practiceAvailable=true;result=-1;notice=u8"저장에 실패했습니다. 다시 시도해 주세요.";return;}publishing=true;NetFlush();notice=u8"성장의 기록을 저장하고 진형을 등록합니다.";}
void finish(const char* outcome){
 readReport();if(battle.empty())return;
 if(!reportBattle.empty()&&reportBattle!=battle){notice=u8"이전 대전 결과를 먼저 전송하고 있습니다.";return;}
 reportUser=gNetUserId;reportBattle=battle;reportResult=outcome;
 reportDurable=writeReport();if(!reportDurable){notice=u8"대전 결과 저장에 실패했습니다.";return;}
 retryFrames=0;
}
void tick(){
 if(!FeatureAvailability::pvp()){publishing=refreshPending=false;}
 if(retryFrames>0)--retryFrames;
 if(publishing&&!busy&&!sDirty&&sReq==NETREQ_NONE){publishing=false;request("publish");}
 if(refreshPending&&!busy){refreshPending=false;request("list");}
 readReport();if(!reportBattle.empty()&&reportUser==gNetUserId&&!reportDurable&&!retryFrames){reportDurable=writeReport();if(!reportDurable)retryFrames=600;}
 if(!FeatureAvailability::pvp()&&!busy&&!retryFrames&&reportBattle.empty()&&battle.empty()&&UsingServer()&&!sLocalLogin&&!sToken.empty()){
  std::string unfinished;if(ServerReadFile(encounterJournal().c_str(),unfinished)&&unfinished.size()==32)beginEncounterRequest();
 }
 if(!busy&&damageChoices.empty()&&reportDurable&&!reportBattle.empty()&&reportUser==gNetUserId&&UsingServer()&&!sLocalLogin&&!sToken.empty()&&!retryFrames){NetFlush();request("finish");}
}
}

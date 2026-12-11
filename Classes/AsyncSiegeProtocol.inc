// Authenticated transport. Never applies another account's save to the player.
#include "AsyncSiege.h"
namespace AsyncSiege {
bool busy=false,registered=false;
bool blockedList=false;
bool practiceAvailable=false;
int result=0;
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
static std::string journal(){return "async-siege-result-"+std::to_string(reportUser)+".json";}
static std::string field(const rapidjson::Value& v,const char* key){return v.HasMember(key)&&v[key].IsString()?v[key].GetString():"";}
static long long number(const rapidjson::Value& v,const char* key){return v.HasMember(key)&&v[key].IsInt64()?v[key].GetInt64():0;}
static bool writeReport(){
 rapidjson::StringBuffer b;rapidjson::Writer<rapidjson::StringBuffer>w(b);w.StartObject();w.Key("user");w.Int64(reportUser);w.Key("battle");w.String(reportBattle.c_str());w.Key("result");w.String(reportResult.c_str());w.EndObject();return ServerWriteFile(journal().c_str(),b.GetString());
}
static void readReport(){
 if(loadedReportUser==gNetUserId)return;loadedReportUser=gNetUserId;
 if(reportUser!=gNetUserId){reportBattle.clear();reportResult.clear();reportUser=gNetUserId;reportDurable=false;}
 if(!reportBattle.empty())return;std::string raw;if(!ServerReadFile(journal().c_str(),raw)||raw.size()>1024)return;
 rapidjson::Document d;if(d.Parse(raw.c_str()).HasParseError()||!d.IsObject())return;
 reportUser=number(d,"user");reportBattle=field(d,"battle");reportResult=field(d,"result");
 if(reportBattle.size()!=32||(reportResult!="win"&&reportResult!="loss"&&reportResult!="abandon")){reportBattle.clear();reportResult.clear();}else reportDurable=true;
}
void cancelStart(){++generation;publishing=false;refreshPending=false;}
bool request(const char* operation,long long opponent){
 if(busy)return false;
 result=0;
 if(!UsingServer()||sLocalLogin||sToken.empty()){practiceAvailable=true;notice=u8"서버에 연결할 수 없어 연습 대전을 이용합니다.";result=-1;return false;}
 if(std::string(operation)=="start"){readReport();if(!reportBattle.empty()){notice=u8"이전 대전 결과를 먼저 전송하고 있습니다.";return false;}}
 rapidjson::StringBuffer b;rapidjson::Writer<rapidjson::StringBuffer>w(b);w.StartObject();w.Key("action");w.String(operation);
 const std::string action=operation,token=sToken;const long long user=gNetUserId;const unsigned current=generation;
 if(action=="publish"){
  if(sDirty||sReq!=NETREQ_NONE)return false;
  const auto profile=MergeRouletteAsyncDefenseProfile();rapidjson::Document d;
  if(profile.empty()||d.Parse(profile.c_str()).HasParseError()){notice=u8"로비에서 장비를 확인한 후 다시 등록해 주세요.";result=-1;return false;}
  w.Key("profile");d.Accept(w);
 }else if(action=="start"||action=="block"||action=="unblock"||action=="report"){w.Key("opponent");w.Int64(opponent);}
 else if(action=="finish"){w.Key("battle");w.String(reportBattle.c_str());w.Key("result");w.String(reportResult.c_str());}
 w.EndObject();const std::string body=b.GetString(),sentBattle=reportBattle,sentResult=reportResult;
 auto* req=new(std::nothrow)network::HttpRequest();if(!req){result=-1;return false;}
 req->setUrl(std::string(NetServerUrl())+"/v1/async-siege");req->setRequestType(network::HttpRequest::Type::POST);
 req->setHeaders({"Content-Type: application/json; charset=utf-8","Authorization: Bearer "+token});req->setRequestData(body.data(),body.size());busy=true;
 req->setResponseCallback([user,token,current,action,sentBattle,sentResult,opponent](network::HttpClient*,network::HttpResponse* response){
  busy=false;if(user!=gNetUserId||token!=sToken)return;
  if(current!=generation&&action!="start")return;
  if(!response||!response->isSucceed()){
   if(action=="spin"){practiceAvailable=true;result=3;notice=u8"서버에 연결할 수 없어 연습 대전을 이용합니다.";return;}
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
  if(!bytes||d.Parse(bytes->data(),bytes->size()).HasParseError()||!d.IsObject()){result=action=="spin"?3:-1;practiceAvailable=true;return;}
  // Stage 1 deliberately cannot start an unpriced real match. Server spin,
  // fees and its immutable ticket are connected in the subsequent stages.
  if(action=="spin"){practiceAvailable=true;result=3;notice=u8"연습 대전 · 보상 없음";return;}
  if(action=="report"||action=="block"||action=="unblock"){
   if(action=="block"||action=="unblock")opponents.erase(std::remove_if(opponents.begin(),opponents.end(),[opponent](const Opponent& o){return o.id==opponent;}),opponents.end());
   notice=action=="report"?u8"닉네임 신고를 접수했습니다.":action=="block"?u8"차단한 상대는 대전 목록에 표시되지 않습니다.":u8"차단을 해제했습니다.";result=1;return;
  }
  if(action=="finish"){
   if(sentBattle==reportBattle&&sentResult==reportResult){reportBattle.clear();reportResult.clear();if(!writeReport()){reportBattle=sentBattle;reportResult=sentResult;}}
   if(battle==sentBattle)battle.clear();if(pendingBattle==sentBattle){pendingBattle.clear();pendingOpponent=0;}result=1;return;
  }
  if(action=="start"){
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
    if(o.id>0&&o.id!=user&&o.name.size()<=64&&o.castle>=0&&o.castle<19&&o.grid>=16&&o.grid<=32&&opponents.size()<20)opponents.push_back(o);
   }
   if(d.HasMember("pending")&&d["pending"].IsObject()){pendingBattle=field(d["pending"],"battle");pendingOpponent=number(d["pending"],"opponent");}
   notice=blockedList?u8"차단 목록":u8"현재 장비와 동료의 방어 진형을 등록했습니다.";
  }else {notice=registered?u8"현재 장비와 동료의 방어 진형을 등록했습니다.":u8"방어 진형 등록을 해제했습니다.";if(action=="publish")refreshPending=true;}
  result=1;
 });network::HttpClient::getInstance()->send(req);req->release();return true;
}
void publish(){if(busy||publishing)return;result=0;SaveGame();if(!NetCheckpoint()){practiceAvailable=true;result=-1;notice=u8"저장에 실패했습니다. 다시 시도해 주세요.";return;}publishing=true;NetFlush();notice=u8"성장의 기록을 저장하고 진형을 등록합니다.";}
void finish(const char* outcome){
 readReport();if(battle.empty())return;
 if(!reportBattle.empty()&&reportBattle!=battle){notice=u8"이전 대전 결과를 먼저 전송하고 있습니다.";return;}
 reportUser=gNetUserId;reportBattle=battle;reportResult=outcome;
 reportDurable=writeReport();if(!reportDurable){notice=u8"대전 결과 저장에 실패했습니다.";return;}
 retryFrames=0;
}
void tick(){
 if(retryFrames>0)--retryFrames;
 if(publishing&&!busy&&!sDirty&&sReq==NETREQ_NONE){publishing=false;request("publish");}
 if(refreshPending&&!busy){refreshPending=false;request("list");}
 readReport();if(!reportBattle.empty()&&reportUser==gNetUserId&&!reportDurable&&!retryFrames){reportDurable=writeReport();if(!reportDurable)retryFrames=600;}
 if(!busy&&reportDurable&&!reportBattle.empty()&&reportUser==gNetUserId&&UsingServer()&&!sLocalLogin&&!sToken.empty()&&!retryFrames)request("finish");
}
}

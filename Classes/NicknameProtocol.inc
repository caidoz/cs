#include "Nickname.h"
#include "NicknamePolicy.h"
namespace Nickname {
bool busy=false,openRequested=false;int result=0;std::string name;
bool request(const char* action,const std::string& value){
 if(busy)return false;
 result=0;
#ifdef GAMEDEBUG
 // Explicit isolated local simulator accounts have no remote nickname service.
 // Keep registration and validation, scoped to this account's existing save.
 const char* localAccount=getenv("CS_QA_ACCOUNT_PATH");
 if(!UsingServer()&&getenv("CS_DEBUG_LOCAL_SAVE")&&localAccount&&std::string(localAccount).find("/output/")!=std::string::npos){
  const std::string operation=action;
  if(operation=="status"){name=robin.nickname;result=name.empty()?4:3;return true;}
  if(operation=="suggest"){name="TestCaptain";result=1;return true;}
  if(operation!="check"&&operation!="claim"){result=-2;return false;}
  if(NicknamePolicy::validate(value)!=NicknamePolicy::Valid){result=-2;return true;}
  name=value;
  if(!robin.nickname.empty()&&robin.nickname!=value){result=2;return true;}
  result=operation=="claim"?3:1;return true;
 }
#endif
 if(!UsingServer()||sLocalLogin||sToken.empty()){result=-1;return false;}
 auto* req=new(std::nothrow) network::HttpRequest();if(!req){result=-1;return false;}
 rapidjson::StringBuffer buffer;rapidjson::Writer<rapidjson::StringBuffer> w(buffer);
 w.StartObject();w.Key("action");w.String(action);w.Key("name");w.String(value.c_str());w.Key("locale");w.String(GameLocalization::code(option.language));w.EndObject();
 const std::string body=buffer.GetString(),token=sToken,operation=action;const long long user=gNetUserId;
 req->setUrl(std::string(NetServerUrl())+"/v1/nickname");req->setRequestType(network::HttpRequest::Type::POST);
 req->setHeaders({"Content-Type: application/json; charset=utf-8","Authorization: Bearer "+token});req->setRequestData(body.data(),body.size());busy=true;
 req->setResponseCallback([user,token,operation](network::HttpClient*,network::HttpResponse* response){
  busy=false;if(user!=gNetUserId||token!=sToken){result=-1;return;}
  if(!response||!response->isSucceed()){result=response&&response->getResponseCode()==409?2:response&&response->getResponseCode()==400?-2:-1;return;}
  const auto* data=response->getResponseData();rapidjson::Document d;
  if(!data||d.Parse(data->data(),data->size()).HasParseError()||!d.IsObject()){result=-1;return;}
  if(d.HasMember("name")&&d["name"].IsString())name=d["name"].GetString();
  else {result=-1;return;}
  if(operation=="status"&&name.empty()){result=4;return;}
  if(operation=="claim"&&d.HasMember("claimed")&&d["claimed"].IsBool()&&d["claimed"].GetBool())Funnel::Mark(Funnel::NameRegistered);
  result=d.HasMember("claimed")&&d["claimed"].IsBool()&&d["claimed"].GetBool()?3:
   d.HasMember("available")&&d["available"].IsBool()&&d["available"].GetBool()?1:2;
 });network::HttpClient::getInstance()->send(req);req->release();return true;
}
}

namespace SocialAuth {
std::string message;
bool session=false,linkView=false;
bool linkedGoogle=false,linkedApple=false;
std::string profileName,profileProvider,profilePicture;
static bool google=false,apple=false,fetching=false,inProgress=false,linking=false,reauth=false;
static bool accountBusy=false;
bool accountDeleteView=false,accountDeleteKnown=false;
long long accountDeleteAt=0;
static int generation=0,selectedProvider=-1;
static std::string flow,secret,ticket,returnURI;
static long long expectedUser=0;
static double expires=0,nextPoll=0,nextProviders=-1;
static std::atomic<int> loopGeneration(0);
double clock(){static const auto birth=std::chrono::steady_clock::now();return std::chrono::duration<double>(std::chrono::steady_clock::now()-birth).count();}
bool busy(){return inProgress||accountBusy;}
std::string profileLabel(int maxChars){if(profileName.empty()||maxChars<=0)return "";int count=0;size_t at=0;while(at<profileName.size()){if(count==maxChars)return profileName.substr(0,at)+u8"…";++count;++at;while(at<profileName.size()&&(static_cast<unsigned char>(profileName[at])&0xC0)==0x80)++at;}return profileName;}
bool modal(){return linkView||(inProgress&&drawHandle!=MD_TITLE);}
bool needsReauth(){return session&&sNeedRelogin;}
bool available(int p){
#if CC_TARGET_PLATFORM == CC_PLATFORM_WIN32 || CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID || CC_TARGET_PLATFORM == CC_PLATFORM_IOS
 return UsingServer()&&(p==LOGIN_GOOGLE?google:p==LOGIN_APPLE?apple:false);
#else
 return false;
#endif
}
std::string field(const rapidjson::Value& d,const char* key){return d.IsObject()&&d.HasMember(key)&&d[key].IsString()?d[key].GetString():"";}
bool proof(const std::string& value){if(value.size()!=64)return false;for(char c:value)if(!((c>='0'&&c<='9')||(c>='a'&&c<='f')))return false;return true;}
std::string jsonBody(bool begin=false){rapidjson::StringBuffer b;rapidjson::Writer<rapidjson::StringBuffer>w(b);w.StartObject();if(begin){w.Key("provider");w.String(selectedProvider==LOGIN_GOOGLE?"google":"apple");w.Key("intent");w.String(linking?"link":reauth?"reauth":"login");w.Key("return_uri");w.String(returnURI.c_str());}else{w.Key("flow");w.String(flow.c_str());w.Key("poll_secret");w.String(secret.c_str());if(!ticket.empty()){w.Key("ticket");w.String(ticket.c_str());}}w.EndObject();return b.GetString();}
void failed(const char* text){inProgress=false;fetching=false;flow.clear();secret.clear();ticket.clear();++loopGeneration;message=text;if(!linking&&!reauth){sBootResult=NETRESULT_NONE;sBootStep=NETBOOT_NONE;sLoginChoiceWaiting=true;}}
std::string beginReturn(){
#if CC_TARGET_PLATFORM == CC_PLATFORM_WIN32
 WSADATA data;if(WSAStartup(MAKEWORD(2,2),&data))return "";
 auto listener=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);if(listener==static_cast<UINT_PTR>(-1)){WSACleanup();return "";}
 sockaddr_in address={};address.sin_family=AF_INET;address.sin_addr.s_addr=htonl(INADDR_LOOPBACK);address.sin_port=0;
 if(bind(listener,(sockaddr*)&address,sizeof(address))||listen(listener,2)){closesocket(listener);WSACleanup();return "";}
 int length=sizeof(address);if(getsockname(listener,(sockaddr*)&address,&length)){closesocket(listener);WSACleanup();return "";}
 const int own=++loopGeneration;const std::string base="http://127.0.0.1:"+std::to_string(ntohs(address.sin_port));
 std::thread([listener,own,base](){const auto end=std::chrono::steady_clock::now()+std::chrono::minutes(5);
  while(loopGeneration==own&&std::chrono::steady_clock::now()<end){fd_set set;FD_ZERO(&set);FD_SET(listener,&set);timeval wait={0,200000};if(select(0,&set,nullptr,nullptr,&wait)<=0)continue;auto client=accept(listener,nullptr,nullptr);if(client==static_cast<UINT_PTR>(-1))continue;
   DWORD timeout=1500;setsockopt(client,SOL_SOCKET,SO_RCVTIMEO,(const char*)&timeout,sizeof(timeout));char buffer[4096]={};const int n=recv(client,buffer,sizeof(buffer)-1,0);std::string path;
   if(n>0){const std::string request(buffer,n);const auto stop=request.find(' ',4);if(request.compare(0,4,"GET ")==0&&stop!=std::string::npos)path=request.substr(4,stop-4);}
   const bool valid=path.compare(0,15,"/auth/complete?")==0;const std::string body=valid?u8"인증 결과를 받았습니다. 캐슬서바이버로 돌아가 주세요.":"Not found.";
   const std::string response=std::string(valid?"HTTP/1.1 200 OK\r\n":"HTTP/1.1 404 Not Found\r\n")+"Content-Type: text/plain; charset=utf-8\r\nCache-Control: no-store\r\nReferrer-Policy: no-referrer\r\nConnection: close\r\nContent-Length: "+std::to_string(body.size())+"\r\n\r\n"+body;send(client,response.c_str(),(int)response.size(),0);closesocket(client);
   if(valid)cocos2d::Director::getInstance()->getScheduler()->performFunctionInCocosThread([base,path,own](){if(loopGeneration==own)receiveURL((base+path).c_str());});
  }closesocket(listener);WSACleanup();
 }).detach();return base+"/auth/complete";
#elif CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID || CC_TARGET_PLATFORM == CC_PLATFORM_IOS
 return "castlesurvivor://auth/complete";
#else
 return "";
#endif
}
void request(int kind){ // 0 capability, 1 start, 2 poll/finish
 auto req=new(std::nothrow) network::HttpRequest();if(!req){if(kind)failed(u8"로그인을 시작하지 못했습니다.");return;}
 fetching=true;const int own=generation;const std::string url=std::string(NetServerUrl())+(kind==0?"/v1/auth/providers":kind==1?"/v1/auth/start":"/v1/auth/poll");req->setUrl(url);req->setRequestType(kind==0?network::HttpRequest::Type::GET:network::HttpRequest::Type::POST);
 std::vector<std::string> headers={"Content-Type: application/json; charset=utf-8"};if((kind==0||linking)&&!sToken.empty())headers.push_back("Authorization: Bearer "+sToken);req->setHeaders(headers);
 const auto body=jsonBody(kind==1);if(kind)req->setRequestData(body.c_str(),body.size());
 req->setResponseCallback([kind,own](network::HttpClient*,network::HttpResponse* res){
  if(own!=generation)return;fetching=false;const int code=res?(int)res->getResponseCode():0;std::string raw;if(res&&res->getResponseData())raw.assign(res->getResponseData()->begin(),res->getResponseData()->end());rapidjson::Document d;d.Parse<0>(raw.c_str());const bool object=!d.HasParseError()&&d.IsObject();
  if(code==503)Mailbox::acceptStatus(raw);
  if(kind==0){if(code==200&&object&&d.HasMember("providers")&&d["providers"].IsArray()){google=apple=false;for(const auto& p:d["providers"].GetArray())if(p.IsString()){google|=std::string(p.GetString())=="google";apple|=std::string(p.GetString())=="apple";}}else nextProviders=clock()+5;if(code==200&&object&&d.HasMember("linked")&&d["linked"].IsArray()){linkedGoogle=linkedApple=false;for(const auto& p:d["linked"].GetArray())if(p.IsString()){linkedGoogle|=std::string(p.GetString())=="google";linkedApple|=std::string(p.GetString())=="apple";}}if(code==200&&object){mustRefresh=true;profileName.clear();profileProvider.clear();profilePicture.clear();if(d.HasMember("profile")&&d["profile"].IsObject()){profileName=field(d["profile"],"name");profileProvider=field(d["profile"],"provider");profilePicture=field(d["profile"],"picture");}}return;}
  if(code!=200||!object){if(code==409&&object&&field(d,"error")=="link_taken")failed(u8"이미 다른 게임 계정에 연결된 소셜 계정입니다. 진행 상황은 유지됩니다.");else if(code==410)failed(u8"인증 시간이 만료되었습니다. 다시 시도해 주세요.");else if(kind==2&&code==0&&clock()<expires){message=u8"인증 결과를 다시 확인하고 있습니다.";nextPoll=clock()+3;}else failed(u8"인증 서버에 연결하지 못했습니다. 다시 시도해 주세요.");return;}
  if(kind==1){flow=field(d,"flow");secret=field(d,"poll_secret");const auto browser=field(d,"url");bool validURL=browser.find("https://accounts.google.com/")==0||browser.find("https://appleid.apple.com/")==0;
#ifdef GAMEDEBUG
   if(getenv("CS_SOCIAL_REVIEW"))validURL=browser.find(NetServerUrl())==0;
#endif
   if(!proof(flow)||!proof(secret)||!validURL){failed(u8"올바르지 않은 인증 응답입니다.");return;}message=u8"브라우저에서 인증한 뒤 게임으로 돌아와 주세요.";nextPoll=clock()+2;
#ifdef GAMEDEBUG
   if(getenv("CS_SOCIAL_REVIEW"))return;
#endif
   if(!Application::getInstance()->openURL(browser))failed(u8"브라우저를 열지 못했습니다.");return;
  }
  const std::string status=field(d,"status");if(status=="error"||status=="cancelled"){failed(field(d,"error")=="link_taken"?u8"다른 게임 계정에 연결된 소셜 계정입니다.":u8"인증이 취소되었거나 실패했습니다. 다시 시도해 주세요.");return;}
  if(status!="ready"){nextPoll=clock()+2;return;}
  if(field(d,"intent")!=(linking?"link":reauth?"reauth":"login")){failed(u8"인증 요청이 일치하지 않습니다. 다시 시도해 주세요.");return;}
  const auto meta=field(d,"meta");const long long user=NetPeekMeta(meta,"#user"),revision=NetPeekMeta(meta,"#revision");const auto token=NetPeekMetaStr(meta,"#token");
  if(user<=0||token.empty()||((linking||reauth)&&user!=expectedUser)){failed(u8"현재 게임 계정과 다른 계정입니다. 기존 계정으로 인증해 주세요.");return;}
  sToken=token;sLocalLogin=false;sNeedRelogin=false;sSaveWait=0;inProgress=false;++loopGeneration;flow.clear();secret.clear();ticket.clear();
  if(linking){if(selectedProvider==LOGIN_GOOGLE)linkedGoogle=true;else linkedApple=true;nextProviders=-1;message=u8"계정 연결이 완료되었습니다.\n현재 진행 상황이 보존됩니다.";return;}
  if(reauth){nextProviders=-1;message=u8"다시 로그인했습니다.";linkView=false;return;}
  GameSetAccountReady(false);session=true;profileName.clear();profileProvider.clear();profilePicture.clear();linkedGoogle=linkedApple=false;nextProviders=-1;message.clear();gNetUserId=user;gNetRevision=revision;sLoginChoiceWaiting=false;sBootResult=NETRESULT_NONE;sBootStep=NETBOOT_LOAD;sDirty=false;sNeedReload=false;NetRequest(NETREQ_LOAD);
  ServerWriteFile("login-resume.dat",selectedProvider==LOGIN_GOOGLE?"social-google":"social-apple");rememberedGuestLogin=0;
 });network::HttpClient::getInstance()->send(req);req->release();
}
bool start(int provider,bool link){
 if(!available(provider)||busy()||fetching||Mailbox::maintenance()||NetIsBusy())return false;
 if(link&&(sToken.empty()||sLocalLogin)){message=u8"서버에 연결된 게임 계정에서 연결할 수 있습니다.";return false;}
 if(!link&&drawHandle==MD_TITLE&&(sTermsWaiting||sTermsAgreed<=0)){message=u8"이용약관 동의를 먼저 완료해 주세요.";return false;}
 if(sDirty&&!(session&&sNeedRelogin&&!link)){NetFlush();message=u8"진행 상황을 저장하고 있습니다. 잠시 후 다시 시도해 주세요.";return false;}
 returnURI=beginReturn();if(returnURI.empty()){message=u8"인증을 받을 창구를 열지 못했습니다.";return false;}
 selectedProvider=provider;linking=link;reauth=!link&&drawHandle!=MD_TITLE;expectedUser=(link||reauth)?gNetUserId:0;
 if(!link&&!reauth){sBootStep=NETBOOT_NONE;sBootResult=NETRESULT_NONE;sLoginChoiceWaiting=false;}
 ++generation;flow.clear();secret.clear();ticket.clear();message=u8"인증 창을 열고 있습니다.";inProgress=true;expires=clock()+300;request(1);return true;
}
void cancel(){++generation;++loopGeneration;inProgress=fetching=false;flow.clear();secret.clear();ticket.clear();message=u8"로그인을 취소했습니다. 진행 상황은 유지됩니다.";if(!linking&&!reauth){sLoginChoiceWaiting=true;sBootStep=NETBOOT_NONE;sBootResult=NETRESULT_NONE;}}
void receiveURL(const char* value){if(!inProgress||!value)return;const std::string url=value,prefix=returnURI+"?";if(url.compare(0,prefix.size(),prefix)!=0)return;
 const auto param=[&](const char* name){const std::string needle=std::string(name)+"=";size_t at=url.find(needle,prefix.size());if(at==std::string::npos||(at>prefix.size()&&url[at-1]!='&'))return std::string();at+=needle.size();return url.substr(at,url.find('&',at)-at);};
 if(param("flow")!=flow||!proof(param("ticket")))return;ticket=param("ticket");nextPoll=0;message=u8"게임 계정을 확인하고 있습니다.";
}
void tick(){
 if(!UsingServer())return;
 if(session&&sNeedRelogin&&!busy()){linkView=true;message=u8"로그인이 만료되었습니다. 기존 소셜 계정으로 다시 인증해 주세요.";}
 if(fetching)return;
 if(inProgress){if(clock()>expires){failed(u8"인증 시간이 만료되었습니다. 다시 시도해 주세요.");return;}if(!flow.empty()&&clock()>=nextPoll){nextPoll=clock()+2;request(2);}return;}
 if(clock()>=nextProviders){nextProviders=clock()+60;request(0);}
}
void refreshProviders(){nextProviders=-1;}
void accountRequest(int action){ // 0 status, 1 schedule deletion, 2 cancel deletion
 if(accountBusy||!UsingServer()||gNetUserId<=0||sToken.empty()){
  message=u8"계정 관리는 온라인 로그인 후 이용할 수 있습니다.";return;
 }
 auto req=new(std::nothrow) network::HttpRequest();if(!req)return;
 accountBusy=true;const auto user=gNetUserId;
 req->setUrl(std::string(NetServerUrl())+"/v1/account");
 req->setRequestType(action==0?network::HttpRequest::Type::GET:action==1?network::HttpRequest::Type::DELETE:network::HttpRequest::Type::POST);
 req->setHeaders({"Authorization: Bearer "+sToken,"Content-Type: text/plain; charset=utf-8"});
 req->setResponseCallback([action,user](network::HttpClient*,network::HttpResponse* response){
  accountBusy=false;if(user!=gNetUserId)return;
  if(!response||response->getResponseCode()!=200){message=u8"계정 요청에 실패했습니다. 연결을 확인하고 다시 시도해 주세요.";return;}
  std::string body;if(response->getResponseData())body.assign(response->getResponseData()->begin(),response->getResponseData()->end());
  accountDeleteAt=NetPeekMeta(body,"#delete_at");accountDeleteKnown=true;
  message=action==1?u8"탈퇴가 예약되었습니다.":action==2?u8"탈퇴 예약을 취소했습니다.":"";
 });
 network::HttpClient::getInstance()->send(req);req->release();
}
void prepareReview(){
#ifdef GAMEDEBUG
 if(!getenv("CS_SOCIAL_REVIEW"))return;
 sToken="review-existing";sTermsAgreed=1;sTermsWaiting=false;sTermsBody.clear();sTermsSent=true;sLocalLogin=false;sDirty=false;sNeedReload=sNeedRelogin=false;sBootStep=NETBOOT_DONE;sBootResult=NETRESULT_OK;sLoginChoiceWaiting=true;gNetUserId=111;gNetRevision=7;
#endif
}
void expireReview(){
#ifdef GAMEDEBUG
 if(!getenv("CS_SOCIAL_REVIEW"))return;session=true;sToken.clear();sNeedRelogin=true;sDirty=true;sHold=0;sSaveWait=0;linkView=true;
#endif
}
}
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
#include <jni.h>
extern "C" JNIEXPORT void JNICALL Java_org_cocos2dx_cpp_AppActivity_nativeSocialAuthReturn(JNIEnv* env,jclass,jstring raw){const char* chars=env->GetStringUTFChars(raw,nullptr);const std::string url=chars?chars:"";if(chars)env->ReleaseStringUTFChars(raw,chars);cocos2d::Director::getInstance()->getScheduler()->performFunctionInCocosThread([url](){SocialAuth::receiveURL(url.c_str());});}
#endif

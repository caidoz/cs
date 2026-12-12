// Executes the shipped queue/transport code with explicit clock/network fixtures.
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <functional>
#include <map>
#include <string>
#include <vector>
#include "../../Classes/Funnel.h"
#include "../../cocos2d/external/json/document.h"
#ifndef FUNNEL_TEST_RELEASE
#define GAMEDEBUG
#endif
static long long gNetUserId=10;
static bool sLocalLogin=false;
static std::string sToken="isolated-test-token",url="http://127.0.0.1:12345";
static bool UsingServer(){return !url.empty();}
static const char* NetServerUrl(){return url.c_str();}
static std::map<std::string,std::string> files;static int writes=0;
static bool ServerReadFile(const char* name,std::string& text){auto i=files.find(name);if(i==files.end())return false;text=i->second;return true;}
static bool ServerWriteFile(const char* name,const std::string& text){files[name]=text;++writes;return true;}
namespace Mailbox {static bool maintenance(){return false;}}
namespace network {
struct HttpClient;
struct HttpResponse {
 int status;std::vector<char> data;
 HttpResponse(int code,const std::string& text):status(code),data(text.begin(),text.end()){}
 int getResponseCode(){return status;}bool isSucceed(){return status==200;}
 const std::vector<char>* getResponseData(){return &data;}
};
struct HttpRequest {
 enum class Type{POST};std::string body,endpoint;
 std::function<void(HttpClient*,HttpResponse*)> callback;
 void setUrl(const std::string& s){endpoint=s;}void setRequestType(Type){}
 void setHeaders(const std::vector<std::string>&){}void setRequestData(const char* p,size_t n){body.assign(p,n);}
 void setResponseCallback(const std::function<void(HttpClient*,HttpResponse*)>& f){callback=f;}
 void release(){}
};
static std::vector<HttpRequest*> sent;
struct HttpClient {static HttpClient* getInstance(){static HttpClient h;return &h;}void send(HttpRequest* r){sent.push_back(r);}};
}
#include "../../Classes/FunnelProtocol.inc"
static void readyClock(){Funnel::lastAttempt=-1000;Funnel::nextAt=0;}
static void ack(int code=200,const std::string& overrideBody=""){
 auto* r=network::sent.back();network::HttpResponse response(code,overrideBody.empty()?r->body:overrideBody);r->callback(network::HttpClient::getInstance(),&response);
}
int main(){
#ifndef FUNNEL_TEST_RELEASE
 _putenv_s("CS_QA_FUNNEL","");_putenv_s("CS_QA_ACCOUNT_PATH","C:/work/output/funnel/client/");
 Funnel::Mark(Funnel::LoginReady);Funnel::Tick();assert(network::sent.empty());
 _putenv_s("CS_QA_FUNNEL","1");
 // Even an opted-in debug fixture cannot send to production.
 url="https://api.bigpixel.kr";Funnel::Mark(Funnel::LoginReady);Funnel::Tick();assert(network::sent.empty());url="http://127.0.0.1:12345";
#endif
 Funnel::Mark(Funnel::LoginReady);int after=writes;
 for(int i=0;i<10000;++i)Funnel::Mark(Funnel::LoginReady);assert(writes==after);
 Funnel::Tick();assert(network::sent.size()==1&&network::sent.back()->body.size()<128);
 // New events arriving during a request must survive its older ACK.
 Funnel::Mark(Funnel::NameOpen);ack();assert((Funnel::state.acked&(1ull<<Funnel::NameOpen))==0);
 Funnel::Tick();assert(network::sent.size()==1);readyClock();Funnel::Tick();assert(network::sent.size()==2);ack(503);
 assert((Funnel::state.acked&(1ull<<Funnel::NameOpen))==0);Funnel::Tick();assert(network::sent.size()==2);
 readyClock();Funnel::Tick();ack();assert(Funnel::state.acked==Funnel::state.seen);
 // Persisted queue survives cold process-state reset; ACKed events do not resend.
 Funnel::Mark(Funnel::Merge);Funnel::state=Funnel::State();readyClock();Funnel::Tick();assert((Funnel::state.seen&(1ull<<Funnel::Merge))!=0);ack();
 const auto firstSeen=Funnel::state.seen;
 gNetUserId=20;Funnel::Mark(Funnel::CastleOpen);assert(Funnel::state.seen==(1ull<<Funnel::CastleOpen));
 readyClock();Funnel::Tick();gNetUserId=10;Funnel::Mark(Funnel::Cannon);ack();assert(Funnel::state.user==10&&Funnel::state.acked==firstSeen);
 readyClock();Funnel::Tick();ack();
 // Corrupt ownership in an account-scoped file cannot bind another user's events.
 files["funnel-v1-30.dat"]="F1 10 123 7 7 7 7";gNetUserId=30;Funnel::Mark(Funnel::NameChecked);assert(Funnel::state.seen==(1ull<<Funnel::NameChecked));
 readyClock();Funnel::Tick();ack(404);const auto count=network::sent.size();readyClock();Funnel::Flush();assert(network::sent.size()==count);
 gNetUserId=40;Funnel::Mark(Funnel::GearEquipped);readyClock();Funnel::Tick();ack(200,"{\"v\":1,\"first\":\"0000000000000000\",\"daily\":\"0000000000000000\"}");assert(Funnel::state.acked==0);
 readyClock();Funnel::Tick();ack();Funnel::state.day-=1;Funnel::Mark(Funnel::ShopOpen);assert(Funnel::state.daily==(1ull<<Funnel::ShopOpen));
 gNetUserId=0;sToken.clear();Funnel::Mark(Funnel::LoginBegin);Funnel::Mark(Funnel::Cannon);
 gNetUserId=50;sToken="another-isolated-token";Funnel::Mark(Funnel::LoginReady);
 assert(Funnel::state.seen==((1ull<<Funnel::LoginBegin)|(1ull<<Funnel::LoginReady)));
 assert(Funnel::state.daily==Funnel::state.seen);
 for(auto* r:network::sent)delete r;
 std::puts("PASS shipped funnel queue: batching, debounce, loss/restart, account isolation, exact ACK, old server, debug exclusion; no game state exists in fixture");
}

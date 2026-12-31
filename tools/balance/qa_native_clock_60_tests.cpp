// Exercise the real QA clock with a minimal Director and no game/account input.
#include <cassert>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <string>
namespace cocos2d {
struct EventCustom {};
struct EventDispatcher {
 template<class F> void addCustomEventListener(const char*,F){}
};
class Director {
protected: float _deltaTime=0;
public:
 inline static constexpr const char* EVENT_BEFORE_UPDATE="before";
 inline static constexpr const char* EVENT_AFTER_DRAW="after";
 float interval=0;EventDispatcher events;
 static Director* getInstance(){static Director d;return &d;}
 void setAnimationInterval(float seconds){interval=seconds;}
 EventDispatcher* getEventDispatcher(){return &events;}
 float delta()const{return _deltaTime;}
};
}
#include "qa_native_clock.h"
int main(int argc,char** argv){
 assert(argc==2);const auto root=std::filesystem::absolute(argv[1]);
 std::filesystem::create_directories(root);
 const auto account=root.generic_string()+"/";
 const auto input=(root/"clock.txt").generic_string(),output=(root/"clock-progress.txt").generic_string(),profile=(root/"frame-profile.json").generic_string();
 {std::ofstream f(input);f<<1000000000<<' '<<7;}
 _putenv_s("CS_DEBUG_LOCAL_SAVE","1");_putenv_s("CS_QA_ACCOUNT_PATH",account.c_str());
 _putenv_s("CS_QA_NATIVE_CLOCK",input.c_str());_putenv_s("CS_QA_NATIVE_CLOCK_PROGRESS",output.c_str());
 _putenv_s("CS_QA_FRAME_PROFILE",profile.c_str());_putenv_s("CS_QA_NATIVE_REALTIME_START_UNIX","");
 using namespace QANativeClock;
 install();assert(std::abs(cocos2d::Director::getInstance()->interval-1.f/60)<1e-8);
 frame();assert(state().frames==7); // Bootstrap cannot consume active time.
 state().running=true;
 for(int i=0;i<60;++i)frame();
 assert(state().frames==67&&now()==1000000001);
 assert(std::abs(cocos2d::Director::getInstance()->delta()-1.f/60)<1e-8);
 for(int i=0;i<540;++i)frame();
 assert(state().frames==607&&now()==1000000010);
 freeze();for(int i=0;i<60;++i)frame();assert(state().frames==607);
 {long long b=0,n=0,t=0;std::ifstream f(output);f>>b>>n>>t;assert(b==1000000000&&n==607&&t==1000000010);}
 state().frozen=false;state().running=false;frame();assert(state().frames==607);
 state().running=true;renderedFrame();for(int i=0;i<300;++i){frame();renderedFrame();}
 {std::ifstream f(profile);std::string json((std::istreambuf_iterator<char>(f)),{});assert(json.find("\"render_frames\":300")!=std::string::npos&&json.find("\"clock_updates\":300")!=std::string::npos&&json.find("\"target_fps\":60")!=std::string::npos);}
 const auto wall=std::chrono::duration<double>(std::chrono::system_clock::now().time_since_epoch()).count();
 _putenv_s("CS_QA_NATIVE_REALTIME_START_UNIX",std::to_string(wall-120).c_str());
 _putenv_s("CS_QA_NATIVE_REALTIME_EPOCH","1000000000");
 assert(std::abs(now()-1000000120)<=1); // Calendar is elapsed wall time, independently of render count.
 std::puts("PASS 60 rendered frames = 60 single 1/60 updates = one native second; bootstrap/pause/freeze, odd remainder, telemetry, and real-time calendar preserved");
}

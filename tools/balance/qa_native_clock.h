#pragma once
// Linked only into a separate native QA overlay, never the shipping target.
#include <cstdlib>
#include <fstream>
#include <string>
#include <cmath>
#include <chrono>
#include <array>
#include <algorithm>
#include <cstdio>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <GL/gl.h>
#pragma comment(lib,"opengl32.lib")
namespace QANativeClock {
struct State {long long base=0,frames=0;bool frozen=false,ready=false,running=false;std::string output;};
inline State& state(){static State s;return s;}
inline bool enabled(){return std::getenv("CS_QA_NATIVE_CLOCK")!=nullptr;}
inline void setup(){
 auto& s=state();if(s.ready)return;
 const char* path=std::getenv("CS_QA_ACCOUNT_PATH"),*input=std::getenv("CS_QA_NATIVE_CLOCK"),*output=std::getenv("CS_QA_NATIVE_CLOCK_PROGRESS");
 if(!path||!input||!output||!std::getenv("CS_DEBUG_LOCAL_SAVE")||std::string(path).find("/output/rail-story/f2p-native-")==std::string::npos)std::abort();
 std::ifstream file(input);file>>s.base;if(!file||s.base<800000000||s.base>2000000000)std::abort();
 long long remainder=0;if(file>>remainder){if(remainder<0||remainder>=60)std::abort();s.frames=remainder;}
 s.output=output;s.ready=true;
}
inline long now(){
 setup();
 if(const char* start=std::getenv("CS_QA_NATIVE_REALTIME_START_UNIX")){
  const char* epoch=std::getenv("CS_QA_NATIVE_REALTIME_EPOCH");if(!epoch)std::abort();
  const double wall=std::chrono::duration<double>(std::chrono::system_clock::now().time_since_epoch()).count();
  return (long)(std::atoll(epoch)+std::max(0.,wall-std::atof(start)));
 }
 return (long)(state().base+state().frames/60);
}
inline void flush(){if(!enabled())return;setup();const auto tmp=state().output+".tmp";{std::ofstream out(tmp);out<<state().base<<' '<<state().frames<<' '<<now()<<'\n';out.flush();if(!out)return;}MoveFileExA(tmp.c_str(),state().output.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);}
inline void freeze(){if(!enabled())return;state().frozen=true;flush();}
struct FixedDirector: cocos2d::Director {
 static void setDelta(){auto field=&FixedDirector::_deltaTime;cocos2d::Director::getInstance()->*field=1.f/60.f;}
};
inline void frame(){
 if(!enabled())return;setup();FixedDirector::setDelta();
 if(state().running&&!state().frozen)++state().frames;
 if(state().running&&!state().frozen&&state().frames%60==0)flush();
 static bool vsync=false;if(!vsync){
  using Swap=BOOL(WINAPI*)(int);auto swap=(Swap)wglGetProcAddress("wglSwapIntervalEXT");if(swap){swap(0);vsync=true;}
 }
}
inline void renderedFrame(){
 const char* path=std::getenv("CS_QA_FRAME_PROFILE");if(!path)return;
 using Clock=std::chrono::steady_clock;
 static Clock::time_point previous;static bool ready=false;
 static std::array<double,300> intervals;static int count=0;static long long firstTick=0;
 if(!state().running||state().frozen){ready=false;count=0;return;}
 const auto now=Clock::now();
 if(!ready){previous=now;firstTick=state().frames;ready=true;return;}
 intervals[count++]=std::chrono::duration<double,std::milli>(now-previous).count();previous=now;
 if(count!=(int)intervals.size())return;
 double total=0;for(double ms:intervals)total+=ms;
 std::sort(intervals.begin(),intervals.end());
 const auto temp=std::string(path)+".tmp";
 if(FILE* f=std::fopen(temp.c_str(),"w")){
  std::fprintf(f,"{\"render_frames\":300,\"clock_updates\":%lld,\"target_fps\":60,\"fixed_delta\":%.9f,\"fps\":%.3f,\"mean_ms\":%.3f,\"p95_ms\":%.3f,\"max_ms\":%.3f}\n",state().frames-firstTick,1./60.,300000./total,total/300,intervals[284],intervals[299]);
  std::fclose(f);MoveFileExA(temp.c_str(),path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
 }
 count=0;firstTick=state().frames;
}
inline void install(){
 if(!enabled())return;setup();auto* director=cocos2d::Director::getInstance();
 director->setAnimationInterval(1.f/60.f);
 director->getEventDispatcher()->addCustomEventListener(cocos2d::Director::EVENT_BEFORE_UPDATE,[](cocos2d::EventCustom*){frame();});
 director->getEventDispatcher()->addCustomEventListener(cocos2d::Director::EVENT_AFTER_DRAW,[](cocos2d::EventCustom*){renderedFrame();});
}
}
bool QAF2PExtrasFrame();
bool QAF2PJourneyEntry();
bool QAF2PCommonModal();
bool QAF2PStepDrag();

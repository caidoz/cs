#include "../../Classes/RaidBossEntrance.h"
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
 for(float outside:{900.f,1400.f,2000.f})for(float speed:{.004f,.008f,.016f}){
  const float start=1.35f,stop=.8f,visible=544.f,destination=490.f;
  const auto pose=[&](float x){return RaidBossEntrance::center(outside,visible,destination,start,stop,speed,x);};
  assert(pose(start)==outside&&pose(stop)==destination);
  float previous=outside;
  for(int tick=0;tick<=15000;++tick){
   const float x=std::max(stop,start-speed*tick/60.f),now=pose(x);
   assert(std::isfinite(now)&&now<=previous+.01f&&now>=destination-.01f);
   if(tick>=181)assert(now<=visible+.1f);
   previous=now;
  }
  const float boundary=start-speed*RaidBossEntrance::EntrySeconds;
  assert(std::abs(pose(boundary+speed*.001f)-pose(boundary-speed*.001f))<.05f);
 }
 std::puts("PASS boss entrance: fully outside start, visible body by 3s, monotonic march and continuous transition");
}

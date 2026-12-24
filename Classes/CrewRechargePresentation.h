#pragma once
#include <algorithm>
#include <cstdint>
#include <cmath>
// Cosmetic interpolation only. The run's crewReady remains authoritative.
struct CrewRechargePresentation {
 static constexpr float FillSeconds=.35f;
 int waiting=-1;
 float amount=1.f,from=1.f,target=1.f,age=FillSeconds,readyAge=-1.f;
 std::uint64_t frame=~std::uint64_t(0);
 // The cast turn is consumed by finishCrewTurn; only intervening waits recharge.
 static float progress(int left,int interval){return std::max(0.f,std::min(1.f,1.f-left/(float)std::max(1,interval-1)));}
 void sample(int left,int interval,float delta,std::uint64_t stamp){
  if(frame==stamp)return;
  frame=stamp;delta=std::max(0.f,std::min(.1f,delta));
  const float next=progress(left,interval);
  if(waiting<0){waiting=left;amount=from=target=next;age=FillSeconds;readyAge=-1.f;return;}
  if(left!=waiting){
   from=amount;target=next;age=0;
   if(left>waiting){from=amount=next;readyAge=-1.f;}
   else readyAge=left==0?0.f:-1.f;
   waiting=left;
  }
  age=std::min(.35f,age+delta);
  const float t=age/FillSeconds,ease=1.f-(1.f-t)*(1.f-t)*(1.f-t);
  amount=from+(target-from)*ease;
  if(readyAge>=0)readyAge+=delta;
 }
 float glow()const{
  const float t=(readyAge-FillSeconds)/.6f;
  return t>0&&t<1?std::sin(t*3.14159265f):0.f;
 }
};

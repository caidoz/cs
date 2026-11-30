#pragma once
#include <algorithm>
#include <cmath>
namespace Gatling {
// Integrated angular velocity: spin up, sustained fire, then a short coast.
inline float angle(int age,int release,int lastLaunch){
 const float t=std::max(0.f,(float)(age-release+12));
 const float wind=std::min(12.f,t);
 float phase=.035f*wind*wind;
 if(t>12){
  const float steady=std::max(0.f,(float)(lastLaunch-release+3));
  const float running=std::min(t-12,steady);
  const float coast=std::min(16.f,std::max(0.f,t-12-steady));
  phase+=.84f*running+.84f*(coast-coast*coast/32.f);
 }
 return phase;
}
}

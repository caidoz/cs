#pragma once
#include <algorithm>

namespace TitleCruise {
constexpr float Arrival=2.4f,Ramp=1.6f,Speed=4.f;
// Integrated smooth velocity: a seamless, very slow cruise after arrival.
inline float distance(float age){
 const float t=std::max(0.f,age-Arrival);
 if(t>=Ramp)return Speed*(t-Ramp*.5f);
 const float r=t/Ramp;return Speed*Ramp*(r*r*r-.5f*r*r*r*r);
}
}

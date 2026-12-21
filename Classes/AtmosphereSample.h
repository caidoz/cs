#pragma once
#include <algorithm>
#include "GameBgm.h"
namespace AtmosphereSample {
// Sample branch only. No progression, receipts or combat model lives here.
constexpr bool Build=true;
constexpr float Duration=38.f;
enum Beat { Parked, Rush, Omen, Threat, Relief, Rest };
inline Beat beat(float t){return t<8?Parked:t<22?Rush:t<25?Omen:t<31?Threat:t<36?Relief:Rest;}
inline float unit(float x){return std::max(0.f,std::min(1.f,x));}
inline float ease(float x){x=unit(x);return x*x*(3-2*x);}
inline float travel(float t){
 // Integrated soft start/stop. The background and wheel rims share this distance.
 if(t<=8)return 0;
 if(t<10){const float a=t-8;return 150*(a*a*a/4-a*a*a*a/16);}
 if(t<20)return 150*(t-9);
 if(t<22){const float a=t-20;return 1650+150*(a-a*a*a/4+a*a*a*a/16);}
 return 1800;
}
inline int music(float t){const auto b=beat(t);return b==Rush?GameBgm::SampleRush:b==Omen||b==Threat?GameBgm::SampleTension:GameBgm::SamplePeace;}
}
int AtmosphereSampleMusicScene();

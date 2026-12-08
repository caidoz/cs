#pragma once
#include <algorithm>
#include <cmath>
namespace BaseCamp {
inline float ease(float age,float begin,float end){float t=std::max(0.f,std::min(1.f,(age-begin)/(end-begin)));return t*t*(3.f-2.f*t);}
// Boarding: each actor runs to the castle, jumps up at full size and walks in through the gate.
// 0..BoardRun runs, BoardRun..BoardJump is in the air, the rest goes through the gate.
static constexpr float BoardRun=.42f,BoardJump=.78f;
inline float boarding(float age,int actor){return age<0?0:std::max(0.f,std::min(1.f,(age-actor*.12f)/.78f));}
inline float gateOpen(float age){return age<0?0:ease(age,.08f,.30f)*(1.f-ease(age,1.15f,1.45f));}
inline float gateShow(float age){return age<0?0:ease(age,0,.14f)*(1.f-ease(age,1.50f,1.72f));}
inline float closure(float age){return age<0?0:ease(age,1.15f,1.65f);}
inline float accelerationSeconds(int castle=0){return 1.2f+3.6f*std::max(0,std::min(18,castle))/18.f;}
inline float travel(float age,int castle=0){const float t=std::max(0.f,std::min(1.f,(age-1.65f)/accelerationSeconds(castle)));return t*t*t;}
inline float distance(float age,int castle=0){return 110.f*3.25f*accelerationSeconds(castle)*travel(age,castle)/3.f;}
inline float speed(float age,int castle=0){const float t=std::max(0.f,std::min(1.f,(age-1.65f)/accelerationSeconds(castle)));return 110.f*3.25f*t*t;}
inline float arrivalProgress(float t,int castle){t=std::pow(std::max(0.f,std::min(1.f,t)),1.f+.5f*std::max(0,std::min(18,castle))/18.f);return t*t*t*(10+t*(-15+6*t));}
inline float uiExit(float age){return age<0?0:ease(age,0,.40f);}
inline float duration(int castle=0){return 1.65f+accelerationSeconds(castle);}
inline float wander(float time,int actor){return std::sin(time*.62f+actor*2.1f);}
}

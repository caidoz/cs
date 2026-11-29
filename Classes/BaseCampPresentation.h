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
inline float travel(float age){return age<0?0:ease(age,1.65f,2.85f);}
inline float uiExit(float age){return age<0?0:ease(age,0,.40f);}
inline float duration(){return 2.85f;}
inline float wander(float time,int actor){return std::sin(time*.62f+actor*2.1f);}
}

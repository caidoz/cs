#pragma once
#include <algorithm>
// One reversible presentation grammar; all values are UI-only logical pixels.
namespace LobbyUiMotion {
enum Group { Upper, Lower, CastleName, Region, Side };
struct Pose {float x=0,y=0,scale=1,alpha=1;};
constexpr float Duration=.42f;
inline float ease(float value){const float t=std::max(0.f,std::min(1.f,value));return 1.f-(1.f-t)*(1.f-t)*(1.f-t);}
inline Pose pose(Group group,float entrance,float departure,float width,float height,int row=0){
 const float delay=group==Upper?.36f:group==Region?.50f:group==CastleName?.58f:group==Lower?.68f:.78f+std::max(0,row)*.035f;
 const float entered=entrance<0?1.f:ease((entrance-delay)/Duration);
 const float exited=departure<0?0.f:1.f-ease(1.f-departure/Duration);
 const float hidden=std::max(1.f-entered,exited),s=width/640.f;
 Pose out;
 if(group==Upper)out.y=(height+120*s)*hidden;
 else if(group==Lower)out.y=-(height+120*s)*hidden;
 else if(group==CastleName)out.x=(width+80*s)*hidden;
 else if(group==Region)out.x=-(width+80*s)*hidden;
 else {out.y=-28*s*hidden;out.scale=1.f-.45f*hidden;out.alpha=1.f-hidden;}
 return out;
}
}

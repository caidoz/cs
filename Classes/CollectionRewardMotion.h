#pragma once
#include <algorithm>
#include <cmath>
namespace CollectionRewardMotion {
enum Kind {Other,Gear,Crew,Ore,Essence};
enum {Drop=7,NormalSettle=9,RareSettle=26};
inline bool valuable(Kind kind,int detail,int stars){
 return ((kind==Gear||kind==Crew)&&stars>=5)||(kind==Ore&&(detail==5||detail==6))||(kind==Essence&&(detail==18||detail==40));
}
struct Pose {float y=0,scale=1,angle=0,impact=0;};
inline int duration(bool rare){return Drop+(rare?RareSettle:NormalSettle);}
inline Pose pose(int elapsed,bool rare){
 Pose p;if(elapsed<Drop){const float t=std::max(0.f,elapsed/(float)Drop);p.y=64*(1-t)*(1-t)*(1-t);p.scale=.75f+.25f*t;return p;}
 const float t=std::min(1.f,(elapsed-Drop)/(float)(rare?RareSettle:NormalSettle)),remain=1-t;
 p.scale=1+(rare?.22f:.07f)*remain*remain;
 p.angle=rare?std::sin(t*18.8495559f)*6*remain:0;
 p.y=-4*std::sin(t*3.14159265f)*remain;
 p.impact=std::max(0.f,1-(elapsed-Drop)/8.f);return p;
}
}

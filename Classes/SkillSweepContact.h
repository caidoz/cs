#pragma once
#include <algorithm>
#include <cmath>
namespace SkillSweepContact {
// Open-rectangle segment intersection. A boundary touch alone is not a hit.
inline bool crossing(float x0,float y0,float x1,float y1,float left,float top,float right,float bottom,float& when){
 float enter=0.f,leave=1.f;
 const auto axis=[&](float start,float delta,float lo,float hi){
  if(std::abs(delta)<.00001f)return start>lo&&start<hi;
  float a=(lo-start)/delta,b=(hi-start)/delta;if(a>b)std::swap(a,b);
  enter=std::max(enter,a);leave=std::min(leave,b);return leave-enter>.00001f;
 };
 if(right<=left||bottom<=top||!axis(x0,x1-x0,left,right)||!axis(y0,y1-y0,top,bottom))return false;
 when=(enter+leave)*.5f;return true;
}
}

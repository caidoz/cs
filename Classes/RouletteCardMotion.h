#pragma once
#include <algorithm>
#include <cmath>

// One launch/landing motion for both sides. Rendering only; no run mutation.
namespace RouletteCardMotion {
struct Pose {float x,y,sizeProgress,pulse;};
inline Pose sample(float fromX,float fromY,float toX,float toY,float progress,float scale,float arc=45.f){
 const float p=std::max(0.f,std::min(1.f,progress));
 const float dx=toX-fromX,dy=toY-fromY,distance=std::sqrt(dx*dx+dy*dy);
 const float kick=distance>0?6.f*scale/distance:0;
 if(p<.10f){
  const float t=p/.10f,back=std::sin(t*1.57079633f);
  return {fromX-dx*kick*back,fromY-dy*kick*back,0,1+.06f*std::sin(t*3.14159265f)};
 }
 if(p<.78f){
  const float t=(p-.10f)/.68f,e=1-std::pow(1-t,3.f);
  return {fromX-dx*kick+(dx+dx*kick)*e,
          fromY-dy*kick+(dy+dy*kick)*e+std::sin(t*3.14159265f)*arc*scale,e,1};
 }
 const float t=(p-.78f)/.22f,bounce=std::sin(t*3.14159265f);
 return {toX,toY-8.f*scale*bounce,1,1+.08f*bounce};
}
}

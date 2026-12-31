#pragma once
#include <algorithm>
#include <cmath>
#include <cstdlib>

// Presentation margins in native bottom-up coordinates. Keep the full world
// canvas and every source-pixel scale; only edge-anchored controls move.
namespace PortraitSafeInsets {
struct Insets {int top,bottom;};
struct Native {float top=0,bottom=0;};
inline Native& native(){static Native value;return value;}
inline void setNative(int width,int top,int bottom){
 const float s=width>0?640.f/width:0.f;
 native().top=std::max(0,top)*s;native().bottom=std::max(0,bottom)*s;
}
inline Insets calculate(int width,int height){
 if(width<=0)return {0,0};
#ifdef GAMEDEBUG
 // Isolated content-frame captures already exclude the OS safe areas outside
 // their render canvas. Do not inset that canvas a second time.
 if(std::getenv("CS_QA_CONTENT_FRAME")&&std::getenv("CS_DEBUG_LOCAL_SAVE")&&std::getenv("CS_QA_ACCOUNT_PATH"))return {0,0};
#endif
 const float s=width/640.f;
 const float t=std::max(0.f,std::min(1.f,(height/(float)width-1.33f)/.87f));
 return {(int)std::round(std::max(64*t,native().top)*s),
         (int)std::round(std::max(48*t,native().bottom)*s)};
}
}

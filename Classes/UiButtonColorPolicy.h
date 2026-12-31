#pragma once
#include <algorithm>
#include <cmath>

namespace UiButtonColorPolicy {
constexpr int DarkText=0x142536,LightText=0xFFFFFF,DisabledText=LightText;
constexpr int Blue=0x1976AC,Red=0xC84337,Green=0x72BD32,Yellow=0xFFC400;
inline double channel(int value){const double s=value/255.;return s<=.04045?s/12.92:std::pow((s+.055)/1.055,2.4);}
inline double luminance(int color){return .2126*channel((color>>16)&255)+.7152*channel((color>>8)&255)+.0722*channel(color&255);}
inline double contrast(int a,int b){const double x=luminance(a),y=luminance(b);return (std::max(x,y)+.05)/(std::min(x,y)+.05);}
inline int ink(int){
 // All menu captions share white lettering; the native one-pixel black
 // glyph edge and lower shadow separate them from bright button faces.
 return LightText;
}
}

#pragma once
#include <algorithm>
#include "UiButtonColorPolicy.h"
namespace RaisedButton {
constexpr int Red=UiButtonColorPolicy::Red,Green=UiButtonColorPolicy::Green,Blue=UiButtonColorPolicy::Blue,Yellow=UiButtonColorPolicy::Yellow;
enum Tone { RedTone,GreenTone,BlueTone,YellowTone,NeutralTone };
struct Palette {int face,depth,edge,light;};
inline Tone tone(int fill){
 const int r=(fill>>16)&255,g=(fill>>8)&255,b=fill&255;
 if(std::max(r,std::max(g,b))-std::min(r,std::min(g,b))<32&&std::max(r,std::max(g,b))<160)return NeutralTone;
 if(r>g*.90f&&g>r*.58f&&g>b*1.20f)return YellowTone;
 if(r>g*1.25f&&r>b*1.25f)return RedTone;
 if(g>r*1.05f&&g>b*1.05f)return GreenTone;
 return BlueTone;
}
inline Palette palette(int fill,bool enabled=true){
 // Disabled actions stay neutral, with a dark face and readable light copy.
 if(!enabled)return {0x393939,0x272727,0x171717,0x666666};
 switch(tone(fill)){
  case NeutralTone:return {0x263A49,0x192B37,0x0C1720,0x8299AA};
  case RedTone:return {Red,0xA52F29,0x46221D,0xFF9880};
  case GreenTone:return {Green,0x3C7A24,0x243E18,0xB4E778};
  case YellowTone:return {Yellow,0xCB8300,0x493016,0xFFE96F};
  default:return {Blue,0x176492,0x173749,0x72D6FA};
 }
}
inline int depth(int height,int pixel){return std::max(3*pixel,std::min(9*pixel,height/7));}
inline int press(int height,int pixel){return std::max(pixel,depth(height,pixel)/2);}
}

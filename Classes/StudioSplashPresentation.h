#pragma once
#include <algorithm>
#include <cmath>

// Studio branding only; startup resource jobs keep their original order.
namespace StudioSplash {
constexpr float Duration=2.20f;
constexpr float AssembleEnd=.85f;
struct Layout {float zoom,w,h,top,wordTop;};
inline Layout layout(int width,int height,int sourceW,int sourceH){
 const float w=width*.20f,zoom=w/std::max(1,sourceW),h=sourceH*zoom;
 const float top=height*.5f+(h+18.f+21.f)*.5f;
 return {zoom,w,h,top,top-h-18.f};
}
inline float unit(float x){return std::max(0.f,std::min(1.f,x));}
inline float smooth(float x){x=unit(x);return x*x*(3-2*x);}
// Keep the fully assembled final pose visible until the title actually replaces it.
inline float opacity(float){return 1.f;}
inline float wordOpacity(float age){return smooth((age-.58f)/.30f)*opacity(age);}
inline float wordLift(float age){return 10.f*(1-smooth((age-.58f)/.30f));}
struct Cell {int col,row;};
static const Cell Cells[]={{0,0},{0,2},{0,3},{1,3},{2,3},{2,2},{2,1},{1,1}};
struct Tile {float x,y,zoom,alpha;};
inline Tile tile(int index,float age){
 const auto cell=Cells[index];
 const float t=unit((age-.06f-index*.045f)/.43f),ease=1-std::pow(1-t,3.f);
 const float settle=std::sin(t*3.14159265f)*(1-t)*.09f;
 return {(cell.col-1)*28.f*(1-ease),-(18.f+cell.row*7)*(1-ease),
         .74f+.26f*ease+settle,smooth(t/.65f)*opacity(age)};
}
struct Clock {
 float age=0;
 void advance(float dt){age=std::min(Duration,age+std::max(0.f,std::min(.05f,dt)));}
 bool finished()const{return age>=Duration;}
};
}

#include "../../Classes/SkillHandoffPresentation.h"
#include <cassert>
#include <cstdio>
using namespace SkillHandoff;
static bool close(float a,float b){return std::abs(a-b)<.01f;}
int main(){
 for(float scale:{.5f,1.f,2.f})for(int direction:{-1,1}){
  Point a={320*scale,500*scale},b={(320+direction*180)*scale,550*scale};
  const auto start=pose(0,a,b,scale),launch=pose(Rise,a,b,scale);
  const auto middle=pose(Rise+Flight/2,a,b,scale),land=pose(Rise+Flight,a,b,scale);
  assert(close(start.at.x,a.x)&&close(start.at.y,a.y));
  assert(close(launch.at.x,a.x)&&close(launch.at.y,a.y+18*scale));
  assert(close(land.at.x,b.x)&&close(land.at.y,b.y));
  assert(middle.at.y>(launch.at.y+land.at.y)*.5f+20*scale);
  float previous=a.x;
  for(int frame=0;frame<HeroStart+120;++frame){
   const auto p=pose(frame,a,b,scale);assert(std::isfinite(p.at.x)&&p.zoom>0);
   assert((p.at.x-previous)*direction>=-.001f);previous=p.at.x;
   if(frame>=Rise+Flight)assert(close(p.at.x,b.x)&&close(p.at.y,b.y));
  }
 }
 std::puts("PASS mirrored/scaled arc, exact head endpoints, rise and arrival before hero start, held target anchor");
}

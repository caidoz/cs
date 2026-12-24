#include "../../Classes/StudioSplashPresentation.h"
#include <cassert>
#include <cstdio>

int main(){
 using namespace StudioSplash;
 const auto shortPhone=layout(640,850,192,256),tallPhone=layout(640,1408,192,256);
 assert(std::abs(shortPhone.w-96)<.01f&&std::abs(tallPhone.w-96)<.01f&&shortPhone.zoom==tallPhone.zoom);
 assert(shortPhone.wordPixel==2&&tallPhone.wordPixel==2);
 assert(shortPhone.groupW==96&&tallPhone.groupW==96&&shortPhone.groupH==tallPhone.groupH);
 assert(std::abs(layout(1280,720,192,256).w-192)<.01f&&layout(1280,720,192,256).groupW==192);
 for(int width:{320,640,750,1280}){
  const auto box=layout(width,1408,192,256);const int target=(int)std::round(box.w),pixel=box.wordPixel;
  assert(wordOffset(0,pixel,target)==0&&wordOffset(7,pixel,target)+5*pixel==target);
  for(int i=1;i<8;++i)assert(wordOffset(i,pixel,target)>=wordOffset(i-1,pixel,target)+5*pixel);
 }
 for(int fps:{30,60,120}){
  Clock clock;int draws=0;
  while(!clock.finished()){clock.advance(1.f/fps);assert(++draws<fps*3);}
  assert(draws/(float)fps>=Duration-.001f&&draws/(float)fps<Duration+.05f);
 }
 Clock stalled;stalled.advance(5);assert(stalled.age<=.051f&&!stalled.finished());
 stalled.advance(-1);assert(stalled.age>=0);
 bool occupied[4][3]={};
 for(int i=0;i<8;++i){
  const auto cell=Cells[i];assert(!occupied[cell.row][cell.col]);occupied[cell.row][cell.col]=true;
  const auto landed=tile(i,AssembleEnd);
  assert(std::abs(landed.x)<.001f&&std::abs(landed.y)<.001f&&std::abs(landed.zoom-1)<.001f);
  for(int f=0;f<=220;++f){const auto p=tile(i,f*.01f);assert(p.alpha>=0&&p.alpha<=1&&p.zoom>=.7f&&p.zoom<1.05f);}
 }
 assert(opacity(1.7f)==1&&opacity(Duration)==1&&wordOpacity(0)==0&&wordOpacity(1)==1);
 for(float age:{Duration,3.2f,5.2f,60.f}){
  assert(opacity(age)==1&&wordOpacity(age)==1&&wordLift(age)==0);
  for(int i=0;i<8;++i){const auto p=tile(i,age);assert(p.x==0&&p.y==0&&p.zoom==1&&p.alpha==1);}
 }
 std::puts("PASS 30/60/120fps duration, preload stall guard, eight native cells and visible frozen final pose through loading");
}

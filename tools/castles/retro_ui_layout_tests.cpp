#include "../../Classes/RetroUiLayout.h"
#include <cassert>
#include <iostream>
int main(){
 for(int width:{320,640,960,1280})for(float ratio:{1.33f,2.2f}){
  const auto r=RetroUi::Dialog(width,(int)(width*ratio));const auto close=RetroUi::Close(r,width);
  const float scale=width/640.f;
  const int safeTop=(int)(width*ratio)-AdaptiveUi::portraitTopInset(width,(int)(width*ratio))-(int)(66*scale)-(int)(8*scale),safeBottom=PortraitGame::lobby(width,(int)(width*ratio)).navTop+(int)(8*scale);
  assert(r.top<=safeTop&&r.top-r.h>=safeBottom);
  assert(r.h==RetroUi::Dialog(width,(int)(width*1.33f)).h);
  assert(std::abs((r.top+r.top-r.h)-(safeTop+safeBottom))<=1);
  assert(r.x==(int)(16*scale)&&r.w==width-2*r.x);
  assert(r.x>=0&&r.top-r.h>=0&&r.top<=(int)(width*ratio));
  assert(close.x>=r.x&&close.x+close.w<=r.x+r.w&&close.top<=r.top&&close.top-close.h>=r.top-r.h);
  assert(close.x==r.x+(int)std::round(12*scale));
  assert(close.top==r.top-(int)std::round(4*scale));
  assert(close.w==(int)std::round(56*scale)&&close.h==close.w);
  long long area=0;
  for(int i=0;i<9;++i){const auto a=RetroUi::Slice(r,width,i);assert(a.r.w>0&&a.r.h>0);area+=(long long)a.r.w*a.r.h;
   for(int j=0;j<i;++j){const auto b=RetroUi::Slice(r,width,j);
    const int overlapW=std::min(a.r.x+a.r.w,b.r.x+b.r.w)-std::max(a.r.x,b.r.x);
    const int overlapH=std::min(a.r.top,b.r.top)-std::max(a.r.top-a.r.h,b.r.top-b.r.h);
    assert(overlapW<=0||overlapH<=0);
   }
  }
  assert(area==(long long)r.w*r.h);
  // Resizing a window changes its center and edges, never its corner size.
  auto larger=r;larger.w+=100;larger.h+=200;
  assert(RetroUi::Slice(r,width,0).r.w==RetroUi::Slice(larger,width,0).r.w);
  assert(RetroUi::Slice(r,width,0).r.h==RetroUi::Slice(larger,width,0).r.h);
 }
 std::cout<<"PASS nine-patch coverage, non-overlap, dialog/close bounds and fixed corners at four resolutions and two ratios\n";
}

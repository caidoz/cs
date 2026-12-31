#pragma once
#include <algorithm>
#include "ResourceHeaderLayout.h"
#include "UiButtonSizing.h"
namespace RewardReveal {
constexpr float CardZoom=.42f*1.25f; // 25% larger than the original reward cards.
struct Layout {
 float scale,zoom,w,h,gap,top,bottom,view,content,maximum;
 float ribbonTop,footerTop,footerBottom,dockTop;
 int columns,rows;
 Layout(int width,int height,int count,float headerExtra=0){
  scale=width/640.f;zoom=CardZoom*scale;w=240*zoom;h=332*zoom;gap=12*scale;
  ribbonTop=ResourceHeaderLayout::top(width,height)-ResourceHeaderLayout::Height*scale-16*scale;
  dockTop=AdaptiveUi::portraitBottomInset(width,height)+UiAction::Sizing::navigationHeight((int)(88*scale),true);
  footerBottom=dockTop+16*scale;footerTop=footerBottom+72*scale;
  top=ribbonTop-(128+headerExtra)*scale;bottom=footerTop+24*scale;view=std::max(1.f,top-bottom);
  columns=std::max(1,(int)((width-40*scale+gap)/(w+gap)));
  rows=(count+columns-1)/columns;
  content=rows?rows*h+(rows-1)*gap:0;
  maximum=std::max(0.f,content-view);
 }
 float rowTop(int index,float scroll)const{
  return top-std::max(0.f,(view-content)*.5f)-(index/columns)*(h+gap)+scroll;
 }
 float left(int index,int count,int width)const{
  const int used=std::min(columns,count);
  return (width-(used*w+(used-1)*gap))*.5f+(index%columns)*(w+gap);
 }
};
}

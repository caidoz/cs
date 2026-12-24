#pragma once
#include <algorithm>
#include "UiButtonSizing.h"
#include "PortraitGameLayout.h"
// Identity: flat, sparse retro UI. Color accents belong to the pixel content.
namespace RetroUi {
struct Rect {int x,top,w,h;};
inline int Pixel(int width){return std::max(1,(width+320)/640);}
inline Rect Dialog(int width,int height){
 if(AdaptiveUi::centeredMenu()){
  const int w=(int)(AdaptiveUi::state().layout.width*.90f),h=std::min(height-144,std::max(650,(int)(height*.84f)));
  return {(width-w)/2,(height+h)/2,w,h};
 }
 const float s=width/640.f;const int side=(int)(16*s),gap=(int)(8*s);
 const int top=height-AdaptiveUi::portraitTopInset(width,height)-(int)(66*s)-gap,bottom=PortraitGame::lobby(width,height).navTop+gap;
 const int referenceHeight=(int)(width*1.33f)-(int)(66*s)-gap-bottom+AdaptiveUi::portraitBottomInset(width,height);
 const int h=std::max(1,std::min(referenceHeight,top-bottom));
 return {side,(top+bottom+h)/2,width-2*side,h};
}
inline Rect Close(const Rect& r,int width){const float s=width/640.f;const int edge=AdaptiveUi::centeredMenu()?std::max(UiAction::Sizing::px(UiAction::Sizing::CloseEdge,s),(int)std::ceil(AdaptiveUi::minimumTouch())):UiAction::Sizing::px(UiAction::Sizing::CloseEdge,s),pad=UiAction::Sizing::px(12,s);return {r.x+pad,r.top-UiAction::Sizing::px(4,s),edge,edge};}
struct Patch {Rect r;int row,column;};
inline Patch Slice(const Rect& r,int width,int index){
 const int cap=std::min(6*Pixel(width),std::min(r.w,r.h)/2),row=index/3,col=index%3;
 const int x[]={r.x,r.x+cap,r.x+r.w-cap,r.x+r.w},y[]={r.top,r.top-cap,r.top-r.h+cap,r.top-r.h};
 return {{x[col],y[row],x[col+1]-x[col],y[row]-y[row+1]},row,col};}
}

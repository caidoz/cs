#include "RetroUiLayout.h"
// One analytic nine-patch for every popup. No texture or stretched corners.
void DrawUiPopupFrame(int x,int top,int w,int h){
 if(w<=0||h<=0)return;
 const int alpha=m_lgrpAlpha,color=baseColor,p=RetroUi::Pixel(DX);SetColor(0);
 const RetroUi::Rect bounds={x,top,w,h};
 for(int i=0;i<9;++i){const auto q=RetroUi::Slice(bounds,DX,i);const auto& r=q.r;
  MemRect(r.x,r.top,r.w,r.h,0x111821);
  if(q.row==0)MemRect(r.x,r.top,r.w,p,0xA7AFB8);
  if(q.row==2)MemRect(r.x,r.top-r.h+p,r.w,p,0x66717E);
  if(q.column==0)MemRect(r.x,r.top,p,r.h,0xA7AFB8);
  if(q.column==2)MemRect(r.x+r.w-p,r.top,p,r.h,0x66717E);
 }
 MemRect(x+p,top-p,w-2*p,p,0x070B11);MemRect(x+p,top-h+2*p,w-2*p,p,0x070B11);
 MemRect(x+p,top-p,p,h-2*p,0x070B11);MemRect(x+w-2*p,top-p,p,h-2*p,0x070B11);
 SetColor(color);SetAlpha(alpha);
}
void DrawUiRetroSurface(int x,int top,int w,int h,bool selected,bool enabled){
 if(w<=0||h<=0)return;const int p=RetroUi::Pixel(DX),color=baseColor;SetColor(0);
 MemRect(x,top,w,h,enabled?0x17212C:0x10161D);MemRectFrameThick(x,top,w,h,selected?0x8DB8AE:enabled?0x556473:0x303D49,p);
 if(selected&&h>6*p)MemRect(x+3*p,top-3*p,2*p,h-6*p,0x8DB8AE);SetColor(color);
}
void DrawUiPopupClose(int x,int top,int size){
 if(size<=0)return;
 const int color=baseColor;
 const int cell=std::max(1,size/12),extent=9*cell;
 const int left=x+(size-extent)/2,upper=top-(size-extent)/2;
 SetColor(0);
 // Solid stepped diagonals stay legible without a font or image asset.
 for(int row=0;row<9;++row)for(int col=0;col<9;++col){
  if(std::abs(row-col)<=1||std::abs(row+col-8)<=1)
   MemRect(left+col*cell,upper-row*cell,cell,cell,0xE85454);
 }
 SetColor(color);
}

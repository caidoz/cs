#pragma once
#include "RaisedButtonStyle.h"
// Menu-only presentation. Currency values, item art, and commands come from callers.
namespace MenuUi {
constexpr int Canvas=0x101D30,Surface=0x1B3049,Edge=0x416181;
constexpr int Paper=0xF4ECD9,PaperShade=0xE7DBC1,Ink=0x333333,Muted=0x91AAC2;
constexpr int Blue=0x28659F,Gold=0xE7BC63,Light=0xFFF7E6;
inline RetroUi::Rect detailRect(){
 const float s=DX/640.f;const int w=Min(DX-(int)(32*s),(int)(608*s));
 const int available=DY-AdaptiveUi::portraitTopInset(DX,DY)-AdaptiveUi::portraitBottomInset(DX,DY)-(int)(48*s);
 const int h=Min(w*133/100,available),bottom=AdaptiveUi::portraitBottomInset(DX,DY)+(available-h)/2+(int)(24*s);
 return {(DX-w)/2,bottom+h,w,h};
}
inline bool artwork(const char* path,int x,int top,int w,int h,bool cover=true){
 auto* t=cocos2d::Director::getInstance()->getTextureCache()->addImage(path);if(!t)return false;
 t->setAliasTexParameters();const auto n=t->getContentSizeInPixels();
 if(cover){const float scale=Max(w/n.width,h/n.height);const int sw=Min((int)n.width,(int)(w/scale)),sh=Min((int)n.height,(int)(h/scale));
  DrawMenuBackdropCrop(t,((int)n.width-sw)/2,((int)n.height-sh)/2,sw,sh,x,top,w,h);
 }else {const float scale=Min(w/n.width,h/n.height);const int dw=(int)(n.width*scale),dh=(int)(n.height*scale);
  DrawMenuBackdropCrop(t,0,0,(int)n.width,(int)n.height,x+(w-dw)/2,top-(h-dh)/2,dw,dh);}
 return true;
}
inline void exhibit(int x,int top,int w,int h,bool ground=true){
 // A quiet fitting area: the actual object supplies the detail and colour.
 MemRect(x,top,w,h,0x1A2A34);
 if(!ground)return;
 const int floor=top-(int)(h*.76f);
 MemRect(x,floor,w,Max(1,h-(int)(h*.76f)),0x22363D);
 MemRect(x+16,floor,w-32,1,0x41545A);
}
inline void panel(int x,int top,int w,int h,int fill=Surface,int edge=Edge){
 const int p=Max(1,DX/640),cut=4*p;
 MemRect(x+cut,top-4*p,w-cut*2,h,0x080F1C);
 MemRect(x+cut,top,w-cut*2,h,edge);MemRect(x,top-cut,w,h-cut*2,edge);
 MemRect(x+cut,top-2*p,w-cut*2,h-4*p,fill);MemRect(x+2*p,top-cut,w-4*p,h-cut*2,fill);
}
inline void label(const std::string& value,int x,int top,int w,int h,int pixels=22,int color=Light,bool center=false){
 const int old=fontColor;SetFontColor(color==0x67717B?Ink:color);
 const float z=pixels/(float)(FONT_HEIGHT+_2X)*DX/640.f;
 FittedTextStrSolid(value.c_str(),center?x+w/2:x,top,w,h,z,center?CENTER:LEFT,false);SetFontColor(old);
}
inline void header(const char* title,int x,int top,int w,int command=TOUCH_FUNC_POPUP_CLOSE){
 MemRect(x,top,w,58,Surface);MemRect(x,top-56,w,2,Edge);
 DrawUiOutlinedText(title,x+80,top-8,w-160,40,28,Light);
 if(command)DrawMenuBackButton(x+12,top-4,command);
}
inline void section(const char* title,int x,int top,int w){
 MemRect(x,top-6,4,28,Gold);
 label(title,x+16,top-6,w-32,32,24,Light);
 MemRect(x,top-43,w,1,Edge);
}
inline void action(const char* text,int x,int top,int w,int h,int command,int fill=RaisedButton::Blue,bool enabled=true,UiAction::WidthRole widthRole=UiAction::ContentWidth,UiAction::SizeRole sizeRole=UiAction::MenuActionSize){
 UiAction::Button b;b.text=text;b.command=command;b.fill=fill;b.enabled=enabled;b.sizeRole=sizeRole;b.widthRole=widthRole;
 DrawUiActionButton(x,top,w,h,b);
}
}

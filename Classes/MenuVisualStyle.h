#pragma once
// Menu-only presentation. Currency values, item art, and commands come from callers.
namespace MenuUi {
constexpr int Canvas=0x101D30,Surface=0x1B3049,Edge=0x416181;
constexpr int Paper=0xF4ECD9,PaperShade=0xE7DBC1,Ink=0x25344A,Muted=0x91AAC2;
constexpr int Blue=0x28659F,Gold=0xE7BC63,Light=0xFFF7E6;
inline void panel(int x,int top,int w,int h,int fill=Surface,int edge=Edge){
 const int p=Max(1,DX/640),cut=4*p;
 MemRect(x+cut,top-4*p,w-cut*2,h,0x080F1C);
 MemRect(x+cut,top,w-cut*2,h,edge);MemRect(x,top-cut,w,h-cut*2,edge);
 MemRect(x+cut,top-2*p,w-cut*2,h-4*p,fill);MemRect(x+2*p,top-cut,w-4*p,h-cut*2,fill);
}
inline void label(const std::string& value,int x,int top,int w,int h,int pixels=22,int color=Light,bool center=false){
 const int old=fontColor;SetFontColor(color);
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
}

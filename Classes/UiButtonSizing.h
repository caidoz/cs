#pragma once
#include <algorithm>
#include <cmath>
#include <string>
#include <limits>

namespace UiAction {
// All values below are logical pixels at a 640-pixel viewport width.
enum SizeRole { AutoSize, CompactSize, PriceSize, StandardSize, PrimarySize, ToolSize };
enum Resource { NoResource, GoldResource, GemResource, EnergyResource };
namespace Sizing {
constexpr int Grid=8,MinWidth=80,MinHeight=32,Padding=16,Gap=8;
constexpr int PriceHeight=40,StandardHeight=48,PrimaryHeight=64;
constexpr int PriceMaxWidth=200,CurrencyIcon=24,ActionIcon=32,PrimaryIcon=40;
constexpr int ToolEdge=40,CloseEdge=44,CloseMark=28,TitleHeight=24,TitleGap=8;
constexpr int CompactFont=16,StandardFont=20,PrimaryFont=24;
inline int grid(int value){return (value+Grid-1)/Grid*Grid;}
inline int px(float value,float scale){return (int)std::round(value*scale);}
inline int height(SizeRole role,int requested){
 if(role==ToolSize)return ToolEdge;
 if(role==CompactSize)return MinHeight;
 if(role==PriceSize)return PriceHeight;
 if(role==StandardSize)return StandardHeight;
 if(role==PrimarySize)return PrimaryHeight;
 return grid(std::max(MinHeight,requested));
}
inline int font(int h){return h<=MinHeight?CompactFont:h>=PrimaryHeight?PrimaryFont:StandardFont;}
inline int actionIcon(int h){return h>=PrimaryHeight?PrimaryIcon:ActionIcon;}
inline int resourceWidth(int characters,int digitWidth=10){
 return std::min(PriceMaxWidth,grid(std::max(MinWidth,2*Padding+CurrencyIcon+Gap+characters*digitWidth)));
}
inline std::string amount(long long value){
 std::string digits=std::to_string(std::max(0LL,value));
 for(int i=(int)digits.size()-3;i>0;i-=3)digits.insert((size_t)i,",");
 return digits;
}
inline bool parseAmount(const char* text,long long& value){
 value=0;bool digit=false;
 for(const char* p=text?text:"";*p;++p){if(*p==',')continue;if(*p<'0'||*p>'9')return false;
  if(value>(std::numeric_limits<long long>::max()-(*p-'0'))/10)return false;
  digit=true;value=value*10+*p-'0';}
 return digit;
}
struct Bounds {int x,top,w,h;};
inline Bounds bounds(int x,int top,int w,int h,SizeRole role,float scale,int preferredWidth=0){
 const int logicalH=(int)std::round(h/scale);
 const int outH=px(height(role,logicalH),scale);
 const int logicalW=role==ToolSize?ToolEdge:grid(std::max(MinWidth,preferredWidth?preferredWidth:(int)std::round(w/scale)));
 const int outW=px(logicalW,scale);
 return {x+(w-outW)/2,top+(outH-h)/2,outW,outH};
}
}
}

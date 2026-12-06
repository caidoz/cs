#pragma once
#include <algorithm>
#include <cmath>
#include <string>
#include <limits>

namespace UiAction {
// All values below are logical pixels at a 640-pixel viewport width.
enum SizeRole { AutoSize, CompactSize, PriceSize, StandardSize, PrimarySize, ToolSize, HeaderToolSize, LobbyUtilitySize };
enum Resource { NoResource, GoldResource, GemResource, EnergyResource };
namespace Sizing {
constexpr int Grid=8,MinWidth=80,MinHeight=32,Padding=16,Gap=8;
constexpr int PriceHeight=40,StandardHeight=48,PrimaryHeight=64;
constexpr int LobbyUtilityHeight=52; // User-authored +4px utility row exception.
constexpr int PriceMaxWidth=200,CurrencyIcon=30,ActionIcon=36,PrimaryIcon=44;
constexpr int ToolEdge=40,CloseEdge=44,CloseMark=28,TitleHeight=24,TitleGap=8;
constexpr int ShortcutHeight=96;
constexpr int CompactFont=18,StandardFont=22,PrimaryFont=28;
constexpr int PriceNumberFont=30,RewardNumberFont=28;
constexpr int InkOutline=2,NavCaption=24,NavIdleIcon=60,NavSelectedIcon=64;
inline int navigationHeight(int base,bool selected){return base+(selected?base*16/74:0);}
inline int navigationIcon(int w,int h,bool selected,int scale=1){return std::min((selected?NavSelectedIcon:NavIdleIcon)*scale,std::min(w-12*scale,h-(selected?NavCaption:0)*scale-4*scale));}
inline int grid(int value){return (value+Grid-1)/Grid*Grid;}
inline int px(float value,float scale){return (int)std::round(value*scale);}
inline int height(SizeRole role,int requested){
 if(role==ToolSize)return ToolEdge;
 if(role==HeaderToolSize)return 56;
 if(role==LobbyUtilitySize)return LobbyUtilityHeight;
 if(role==CompactSize)return MinHeight;
 if(role==PriceSize)return PriceHeight;
 if(role==StandardSize)return StandardHeight;
 if(role==PrimarySize)return PrimaryHeight;
 return grid(std::max(MinHeight,requested));
}
inline int font(int h){return h<=MinHeight?CompactFont:h>=PrimaryHeight?PrimaryFont:StandardFont;}
inline int actionIcon(int h){return h>=PrimaryHeight?PrimaryIcon:ActionIcon;}
inline int resourceWidth(int characters,int digitWidth=11){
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
 const int logicalW=role==HeaderToolSize?56:role==ToolSize?ToolEdge:grid(std::max(MinWidth,preferredWidth?preferredWidth:(int)std::round(w/scale)));
 const int outW=px(logicalW,scale);
 return {x+(w-outW)/2,top+(outH-h)/2,outW,outH};
}
}
}

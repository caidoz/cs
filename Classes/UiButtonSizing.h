#pragma once
#include <algorithm>
#include <cmath>
#include <string>
#include <limits>

namespace UiAction {
// All values below are logical pixels at a 640-pixel viewport width.
enum SizeRole { AutoSize, CompactSize, PriceSize, StandardSize, PrimarySize, ToolSize, HeaderToolSize, LobbyUtilitySize, BattleActionSize, LanguageChoiceSize, SettingsFooterSize, SettingsFlagSize, LobbyStartSize, MenuActionSize };
enum WidthRole { ContentWidth, SmallWidth, MediumWidth, LargeWidth };

enum Resource { NoResource, GoldResource, GemResource, EnergyResource };
namespace Sizing {
constexpr int Grid=8,MinWidth=80,MinHeight=32,Padding=16,Gap=8;
constexpr int PriceHeight=48,StandardHeight=48,PrimaryHeight=48;
constexpr int LobbyUtilityHeight=64;
constexpr int SmallWidthPixels=96,MediumWidthPixels=176,LargeWidthPixels=304;
constexpr int PriceMaxWidth=304,CurrencyIcon=30,ActionIcon=36,PrimaryIcon=44;
constexpr int ToolEdge=40,CloseEdge=56,CloseMark=28,TitleHeight=24,TitleGap=8;
constexpr int ShortcutHeight=96;
constexpr int CompactFont=18,StandardFont=22,PrimaryFont=28;
constexpr int PriceNumberFont=30,RewardNumberFont=28;
constexpr int InkOutline=2,NavCaption=24,NavIdleIcon=60,NavSelectedIcon=64;
inline int navigationHeight(int base,bool selected){return base+(selected?base*16/74:0);}
inline int navigationIcon(int w,int h,bool selected,int scale=1){return std::min((selected?NavSelectedIcon:NavIdleIcon)*scale,std::min(w-12*scale,h-(selected?NavCaption:0)*scale-4*scale));}
inline int grid(int value){return (value+Grid-1)/Grid*Grid;}
inline int px(float value,float scale){return (int)std::round(value*scale);}
inline int height(SizeRole role,int requested){
 if(role==LanguageChoiceSize)return std::max(64,requested); // Spacious language grid, with caller-reserved physical touch height.
 if(role==SettingsFooterSize||role==SettingsFlagSize)return 64;
 if(role==BattleActionSize||role==LobbyStartSize||role==MenuActionSize)return requested;
 if(role==ToolSize)return ToolEdge;
 if(role==HeaderToolSize)return 56;
 if(role==LobbyUtilitySize)return LobbyUtilityHeight;
 if(role==CompactSize)return MinHeight;
 if(role==PriceSize)return PriceHeight;
 if(role==StandardSize)return StandardHeight;
 if(role==PrimarySize)return PrimaryHeight;
 // Shared automatic faces grow to the caller's reserved height, rather than
 // silently collapsing tall buttons and their centered captions back to 48px.
 return std::max(StandardHeight,requested);
}
inline int font(int h){return h<=MinHeight?CompactFont:h>=64?PrimaryFont:StandardFont;}
inline int actionIcon(int h){return h>=64?PrimaryIcon:ActionIcon;}
// Only actual currency content may exceed the largest standard pattern.
inline int width(int needed,WidthRole role=ContentWidth,bool longCurrency=false){
 if(role==SmallWidth)return SmallWidthPixels;
 if(role==MediumWidth)return MediumWidthPixels;
 if(role==LargeWidth)return LargeWidthPixels;
 if(needed<=SmallWidthPixels)return SmallWidthPixels;
 if(needed<=MediumWidthPixels)return MediumWidthPixels;
 if(needed<=LargeWidthPixels||!longCurrency)return LargeWidthPixels;
 return grid(needed);
}
inline int resourceWidth(int characters,int digitWidth=11){
 return width(2*Padding+CurrencyIcon+Gap+characters*digitWidth,ContentWidth,true);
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
inline Bounds bounds(int x,int top,int w,int h,SizeRole role,float scale,int preferredWidth=0,WidthRole widthRole=ContentWidth,bool longCurrency=false){
 // Battle controls retain their authored three-column layout and touch area.
 if(role==BattleActionSize||role==LobbyStartSize||role==MenuActionSize)return {x,top,w,h};
 // Settings legal actions share the user-selected two-thirds screen width.
 if(role==SettingsFooterSize)return {x,top,w,px(64,scale)};
 const int logicalH=(int)std::round(h/scale);
 const int outH=px(height(role,logicalH),scale);
 const int logicalW=role==HeaderToolSize?56:role==ToolSize?ToolEdge:width(preferredWidth?preferredWidth:(int)std::round(w/scale),widthRole,longCurrency);
 const int outW=px(logicalW,scale);
 return {x+(w-outW)/2,top+(outH-h)/2,outW,outH};
}
}
}

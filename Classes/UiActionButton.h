#pragma once
#include <algorithm>
#include <vector>
#include "UiButtonSizing.h"

// The only action-button renderer is DrawUiActionButton. Icon painters may draw
// artwork only: no captions, frames, touch registration or disabled-state policy.
namespace UiAction {
enum Content { Text, IconText, SplitIcons };
enum Surface { Raised, LobbyNavigation, Shortcut, PopupClose, SelectionTab, Secondary, PopupAction, SignInProvider, AuthenticationLink };
enum TitleAlign { TitleCenter, TitleLeft, TitleRight };
#pragma pack(push, 4)
struct Icon {
 int image=0,tag=0;
 bool staticArtwork=false;
 void (*paint)(int x,int top,int size,int tag)=nullptr;
 void (*legacyPaint)(int x,int top,int size)=nullptr;
};
struct Button {
 Content content=Text;
 Surface surface=Raised;
 TitleAlign titleAlign=TitleCenter;
 SizeRole sizeRole=AutoSize;
 WidthRole widthRole=ContentWidth;
 Resource resource=NoResource;
 long long amount=-1;
 const char* title=nullptr; // Above the face by default; inlineTitle opts into an action/cost face.
 const char* text="";      // Caption, price or amount inside the face.
 Icon primary,secondary;
 int fill=0x229ACF,command=0,iconSize=40,textColor=0xFFFFFF,navigationIndex=0,fontPixels=0;
 float textZoom=1.f,titleZoom=1.f;
 bool enabled=true,selected=false,pressed=false,claimable=false,compactCaption=false;
 int captionLift=0;
 bool locked=false; // Disabled artwork while inspection input remains available.
 bool inlineTitle=false; // Shared action + title + optional currency/amount layout.
};
#pragma pack(pop)
// Legacy adapters may register input before or after painting. Both use the final face.
struct InputBounds {Sizing::Bounds slot,face;bool enabled;};
// Last primary artwork rectangle lets overlays follow the shared button layout.
inline Sizing::Bounds& primaryIconBounds(){static Sizing::Bounds value={0,0,0,0};return value;}
inline std::vector<InputBounds>& inputBounds(){static std::vector<InputBounds> value;return value;}
inline bool remapInput(int& x,int& top,int& w,int& h){
 for(auto i=inputBounds().rbegin();i!=inputBounds().rend();++i)
  if(i->slot.x==x&&i->slot.top==top&&i->slot.w==w&&i->slot.h==h){
   x=i->face.x;top=i->face.top;w=i->face.w;h=i->face.h;return i->enabled;
  }
 return true;
}
struct Placement {int primary,secondary,text,width;};
inline Placement place(Content type,int width,int size,int textWidth,int pad,int gap){
 if(type==Text)return {0,0,pad,std::max(0,width-2*pad)};
 if(type==SplitIcons){
  const int right=std::max(pad+size+gap,width-pad-textWidth);
  return {pad,std::max(pad+size+gap,right-gap-size),right,std::max(0,width-pad-right)};
 }
 const int group=size+(textWidth?gap+textWidth:0),left=std::max(pad,(width-group)/2);
 return {left,0,left+size+(textWidth?gap:0),textWidth};
}
}
void DrawUiActionButton(int x,int top,int w,int h,const UiAction::Button& button);
int UiSignInProviderImage(bool apple);
void DrawUiOutlinedIcon(const UiAction::Icon& icon,int x,int top,int size,bool enabled=true);
void DrawUiOutlinedText(const char* text,int x,int top,int w,int h,int fontPixels=22,int color=0xFFFFFF);
// Shared content feedback; no input or item-grant behavior.
void DrawUiClaimableFrame(int x,int top,int w,int h,bool claimable);
void DrawUiRedDot(int centerX,int centerY,bool visible=true);
// Artwork-only callback for rewarded-video actions; the button owns its frame.
void DrawLobbyShortcutArtwork(int x,int top,int size,int tag);
void DrawUiVideoArtwork(int x,int top,int size,int tag);

// Same native gear artwork for title and in-game settings tools.
void DrawUiSettingsArtwork(int x,int top,int size,int tag);
void DrawMenuBackArrow(int x,int top,int size,int tag);

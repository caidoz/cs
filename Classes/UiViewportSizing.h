#pragma once
#include "UiButtonSizing.h"

namespace UiViewportSizing {
// Ordinary viewports share one logical composition. Only large split-screen
// layouts apply the density/available-space sizing policy.
constexpr float ReferenceWidth=640,ReferenceHeight=850;
constexpr float MinimumZoom=.85f,MaximumZoom=1.35f;
constexpr float MinimumTargetDp=48;
struct TitleGroup {int width,height,gap,bottom;float zoom;};
inline TitleGroup title(float logicalHeight,float widthDp,float heightDp,float dpPerLogical,bool split,float renderScale){
 if(!split)return {320,48,12,std::max(86,std::min(150,(int)(logicalHeight/9))),1.f};
 const float dp=std::max(.1f,dpPerLogical),style=std::max(1.f,renderScale);
 const float fit=std::min(widthDp/ReferenceWidth,heightDp/ReferenceHeight);
 const float zoom=std::max(MinimumZoom,std::min(MaximumZoom,fit));
 const int minimum=(int)std::ceil(MinimumTargetDp/dp);
 const int desired=std::max(minimum,(int)std::round(48*zoom));
 int units=UiAction::Sizing::grid(std::max(32,(int)std::round(desired/style)));
 int height=(int)std::round(units*style);
 while(height<minimum){units+=UiAction::Sizing::Grid;height=(int)std::round(units*style);}
 const float width=std::max((split?400.f:320.f)*zoom,(split?300.f:240.f)/dp);
 const int gap=(int)std::ceil(std::max(12*zoom,8/dp));
 const int bottom=std::max(height+28,std::max(86,std::min(150,(int)(logicalHeight/9))));
 return {(int)std::round(std::min(576.f,width)),height,gap,bottom,zoom};
}
}

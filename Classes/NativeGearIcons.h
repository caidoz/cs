#pragma once
#include <algorithm>
// Dedicated identities avoid replacing unrelated legacy icons that share a cell.
namespace NativeGearIcons {
enum { GloveFirst=0x8100, Heroes=3, Tiers=8, GloveEnd=GloveFirst+Heroes*Tiers };
inline bool IsGlove(int icon){return icon>=GloveFirst&&icon<GloveEnd;}
inline int Glove(int hero,int tier){return GloveFirst+hero*Tiers+(tier<0?0:tier>=Tiers?Tiers-1:tier);}
inline int Hero(int icon){return (icon-GloveFirst)/Tiers;}
inline int Tier(int icon){return (icon-GloveFirst)%Tiers;}
inline float DisplayZoom(float nativeZoom,float width,float height,float artworkWidth,float artworkHeight){
    if(width<=0||height<=0||artworkWidth<=0||artworkHeight<=0)return nativeZoom;
    return std::min(nativeZoom*1.35f,std::min(width*.96f/artworkWidth,height*.96f/artworkHeight));
}
}

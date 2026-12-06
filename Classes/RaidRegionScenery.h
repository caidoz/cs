#pragma once
#include "LobbySkyCycle.h"
#include "RailDayCycle.h"

namespace RaidRegionScenery {
constexpr int Count=19,BiomeCount=15;
struct DrawStats {int scene=-1,image=-1,layers=0;bool uniform=true,shader=false;};
extern DrawStats LastDraw;
struct Colors {int sky,horizon,farLand,nearLand;};
static const Colors Regions[BiomeCount]={
 {0x64868A,0xA0B4A7,0x66877E,0x385E53}, // marsh
 {0x93867E,0xC1B4A1,0x8E827A,0x625650}, // canyon
 {0x537E8D,0x91B1B3,0x547E87,0x315A63}, // Atlantis
 {0x657B76,0xA2AEA0,0x667C72,0x40574D}, // sewers
 {0x858D75,0xC0C2A3,0x88977D,0x53664E}, // plains
 {0x776B73,0xB49A8A,0x7B6566,0x514247}, // ash
 {0x819AA8,0xD0D9D6,0x91AAB4,0x617C8D}, // ice
 {0x717A91,0xAAAFC0,0x757D96,0x474F68}, // storm
 {0xA0A893,0xD5D3B6,0xA0A28A,0x6C7866}, // light
 {0x938D81,0xC6BAA4,0x968E7F,0x686357}, // quarry
 {0x5A727D,0x92A5A7,0x5E7E80,0x344F58}, // darkness
 {0x877879,0xBCADA0,0x887B7D,0x5D5159}, // dragon gorge
 {0x797588,0xAFA7B4,0x7F788C,0x514B61}, // dead city
 {0x7F6F79,0xAE9295,0x82676E,0x523D4A}, // demon territory
 {0x60667F,0x9C9EB4,0x636C8A,0x3B425D}, // void
};
inline LobbySkyCycle::RGB rgb(int c){return {float((c>>16)&255),float((c>>8)&255),float(c&255)};}
inline int pack(LobbySkyCycle::RGB c){return (int(c.r)<<16)|(int(c.g)<<8)|int(c.b);}
inline int shade(int color,double hour,int layer){
 const auto p=RailDayCycle::palette(hour);
 const auto night=layer==0?rgb(0x060D1C):layer==1?rgb(0x152536):layer==2?rgb(0x1E3540):rgb(0x102832);
 auto day=rgb(color);
 if(p.night>.1f&&p.night<.8f)day=LobbySkyCycle::mix(day,p.horizon,.12f);
 return pack(LobbySkyCycle::mix(day,night,p.night));
}
// Stable authored nineteen-castle route. Combat rosters and scene artwork must
// use the same Biomes entry; the retired ten-stage region formula hid regions 2-14.
static const int Assets[Count]={0,15,1,2,3,4,5,6,7,8,9,10,11,12,13,16,14,17,18};
static const int Biomes[Count]={0,0,1,2,3,4,5,6,7,8,9,10,11,12,13,13,14,14,14};
static const char* Names[Count]={
 u8"늪지대",u8"늪의 폐마을",u8"금단의 계곡",u8"아틀란티스",u8"지하수로",
 u8"아델라인 평원",u8"화염지대",u8"빙하지대",u8"번개지대",u8"빛의 지대",
 u8"골렘협곡",u8"어둠의 협곡",u8"드래곤협곡",u8"망자의 도시",u8"마왕성",
 u8"마왕성 외곽",u8"우주지대",u8"버려진 전초기지",u8"붕괴한 궤도"
};
inline int sceneForStage(int stage){return stage<0?0:stage>=Count?Count-1:stage;}
inline int regionForStage(int stage){return Biomes[sceneForStage(stage)];}
inline const char* name(int stage){return Names[sceneForStage(stage)];}
inline int imageOffset(int stage){const int asset=Assets[sceneForStage(stage)];return asset<BiomeCount?asset*5:(asset-BiomeCount)*5+1;}
inline int sceneForBiome(int biome){for(int i=0;i<Count;++i)if(Biomes[i]==biome)return i;return 0;}
}

// Both layers use the same physical atlas but different crop, palette and travel speed.
void DrawRaidRegionBackdrop(int region,int ground,float travel,double hour);
void DrawRaidRegionPreview(int scene,int x,int top,int w,int h,double hour);

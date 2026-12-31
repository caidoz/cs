#pragma once
#include <algorithm>
#include <cmath>
#include "Data/RegionCombatRoster.h"
#include "RaidRegionScenery.h"

// Adventure progress is independent of the nineteen owned castle models.
namespace AdventureCampaign {
enum { Regions=15, StagesPerRegion=100, TotalStages=Regions*StagesPerRegion };
inline int clamp(int stage){return std::max(0,std::min(TotalStages-1,stage));}
inline int region(int stage){return clamp(stage)/StagesPerRegion;}
inline int local(int stage){return clamp(stage)%StagesPerRegion;}
inline int scene(int stage){return RaidRegionScenery::sceneForBiome(region(stage));}
inline bool finalBoss(int stage,int wave){return local(stage)==99&&wave==14;}
inline int basic(int region,int slot){
 static const int pairs[Regions][2]={
  {ENEMY_SNAIL,ENEMY_TREE},{ENEMY_SLING,ENEMY_BOAR},
  {ENEMY_LIZARD,ENEMY_JELLYFISH},{ENEMY_SLIME,ENEMY_SPIDER},
  {ENEMY_SLING,ENEMY_BOAR},{ENEMY_FLAME,ENEMY_BOAR},
  {ENEMY_SNOWMAN,ENEMY_SLIME},{ENEMY_LIGHTNING,ENEMY_THUNDER},
  {ENEMY_FAIRY,ENEMY_CIRCLE},{ENEMY_SPIDER,ENEMY_BOAR},
  {ENEMY_GHOST,ENEMY_SKELETON},{ENEMY_BOAR,ENEMY_SPIDER},
  {ENEMY_GHOST,ENEMY_SKELETON},{ENEMY_SKELETON,ENEMY_KNIGHT},
  {ENEMY_CIRCLE,ENEMY_CRYSTAL}};
 return pairs[std::max(0,std::min(Regions-1,region))][slot&1];
}
inline int count(int stage,int wave){
 const int n=local(stage);
 if(wave==0)return 1;
 if(finalBoss(stage,wave))return 3;
 if(n<5)return wave<3?1:wave<9?1+(wave+n)%2:2;
 if(n<15)return wave<3?1:wave<9?2:2+(wave+n)%2;
 return wave<3?1+(n+wave)%2:wave<9?2:3;
}
inline bool rareVariant(int stage,int wave){
 const int n=local(stage)+1;
 return (wave==4||wave==9)&&(n==10||n==25||n==50||n==75||n==100);
}
inline int bossIdentity(int npc){return npc==ENEMY_TREE?ENEMY_TREE_RED:npc;}
inline int npc(int stage,int wave,int member=0){
 const int r=region(stage),n=local(stage);
 // The mandatory opening teaches snail, snail, then the single tree boss.
 if(stage==0&&wave<3)return wave==2?ENEMY_TREE_RED:ENEMY_SNAIL;
 if(wave==0)return basic(r,0);
 if(member==0){
  if(finalBoss(stage,wave))return RegionCombat::Rows[r].boss[2];
  // Region gatekeepers occur only at quarter-region milestones.
  if(wave==14&&(n==24||n==49||n==74)){
   const int gate=RegionCombat::Rows[r].boss[n==49?1:0];
   if(gate<54)return gate;
  }
  if(rareVariant(stage,wave))return basic(r,wave==9?1:0)+51; // native red variant
 }
 // Enumerate both identities independently at all three occupied seats.
 const int group=wave/5,slot=wave%5;
 const int combination=(n+group*3+slot)%8;
 const int chosen=basic(r,(combination>>member)&1);
 return member==0&&(wave==4||wave==9||wave==14)?bossIdentity(chosen):chosen;
}
inline int healthPct(int wave){
 static const int curve[15]={40,48,56,64,150,82,92,102,112,270,168,184,200,216,560};
 return curve[std::max(0,std::min(14,wave))];
}
inline int attackPct(int wave){
 static const int curve[15]={35,45,55,65,150,90,100,110,120,240,165,180,195,210,540};
 return curve[std::max(0,std::min(14,wave))];
}
// 17% per region, spread across 100 stages. Never apply 1.17^1500.
inline double growth(int stage){return std::pow(1.17,clamp(stage)/100.0);}
inline int next(int cleared,int receipt){return cleared==receipt&&cleared<TotalStages?cleared+1:cleared;}
}

#pragma once
#include <algorithm>
#include "Data/RegionCombatRoster.h"
#include "RaidRegionScenery.h"
#include "AdventureCampaign.h"

// Authored encounters. IDs refer to existing native monsters, never recoloured
// substitutes from another region. Member zero is the leader; escorts are 1/2.
namespace RegionalEncounter {
enum Pattern { Ordinary, Shell, Regrowth, Timber, Windup, Armor, Exposure, Escort };
inline int region(int stage){return std::max(0,std::min(14,RaidRegionScenery::regionForStage(stage)));}
inline bool boss(int wave){return wave==4||wave==9||wave==14;}
inline bool bossOnly(int npc){
 if(npc<3)return false;
 const int base=3+(npc-3)%51;
 // Native large/controller bosses, plus the authored regional gatekeepers.
 if(base>=ENEMY_FROG)return true;
 for(const auto& row:RegionCombat::Rows)for(int b:row.boss)
  if(b<54?base==b:npc==b)return true;
 return false;
}
inline int ordinary(int r,int slot){
 int pool[4],size=0;
 for(int n:RegionCombat::Rows[r].normal)if(!bossOnly(n)){
  bool duplicate=false;for(int i=0;i<size;++i)duplicate|=pool[i]==n;
  if(!duplicate)pool[size++]=n;
 }
 return size?pool[std::max(0,slot)%size]:ENEMY_SNAIL;
}
inline int count(int stage,int wave,int campaign=-1){
 if(campaign>=0)return AdventureCampaign::count(campaign,wave);
 wave=std::max(0,std::min(14,wave));
 if(region(stage)==0){static const int sizes[15]={1,1,1,2,1,2,2,1,3,1,2,3,2,3,3};return sizes[wave];}
 if(wave==4)return 1;
 if(wave==9)return 2;
 if(wave==14)return 3;
 return wave<3?1:wave<8?2:3;
}
inline int npc(int stage,int wave,int member=0,int campaign=-1){
 if(campaign>=0)return AdventureCampaign::npc(campaign,wave,member);
 const int r=region(stage);wave=std::max(0,std::min(14,wave));
 const auto& roster=RegionCombat::Rows[r];
 if(r==0){
  if(member>0)return wave==14?ENEMY_SNAIL:((wave+member)%2?ENEMY_SNAIL:ENEMY_TREE);
  if(wave==4)return ENEMY_SNAIL_BLACK;
  if(wave==9)return ENEMY_SNAIL_GREEN;
  if(wave==7)return ENEMY_TREE_RED;
  if(wave==14)return ENEMY_FROG;
  return (wave==2||wave==3||wave==6||wave==10||wave==12)?ENEMY_TREE:ENEMY_SNAIL;
 }
 if(member>0)return ordinary(r,wave+member-1);
 if(boss(wave))return roster.boss[wave==4?0:wave==9?1:2];
 return ordinary(r,wave/2);
}
inline Pattern pattern(int stage,int wave,int type){
 if(type==ENEMY_SNAIL_BLACK)return Shell;
 if(type==ENEMY_SNAIL_GREEN&&boss(wave))return Regrowth;
 if(type>=3&&(type-3)%51==ENEMY_TREE-3)return Timber;
 if(!boss(wave))return Ordinary;
 // Each region's two gatekeepers teach the final encounter's response.
 static const Pattern gates[15][2]={
  {Shell,Regrowth},{Windup,Armor},{Regrowth,Exposure},{Armor,Escort},
  {Windup,Escort},{Windup,Exposure},{Timber,Armor},{Exposure,Windup},
  {Armor,Exposure},{Armor,Windup},{Escort,Regrowth},{Windup,Armor},
  {Regrowth,Exposure},{Escort,Armor},{Exposure,Windup}};
 if(wave!=14)return gates[region(stage)][wave==9?1:0];
 return count(stage,wave)>1?Escort:Ordinary;
}
inline bool closed(Pattern p,int turn){return p==Shell&&turn%4<2;}
inline int attackPct(Pattern p,int turn){
 if(p==Regrowth)return 55;
 if(p==Timber)return 125;
 if(p==Windup)return turn%3==2?150:65;
 return 100;
}
inline int healthPct(Pattern p){return p==Timber?140:p==Regrowth?115:100;}
inline long long healing(Pattern p,long long hp,long long max){
 return p==Regrowth&&hp>0&&hp<=max/2?std::min(max-hp,std::max(1LL,max*12/100)):0;
}
inline long long damage(Pattern p,int turn,long long value,bool fire,bool pierce){
 if(value<=0)return 0;
 if(closed(p,turn)&&!pierce)return 1;
 // Element weaknesses are resolved exclusively by CombatElement::matchup.
 if(p==Armor&&!pierce)return std::max(1LL,value*60/100);
 if(p==Exposure)return value*(turn%3==2?170:75)/100;
 return value;
}
inline const char* hint(Pattern p,int turn){
 switch(p){
 case Shell:return closed(p,turn)?u8"껍질 방어: 피해 1 · 방어 무시 또는 껍질 개방을 노리세요":u8"껍질 개방! 연속으로 강한 공격을 집중하세요";
 case Regrowth:return u8"체력 절반 이하 매 행동 12% 회복 · 강한 한 방으로 마무리";
 case Timber:return u8"대지 속성·높은 체력 · 번개 공격 피해 2배";
 case Windup:return turn%3==2?u8"강타 임박! 방어를 확보하세요":u8"3행동마다 강타 · 준비 중 공격을 집중하세요";
 case Armor:return u8"중장갑 · 방어 무시 공격으로 돌파하세요";
 case Exposure:return turn%3==2?u8"약점 노출! 지금 강한 공격을 집중하세요":u8"3행동마다 약점 노출 · 공격을 준비하세요";
 case Escort:return u8"보스와 호위 몬스터 · 광역 공격으로 호위부터 정리";
 default:return u8"한 마리는 단일 집중 · 여러 마리는 광역 공격";
 }
}
}

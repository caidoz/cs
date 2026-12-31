#pragma once
#include "CombatElementRules.h"
#include "Config/BalanceGenerated.h"
// Native slots, damage multipliers and ailments share one source table.
// Element IDs and five debuff IDs remain compatible with existing saves.
namespace BossAttack {
// ShipMainMove gives each of its four cannons one tenth of the hull HP.
// Divide the existing encounter budget in that ratio; never add extra HP.
struct ShipProgress {
 bool active=false;long long cannon[4]={},maximum[4]={},hull=0,hullMax=0;
 int target()const{for(int i=0;i<4;++i)if(cannon[i]>0)return i;return 4;}
 long long health()const{long long hp=hull;for(auto n:cannon)hp+=n;return hp;}
 void reset(long long total,long long remaining){
  *this=ShipProgress();active=true;const long long part=std::max(0LL,total/14);hullMax=std::max(0LL,total-part*4);hull=std::min(hullMax,std::max(0LL,remaining));remaining-=hull;
  for(int i=3;i>=0;--i){maximum[i]=part;cannon[i]=std::min(part,std::max(0LL,remaining));remaining-=cannon[i];}
 }
 long long hit(long long damage){auto& hp=target()<4?cannon[target()]:hull;const auto applied=std::min(hp,std::max(0LL,damage));hp-=applied;return applied;}
 long long hitPart(int part,long long damage){if(part<0||part>4||(part==4&&target()<4))return 0;auto& hp=part<4?cannon[part]:hull;const auto applied=std::min(hp,std::max(0LL,damage));hp-=applied;return applied;}
 void heal(long long amount){const int part=target();auto& hp=part<4?cannon[part]:hull;hp=std::min(part<4?maximum[part]:hullMax,hp+std::max(0LL,amount));}
};
struct Pattern {int slot,powerPct,status,chancePct,turns,element,hits;const char* nativeState;};
#include "Data/BossAttackPatternsGenerated.inc"
inline int species(int npc){return npc>=3&&npc<360?3+(npc-3)%51:-1;}
inline Pattern get(int npc,int turn,int nativeSlot=-1){
 const int base=species(npc);if(base<3)return {-1,100,-1,0,0,0,1,"NONE"};
 // Coloured snails can spend their second native slot hiding in their shell.
 // Keep that defensive pose; it has no attack rectangle or damage payment.
 if(base==ENEMY_SNAIL&&nativeSlot==1)return {1,0,-1,0,0,0,1,"SNAIL_HIDE"};
 const auto& row=Patterns[base-3];
 if(nativeSlot>=0&&nativeSlot<3&&row[nativeSlot].slot>=0)return row[nativeSlot];
 int available[3],count=0;for(int i=0;i<3;++i)if(row[i].slot>=0)available[count++]=i;
 return count?row[available[(turn<0?0:turn)%count]]:Pattern{-1,100,-1,0,0,0,1,"NONE"};
}
// 광역이면 서 있는 히어로 모두, 아니면 한 명이 맞는다. 몸통이 닿는 일격(돌진·발톱·집중 광선)은 한 명,
// 퍼지는 불·탄막·폭격은 전원이다. 표에 없는 일반 몬스터는 타수가 많은(4+) 연타만 전원.
inline bool area(int npc,int turn,int nativeSlot=-1){
 const auto p=get(npc,turn,nativeSlot);if(p.slot<0)return false;
 switch(species(npc)){
  case ENEMY_FOGRA:return p.slot!=0;
  case ENEMY_BAHAMUT:return p.slot!=2;
  case ENEMY_KIMERA:return p.slot==2;
  case ENEMY_ELKEIN:return p.slot==2;
  case ENEMY_LABETH:return p.slot==1;
  case ENEMY_CASTLE_BOSS1:return p.slot==2;
  case ENEMY_SHIP:return true;
  default:return p.hits>=4;
 }
}
inline const char* statusName(int status){static const char* names[]={u8"둔화",u8"실명",u8"중독",u8"기절",u8"저주"};return status>=0&&status<5?names[status]:u8"없음";}
inline const char* label(int npc,int turn,int nativeSlot=-1){
 const auto p=get(npc,turn,nativeSlot);const char* const* names=nullptr;
 static const char* fogra[]={u8"상공 레이저",u8"본체 방사탄",u8"위성 난사"};
 static const char* bahamut[]={u8"화염 숨결",u8"연속 탄막",u8"발톱 공격"};
 static const char* kimera[]={u8"화염탄",u8"냉기탄",u8"회전 강타"};
 static const char* elkein[]={u8"돌진",u8"도약 강타",u8"마력 포격"};
 static const char* labeth[]={u8"집중 광선",u8"화염 분사",u8"저주 마법"};
 static const char* castle[]={u8"집중 레이저",u8"가시 꿰뚫기",u8"독성 폭격"};
 switch(species(npc)){case ENEMY_FOGRA:names=fogra;break;case ENEMY_BAHAMUT:names=bahamut;break;case ENEMY_KIMERA:names=kimera;break;case ENEMY_ELKEIN:names=elkein;break;case ENEMY_LABETH:names=labeth;break;case ENEMY_CASTLE_BOSS3:names=castle;break;}
 if(names&&p.slot>=0&&p.slot<3)return names[p.slot];
 return p.powerPct==0?u8"방어 자세":p.powerPct>=800?u8"대형 공격":p.powerPct>=300?u8"강화 공격":u8"기본 공격";
}
}

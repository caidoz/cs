#pragma once
#include "CombatElementRules.h"
#include "Config/BalanceGenerated.h"
// Native slots, damage multipliers and ailments share one source table.
// Element IDs and five debuff IDs remain compatible with existing saves.
namespace BossAttack {
struct Pattern {int slot,powerPct,status,chancePct,turns,element,hits;const char* nativeState;};
#include "Data/BossAttackPatternsGenerated.inc"
inline int species(int npc){return npc>=3&&npc<360?3+(npc-3)%51:-1;}
inline Pattern get(int npc,int turn,int nativeSlot=-1){
 const int base=species(npc);if(base<3)return {-1,100,-1,0,0,0,1,"NONE"};
 const auto& row=Patterns[base-3];
 if(nativeSlot>=0&&nativeSlot<3&&row[nativeSlot].slot>=0)return row[nativeSlot];
 int available[3],count=0;for(int i=0;i<3;++i)if(row[i].slot>=0)available[count++]=i;
 return count?row[available[(turn<0?0:turn)%count]]:Pattern{-1,100,-1,0,0,0,1,"NONE"};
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

#pragma once
#include "Config/BalanceGenerated.h"
#include <algorithm>
namespace AccountUpgrade {
enum Kind { Equipment, Hero, CastleRoom, CastleTurret, CastleExpansion };
inline int stars(int kind,int rarity,int level){
 level=std::max(1,level);rarity=std::max(1,std::min(6,rarity));
 if(kind==Equipment)return ACCOUNT_STAR_EQUIPMENT_BASE+rarity*ACCOUNT_STAR_EQUIPMENT_RARITY+std::min(10,level/5);
 if(kind==Hero)return ACCOUNT_STAR_HERO_BASE+std::min(20,level/5);
 if(kind==CastleExpansion)return ACCOUNT_STAR_CASTLE_EXPANSION+std::min(18,level)*5;
 return ACCOUNT_STAR_CASTLE_ROOM+std::min(5,level)*2;
}
}
void AccountUpgradeAward(int kind,int rarity,int level,const char* title,const char* detail,float x=-1,float y=-1);
void AccountGrowthAward(int stars,const char* title,const char* detail,float x=-1,float y=-1);
void AccountUpgradeDraw(float delta);
bool AccountUpgradeActive();
bool AccountUpgradeTouch(int phase,int id,float x,float y);
void AccountUpgradeReset();
bool AccountUpgradeNativeReview(const char* path);

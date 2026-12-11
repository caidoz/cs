#pragma once
#include "BalancePacing.h"
#include "Data/CastleTurretProgression.h"
namespace SiegeVitals {
struct Quote {long long hero=1,castle=1,guard=0;long long total()const{return hero+castle;}};
inline Quote profile(long long health,long long wornGuard,int stage,int castleDefensePct){
 stage=std::max(0,std::min(18,stage));
 Quote q;q.hero=std::max(1LL,health*BalancePacing::SiegeHeroHealthPct/100);
 const long long structure=(long long)(BalancePacing::SiegeCastleBase*std::pow(BalancePacing::SiegeCastleGrowth/100.0,stage));
 q.castle=std::max(1LL,(structure+std::max(0LL,health)*BalancePacing::SiegeCastleGearPct/100)*(100+std::max(0,castleDefensePct))/100);
 q.guard=std::max(0LL,wornGuard);
 return q;
}
inline long long protection(long long actual){return std::max(0LL,actual)*BalancePacing::SiegeProtectionPct/100;}
inline long long artillery(long long actual,int stage){
 stage=std::max(0,std::min(18,stage));
 const long long coefficient=BalancePacing::SiegeCannonEntryPct+stage*BalancePacing::SiegeCannonStagePct;
 return std::max(0LL,actual)*coefficient/CastleTurrets::Of(stage).entryPercent;
}
enum Verdict { Ongoing,AttackerWin,DefenderWin };
inline Verdict budget(long long mine,long long myMax,long long enemy,long long enemyMax,int myEnergy,int enemyEnergy){
 if(mine<=0)return DefenderWin;if(enemy<=0)return AttackerWin;
 if(myEnergy>0||enemyEnergy>0)return Ongoing;
 // Compare the real surviving health; never invent a finishing hit. A tie is a defense.
 return mine/(long double)std::max(1LL,myMax)>enemy/(long double)std::max(1LL,enemyMax)?AttackerWin:DefenderWin;
}
}

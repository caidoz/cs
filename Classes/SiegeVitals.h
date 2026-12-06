#pragma once
#include "BalancePacing.h"
namespace SiegeVitals {
struct Quote {long long hero=1,castle=1,guard=0;long long total()const{return hero+castle;}};
inline Quote mirrored(long long formationHit,long long cannonDamage,int castleDefensePct){
 const long long hit=std::max(1LL,formationHit);
 Quote q;q.hero=hit*BalancePacing::SiegeHeroHitBudget;
 q.castle=q.hero*(100+std::max(0,castleDefensePct))/100;q.guard=hit/BalancePacing::SiegeGuardDivisor;
 const long long minimum=std::max(1LL,cannonDamage)*BalancePacing::SiegeCannonHitBudget;
 const long long original=q.total();
 if(original<minimum){q.hero=std::max(1LL,minimum*100/(200+std::max(0,castleDefensePct)));q.castle=minimum-q.hero;}
 return q;
}
}

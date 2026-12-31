#pragma once
#include <algorithm>
namespace HeroCallBalance {
// Coefficients only: a companion unlocks an action on each recipient weapon.
// 10000 basis points = 100%. Training and facilities each apply once.
inline long long percentBps(int skillPct,int growthPct,int facilityPct){
 return std::max(0,skillPct)*100LL*std::max(100,growthPct)/100*(100+std::max(0,facilityPct))/100;
}
inline long long damage(long long weapon,long long percentBps){return std::max(0LL,weapon)*std::max(0LL,percentBps)/10000;}
}

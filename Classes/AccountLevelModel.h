#pragma once
#include <algorithm>
#include "Config/BalanceGenerated.h"
// Saved levels are zero-based. Account mastery does not increase combat power.
namespace AccountLevel {
constexpr int Max=99;
inline int bounded(int level){return std::max(0,std::min(Max,level));}
inline long long legacyFloor(int level){const long long n=bounded(level);return 100*n+25*n*(n-1)/2;}
inline long long floor(int level){const long long n=bounded(level);return ACCOUNT_STAR_LEVEL_BASE*n+ACCOUNT_STAR_LEVEL_STEP*n*(n-1)/2;}
inline long long next(int level){return floor(std::min(Max,bounded(level)+1));}
inline int bossExp(int stage){return 100+20*std::max(0,std::min(18,stage));}
inline int clearStars(int stage){return ACCOUNT_STAR_REGION_CLEAR_BASE+ACCOUNT_STAR_REGION_CLEAR_STEP*std::max(0,std::min(18,stage));}
inline int energyBonus(int level){return bounded(level);}
inline int advance(int level,long long total){int n=bounded(level);while(n<Max&&total>=next(n))++n;return n;}
inline long long normalizedTotal(int level,long long total){
 const int n=bounded(level);if(n==Max)return floor(Max);
 if(total>=floor(n)&&total<next(n))return total;
 // The old valid interval lies strictly below the new floor for every n>0.
 // Rebase earned levels, preserving each unspent star exactly. The result is
 // inside the new interval, so repeated load/save is idempotent without flags.
 if(n>0&&total>=legacyFloor(n)&&total<legacyFloor(n+1))return floor(n)+(total-legacyFloor(n));
 return floor(n);
}
inline long long progress(int level,long long total){return bounded(level)==Max?0:normalizedTotal(level,total)-floor(level);}
}

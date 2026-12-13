#pragma once
#include <algorithm>
#include "Config/BalanceGenerated.h"
namespace HeroFragmentGrowth {
constexpr int MaxLevel=HERO_GROWTH_MAX_LEVEL,UnlockReserve=100;
inline int fragments(int level){return level>=1&&level<MaxLevel?HERO_GROWTH_BASE_FRAGMENTS+(level-1)/HERO_GROWTH_FRAGMENT_BAND:0;}
inline long long gold(int level){return level>=1&&level<MaxLevel?(long long)HERO_GROWTH_GOLD_PER_LEVEL*level:0;}
inline int available(int total){return std::max(0,total-UnlockReserve);}
inline int powerPercent(int level){return 100+std::max(0,std::min(MaxLevel-1,level-1))*HERO_GROWTH_POWER_PER_LEVEL_PCT;}
inline long long scale(long long value,int level){
 value=std::max(0LL,value);const int steps=std::max(0,std::min(MaxLevel-1,level-1));
 return std::max(value+steps,value*powerPercent(level)/100);
}
inline long long rebase(long long value,int fromLevel,int toLevel){
 if(fromLevel==toLevel)return value;
 long long low=0,high=std::max(0LL,value);
 while(low<high){const long long mid=low+(high-low+1)/2;if(scale(mid,fromLevel)<=value)low=mid;else high=mid-1;}
 return scale(low,toLevel);
}
inline int target(const int* levels,const int* totals,int preferred=-1){
 if(preferred>=0&&preferred<3&&totals[preferred]>=UnlockReserve&&levels[preferred]<MaxLevel)return preferred;
 int best=-1;for(int h=0;h<3;++h)if(totals[h]>=UnlockReserve&&levels[h]<MaxLevel)
  if(best<0||levels[h]<levels[best]||(levels[h]==levels[best]&&available(totals[h])<available(totals[best])))best=h;
 return best;
}
inline bool upgrade(int level,int& total,long long& wallet){
 const int cost=fragments(level);const auto price=gold(level);
 if(cost<=0||available(total)<cost||wallet<price)return false;
 total-=cost;wallet-=price;return true;
}
}

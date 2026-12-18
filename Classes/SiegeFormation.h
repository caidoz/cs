#pragma once
#include <algorithm>
namespace SiegeFormation {
inline int count(unsigned mask){int n=0;for(int h=0;h<3;++h)n+=(mask>>h)&1;return n;}
// Keep the existing total hero HP budget; each present hero owns one segment.
// Incoming damage consumes the front segment first, then the next living hero.
inline unsigned living(long long hp,long long maximum,unsigned present){
 int n=count(present),rank=0;unsigned result=0;
 for(int h=0;h<3;++h)if(present&(1u<<h)){
  const long long rear=maximum*(n-1-rank++)/std::max(1,n);
  if(hp>rear)result|=1u<<h;
 }
 return result;
}
inline int front(unsigned mask){for(int h=0;h<3;++h)if(mask&(1u<<h))return h;return -1;}
inline int seat(unsigned mask,int hero){int rank=0;for(int h=0;h<hero;++h)rank+=(mask>>h)&1;return rank;}
// Five complete rounds at each tier: rounds 1..5 x1, 6..10 x2, 11..15 x3.
inline int damageMultiplier(int round){return 1+std::max(0,round-1)/5;}
}

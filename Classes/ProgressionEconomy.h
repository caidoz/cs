#pragma once
#include <algorithm>
#include <cstdint>
#include "BalancePacing.h"
// Account progression. Claims and purchase entitlements deliberately have separate storage.
namespace Progression {
enum { StateCount=32, Grid=0, ChestDay=1, AdDay=2, AdGold=3, AdEnergy=4, AdGems=5,
 Adventure=6, Collection=7, Boss=8, FreeClaims=9, PaidClaims=12, HeroClaims=15,
 AttendanceStart=18, AttendanceClaims=19, AttendanceDay=20, WaveWins=21, BossWins=22, CrewSeen=23, HeroTrainingTarget=30 };
constexpr int Tiers=20, DiamondWon=10;
inline void discover(int* state,int detail){
 if(detail<0||detail>=64)return;
 state[CrewSeen+detail/32]=(int)((uint32_t)state[CrewSeen+detail/32]|(uint32_t(1)<<(detail%32)));
 int count=0;for(int i=0;i<64;++i)count+=((uint32_t)state[CrewSeen+i/32]>>(i%32))&1u;
 state[Collection]=std::max(state[Collection],count);
}
inline int day(long long now){return now>0?(int)(now/86400)+1:0;}
inline int gridLevel(int gems,int cash){return cash>0?4:std::max(0,std::min(3,gems));}
inline int gridCost(int level){const int a[]={3000,8000,15000};return level>=0&&level<3?a[level]:0;}
inline bool buyGrid(int* state,int cash,int target,long long& diamonds){
 if(target<1||target>3||target<=gridLevel(state[Grid],cash))return false;
 const int cost=gridCost(target-1);if(diamonds<cost)return false;
 diamonds-=cost;state[Grid]=std::max(state[Grid],target);return true;
}
inline int threshold(int pass,int tier){return BalancePacing::passThreshold(pass,tier);}
struct Reward {long long gold=0,gems=0,energy=0;int boxes=0,boxTier=0,material=0,heroFragments=0;};
inline Reward reward(int pass,int tier,bool paid){
 if(pass<0||pass>=3||tier<0||tier>=Tiers)return {};
 Reward r;r.gold=(paid?2000+1000*pass:250)*(tier+1);r.gems=paid?600+300*pass:25;
 // Each lane grants exactly two authored rewards: gold and diamonds.
 return r;
}
inline bool canClaim(int progress,int claims,int pass,int tier,bool owned){
 return owned&&pass>=0&&pass<3&&tier>=0&&tier<Tiers&&progress>=threshold(pass,tier)&&!(claims&(1<<tier));
}
inline bool fits(const Reward& r,long long gold,long long gems,long long energy,long long cap){
 return r.gold>=0&&r.gems>=0&&r.energy>=0&&gold<=cap-r.gold&&gems<=9000000000000000000LL-r.gems&&energy<=9000000000000000000LL-r.energy;
}
inline Reward heroReward(int tier){return tier>=0&&tier<4?Reward{12000LL*(tier+1),600LL*(tier+1),24LL*(tier+1)}:Reward{};}
inline Reward heroTotal(){Reward total;for(int tier=0;tier<4;++tier){const auto r=heroReward(tier);total.gold+=r.gold;total.gems+=r.gems;total.energy+=r.energy;}return total;}
inline Reward adReward(int kind){return kind==0?Reward{1000,0,0}:kind==1?Reward{0,0,10}:Reward{0,20,0};}
inline int adCap(int kind){return kind==2?1:3;}
struct AdSession {
 unsigned token=0;int kind=-1;bool awarded=false;
 unsigned begin(int placement){if(kind>=0||placement<0||placement>4)return 0;kind=placement;awarded=false;return ++token;}
 bool earn(unsigned id){if(id!=token||kind<0||awarded)return false;awarded=true;return true;}
 void close(unsigned id){if(id==token){kind=-1;awarded=false;}}
};
}

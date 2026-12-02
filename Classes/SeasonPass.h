#pragma once
#include "ProgressionEconomy.h"
namespace SeasonPass {
// Season 1: 2026-12-01 00:00 KST. GameEpoch is already KST 2000-01-01.
constexpr long long Start=9831LL*86400,Duration=30LL*86400;
enum { Key=26,AdventureBase=27,CollectionBase=28,BossBase=30,CollectionCards=31 };
inline int id(long long now){return now>=Start?(int)((now-Start)/Duration)+1:0;}
inline long long remaining(long long now){const int season=id(now);return season?Start+season*Duration-now:0;}
inline bool owned(int entitlement,long long now){return id(now)>0&&entitlement==id(now);}
inline int baseIndex(int pass){return pass==0?AdventureBase:pass==1?CollectionBase:BossBase;}
inline int lifetime(const int* state,int pass){return pass==1?state[CollectionCards]:pass==0?std::max(state[Progression::Adventure],state[Progression::WaveWins]):std::max(state[Progression::Boss],state[Progression::BossWins]);}
inline void sync(int* state,long long now){
 const int season=id(now);if(!season||state[Key]>=season)return;
 if(state[Key])for(int pass=0;pass<3;++pass){state[baseIndex(pass)]=lifetime(state,pass);state[Progression::FreeClaims+pass]=state[Progression::PaidClaims+pass]=0;}
 else if(!state[CollectionCards])state[CollectionCards]=state[Progression::Collection]*5;
 state[Key]=season;
}
inline int progress(const int* state,int pass,long long now){
 if(state[Key]!=id(now)||id(now)<=0)return 0;
 int value=std::max(0,lifetime(state,pass)-state[baseIndex(pass)]);
 // Retuning a running season cannot take away an already-earned tier.
 const unsigned claims=(unsigned)(state[Progression::FreeClaims+pass]|state[Progression::PaidClaims+pass]);
 for(int t=0;t<Progression::Tiers;++t)if(claims&(1u<<t))value=std::max(value,Progression::threshold(pass,t));
 return value;
}
}

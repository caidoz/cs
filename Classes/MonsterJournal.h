#pragma once
#include <algorithm>
#include <cstdint>
namespace MonsterJournal {
enum { Species=51, Tiers=4, MaxKills=1000000000 };
struct State { int kills[Species]={}; unsigned char claims[Species]={}; };
inline int index(int npc){return npc>=3&&npc<360?(npc-3)%Species:-1;}
inline int threshold(int tier){const int values[]={10,50,100,300};return tier>=0&&tier<Tiers?values[tier]:0;}
inline int gold(int tier){const int values[]={500,1500,3000,10000};return tier>=0&&tier<Tiers?values[tier]:0;}
inline int gems(int tier){const int values[]={5,10,20,50};return tier>=0&&tier<Tiers?values[tier]:0;}
inline void record(State& s,int npc){const int i=index(npc);if(i>=0)s.kills[i]=std::min((int)MaxKills,std::max(0,s.kills[i])+1);}
inline bool ready(const State& s,int i,int tier){return i>=0&&i<Species&&tier>=0&&tier<Tiers&&s.kills[i]>=threshold(tier)&&!(s.claims[i]&(1<<tier));}
inline bool claimable(const State& s){for(int i=0;i<Species;++i)for(int t=0;t<Tiers;++t)if(ready(s,i,t))return true;return false;}
// Explicit little endian wire layout; no structure padding or compiler ABI.
enum { WireSize=Species*5 };
inline int byte(const State& s,int n){return n<Species*4?(uint32_t(s.kills[n/4])>>(8*(n%4)))&255:s.claims[n-Species*4]&15;}
inline void read(State& s,int n,int v){if(n<0||n>=WireSize||v<0||v>255)return;if(n<Species*4)s.kills[n/4]|=uint32_t(v)<<(8*(n%4));else s.claims[n-Species*4]=v&15;}
inline void normalize(State& s){for(int& n:s.kills)n=std::max(0,std::min((int)MaxKills,n));}
}

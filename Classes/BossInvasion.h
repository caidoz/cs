#pragma once
#include <algorithm>
#include <cstdint>
#include <limits>
namespace BossInvasion {
constexpr int Cost=30, UnlockStage=5, Duration=3*86400, WireSize=64;
enum Field { Status, Deadline, Hp, MaxHp, Gold, Castle, Region, Attempts };
enum Phase { Hidden, Active, Cleared, Expired };
struct State { std::int64_t value[8]={}; };
inline bool unlocked(int clears){return clears>=UnlockStage;}
inline bool expire(State& s,std::int64_t now){
 if(s.value[Status]!=Active||now<s.value[Deadline])return false;
 s.value[Status]=Expired;s.value[Gold]=0;s.value[Hp]=0;return true;
}
inline void begin(State& s,std::int64_t now,int castle,int region){
 s=State();s.value[Status]=Active;s.value[Deadline]=now+Duration;
 s.value[Castle]=castle;s.value[Region]=region;
}
inline std::int64_t coins(std::int64_t damage){return std::max<std::int64_t>(0,damage)/10;}
inline void earn(State& s,std::int64_t damage){
 const auto gain=coins(damage);s.value[Gold]+=std::min(gain,std::numeric_limits<std::int64_t>::max()-s.value[Gold]);
}
inline int byte(const State& s,int n){return (std::uint64_t(s.value[n/8])>>(8*(n%8)))&255;}
inline void read(State& s,int n,int v){if(n>=0&&n<WireSize&&v>=0&&v<=255)s.value[n/8]|=std::uint64_t(v)<<(8*(n%8));}
inline bool valid(const State& s){
 return s.value[Status]>=Hidden&&s.value[Status]<=Expired&&s.value[Deadline]>=0&&s.value[Hp]>=0&&s.value[MaxHp]>=s.value[Hp]&&s.value[Gold]>=0&&s.value[Castle]>=0&&s.value[Castle]<=18&&s.value[Region]>=0&&s.value[Region]<=18&&s.value[Attempts]>=0;
}
}

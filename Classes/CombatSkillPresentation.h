#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
namespace CombatSkill {
enum Kind { Slash, Bolt, Spread, Rockets, Homing, Satellite, Beam, Flame, Orbit, Heal, Shield, Energy, Empower, Cleanse, Leech };
struct Profile {
 Kind kind=Slash;int color=0xFFCC76;
 bool utility()const{return kind==Heal||kind==Shield||kind==Energy||kind==Empower||kind==Cleanse||kind==Leech;}
};
inline Profile profile(int hero,int attack){
 Profile p;const int slot=attack-11;
 if(hero==0){
  static const Kind kinds[12]={Slash,Slash,Slash,Bolt,Orbit,Beam,Spread,Shield,Shield,Heal,Energy,Shield};
  if(slot>=0&&slot<12)p.kind=kinds[slot];p.color=0xFFC36B;
 }else if(hero==1){
  static const Kind kinds[12]={Spread,Beam,Flame,Rockets,Homing,Spread,Satellite,Heal,Empower,Leech,Empower,Empower};
  if(slot>=0&&slot<12)p.kind=kinds[slot];p.color=0x83E8FF;
 }else{
  static const Kind kinds[11]={Slash,Bolt,Bolt,Orbit,Homing,Orbit,Bolt,Leech,Shield,Cleanse,Empower};
  if(slot>=0&&slot<11)p.kind=kinds[slot];p.color=0xCA8BFF;
 }
 if(p.kind==Rockets)p.color=0xFFB36B;
 if(p.kind==Satellite)p.color=0xD5A0FF;
 if(p.kind==Flame)p.color=0xFFA052;
 if(p.utility())p.color=p.kind==Heal?0x89F1B5:0x89CCFF;
 return p;
}
inline int nativeSkill(int hero,int attack){if(hero>=0&&hero<3&&(attack==2||attack==4))return hero*30+(attack==2?0:4);const int slot=attack-11;return slot<0||slot>=(hero==2?11:12)?-1:(hero==0?18:hero==1?48:79)+slot;}
inline float ease(float t){t=std::max(0.f,std::min(1.f,t));return t*t*(3-2*t);}
inline float spring(float t){return t>=1?0.f:std::sin(t*12.f)*std::exp(-t*5.f);}
inline long long share(long long total,int i,int count){return count<=0?0:total/count+(i<total%count?1:0);}
inline long long healing(long long current,long long maximum,int pct){return std::max(0LL,std::min(maximum-current,maximum*std::max(1,std::min(100,pct))/100));}
}

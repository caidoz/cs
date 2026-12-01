#pragma once
// Shared by the shop and lobby monthly offers. Times are server-adjusted seconds.
namespace DailySupply {
struct Reward {long long gold=0,gems=0,energy=0;};
// GameEpoch is already 2000-01-01 00:00 KST; do not add the timezone twice.
inline int Day(long long now){return now>0?(int)(now/86400)+1:0;}
inline Reward Daily(bool growth,bool energy){Reward r;r.gold=300+(growth?700:0);r.gems=growth?300:0;r.energy=5+(energy?10:0);return r;}
inline Reward Pending(long long now,long long growthUntil,long long energyUntil,const int* claimed){
 Reward r;const int day=Day(now);if(!day)return r;
 if(claimed[0]<day){r.gold=300;r.energy=5;}
 if(growthUntil>now&&claimed[1]<day){r.gold+=700;r.gems=300;}
 if(energyUntil>now&&claimed[2]<day)r.energy+=10;
 return r;
}
inline bool Any(const Reward& r){return r.gold>0||r.gems>0||r.energy>0;}
inline void Mark(long long now,long long growthUntil,long long energyUntil,int* claimed){const int day=Day(now);if(day>claimed[0])claimed[0]=day;if(growthUntil>now&&day>claimed[1])claimed[1]=day;if(energyUntil>now&&day>claimed[2])claimed[2]=day;}
}

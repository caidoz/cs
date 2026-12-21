#pragma once
#include "ProgressionEconomy.h"
// GameEpoch already starts at 2000-01-01 00:00 KST. No host timezone conversion.
namespace AttendanceCalendar {
constexpr int MonthState=25;
// Reuse the persisted calendar slot as a migration version; save layout unchanged.
constexpr int CycleVersion=-30, CycleDays=30;
struct Month {int year=2000,month=1,date=1,days=31,firstWeekday=6,key=200001;};
inline bool leap(int y){return y%4==0&&(y%100!=0||y%400==0);}
inline int daysInMonth(int y,int m){const int d[]={31,28,31,30,31,30,31,31,30,31,30,31};return d[m-1]+(m==2&&leap(y));}
inline Month month(long long now){
 Month c;int remaining=(int)(std::max(0LL,now)/86400),first=remaining;
 while(remaining>=365+(int)leap(c.year)){remaining-=365+(int)leap(c.year);++c.year;}
 while(remaining>=daysInMonth(c.year,c.month)){remaining-=daysInMonth(c.year,c.month);++c.month;}
 c.date=remaining+1;c.days=daysInMonth(c.year,c.month);c.firstWeekday=(first-remaining+6)%7;c.key=c.year*100+c.month;return c;
}
inline uint32_t bit(int date){return date>=1&&date<=31?uint32_t(1)<<(date-1):0;}
inline int completed(const int* state){
 uint32_t mask=(uint32_t)state[Progression::AttendanceClaims]&0x7fffffffu;
 int count=0;while(mask){count+=mask&1u;mask>>=1;}return std::min(CycleDays,count);
}
inline int current(const int* state,long long now){
 const int count=completed(state);
 return state[Progression::AttendanceDay]==Progression::day(now)?std::max(1,count):std::min(CycleDays,count+1);
}
inline void sync(int* state,long long now){
 if(now<=0)return;
 if(state[MonthState]!=CycleVersion){
  // Retain the number of old receipts, including today's claim, without
  // granting anything or changing the last server-day anti-repeat gate.
  int count=completed(state);
  if(!count&&state[Progression::AttendanceDay]==Progression::day(now))count=1;
  state[Progression::AttendanceClaims]=count?(int)((uint32_t(1)<<count)-1):0;
  state[MonthState]=CycleVersion;
 }
 if(completed(state)==CycleDays&&state[Progression::AttendanceDay]<Progression::day(now))
  state[Progression::AttendanceClaims]=0;
}
inline bool canClaim(const int* state,long long now,int date){
 if(now<=0)return false;
 return state[MonthState]==CycleVersion&&date>=1&&date<=CycleDays
  &&date==completed(state)+1&&state[Progression::AttendanceDay]<Progression::day(now);
}
inline Progression::Reward baseReward(int date,int days){
 (void)days;
 if(date<1||date>CycleDays)return {};
 if(date==CycleDays)return {0,300,0};
 switch((date-1)%7){case 0:return {500,0,0};case 1:return {0,0,10};case 2:return {0,25,0};
 case 3:return {1000,0,0};case 4:return {0,0,15};case 5:return {0,50,0};default:return {0,100,0};}
}
inline Progression::Reward reward(int date,int days,bool heroAvailable=true){
 auto r=baseReward(date,days);
 const int fragments=date>0&&date<=CycleDays?(date==CycleDays?10:date%7==0?5:0):0;
 if(heroAvailable&&fragments){r={};r.heroFragments=fragments;}
 return r;
}
inline void mark(int* state,long long now,int date){
 if(!canClaim(state,now,date))return;
 state[Progression::AttendanceClaims]|=(int)bit(date);state[Progression::AttendanceDay]=Progression::day(now);
}
}

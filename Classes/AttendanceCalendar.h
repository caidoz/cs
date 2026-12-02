#pragma once
#include "ProgressionEconomy.h"
// GameEpoch already starts at 2000-01-01 00:00 KST. No host timezone conversion.
namespace AttendanceCalendar {
constexpr int MonthState=25;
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
inline void sync(int* state,long long now){
 if(now<=0)return;const auto c=month(now);
 if(state[MonthState]>=c.key)return; // Moving the clock backwards cannot reopen a month.
 const bool claimedToday=state[Progression::AttendanceDay]==Progression::day(now);
 state[MonthState]=c.key;state[Progression::AttendanceClaims]=claimedToday?(int)bit(c.date):0;
}
inline bool canClaim(const int* state,long long now,int date){
 if(now<=0)return false;const auto c=month(now);
 return date==c.date&&state[MonthState]==c.key&&state[Progression::AttendanceDay]<Progression::day(now)
  &&!((uint32_t)state[Progression::AttendanceClaims]&bit(date));
}
inline Progression::Reward baseReward(int date,int days){
 if(date<1||date>days)return {};
 if(date==days)return {0,300,0};
 switch((date-1)%7){case 0:return {500,0,0};case 1:return {0,0,10};case 2:return {0,25,0};
 case 3:return {1000,0,0};case 4:return {0,0,15};case 5:return {0,50,0};default:return {0,100,0};}
}
inline Progression::Reward reward(int date,int days){
 auto r=baseReward(date,days);
 if(date>0&&date<=days)r.heroFragments=date==days?10:date%7==0?5:0;
 return r;
}
inline void mark(int* state,long long now,int date){
 state[Progression::AttendanceClaims]|=(int)bit(date);state[Progression::AttendanceDay]=Progression::day(now);
}
}

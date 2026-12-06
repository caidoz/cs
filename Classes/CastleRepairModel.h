#pragma once
#include <algorithm>
#include <cstdint>
#include <limits>
namespace CastleRepair {
enum { Parts=25,Turret=24,DailyInvasions=5,DailyLosses=3 };
#pragma pack(push,1)
struct State {
 int version=0,castle=0,day=0,invasions=0,losses=0,liability=0;
 int64_t lastResult=0;
 unsigned char damage[Parts]={};
 int64_t until[Parts]={};
 int32_t raidProofDay=0; // Appended: preserve the raw-save prefix and starter ownership.
 int64_t materialIncomeTs=0;
 template<class A>void serialize(A& a){a(version,castle,day,invasions,losses,liability,lastResult,damage,until,raidProofDay,materialIncomeTs);}
};
#pragma pack(pop)
static_assert(sizeof(State)==269,"Repair flag transport must be identical on Win32 and Android");
inline void normalize(State& s,int castle){
 if(s.version!=1||s.castle!=castle){const int proof=s.raidProofDay;const auto stamp=s.materialIncomeTs;s=State();s.version=1;s.castle=castle;s.raidProofDay=proof;s.materialIncomeTs=stamp;}
 // Negative deadlines are durable, presentation-only completion receipts.
 // Keep the existing 269-byte save/flag layout; effects have already settled.
 for(int i=0;i<Parts;++i){s.damage[i]=std::min<int>(100,s.damage[i]);if(s.until[i]==std::numeric_limits<int64_t>::min()||(!s.damage[i]&&s.until[i]>0))s.until[i]=0;}
}
inline void settle(State& s,int64_t now){for(int i=0;i<Parts;++i)if(s.until[i]>0&&s.until[i]<=now){s.until[i]=-s.until[i];s.damage[i]=0;}}
inline bool completed(const State& s,int part){return part>=0&&part<Parts&&s.until[part]<0&&s.until[part]!=std::numeric_limits<int64_t>::min();}
inline bool acknowledge(State& s,int part,int64_t receipt){if(!completed(s,part)||s.until[part]!=receipt)return false;s.until[part]=0;return true;}
inline bool damaged(const State& s,int part){return part>=0&&part<Parts&&s.damage[part]>0;}
inline bool healthy(const State& s){for(auto d:s.damage)if(d)return false;return true;}
inline int effect(const State& s,int part,int value){return damaged(s,part)?value*(100-s.damage[part]/2)/100:value;}
inline int price(const State& s,int part,int level){
 if(!damaged(s,part))return 0;
 const int base=(part==Turret?300*(s.castle+1):120+20*s.castle)*(std::max(0,std::min(5,level))+1);
 return std::max(1,base*s.damage[part]/100);
}
inline int seconds(const State& s,int part,int level){return damaged(s,part)?(180+60*s.castle+60*std::max(0,std::min(5,level)))*s.damage[part]/25:0;}
inline bool start(State& s,int part,int level,int64_t now,long long& gold){
 settle(s,now);if(!damaged(s,part))return false;for(auto t:s.until)if(t>now)return false;
 const int cost=price(s,part,level);if(gold<cost)return false;
 gold-=cost;s.until[part]=now+seconds(s,part,level);return true;
}
// Only resolved incoming defense results belong here, never outgoing practice losses.
// Result IDs are a monotonically ordered defense-feed cursor.
template<class Level>bool incoming(State& s,int64_t result,bool defended,int64_t now,int rooms,int dailyBudget,Level level){
 if(result<=s.lastResult||result<=0||now<=0)return false;
 settle(s,now);s.lastResult=result;const int day=(int)(now/86400);
 if(s.day!=day){s.day=day;s.invasions=s.losses=s.liability=0;}
 if(s.invasions>=DailyInvasions)return true;++s.invasions;
 if(defended||s.losses>=DailyLosses)return true;++s.losses;
 const int count=std::min(Parts-1,std::max(0,rooms))+1;
 int outstanding=price(s,Turret,level(Turret));for(int r=0;r<count-1;++r)outstanding+=price(s,r,level(r));
 int applied=0;for(int offset=0;offset<count&&applied<2;++offset){
  const int pick=(int)((result+offset)%count),part=pick==count-1?Turret:pick;
  if(s.until[part]>now||s.damage[part]>=100)continue;
  const int before=price(s,part,level(part)),old=s.damage[part];s.damage[part]=(unsigned char)std::min(100,old+25);
  const int delta=price(s,part,level(part))-before;
  if(s.liability+delta>dailyBudget||outstanding+delta>dailyBudget){s.damage[part]=(unsigned char)old;continue;}
  s.liability+=delta;outstanding+=delta;++applied;
 }return true;
}
}

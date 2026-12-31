#include "../../Classes/ProgressionEconomy.h"
#include "../../Classes/AttendanceCalendar.h"
#include "../../Classes/SeasonPass.h"
#include "../../Classes/DailySupplyModel.h"
#include "../../Classes/Config/IapConfig.h"
#include "../../Classes/Config/ShopConfig.h"
#include <cassert>
#include <cstdio>
#include <cstring>
int main(int argc,char** argv){
 using namespace Progression;
 {
  int seasonal[StateCount]={};const auto first=SeasonPass::Start,next=first+SeasonPass::Duration;
  assert(SeasonPass::id(first-1)==0&&SeasonPass::id(first)==1&&SeasonPass::id(next)==2);
  SeasonPass::sync(seasonal,first);seasonal[WaveWins]=15;seasonal[SeasonPass::CollectionCards]=40;seasonal[BossWins]=3;
  assert(SeasonPass::progress(seasonal,0,first)==15&&SeasonPass::progress(seasonal,1,first)==40);
  seasonal[FreeClaims]=7;seasonal[PaidClaims+1]=3;SeasonPass::sync(seasonal,next-1);assert(seasonal[FreeClaims]==7);
  assert(SeasonPass::progress(seasonal,0,next-1)>=threshold(0,2));
  assert(SeasonPass::progress(seasonal,1,next-1)>=threshold(1,1));
  SeasonPass::sync(seasonal,next);assert(!seasonal[FreeClaims]&&!seasonal[PaidClaims+1]);
  assert(SeasonPass::progress(seasonal,0,next)==0&&SeasonPass::progress(seasonal,1,next)==0&&SeasonPass::progress(seasonal,2,next)==0);
  ++seasonal[WaveWins];++seasonal[SeasonPass::CollectionCards];++seasonal[BossWins];
  for(int pass=0;pass<3;++pass)assert(SeasonPass::progress(seasonal,pass,next)==1);
  assert(!SeasonPass::owned(1,next)&&SeasonPass::owned(2,next)&&SeasonPass::remaining(next)==30LL*86400);
  SeasonPass::sync(seasonal,first);assert(seasonal[SeasonPass::Key]==2&&SeasonPass::progress(seasonal,0,first)==0);
 }
 {
  using namespace AttendanceCalendar;
  assert(month(0).year==2000&&month(0).firstWeekday==6);
  assert(month(59LL*86400).date==29&&month(59LL*86400).days==29);
  assert(month(60LL*86400).month==3&&month(60LL*86400).date==1);
  assert(leap(2000)&&!leap(2100)&&leap(2400)&&daysInMonth(2100,2)==28);
  const long long dec=9831LL*86400,jan=9862LL*86400;
  const auto c=month(dec);assert(c.year==2026&&c.month==12&&c.date==1&&c.firstWeekday==2&&c.days==31);
  int calendar[StateCount]={};calendar[MonthState]=202612;calendar[AttendanceClaims]=bit(7)|bit(13);calendar[AttendanceDay]=day(dec);
  sync(calendar,dec);assert(calendar[MonthState]==CycleVersion&&completed(calendar)==2&&!canClaim(calendar,dec,3));
  assert(!canClaim(calendar,dec,0)&&!canClaim(calendar,dec,31));
  sync(calendar,dec+86400);assert(canClaim(calendar,dec+86400,3));mark(calendar,dec+86400,3);
  assert(completed(calendar)==3&&!canClaim(calendar,dec+86400,4));
  sync(calendar,jan);assert(completed(calendar)==3&&canClaim(calendar,jan,4));
  mark(calendar,jan,4);sync(calendar,dec);assert(completed(calendar)==4&&!canClaim(calendar,dec,5));
  int fresh[StateCount]={};sync(fresh,dec+12*86400);assert(canClaim(fresh,dec+12*86400,1));
  for(int d=1;d<=30;++d){const auto now=dec+(12+d*2)*86400;sync(fresh,now);assert(canClaim(fresh,now,d));mark(fresh,now,d);assert(completed(fresh)==d&&!canClaim(fresh,now,d+1));}
  const auto last=dec+72*86400;sync(fresh,last);assert(completed(fresh)==30&&!canClaim(fresh,last,1));
  sync(fresh,last+86400);assert(completed(fresh)==0&&canClaim(fresh,last+86400,1));
  mark(fresh,last+86400,2);assert(completed(fresh)==0); // Future reward cannot be skipped to.
  int allLegacy[StateCount]={};allLegacy[MonthState]=202612;allLegacy[AttendanceClaims]=0x7fffffff;allLegacy[AttendanceDay]=day(dec);
  sync(allLegacy,dec);assert(completed(allLegacy)==30&&!canClaim(allLegacy,dec,1));
  sync(allLegacy,dec+86400);assert(canClaim(allLegacy,dec+86400,1));
  assert(bit(31)==0x40000000u&&bit(32)==0);
  assert(reward(30,30).gems==0&&reward(30,30).heroFragments==10&&reward(7,30).gems==0);
  for(int d:{7,14,21,28})assert(reward(d,30).heroFragments==5);
  assert(reward(31,31).gems==0&&reward(28,28).gems==0);
  assert(AttendanceCalendar::reward(7,30,false).gems==100&&AttendanceCalendar::reward(30,30,false).gems==300);
  for(int d=1;d<=30;++d){const auto r=reward(d,30);assert((r.heroFragments>0)+(r.gold>0)+(r.gems>0)+(r.energy>0)==1);}
  assert(reward(1,31).gold==500&&reward(2,31).energy==10&&reward(32,31).gems==0);
 }
 if(argc>1&&!std::strcmp(argv[1],"--attendance-only")){std::puts("PASS 30-claim attendance: migration, skips, month boundaries, daily gate, clock rollback, cycle restart and rewards");return 0;}
 for(int level=0;level<4;++level){assert(gridLevel(level,0)==level);assert(gridLevel(level,1)==4);}
 assert(gridCost(0)==3000&&gridCost(1)==8000&&gridCost(2)==15000&&gridCost(3)==0);
 assert(gridLevel(-2,0)==0&&gridLevel(99,1)==4);
 int state[StateCount]={};for(int id:{0,31,32,63,31,-1,64})discover(state,id);assert(state[Collection]==4);
 assert((uint32_t)state[CrewSeen]==0x80000001u&&(uint32_t)state[CrewSeen+1]==0x80000001u);
 for(long long now:{0LL,1LL,86399LL,86400LL,500000000LL})assert(day(now)==DailySupply::Day(now));
 for(int pass=0;pass<3;++pass){long long free=0,paid=0;
  for(int tier=0;tier<Tiers;++tier){const int target=threshold(pass,tier);
   assert(!canClaim(target-1,0,pass,tier,true));assert(!canClaim(target,0,pass,tier,false));
   assert(canClaim(target,0,pass,tier,true));assert(!canClaim(target,1<<tier,pass,tier,true));
   free+=reward(pass,tier,false).gems;paid+=reward(pass,tier,true).gems;
  }assert(free==500&&paid==12000+pass*6000);
 }
 assert(!canClaim(999,0,0,-1,true)&&!canClaim(999,0,0,20,true));
 for(int pass=0;pass<3;++pass)for(int tier=0;tier<Tiers;++tier)for(bool paid:{false,true}){
  const auto r=reward(pass,tier,paid);
  assert(r.gold==(paid?2000+1000*pass:250)*(tier+1)&&r.gems==(paid?600+300*pass:25));
  assert(!r.energy&&!r.boxes&&!r.material&&!r.heroFragments);
  assert((r.gold>0)+(r.gems>0)+(r.energy>0)+(r.boxes>0)+(r.material>0)+(r.heroFragments>0)==2);
 }
 AdSession ad;unsigned first=ad.begin(0);assert(first&&ad.begin(1)==0);
 assert(!ad.earn(first+1)&&ad.earn(first)&&!ad.earn(first));ad.close(first);
 assert(!ad.earn(first));unsigned second=ad.begin(2);assert(second>first);ad.close(first);assert(ad.kind==2);
 ad.close(second);assert(!ad.earn(second)); // Dismissal without completion gives nothing.
 unsigned bronze=ad.begin(3);assert(bronze>second&&!ad.begin(3)&&!ad.earn(second));
 assert(ad.earn(bronze)&&!ad.earn(bronze));ad.close(bronze);assert(!ad.earn(bronze)&&!ad.begin(5));
 unsigned continuation=ad.begin(4);assert(continuation>bronze&&!ad.begin(4));
 assert(!ad.earn(bronze)&&ad.earn(continuation)&&!ad.earn(continuation));
 ad.close(continuation);assert(!ad.earn(continuation));
 continuation=ad.begin(4);ad.close(continuation);assert(!ad.earn(continuation));
 assert(fits({10,20,30},90,0,0,100)&&!fits({11,0,0},90,0,0,100));
 assert(adCap(0)==3&&adCap(1)==3&&adCap(2)==1);
 assert(heroTotal().gems==6000&&heroTotal().gold==120000&&heroTotal().energy==240);
 assert(std::strcmp(IapPlannedKrwPrice(IAP_GRID_32),u8"19,900원")==0);
 { // Diamond energy refill: price/amount ladder, insufficient gems, cap, no partial charge.
  assert(ShopEnergy::Amount(0)==5&&ShopEnergy::Price(0)==10&&ShopEnergy::Amount(2)==20&&ShopEnergy::Price(2)==36);
  assert(ShopEnergy::Amount(3)==0&&ShopEnergy::Price(-1)==0);
  for(int tier=1;tier<ShopEnergy::Tiers;++tier)assert(ShopEnergy::Price(tier)*ShopEnergy::Amount(tier-1)<ShopEnergy::Price(tier-1)*ShopEnergy::Amount(tier)); // volume discount
  long long gems=100,energy=10;assert(ShopEnergy::Buy(1,gems,energy,40)&&gems==81&&energy==20);
  gems=9;energy=0;assert(!ShopEnergy::Buy(0,gems,energy,40)&&gems==9&&energy==0); // not enough diamonds
  gems=100;energy=36;assert(!ShopEnergy::Buy(0,gems,energy,40)&&gems==100&&energy==36); // would exceed cap
  gems=100;energy=35;assert(ShopEnergy::Buy(0,gems,energy,40)&&energy==40&&gems==90); // exactly full is allowed
  gems=100;energy=45;assert(!ShopEnergy::Buy(0,gems,energy,40)); // already above cap
 }
 std::puts("PASS progression: monthly calendar/leap/rollover/migration/replay, independent grids, KST reset, 120 free/premium claims, retroactive unlock, ad nonce/completion/replay, capacity, hero totals, cash price and diamond energy refill");
}

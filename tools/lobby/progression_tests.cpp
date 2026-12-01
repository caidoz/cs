#include "../../Classes/ProgressionEconomy.h"
#include "../../Classes/DailySupplyModel.h"
#include "../../Classes/Config/IapConfig.h"
#include <cassert>
#include <cstdio>
int main(){
 using namespace Progression;
 for(int level=0;level<4;++level){assert(gridLevel(level,0)==level);assert(gridLevel(level,1)==level+(level==3));}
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
  }assert(free==500&&paid==3000+pass*1000);
 }
 assert(!canClaim(999,0,0,-1,true)&&!canClaim(999,0,0,20,true));
 AdSession ad;unsigned first=ad.begin(0);assert(first&&ad.begin(1)==0);
 assert(!ad.earn(first+1)&&ad.earn(first)&&!ad.earn(first));ad.close(first);
 assert(!ad.earn(first));unsigned second=ad.begin(2);assert(second>first);ad.close(first);assert(ad.kind==2);
 ad.close(second);assert(!ad.earn(second)); // Dismissal without completion gives nothing.
 assert(fits({10,20,30},90,0,0,100)&&!fits({11,0,0},90,0,0,100));
 assert(adCap(0)==3&&adCap(1)==3&&adCap(2)==1);
 assert(heroReward(0).gems*4==1500&&heroReward(0).gold*4==30000);
 assert(IapPlannedKrwPrice(IAP_GRID_32)[0]=='3');
 std::puts("PASS progression: independent grids, KST reset, 120 free/premium claims, retroactive unlock, ad nonce/completion/replay, capacity, hero totals and cash price");
}

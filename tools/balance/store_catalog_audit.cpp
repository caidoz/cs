// Read-only export of the currently compiled product reward rules.
#include "../../Classes/ProgressionEconomy.h"
#include "../../Classes/Config/ShopConfig.h"
#include "../../Classes/SeasonPass.h"
#include <cassert>
#include <cstdio>
int main(){
 // Receipts survive repricing; unowned tracks and repeated claims never qualify.
 for(int p=0;p<3;++p){int claims=0;for(int t=0;t<Progression::Tiers;++t){const int goal=Progression::threshold(p,t);
  assert(!Progression::canClaim(goal,claims,p,t,false));assert(!Progression::canClaim(goal-1,claims,p,t,true));
  assert(Progression::canClaim(goal,claims,p,t,true));claims|=1<<t;assert(!Progression::canClaim(goal,claims,p,t,true));}
  int state[Progression::StateCount]={};state[SeasonPass::Key]=1;state[Progression::PaidClaims+p]=claims;
  assert(SeasonPass::progress(state,p,SeasonPass::Start)>=Progression::threshold(p,19));
  SeasonPass::sync(state,SeasonPass::Start+SeasonPass::Duration);assert(state[Progression::PaidClaims+p]==0);
  assert(!SeasonPass::owned(1,SeasonPass::Start+SeasonPass::Duration));}
 assert(Progression::heroReward(-1).gems==0&&Progression::heroReward(4).gems==0);
 std::printf("{\"passes\":[");
 for(int p=0;p<3;++p){
  long long gold=0,gems=0,energy=0;int boxes=0,material=0,boxTier=0;
  for(int t=0;t<Progression::Tiers;++t){const auto r=Progression::reward(p,t,true);gold+=r.gold;gems+=r.gems;energy+=r.energy;boxes+=r.boxes;material+=r.material;if(r.boxes)boxTier=r.boxTier;}
  if(p)std::printf(",");
  std::printf("{\"index\":%d,\"tiers\":%d,\"completion_goal\":%d,\"paid_only_gold\":%lld,\"paid_only_diamonds\":%lld,\"paid_only_energy\":%lld,\"chests\":%d,\"chest_tier\":%d,\"material_quantity\":%d}",p,Progression::Tiers,Progression::threshold(p,Progression::Tiers-1),gold,gems,energy,boxes,boxTier,material);
 }
 long long gold=0,gems=0,energy=0;for(int t=0;t<4;++t){const auto r=Progression::heroReward(t);gold+=r.gold;gems+=r.gems;energy+=r.energy;}
 std::printf("],\"hero_growth\":{\"levels\":[1,10,20,30],\"gold\":%lld,\"diamonds\":%lld,\"energy\":%lld},\"grid_gem_costs\":[%d,%d,%d],\"shop_chest_gem_prices\":[",gold,gems,energy,Progression::gridCost(0),Progression::gridCost(1),Progression::gridCost(2));
 for(int t=1;t<6;++t){if(t>1)std::printf(",");std::printf("%lld",ShopTreasure::Price(t));}
 std::printf("]}\n");
}

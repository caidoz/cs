#include "../../Classes/BossRaidShop.h"
#include "../../Classes/CastleMenuModel.h"
#include "../../Classes/ProgressionEconomy.h"
#include "../../Classes/Config/ShopConfig.h"
#include "../../Classes/RaidRegionScenery.h"
#include <cassert>
#include <cstdio>
int main(){
 bool visited[RaidRegionScenery::BiomeCount]={};int previous=-1;
 for(int c=0;c<RaidRegionScenery::Count;++c){const int region=RaidRegionScenery::regionForStage(c);assert(region>=previous&&region>=0&&region<RaidRegionScenery::BiomeCount);visited[region]=true;previous=region;}
 for(bool reached:visited)assert(reached);
 assert(RaidRegionScenery::regionForStage(18)==14);
 std::puts("PASS nineteen authored castle scenes reach every combat region and the actual final regional boss");
 const long long cap=99990000;
 for(int tier=0;tier<6;++tier){const auto& loot=ShopTreasure::LootFor(tier);const long long cost=ShopTreasure::Price(tier),headroom=loot.goldMax-(ShopTreasure::UsesGems(tier)?0:cost);
  assert(!ShopTreasure::CanPurchase(tier,cap,cost,cap));
  assert(ShopTreasure::CanPurchase(tier,cap-headroom,cost,cap));
  assert(!ShopTreasure::CanPurchase(tier,cap-headroom+1,cost,cap));
  if(ShopTreasure::UsesGems(tier))assert(!ShopTreasure::CanPurchase(tier,0,cost-1,cap));
  else assert(!ShopTreasure::CanPurchase(tier,cost-1,0,cap));
 }
 std::puts("PASS all six paid chest tiers reject wallet overflow and insufficient funds before rolling");
 // Exhaust the configured bronze loot budget, including the pessimistic case
 // that every non-gold card is equipment. Individual lucky draws may profit.
 const auto& bronze=ShopTreasure::LootFor(0);double sum=0,weights=0;
 for(int n=0;n<6;++n){sum+=bronze.stars[n]*BalancePacing::equipmentSaleGold(n+1);weights+=bronze.stars[n];}
 const double resaleAllEquipment=(bronze.cardsMin+bronze.cardsMax)*.5*sum/weights;
 const double goldReturn=bronze.goldRate/100.*(bronze.goldMin+bronze.goldMax)*.5;
 assert(goldReturn+resaleAllEquipment<ShopTreasure::Price(0));
 for(int n=1;n<6;++n)assert(BalancePacing::equipmentSaleGold(n+1)==3*BalancePacing::equipmentSaleGold(n));
 std::printf("PASS bronze expected currency return <= %.2f < price %lld even with all-equipment results\n",goldReturn+resaleAllEquipment,ShopTreasure::Price(0));
 for(int c=0;c<19;++c){
  assert(BalancePacing::incomeHour(c,1000)==BalancePacing::incomeHour(c,64));
  assert(BalancePacing::incomeCapacity(1000,0)==4000);
  assert(BalancePacing::incomeCapacity(1000,100)==8000);
  if(c)assert(CastleMenuModel::GoldPrice(c)>0);
  assert(BalancePacing::clearWeaponStar(c)>=1&&BalancePacing::clearWeaponStar(c)<=5);
 }
 for(int region=0;region<15;++region){
  BossRaid::State weak,strong;weak.begin({},27,60,0,region);strong.begin({},108,240,0,region);
  BossShop::Shop a,b;a.begin(weak,{},4,1);b.begin(strong,{},4,1);
  assert(weak.boss()->maxHp==strong.boss()->maxHp&&weak.minionHp==strong.minionHp);
  assert(weak.enemyHealthBasis(weak.castleMax,true)==strong.enemyHealthBasis(strong.castleMax,true));
  assert(strong.heroDamage>weak.heroDamage&&strong.castleMax>weak.castleMax);
  if(region){assert(BalancePacing::raidWeapon(region)>BalancePacing::raidWeapon(region-1));}
 }
 for(int p=0;p<3;++p){int previous=0;for(int t=0;t<20;++t){const int goal=Progression::threshold(p,t);assert(p==2?goal>=previous:goal>previous);previous=goal;}}
 // A completed 15-wave run costs net energy; individual chests refund none.
 assert(5>BalancePacing::StageClearEnergy&&BalancePacing::StageClearEnergy>=0);
 std::puts("PASS pacing: bounded production, progression, fixed raid enemies, growth benefits and net entry energy");
}

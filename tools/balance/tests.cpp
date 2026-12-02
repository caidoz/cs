#include "../../Classes/BossRaidShop.h"
#include "../../Classes/CastleMenuModel.h"
#include "../../Classes/ProgressionEconomy.h"
#include <cassert>
#include <cstdio>
int main(){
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
 for(int p=0;p<3;++p){int previous=0;for(int t=0;t<20;++t){const int goal=Progression::threshold(p,t);assert(goal>previous);previous=goal;}}
 // A completed 15-wave run costs net energy; individual chests refund none.
 assert(5>BalancePacing::StageClearEnergy&&BalancePacing::StageClearEnergy>=0);
 std::puts("PASS pacing: bounded production, progression, fixed raid enemies, growth benefits and net entry energy");
}

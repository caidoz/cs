#include "../../Classes/HeroFragmentGrowth.h"
#include "../../Classes/HeroLevelModel.h"
#include "../../Classes/HeroFragmentPacing.h"
#include "../../Classes/BossRaidShop.h"
#include <cassert>
#include <cstdio>
#include <climits>
int main(){
 using namespace HeroFragmentGrowth;
 int total=100;long long wallet=10000000;assert(!upgrade(1,total,wallet)&&total==100&&wallet==10000000);
 total=101;assert(!upgrade(1,total,wallet)&&total==101);
 total=102;wallet=249;assert(!upgrade(1,total,wallet)&&total==102&&wallet==249);
 wallet=250;assert(upgrade(1,total,wallet)&&total==100&&wallet==0);
 int sum=0;long long goldSum=0;for(int level=1;level<99;++level){
  const int cost=fragments(level);const auto price=gold(level);assert(cost>=2&&cost<=6&&price>0);
  int balance=100+cost;long long money=price;assert(upgrade(level,balance,money)&&balance==100&&money==0);
  assert(!upgrade(level,balance,money));sum+=cost;goldSum+=price;
 }
 assert(sum==388&&goldSum==1212750);
 for(int invalid:{-1,0,99,INT_MAX}){total=10000;wallet=10000000;assert(!upgrade(invalid,total,wallet)&&total==10000&&wallet==10000000);}
 int levels[3]={1,1,1},totals[3]={100,100,100};assert(target(levels,totals)==0);
 totals[0]=102;assert(target(levels,totals)==1);levels[1]=99;levels[2]=99;assert(target(levels,totals)==0);
 levels[0]=30;levels[1]=levels[2]=1;assert(target(levels,totals,0)==0);levels[1]=levels[2]=99;
 levels[0]=99;assert(target(levels,totals)==-1);
 assert(powerPercent(1)==100&&powerPercent(99)==198&&powerPercent(10000)==198);
 for(int level=2;level<=99;++level)for(long long base:{1LL,20LL,60LL,1000LL,1000000LL})assert(scale(base,level)>scale(base,level-1));
 assert(HeroFragmentPacing::target(99,0)==1&&HeroFragmentPacing::target(100,99)==2);
 {
  BossRaid::State baseline,trained;baseline.begin({},1000,1000,0,0);trained=baseline;
  BossShop::Shop plain,growth;int levels[3]={1,10,20};std::vector<BossShop::Item> pool;
  plain.begin(baseline,pool,8,42,7);growth.begin(trained,pool,8,42,7,levels);
  assert(trained.party[0].damage==baseline.party[0].damage&&trained.party[0].hpMax==baseline.party[0].hpMax);
  for(int h=1;h<3;++h){assert(trained.party[h].damage>baseline.party[h].damage&&trained.party[h].hpMax>baseline.party[h].hpMax&&trained.party[h].hp==trained.party[h].hpMax);}
  const auto hit=trained.party[1].damage;growth.apply(trained);assert(trained.party[1].damage==hit);
  BossRaid::State resumed;BossShop::Shop resumedShop;BossShop::Meta meta;
  assert(BossShop::load(BossShop::save(trained,growth,{0,0,0}),resumed,resumedShop,meta));
  std::copy(levels,levels+3,resumedShop.heroLevels);const auto hp=resumed.party[1].hp;
  resumedShop.apply(resumed);assert(resumed.party[1].damage==hit&&resumed.party[1].hp==hp);
 }
 puts("PASS 98 upgrade costs, insufficient/negative/max/replay guards, 100-fragment ownership reserve, targeting and preserved acquisition priority");
 printf("BUDGET one hero Lv1->99: %d fragments, %lld gold; post-unlock one chest + one region = 9 fragments/day shared across eligible heroes\n",sum,goldSum);
}

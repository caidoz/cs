// Current shop economy at reference progression with actual authored profiles.
// Owned catalog and hero availability are controlled fixtures, not grants.
#define main previous_raid_strategy_test_main
#include "../raid/test_strategy_balance.cpp"
#undef main
int main(){
 std::puts("region,hero_mask,turret_level,build,seed,won,seconds,min_castle_pct,purchases,team_size,healed,cannon_damage");
 for(int region:{0,3,7,10,14})for(int mask:{1,3,7})for(int turret:{0,5})for(int build=0;build<10;++build)for(unsigned seed=1;seed<=16;++seed){
  const long long weapon=(long long)BalancePacing::raidWeapon(region);BossRaid::State s;
  s.begin({},weapon,(long long)BalancePacing::raidHealth(region),0,region);Shop p;p.begin(s,economyPool(),16,seed*7919,mask);
  int castle=0;for(int stage=0;stage<19;++stage)if(RaidRegionScenery::regionForStage(stage)==region)castle=stage;
  s.cannonDamage=weapon*CastleTurrets::Percent(castle,turret)/100;
  int think=0,minHp=100;long long cannon=0,healed=0;
  while(!s.over()&&s.time<900){
   s.step(1.f/30);p.earn(s,1.f/30);minHp=std::min(minHp,(int)(s.castle*100/s.castleMax));
   for(const auto& e:s.events){if(e.type==BossRaid::Hit&&e.source==BossRaid::CannonSource)cannon+=e.amount;if(e.type==BossRaid::Restored)healed+=e.amount;}
   if(s.over())break;if(++think<23)continue;think=0;int best=-1;double top=-1;
   for(int i=0;i<3;++i){const auto& item=p.offers[i];if(!item.valid()||!p.eligible(item))continue;double value=0;
    if(item.kind==Ally){value=p.tacticalValue(item,s)/std::max(1.,p.heroDps());for(int c:Teams[build])if(c==item.id)value*=1.8;}
    else{int part=partOf(item.slot),who=wearer(item.slot);bool fallen=who>=0&&s.party[who].hp<=0;
     value=(item.star-p.gearStar(item.slot))*(part==Armor&&fallen?4.:part==Weapon||part==Gloves?.5:part==Helm||part==Pants?.45:.35);
     if(build==0&&(part==Helm||part==Pants||part==Armor))value*=1.8;if(build==2&&(part==Weapon||part==Gloves))value*=1.8;}
    value/=std::max(1LL,p.price(item));if(p.price(item)>p.coins+60)value*=.35;if(value>top){top=value;best=i;}}
   if(best>=0&&p.canBuy(best))assert(p.buy(best,s));else if(best<0)p.reroll(s);
  }
  std::printf("%d,%d,%d,%d,%u,%d,%.1f,%d,%d,%d,%lld,%lld\n",region,mask,turret,build,seed,s.won,s.time,minHp,p.purchases,(int)p.team.size(),healed,cannon);
 }
}

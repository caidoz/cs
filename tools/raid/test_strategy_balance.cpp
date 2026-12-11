#include "../../Classes/BossRaidShop.h"
#include "../../Classes/Data/CastleTurretProgression.h"
#include "../../Classes/RaidRegionScenery.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
using namespace BossShop;
static const int Teams[10][6]={{18,19,28,38,6,36},{2,14,30,35,6,3},{3,24,37,50,6,39},{11,20,33,46,6,39},{0,22,49,53,6,57},{12,15,25,51,6,54},{26,29,40,48,6,58},{36,14,16,23,6,57},{6,10,17,39,47,61},{3,14,18,20,6,36}};
static void setup(int region,int build,BossRaid::State& s,Shop& p){
 const auto weapon=(long long)BalancePacing::raidWeapon(region),hp=(long long)BalancePacing::raidHealth(region);
 s.begin({},weapon,hp,0,region);p.begin(s,{},16,7,7);
 for(int c:Teams[build]){Item item;item.kind=Ally;item.id=c;item.star=MergeTrees::Star(c);item.level=1;item.owned=true;item.intervalMs=AllyBalance::Profiles[c].attackMs;item.percent=AllyBalance::Profiles[c].attackPercent;p.team.push_back(item);s.addFighter(p.fighter(item));}
 // Funded final loadout for role comparison; costs/acquisition are not simulated.
 for(int h=0;h<3;++h)for(int part=0;part<BodyParts;++part){Item i;i.kind=Gear;i.id=1000+part;i.slot=slotOf(h,part);i.star=(build==0&&(part==Pants||part==Helm))||build==2&&part==Weapon?4:3;i.level=1;i.owned=true;p.gear[i.slot]=i;}
 p.apply(s);for(auto& h:s.party)h.hp=h.hpMax;s.sumParty();s.castle=s.castleMax;
 int castle=0;for(int stage=0;stage<19;++stage)if(RaidRegionScenery::regionForStage(stage)==region)castle=stage;
 s.cannonDamage=weapon*CastleTurrets::Percent(castle,5)/100;
}
static std::vector<Item> economyPool(){std::vector<Item> pool;
 for(int c=0;c<64;++c){Item i;i.kind=Ally;i.id=c;i.star=MergeTrees::Star(c);i.level=1;i.owned=true;i.percent=AllyBalance::Profiles[c].attackPercent;i.intervalMs=AllyBalance::Profiles[c].attackMs;pool.push_back(i);}
 for(int slot=0;slot<SlotCount;++slot)for(int d=0;d<8;++d){Item i;i.kind=Gear;i.id=10000+slot*100+d;i.slot=slot;i.star=std::min(6,1+d*6/8);i.level=1;i.owned=true;pool.push_back(i);}return pool;
}
static int economy(unsigned seeds){assert(seeds>=4&&seeds<=1000);int wins[10]={},byRegion[15]={};
 std::puts("MODEL actual shop prices/receipts and earned battle coins; funded ownership catalog, no initial gear or allies, not acquisition evidence");
 std::puts("region,build,seed,won,seconds,min_castle_pct,purchases,cannon_damage");
 for(int region=0;region<15;++region)for(int build=0;build<10;++build)for(unsigned seed=1;seed<=seeds;++seed){
  const long long weapon=(long long)BalancePacing::raidWeapon(region);BossRaid::State s;s.begin({},weapon,(long long)BalancePacing::raidHealth(region),0,region);Shop p;p.begin(s,economyPool(),16,seed*7919,7);
  int castle=0;for(int stage=0;stage<19;++stage)if(RaidRegionScenery::regionForStage(stage)==region)castle=stage;s.cannonDamage=weapon*CastleTurrets::Percent(castle,5)/100;
  int think=0,minHp=100;long long cannon=0;
  while(!s.over()&&s.time<900){s.step(1.f/30);p.earn(s,1.f/30);minHp=std::min(minHp,(int)(s.castle*100/s.castleMax));for(const auto& e:s.events)if(e.type==BossRaid::Hit&&e.source==BossRaid::CannonSource)cannon+=e.amount;
   if(s.over())break;if(++think<23)continue;think=0;int best=-1;double top=-1;
   for(int i=0;i<3;++i){const auto& item=p.offers[i];if(!item.valid()||!p.eligible(item))continue;double value=0;
    if(item.kind==Ally){value=p.tacticalValue(item,s)/std::max(1.,p.heroDps());for(int c:Teams[build])if(c==item.id)value*=1.8;}
    else{const int part=partOf(item.slot),who=wearer(item.slot);const bool fallen=who>=0&&s.party[who].hp<=0;value=(item.star-p.gearStar(item.slot))*(part==Armor&&fallen?4.:part==Weapon||part==Gloves?.5:part==Helm||part==Pants?.45:.35);if(build==0&&(part==Helm||part==Pants||part==Armor))value*=1.8;if(build==2&&(part==Weapon||part==Gloves))value*=1.8;}
    value/=std::max(1LL,p.price(item));if(p.price(item)>p.coins+60)value*=.35;if(value>top){top=value;best=i;}
   }
   if(best>=0&&p.canBuy(best))assert(p.buy(best,s));else if(best<0)p.reroll(s);
  }
  wins[build]+=s.won;byRegion[region]+=s.won;std::printf("%d,%d,%u,%d,%.1f,%d,%d,%lld\n",region,build,seed,s.won,s.time,minHp,p.purchases,cannon);
 }
 for(int b=0;b<10;++b){std::fprintf(stderr,"ECONOMY BUILD %d wins %d/%u\n",b,wins[b],15*seeds);assert(wins[b]*2>=15*(int)seeds);}
 for(int region=0;region<15;++region)assert(byRegion[region]>=2*(int)seeds);return 0;
}
int main(int argc,char** argv){
 {BossRaid::State s;Shop p;setup(0,6,s,p);s.boss()->x=.8f;for(auto& f:s.fighters)f.timer=0;s.step(.1f);bool periodic=false;for(const auto& q:s.shots)periodic=periodic||q.source==BossRaid::PeriodicSource;assert(periodic);
  assert(p.value({BossRaid::Hit,BossRaid::PeriodicSource,1,100})==0);
  Meta meta;BossRaid::State copy;Shop other;Meta m;assert(load(save(s,p,meta),copy,other,m));assert(copy.shots.size()==s.shots.size());
 }
 if(argc>1)return economy(argc>2?(unsigned)std::atoi(argv[2]):4);int wins[10]={},bossWins[15]={};
 std::puts("FIXTURE funded final raid loadouts, actual regional baseline and maximum owned turret; not natural acquisition evidence");
 std::puts("region,build,won,seconds,min_castle_pct,healing,cannon_damage");
 for(int region=0;region<15;++region)for(int build=0;build<10;++build){BossRaid::State s;Shop p;setup(region,build,s,p);long long healed=0,cannon=0;int minHp=100;bool checked=false;
  while(!s.over()&&s.time<900){s.step(1.f/30);minHp=std::min(minHp,(int)(s.castle*100/s.castleMax));for(const auto& e:s.events){if(e.type==BossRaid::Restored)healed+=e.amount;if(e.type==BossRaid::Hit&&e.source==BossRaid::CannonSource)cannon+=e.amount;}
   if(!checked&&s.time>100){Meta meta;meta.region=region;BossRaid::State copy;Shop q;Meta m;assert(load(save(s,p,meta),copy,q,m));
    assert(copy.fighters.size()==s.fighters.size());for(size_t i=0;i<s.fighters.size();++i)assert(copy.fighters[i].crew==s.fighters[i].crew&&copy.fighters[i].star==s.fighters[i].star);
    // The exact next 30 ticks must match, including healing and shell damage.
    auto a=s;auto b=copy;for(int n=0;n<30;++n){a.step(1.f/30);b.step(1.f/30);}assert(save(a,p,meta)==save(b,q,m));checked=true;
   }
  }
  wins[build]+=s.won;bossWins[region]+=s.won;
  std::printf("%d,%d,%d,%.1f,%lld,%lld,%lld\n",region,build,s.won,s.time,(long long)minHp,healed,cannon);
 }
 for(int b=0;b<10;++b){std::fprintf(stderr,"RAID BUILD %d wins %d/15\n",b,wins[b]);assert(wins[b]>=2);}
 for(int r=0;r<15;++r)assert(bossWins[r]>=2);
 std::fprintf(stderr,"PASS all 15 regional bosses have multiple solutions; BR7 derived identities and exact next-tick resume\n");
}

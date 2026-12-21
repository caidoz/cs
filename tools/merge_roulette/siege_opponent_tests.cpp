#include "../../Classes/SiegeOpponentPolicy.h"
#include "../../Classes/SiegeVitals.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Run board(){Run r;r.choosing=false;r.setBattleShape(0,0);r.setVitals(2000,0);r.enemyHp=r.enemyMax=5000;r.enemyAttack=0;Block b;b.family=Sword;b.level=1;b.x=b.y=0;r.board.push_back(b);return r;}
int main(){
 for(long long health:{95LL,781LL,10000LL,1000000LL})for(int stage:{0,9,18})for(int defense:{0,30,200}){
  const auto q=SiegeVitals::profile(health,health/3,stage,defense);
  const auto grown=SiegeVitals::profile(health*2,health,stage,defense);
  assert(q.hero>0&&q.castle>0&&grown.total()>q.total()&&grown.guard>q.guard);
  assert(SiegeVitals::protection(health*2)>SiegeVitals::protection(health));
  assert(SiegeVitals::artillery(health*2,stage)>SiegeVitals::artillery(health,stage));
 }
 std::puts("PASS independent owned health/armor/castle growth and unclipped artillery/protection coefficients");
 for(int g=0;g<GearCount;++g)for(int l=1;l<=MaxLevel;++l)MergeBoard::SetGearShape(g,l,1,1);
 Stats st;st.weapon=100;st.realVitals=true;
 {
  auto fallen=board();fallen.resting=true;fallen.enemyGuard=fallen.enemyGuardMax=0;
  Block crew;crew.family=0;crew.crew=0;crew.level=1;crew.x=2;crew.y=0;fallen.board.push_back(crew);
  Stats alone=st;alone.crew[0].power=90;
  Stats party=alone;party.partyAttack[0]=1805;party.partyAttack[1]=1890;
  const auto normal=SiegeOpponent::forecast(fallen,alone,10000,false);
  const auto supported=SiegeOpponent::forecast(fallen,party,10000,false);
  assert(normal.health>0&&supported.health==normal.health);
  assert(fallen.preview(party)==fallen.preview(alone));
  fallen.enemyHp=normal.health+1;
  SiegeOpponent::Mind mind;mind.begin(1);
  assert(!SiegeOpponent::forecast(fallen,party,10000,false).lethal);
  assert(SiegeOpponent::decide(fallen,party,10000,0,mind).action==SiegeOpponent::Cannon);
  auto live=fallen;live.resting=false;live.enemyHp=live.enemyMax=10000;
  assert(SiegeOpponent::forecast(live,party,10000,false).health==SiegeOpponent::forecast(live,alone,10000,false).health+3695);
  std::puts("PASS fallen party forecast preserves living companion damage, removes skipped hero attacks, chooses a real cannon finish and retains live supports");
 }
 {
  auto live=board();live.baseArmor=12;Block armor;armor.family=Armor;armor.level=1;armor.x=1;armor.y=0;live.board.push_back(armor);st.armor[Armor-Sword][0]=25;
  assert(SiegeOpponent::equipmentGuard(live,st)==SiegeVitals::protection(37));const auto frozen=live.encode();live.resting=true;
  assert(SiegeOpponent::equipmentGuard(live,st)==0&&live.encode()==frozen);
  auto target=live;target.enemyGuard=target.enemyGuardMax=SiegeOpponent::equipmentGuard(live,st);
  const auto hit=SiegeOpponent::forecast(target,st,70,true);assert(hit.legal&&hit.health==70&&hit.shield==0);
  st.armor[Armor-Sword][0]=0;
  std::puts("PASS fallen hero stops worn/board guard; surviving castle takes exact cannon damage without HP or power changes");
 }
 SiegeOpponent::Mind mind;mind.begin(9);auto r=board();r.enemyHp=250;
 assert(SiegeOpponent::decide(r,st,350,0,mind).action==SiegeOpponent::Attack);
 r.enemyHp=340;assert(SiegeOpponent::decide(r,st,350,0,mind).action==SiegeOpponent::Cannon);
 r.enemyHp=5000;r.enemyGuard=r.enemyGuardMax=1000;mind.consecutiveGrowth=2;
 auto a=SiegeOpponent::forecast(r,st,350,false),c=SiegeOpponent::forecast(r,st,350,true);
 assert(a.health==0&&a.shield==300&&c.health==0&&c.shield==700);
 assert(SiegeOpponent::decide(r,st,350,0,mind).action==SiegeOpponent::Cannon);
 std::puts("PASS lethal formation/cannon and exact double shield damage");
 {
  auto tight=board();tight.board.clear();tight.enemyGuard=tight.enemyGuardMax=299;tight.enemyHp=tight.enemyMax=5000;
  const int capacity=SiegeOpponent::freeCells(tight),occupied=capacity-2;
  for(int n=0;n<occupied;++n){Block b;b.family=n==0?Sword:Armor;b.level=1;b.x=n%tight.shape.width;b.y=n/tight.shape.width;tight.board.push_back(b);}
  assert(SiegeOpponent::freeCells(tight)==2);
  assert(SiegeOpponent::forecast(tight,st,70,false).health==1&&SiegeOpponent::forecast(tight,st,70,true).health==0);
  const auto frozen=tight.encode();
  for(unsigned seed=1;seed<=100;++seed){mind.begin(seed);assert(SiegeOpponent::decide(tight,st,70,0,mind).action==SiegeOpponent::Grow);assert(tight.encode()==frozen);
   mind.consecutiveGrowth=2;assert(SiegeOpponent::decide(tight,st,70,0,mind).action!=SiegeOpponent::Grow);
   mind.begin(seed);assert(SiegeOpponent::decide(tight,st,70,100000,mind).action!=SiegeOpponent::Grow);
  }
  std::puts("PASS two free cells invest past tiny refilling-guard chips without changing board, reel RNG or threat/growth bounds");
  for(int n=occupied;n<capacity;++n){Block b;b.family=Armor;b.level=1;b.x=n%tight.shape.width;b.y=n/tight.shape.width;tight.board.push_back(b);}
  int removed=0;
  while(SiegeOpponent::freeCells(tight)<2){const int index=SiegeOpponent::makeRoomForGrowth(tight,st,70,0);assert(index>=0&&DefensiveGear(tight.board[index].family));
   assert(SiegeOpponent::makeRoomForGrowth(tight,st,70,100000)==-1);const int energy=tight.battleEnergy;const auto random=tight.rng;assert(tight.discard(false,index));assert(tight.battleEnergy==energy&&tight.rng==random);++removed;}
  assert(removed==2&&SiegeOpponent::makeRoomForGrowth(tight,st,70,0)==-1);
  mind.begin(1);assert(SiegeOpponent::decide(tight,st,70,0,mind).action==SiegeOpponent::Grow);
  std::puts("PASS full guarded board makes room by individual defensive discards, preserving offense, energy and reel RNG");
 }
 // A real siege turn restores guard from the public board each turn. Two
 // shield-only volleys therefore do not advance target HP, even though the
 // per-action damage label is nonzero. Prefer growth over that false gain.
 {
  auto blocked=r;
  for(int turn=0;turn<2;++turn){
   blocked.enemyGuard=blocked.enemyGuardMax=1000;blocked.refillBattleEnergy();
   assert(blocked.fireCannon(st,350));while(blocked.step()){}
   assert(blocked.enemyHp==5000&&blocked.enemyGuard==300);
   blocked.finish();
  }
  const auto frozen=r.encode();
  for(unsigned seed=1;seed<=100;++seed){
   mind.begin(seed);auto choice=SiegeOpponent::decide(r,st,350,0,mind);
   assert(choice.action==SiegeOpponent::Grow);
   assert(r.encode()==frozen);
   mind.consecutiveGrowth=2;
   assert(SiegeOpponent::decide(r,st,350,0,mind).action!=SiegeOpponent::Grow);
   mind.begin(seed);
   assert(SiegeOpponent::decide(r,st,350,100000,mind).action!=SiegeOpponent::Grow);
  }
  std::puts("PASS refilling guard stalemate builds without mutating board/RNG or bypassing growth/threat limits");
 }
 r=board();st.partyAttack[0]=100;st.partyAttack[1]=100;r.enemyHp=450;
 assert(SiegeOpponent::forecast(r,st,350,false).health==450);
 assert(SiegeOpponent::decide(r,st,350,0,mind).action==SiegeOpponent::Attack);
 st.partyAttack[0]=st.partyAttack[1]=0;r=board();int actions[3]={},styles[3]={},builderGrowth=0,aggressiveGrowth=0;
 const auto before=r.encode();
 for(unsigned seed=1;seed<=600;++seed){mind.begin(seed);++styles[mind.style];auto choice=SiegeOpponent::decide(r,st,350,0,mind);++actions[choice.action];
  if(choice.action==SiegeOpponent::Grow){builderGrowth+=mind.style==SiegeOpponent::Builder;aggressiveGrowth+=mind.style==SiegeOpponent::Aggressive;}
  assert(r.encode()==before);
  for(int t=0;t<12;++t){auto d=SiegeOpponent::decide(r,st,350,0,mind);assert(!(mind.consecutiveGrowth>=2&&d.action==SiegeOpponent::Grow));mind.remember(d.action);}
 }
 for(int n:actions)assert(n>0);for(int n:styles)assert(n>0);assert(builderGrowth>aggressiveGrowth);
 std::printf("PASS 600 seeded opponents: grow=%d attack=%d cannon=%d; diverse styles, bounded growth, reel RNG unchanged\n",actions[0],actions[1],actions[2]);
 for(unsigned seed=1;seed<=100;++seed){mind.begin(seed);assert(SiegeOpponent::decide(r,st,350,100000,mind).action!=SiegeOpponent::Grow);}
 r.board.clear();for(int y=0;y<r.shape.height;++y)for(int x=0;x<r.shape.width;++x)if(r.shape.contains(x,y)){Block b;b.family=Sword;b.x=x;b.y=y;r.board.push_back(b);}
 assert(SiegeOpponent::freeCells(r)==0);
 for(unsigned seed=1;seed<=100;++seed){mind.begin(seed);assert(SiegeOpponent::decide(r,st,350,0,mind).action!=SiegeOpponent::Grow);}
 std::puts("PASS public incoming lethal threat and full board prevent wasteful growth");
}

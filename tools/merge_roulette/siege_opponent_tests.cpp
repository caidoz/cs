#include "../../Classes/SiegeOpponentPolicy.h"
#include "../../Classes/SiegeVitals.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Run board(){Run r;r.choosing=false;r.setBattleShape(0,0);r.setVitals(2000,0);r.enemyHp=r.enemyMax=5000;r.enemyAttack=0;Block b;b.family=Sword;b.level=1;b.x=b.y=0;r.board.push_back(b);return r;}
int main(){
 for(long long hit:{20LL,100LL,10000LL,100000000LL})for(long long shell:{70LL,500LL,500000LL,1000000000LL})for(int defense:{0,30,200}){
  const auto q=SiegeVitals::mirrored(hit,shell,defense);
  assert(q.total()>=shell*BalancePacing::SiegeCannonHitBudget&&q.hero>0&&q.castle>0);
  assert(q.guard==hit/BalancePacing::SiegeGuardDivisor);
 }
 const auto starter=SiegeVitals::mirrored(100,70,0);assert(starter.hero==1000&&starter.castle==1000&&starter.guard==20);
 std::puts("PASS starter siege unchanged; upgraded mirrored pool requires at least six unguarded base cannon volleys");
 for(int g=0;g<GearCount;++g)for(int l=1;l<=MaxLevel;++l)MergeBoard::SetGearShape(g,l,1,1);
 Stats st;st.weapon=100;st.realVitals=true;
 SiegeOpponent::Mind mind;mind.begin(9);auto r=board();r.enemyHp=250;
 assert(SiegeOpponent::decide(r,st,350,0,mind).action==SiegeOpponent::Attack);
 r.enemyHp=340;assert(SiegeOpponent::decide(r,st,350,0,mind).action==SiegeOpponent::Cannon);
 r.enemyHp=5000;r.enemyGuard=r.enemyGuardMax=1000;mind.consecutiveGrowth=2;
 auto a=SiegeOpponent::forecast(r,st,350,false),c=SiegeOpponent::forecast(r,st,350,true);
 assert(a.health==0&&a.shield==300&&c.health==0&&c.shield==700);
 assert(SiegeOpponent::decide(r,st,350,0,mind).action==SiegeOpponent::Cannon);
 std::puts("PASS lethal formation/cannon and exact double shield damage");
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
 r.board.clear();for(int y=0;y<4;++y)for(int x=0;x<4;++x){Block b;b.family=Sword;b.x=x;b.y=y;r.board.push_back(b);}
 assert(SiegeOpponent::freeCells(r)==0);
 for(unsigned seed=1;seed<=100;++seed){mind.begin(seed);assert(SiegeOpponent::decide(r,st,350,0,mind).action!=SiegeOpponent::Grow);}
 std::puts("PASS public incoming lethal threat and full board prevent wasteful growth");
}

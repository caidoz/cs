#include "runtime_profiles.h"
#include "../../Classes/Data/RegionCombatRoster.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static long long displayed(const Run& r,const Stats& st){
#ifdef QA_OLD_HINT
 return r.counterHit();
#else
 return r.nextCounterQuote(st);
#endif
}
static Run ready(bool armor,bool staleHalf){
 Run r;r.setBattleShape(0,0);r.choosing=false;r.wave=14;r.configureMonster(RegionCombat::Rows[0].boss[2]);r.enemyHp=r.enemyMax=1000000;r.enemyAttack=28;r.setVitals(1000,0);r.guard=0;r.effects.half=staleHalf;
 if(armor){Block b;b.family=Armor;b.level=3;b.x=b.y=0;r.board.push_back(b);}assert(r.boardResolved());return r;
}
int main(){
 BalanceQA::configureCaptainShapes();Stats st;st.realVitals=true;st.heroHealth=1000;st.weapon=1;
 for(bool armor:{true,false}){
  Run r=ready(armor,!armor);const auto original=r.encode();const auto shown=displayed(r,st);assert(r.encode()==original);
  Run actual=r;assert(actual.fireCannon(st,1)&&actual.spendBattleEnergy());while(actual.step()){}const auto before=actual.lives;actual.finish();const auto hit=before-actual.lives;
  std::printf("armor=%d displayed=%lld actual_counter_damage=%lld source_unchanged=%d\n",armor,shown,hit,r.encode()==original);std::fflush(stdout);assert(shown==hit&&r.encode()==original);
  Run cold;assert(cold.decode(original)&&displayed(cold,st)==shown);
 }
 Run pending=ready(false,true);pending.attacking=true;assert(displayed(pending,st)==pending.counterHit());
 Run ordinary=ready(false,true);ordinary.wave=13;assert(displayed(ordinary,st)==ordinary.counterHit());
 Run field=ready(false,true);field.field.active=true;assert(displayed(field,st)==field.counterHit());
 std::puts("PASS next counter hint matches actual cannon counter after armor arrival/removal; pure and cold-stable, pending action and other modes unchanged");
}

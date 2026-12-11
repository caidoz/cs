#include "qa_growth_plan.h"
#include "runtime_profiles.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Run ready(){
 Run r;r.setBattleShape(1,0);r.choosing=false;r.wave=0;r.configureMonster(3);
 r.enemyHp=r.enemyMax=200;r.enemyAttack=1;r.setVitals(1000,0);
 Block b;b.family=Sword;b.level=1;b.x=b.y=0;r.board.push_back(b);
 return r;
}
int main(){
 BalanceQA::configureCaptainShapes();Stats stats;stats.realVitals=true;stats.weapon=20;stats.heroHealth=1000;
 Run r=ready();const auto original=r.encode();
 auto attack=QACannonTactics::forecast(r,stats,300,false),cannon=QACannonTactics::forecast(r,stats,300,true);
 assert(QACannonTactics::preferCannon(attack,cannon));
 assert(QAGrowthPlan::spinEarly(r,stats,0,attack,cannon)&&r.encode()==original);
 assert(!QAGrowthPlan::spinEarly(r,stats,1,attack,cannon));
 r.wave=14;assert(!QAGrowthPlan::spinEarly(r,stats,0,attack,cannon));
 r=ready();r.battleEnergy=2;assert(!QAGrowthPlan::spinEarly(r,stats,0,attack,cannon));
 r=ready();r.spins=1;assert(!QAGrowthPlan::spinEarly(r,stats,0,attack,cannon));
 r=ready();r.lives=1;r.enemyAttack=100000;
 assert(!QAGrowthPlan::spinEarly(r,stats,0,attack,cannon));
 r=ready();r.enemyHp=r.enemyMax=1000000;
 attack=QACannonTactics::forecast(r,stats,30,false);cannon=QACannonTactics::forecast(r,stats,30,true);
 assert(!QAGrowthPlan::spinEarly(r,stats,0,attack,cannon));
 std::puts("PASS QA plans early growth before greedy cannon, preserves source/RNG and refuses lethal counters, late waves, low supply and insufficient action budgets");
}

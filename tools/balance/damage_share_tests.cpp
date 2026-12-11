#include "runtime_profiles.h"
#define main previous_balance_sim_main
#include "../merge_roulette/balance_sim.cpp"
#undef main
#include <cassert>
int main(){
 Run r;r.choosing=false;r.attacking=true;r.enemyHp=r.enemyMax=10;Shot captain;captain.block.family=Sword;captain.damage=1000;Shot ally;ally.block.family=0;ally.block.crew=0;ally.damage=1000;r.shots={captain,ally};
 Result actual;settleDamageShots(r,actual);assert(actual.hero==10&&actual.crew==0&&actual.cannon==0&&r.nextShot==1);
 std::puts("PASS overkill and never-fired packets are excluded from actual damage shares");
 r=Run();r.choosing=false;r.attacking=true;r.enemyHp=r.enemyMax=100;r.enemyGuard=r.enemyGuardMax=100;Shot cannon;cannon.block.family=-1;cannon.damage=75;r.shots={cannon};actual=Result();settleDamageShots(r,actual);
 assert(r.enemyGuard==0&&r.enemyHp==75&&actual.cannon==125);
 std::puts("PASS cannon ledger records the actual 100 shield + 25 HP removed, not its raw 75 quote");
 r=Run();r.choosing=false;r.attacking=true;r.enemyHp=r.enemyMax=100;r.configureMonster(3);r.monsterObjects={{20,20,0},{20,20,0}};ally.damage=10;r.shots={ally};actual=Result();long long before=r.monsterHealth();settleDamageShots(r,actual);
 assert(actual.crew==before-r.monsterHealth()&&actual.crew>10);
 std::puts("PASS splash ledger includes actual per-reinforcement HP removal");
 BalanceQA::configureCaptainShapes();
 gStrategyMode=true;const auto grown=simulate(0,1,27,350,7919,2);assert(gPower==81&&grown.highestCrewStar>=2);
 std::printf("PASS owned-star-1 simulation reaches actual merge star %d without inflating the captain difficulty power %lld\n",grown.highestCrewStar,gPower);
}

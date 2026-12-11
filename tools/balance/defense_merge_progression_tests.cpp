#include "runtime_profiles.h"
// A higher defensive card must retain existing boss-counter mitigation.
#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/Data/RegionCombatRoster.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static int stageCase=0,gridCase=0;
static Run fixture(int family,int level,int wave){
 Run r;r.setBattleShape(stageCase,gridCase);r.stage=stageCase;r.choosing=false;r.wave=wave;r.configureMonster(RegionCombat::Rows[RaidRegionScenery::regionForStage(stageCase)].boss[2]+std::min(2,(stageCase%10)/4)*51);r.enemyHp=r.enemyMax=100000;r.enemyAttack=800;r.setVitals(1000,0);
 Block b;b.family=family;b.level=level;b.x=b.y=0;if(Wide(b)>r.shape.width)b.rot=true;r.board.push_back(b);assert(r.boardResolved());return r;
}
static Run volley(Run r,const Stats& st){assert(r.fireCannon(st,1));assert(r.spendBattleEnergy());while(r.step()){}r.finish();return r;}
int main(){
 BalanceQA::configureCaptainShapes();
 Stats st;st.realVitals=true;st.heroHealth=1000;for(int g=0;g<GearCount;++g)for(int l=0;l<MaxLevel;++l)st.armor[g][l]=25*(1LL<<l);
 bool passed=true;
 for(int stage=0;stage<19;++stage)for(int grid:{0,4})for(int family:{Armor,Helm,Pants})for(int level=2;level<MaxLevel;++level){
  stageCase=stage;gridCase=grid;
  auto low=volley(fixture(family,level,14),st),high=volley(fixture(family,level+1,14),st);
  std::printf("stage=%d cells=%d boss defense family=%d level=%d hp=%lld guard=%lld next_hp=%lld next_guard=%lld\n",stage,16+4*grid,family,level,low.lives,low.guard,high.lives,high.guard);
  // More recovery may differ, but an upgrade cannot expose a previously
  // prevented HP hit on the very first counter from full vitals.
  passed=passed&&high.lives>=low.lives;
 }
 std::fflush(stdout);assert(passed);
 // Keep practice and nonboss exceptional level effects exactly as authored.
 for(int family:{Armor,Helm,Pants})for(int level=1;level<=MaxLevel;++level){
  auto ordinary=fixture(family,level,13);ordinary.gatherDefense(st);assert(ordinary.effects.half==(level==2));
  auto practice=fixture(family,level,14);practice.monsterNpc=-1;practice.gatherDefense(st);assert(practice.effects.half==(level==2));
 }
 std::puts("PASS defensive upgrades retain final-boss mitigation; normal nonboss and practice behavior unchanged");
}

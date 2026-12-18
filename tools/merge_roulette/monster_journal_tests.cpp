#include "MonsterJournal.h"
#include "MergeRouletteModel.h"
#include "MergeCombatPresentation.h"
#include <cassert>
#include <iostream>
int main(){
 using namespace MonsterJournal;
 State state;
 for(int species=0;species<Species;++species){
  assert(index(species+3)==species);
  assert(index(species+54)==species);
  for(int n=0;n<300;++n)record(state,species+3);
  for(int tier=0;tier<Tiers;++tier){assert(ready(state,species,tier));state.claims[species]|=1<<tier;assert(!ready(state,species,tier));}
 }
 assert(!claimable(state));
 State restored;for(int n=0;n<WireSize;++n)read(restored,n,byte(state,n));
 for(int n=0;n<Species;++n){assert(restored.kills[n]==300);assert(restored.claims[n]==15);}
 State old;assert(!claimable(old));record(old,-1);record(old,360);assert(old.kills[0]==0);
 old.kills[0]=MaxKills;record(old,3);assert(old.kills[0]==MaxKills);
 MergeRoulette::Run run;run.choosing=false;run.stage=0;run.wave=0;run.enemyHp=run.enemyMax=300;run.configureGroup(3,3);
 assert(run.groupCount==3&&run.defeatedMonsterMask()==0);
 run.monsterObjects.front().hp=0;const unsigned mask=run.defeatedMonsterMask();assert(mask!=0);
 run.cataloguedKills=mask;
 const auto wire=run.encode();MergeRoulette::Run resume;assert(resume.decode(wire));assert(resume.cataloguedKills==mask);assert(!(resume.defeatedMonsterMask()&~resume.cataloguedKills));
 assert(resume.encode()==wire);
 run.wave=1;run.configureMonster(4);assert(run.cataloguedKills==0);
 // v32 migration reads all previous fields and skips already dead bodies.
 auto legacy=wire;legacy.replace(4,2,"32");legacy.erase(legacy.find_last_of(' '));
 MergeRoulette::Run migrated;assert(migrated.decode(legacy));assert(migrated.cataloguedKills==mask);
 int priorAlpha=12;for(int frame=0;frame<42;++frame){const auto pose=MergeCombat::summonPose(frame,42);assert(pose.lift==0&&pose.zoomMul==1&&!pose.flipped);assert(pose.alpha>=priorAlpha&&pose.alpha<=32);priorAlpha=pose.alpha;}
 assert(MergeCombat::summonPose(0,42).alpha==12&&MergeCombat::summonPose(41,42).alpha==32);
 std::cout<<"PASS 51 species, four one-time claims, wire roundtrip, saturation, death receipt reload, v32 migration and grounded monster summon\n";
}

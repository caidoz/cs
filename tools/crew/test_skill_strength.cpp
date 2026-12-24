#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/SkillAudioPresentation.h"
#include "../../Classes/HeroCallBalance.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
int main(){
 for(long long power:{20LL,30LL,100LL,10000LL}){
  Stats st;st.weapon=power;st.partyAttack[0]=st.partyAttack[1]=power;
  Run r;r.livingHeroMask=7;
  for(int hero=0;hero<3;++hero){Block b;b.family=Sword;b.weaponHero=hero;b.level=1;Effects e;assert(r.evaluate(b,st,e).damage==power);}
  // All caller IDs, all possible saved merge levels: no second reduction or amplification.
  for(int crew=0;crew<64;++crew)if(CrewHeroCallTiers::contains(crew))for(int level=1;level<=6;++level){
   st.crew[crew].heroSkill=true;st.crew[crew].casterHero=0;st.crew[crew].power=power*3;st.crew[crew].trait=Strike;
   Block b;b.family=MergeTrees::Role(crew);b.crew=crew;b.level=level;Effects e;
   assert(r.evaluate(b,st,e).damage==power*3);
  }
  assert(HeroCallBalance::base(power,power,power,0)>=power);
 }
 assert(SkillAudio::impact(1,CombatSkill::Rockets)==43);
 assert(SkillAudio::impact(1,CombatSkill::Beam)==34);
 assert(SkillAudio::impact(2,CombatSkill::Orbit)==33);
 assert(SkillAudio::launch(38)==38);
 assert(SkillAudio::contactDue(0,150,100,-10000));
 assert(!SkillAudio::contactDue(1,150,104,100));
 assert(SkillAudio::contactDue(2,150,108,100));
 assert(SkillAudio::contactDue(149,150,109,108));
 puts("PASS basic 100% all heroes; caller totals independent of cadence/merge; growth and sound policy");
}

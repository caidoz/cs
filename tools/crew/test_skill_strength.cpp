#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/SkillAudioPresentation.h"
#include "../../Classes/HeroCallBalance.h"
#include "../../Classes/SkillContactPresentation.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
int main(){
 for(int skill=0;skill<90;++skill)if(HeroSkillStrength::totalPct(skill)>0){
  assert(HeroSkillStrength::totalPct(skill)%100==0);
  assert(HeroSkillStrength::hitCount(skill)>0);
 }
 assert(HeroSkillStrength::hitCount(49)==30&&HeroSkillStrength::totalPct(49)==600);
 {long long sum=0;for(int i=0;i<30;++i)sum+=SkillContactPresentation::share(594,i,30);assert(sum==594);}
 {
  std::vector<int> contacts={10,11,12,30,31,32};std::vector<unsigned> masks={1,1,1,2,2,2};
  SkillContactPresentation::limitContacts(contacts,masks,2);
  assert((contacts==std::vector<int>{10,12,30,32}));assert((masks==std::vector<unsigned>{1,1,2,2}));
  long long delivered=0;for(int i=0;i<(int)contacts.size();++i)delivered+=SkillContactPresentation::share(999,i,(int)contacts.size());assert(delivered==999);
  SkillContactPresentation::limitContacts(contacts,masks,20);assert(contacts.size()==4);
  contacts={10,11,12};masks={8,16,8};SkillContactPresentation::limitContacts(contacts,masks,1);
  assert((contacts==std::vector<int>{10,11})&&(masks==std::vector<unsigned>{8,16}));
 }
 for(long long power:{20LL,30LL,100LL,10000LL}){
  Stats st;st.weapon=power;st.partyAttack[0]=st.partyAttack[1]=power;
  Run r;r.livingHeroMask=7;
  for(int hero=0;hero<3;++hero){Block b;b.family=Sword;b.weaponHero=hero;b.level=1;Effects e;assert(r.evaluate(b,st,e).damage==power);}
  // Offensive caller budgets stay complete; current body-support roles do no damage.
  for(int crew=0;crew<64;++crew)if(CrewHeroCallTiers::contains(crew))for(int level=1;level<=6;++level){
   st.crew[crew].heroSkill=true;st.crew[crew].casterHero=0;st.crew[crew].power=power*3;st.crew[crew].trait=Strike;
   Block b;b.family=MergeTrees::Role(crew);b.crew=crew;b.level=level;b.x=0;b.y=0;
   const bool bodySupport=BattleStrategy::linkedEquipment(crew)==1;
   Block weapon;weapon.family=bodySupport?Armor:Sword;weapon.level=1;weapon.x=Wide(b);weapon.y=0;r.board={b,weapon};Effects e;
   assert(r.evaluate(b,st,e).damage==(bodySupport?0:power*3));
  }
  assert(HeroCallBalance::damage(power,HeroCallBalance::percentBps(200,119,0))==power*238/100);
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

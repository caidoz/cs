#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/SkillContactPresentation.h"
#include "../../Classes/SkillSweepContact.h"
#include <cassert>
#include <numeric>
#include <cstdio>
using namespace MergeRoulette;
int main(){
 {float t=0;assert(SkillSweepContact::crossing(0,5,100,5,40,0,45,10,t)&&t>.4f&&t<.45f);
  assert(SkillSweepContact::crossing(5,0,5,100,0,40,10,45,t));
  assert(!SkillSweepContact::crossing(0,11,100,11,40,0,45,10,t));
  assert(!SkillSweepContact::crossing(0,10,100,10,40,0,45,10,t));
  assert(!SkillSweepContact::crossing(0,0,30,0,40,0,45,10,t));}
 for(int hits:{1,2,30,150})for(long long power:{1LL,7LL,1001LL,100000LL}){
  Run r;r.choosing=false;r.setBattleShape(0);r.setVitals(10000,0);r.enemyHp=r.enemyMax=3000000;r.configureGroup(ENEMY_SNAIL,3);r.families[0]=MergeTrees::Role(61);
  Block b;b.family=r.families[0];b.crew=61;b.level=MergeTrees::Star(61);b.x=b.y=0;r.board={b};
  Stats st;st.crew[61].power=power;st.crew[61].heroSkill=true;st.crew[61].casterHero=0;st.crew[61].trait=Strike;st.crew[61].area=true;
  assert(r.attack(st)&&r.planContact(0));const auto budgets=r.contactTargets;assert(budgets.size()==3);
  std::vector<long long> before;for(const auto& e:r.monsterObjects)before.push_back(e.hp);before.push_back(r.enemyHp);
  const long long total=std::accumulate(budgets.begin(),budgets.end(),0LL);
  for(int i=0;i<hits;++i){
   std::vector<long long> shares;for(auto n:budgets)shares.push_back(SkillContactPresentation::share(n,i,hits));
   r.deliverContact(std::accumulate(shares.begin(),shares.end(),0LL),0,&shares);
   for(size_t target=0;target<budgets.size();++target){
    const long long cumulative=(budgets[target]/hits)*(i+1)+(budgets[target]%hits)*(i+1)/hits;
    const long long hp=target<r.monsterObjects.size()?r.monsterObjects[target].hp:r.enemyHp;
    assert(before[target]-hp==cumulative); // Independent prefix, including zero-valued shares.
   }
   if(i<hits-1){Run restored;assert(restored.decode(r.encode()));assert(restored.encode()==r.encode());r=restored;}
  }
  assert(r.contactDamage==0&&r.monsterHealth()==3000000-total);
 }
 puts("PASS simultaneous per-target contacts, exact independent totals, low-payload zero shares, 150 contacts, per-hit save/reload");
}

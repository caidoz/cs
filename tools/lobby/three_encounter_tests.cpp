#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/CastleTutorialModel.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
int main(){
 for(int wave=0;wave<3;++wave){
  assert(RegionalEncounter::count(0,wave)==1);
  assert(RegionalEncounter::npc(0,wave)==(wave<2?ENEMY_SNAIL:ENEMY_TREE));
  assert(CastleTutorial::CompletionKill(CastleTutorial::Goal,wave)==(wave==2));
 }
 for(int wave:{3,4})assert(CastleTutorial::CompletionKill(CastleTutorial::Goal,wave));
 for(int wave=3;wave<15;++wave)assert(RegionalEncounter::count(0,wave)>=1);
 for(int family:{Armor,Helm,Pants})for(int missing:{0,1,1000}){
  Run r;r.choosing=false;r.setVitals(1000,0);r.lives=r.maxLives;r.guard=r.guardMax-missing;
  r.configureGroup(ENEMY_SNAIL,1);r.enemyHp=r.enemyMax=1000000;
  Stats st;st.realVitals=true;st.armor[family-Sword][0]=64;
  Block b;b.family=family;b.level=1;b.x=b.y=0;r.board={b};
  const auto before=r.guard,nominal=r.armorOf(b,st);
  assert(nominal>0&&r.attack(st)&&r.planContact(0));
  r.deliverContact(r.contactDamage,r.contactGuard);r.clearContacts();
  assert(r.guard==before); // Showing +nominal never inflates actual guard.
  r.counterResolved=true;r.finish();assert(r.guard==std::min(r.guardMax,before+nominal));
 }
 puts("PASS snail/snail/single tree, third-win completion, old advanced lessons, armor contacts and capped turn-end recharge");
}

#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/MergeStatusView.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Run battle(int crew=-1){Run r;r.choosing=false;r.setBattleShape(0);r.setVitals(100000,0);r.lives=r.maxLives;r.enemyHp=r.enemyMax=10000000;r.enemyAttack=1;r.configureGroup(ENEMY_SNAIL,1);r.encounterRules=1;r.families[0]=crew<0?0:MergeTrees::Role(crew);r.families[1]=Sword;r.families[2]=Armor;Block b;b.family=crew<0?Sword:MergeTrees::Role(crew);b.crew=crew;b.level=crew<0?1:MergeTrees::Star(crew);b.x=b.y=0;r.board={b};return r;}
static void save(Run& r){Run copy;copy.roster=r.roster;const auto wire=r.encode();assert(copy.decode(wire)&&copy.encode()==wire);r=copy;}
static void end(Run& r){while(r.step()){}r.finish();assert(!r.attacking);}
int main(){
 Stats st;st.weapon=100;for(auto& c:st.crew){c.power=100;c.trait=Strike;}
 for(int status=0;status<5;++status){auto r=battle();Shot hit;hit.status=status;r.applyShotStatus(hit);const int n=CombatEffectTiming::statusTurns(status);assert(r.enemyDebuff[status]==n);save(r);
  r.finishDebuffs();assert(r.enemyDebuff[status]==n-(status!=2));
  if(status!=2){for(int i=1;i<n;++i){r.beginTacticsAction();r.finishDebuffs();}assert(r.enemyDebuff[status]==0);}
  else{for(int i=0;i<n;++i){const auto before=r.enemyHp;r.beginTacticsAction();assert(before-r.enemyHp==r.enemyMax*3/100);r.finishDebuffs();save(r);}assert(r.enemyDebuff[status]==0);}
 }
 {auto r=battle();r.heroDebuff[0]=2;r.debuffFresh=1;r.finishDebuffs();assert(r.heroDebuff[0]==2);
  for(int i=0;i<2;++i){assert(r.attack(st));assert(r.shots[0].damage==100*Run::HeroGearPct/100*80/100);end(r);save(r);}assert(r.heroDebuff[0]==0);assert(r.attack(st));assert(r.shots[0].damage==100*Run::HeroGearPct/100);end(r);}
 {auto r=battle();r.heroDebuff[2]=2;r.debuffFresh=4;const auto health=r.lives;r.finishDebuffs();assert(r.lives==health);
  for(int i=0;i<2;++i){r.beginTacticsAction();const auto before=r.lives;r.finishDebuffs();assert(before-r.lives==r.maxLives*3/100);}assert(!r.heroDebuff[2]);}
 {auto r=battle();r.dot=10;r.dotTurns=2;r.dotKind=2;r.dotTarget=0;r.enemyDebuff[2]=2;const auto before=r.enemyHp;r.beginTacticsAction();assert(before-r.enemyHp==r.enemyMax*3/100);}
 {auto r=battle();r.skipTurns=2;r.effects.skip=2;r.attacking=true;r.nextShot=0;r.finish();assert(r.skipTurns==1);}
 {auto r=battle();r.enemyDebuff[2]=2;r.enemyHp=0;r.clearContacts();assert(r.enemyDebuff[2]==0);}
 {auto r=battle();r.setCastleHealth(100000);r.lives=0;r.resting=true;r.heroDebuff[2]=2;const auto castle=r.castleHealth;r.finishDebuffs();assert(r.heroDebuff[2]==0&&r.castleHealth==castle);}
 for(int crew:{15,26,29,40,48,58}){auto r=battle(crew);Stats fire=st;fire.crew[crew].trait=Burn;
  assert(r.attack(fire)&&r.effects.dot==0);assert(r.planContact(0)&&r.effects.dot==0);save(r);assert(r.contactDamage>0);
  const auto damage=r.contactDamage;r.deliverContact(damage/2,0);assert(r.effects.dot>0&&r.shots[0].dotApplied);const auto dot=r.effects.dot;
  save(r);r.deliverContact(r.contactDamage,0);assert(r.effects.dot==dot);r.clearContacts();r.finish();assert(r.dot==dot&&r.dotTurns==CombatEffectTiming::dotTurns(r.dotKind));
  const int ttl=r.dotTurns;
  for(int i=0;i<ttl;++i){const auto before=r.enemyHp;if(i%2)assert(r.fireCannon(fire,1));else assert(r.passTurn(fire));assert(before-r.enemyHp==dot);save(r);end(r);assert(r.dotTurns==ttl-i-1);}
  assert(r.dot==0&&r.dotKind==-1);
 }
 {auto r=battle(15);Stats fire=st;fire.crew[15].trait=Burn;assert(r.attack(fire));assert(r.planContact(0));r.clearContacts();r.finish();assert(r.dot==0&&r.dotTurns==0);}
 {auto r=battle();r.monsterStage=-1;r.configureGroup(ENEMY_SNAIL,2);assert(!r.monsterObjects.empty());r.dot=99;r.dotTurns=2;r.dotKind=1;r.dotTarget=r.monsterObjects[0].steps;r.monsterObjects[0].hp=0;const auto before=r.enemyHp;assert(r.passTurn(st));assert(r.enemyHp==before&&r.dotTurns==0);end(r);}
 {auto r=battle();Shot summon;summon.block.family=1;summon.block.level=5;summon.block.crew=57;summon.damage=10;summon.summonTurns=3;r.summons={summon};for(int i=0;i<3;++i){const auto before=r.enemyHp;if(i==1)assert(r.fireCannon(st,1));else assert(r.passTurn(st));assert(before-r.enemyHp==10);save(r);end(r);}assert(r.summons.empty());}
 {auto r=battle(20);Stats buff=st;buff.crew[20].trait=Expose;assert(r.attack(buff));assert(r.effects.expose>0);r.step();assert(!MergeStatusView::enemy(r,buff,0).empty());end(r);assert(MergeStatusView::enemy(r,buff,0).empty());assert(r.attack(buff));assert(r.effects.expose==0);end(r);}
 puts("PASS exact target opportunities, fresh hero/enemy poison ticks, all paid-action DoT/summon expiry, actual-hit-only DoT, target death, action-bound buffs and save boundaries");
}

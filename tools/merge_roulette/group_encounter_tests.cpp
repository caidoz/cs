#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/NormalEncounterGroups.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Run group(int n){Run r;r.choosing=false;r.enemyHp=r.enemyMax=3000;r.enemyAttack=120;r.setVitals(100000,0);r.lives=r.maxLives;r.configureGroup(ENEMY_SNAIL,n);return r;}
static void settle(Run& r){while(r.step()){}r.finish();}
int main(){
 assert(NormalEncounterGroups::count(0,0)==1);
 for(int s=0;s<1000;++s)for(int w=0;w<15;++w){const int n=NormalEncounterGroups::count(s,w);assert(n>=1&&n<=3);if(w==4)assert(n==1);if(w==14)assert(n==3);}
 Stats st;st.weapon=10;st.realVitals=true;
 for(int n:{1,2,3}){auto r=group(n);assert(r.livingMonsters()==n&&r.monsterHealth()==3000&&r.monsterMaxHealth()==3000);
  const auto old=r.encode();r.configureGroup(ENEMY_SNAIL,n);assert(r.encode()==old);
  Run restored;assert(restored.decode(old)&&restored.encode()==old);
 }
 auto one=group(1),three=group(3);assert(one.counterHit()==three.counterHit());
 Block b;b.family=Sword;b.level=1;b.x=b.y=0;three.board={b};
 const auto before=three.encode();const auto forecast=three.preview(st);assert(three.encode()==before);
 assert(three.attack(st));const long long initial=three.monsterHealth();assert(three.planContact(0));
 assert(three.contactDamage==forecast&&three.monsterHealth()==initial);
 Run pending;assert(pending.decode(three.encode())&&pending.encode()==three.encode());
 const auto first=three.monsterObjects[0].hp,second=three.monsterObjects[1].hp,lead=three.enemyHp;
 three.deliverContact(three.contactDamage,three.contactGuard);
 assert(three.monsterObjects[0].hp<first&&three.monsterObjects[1].hp==second&&three.enemyHp==lead);
 three.clearContacts();three.finish();
 auto area=group(3);assert(area.fireCannon(st,100));const auto leadBefore=area.enemyHp;
 assert(area.step());assert(area.enemyHp<leadBefore&&area.monsterObjects[0].hp<1000&&area.monsterObjects[1].hp<1000);
 assert(area.monsterObjects[0].hp<area.monsterObjects[1].hp&&area.monsterObjects[1].hp==area.enemyHp);
 auto survivors=group(3);survivors.enemyHp=0;const int wave=survivors.wave;
 assert(survivors.counterHit()>0&&survivors.counterHit()<one.counterHit());
 assert(survivors.fireCannon(st,10));settle(survivors);assert(survivors.wave==wave&&survivors.monsterHealth()>0);
 Run saved;assert(saved.decode(survivors.encode())&&saved.enemyHp==0&&saved.livingMonsters()==2);
 assert(saved.fireCannon(st,100000));settle(saved);assert(saved.wave==wave+1&&saved.groupCount==1);
 saved.enemyHp=saved.enemyMax=3000;saved.configureGroup(ENEMY_SNAIL,2);assert(saved.livingMonsters()==2);
 // Earlier four-body saves keep all HP while merging identical summoned bugs.
 auto legacy=group(1);legacy.monsterObjects.resize(3);long long total=legacy.monsterHealth();
 Run migrated;assert(migrated.decode(legacy.encode())&&migrated.monsterObjects.size()==2&&migrated.monsterHealth()==total);
 auto summon=group(1);summon.wave=14;summon.monsterNpc=ENEMY_CASTLE_BOSS3;summon.enemyHp=summon.enemyMax=100000;
 for(int i=0;i<20;++i)summon.takeCounter();assert(summon.monsterObjects.size()<=2);
 assert(summon.monsterObjects.size()==2);
 const auto survivorHp=summon.monsterObjects[1].hp;
 summon.hurtMonster(summon.monsterObjects[0].hp);assert(summon.monsterObjects.size()==1);
 summon.completeCounterEffects();assert(summon.monsterObjects.size()==2&&summon.monsterObjects[0].hp==survivorHp);
 auto slots=group(1);slots.configureGroup(ENEMY_CASTLE_BOSS3,3);assert(slots.groupCount==1&&slots.monsterHealth()==3000);slots.completeCounterEffects();
 const auto frontHp=slots.monsterObjects[1].hp;slots.collisionTargets=1u<<1;assert(slots.fireCannon(st,100000));assert(slots.step());assert(slots.monsterObjects.size()==1&&slots.monsterObjects[0].steps==2&&slots.monsterObjects[0].hp==frontHp);slots.completeCounterEffects();assert(slots.monsterObjects.size()==2&&slots.monsterObjects[0].steps==2&&slots.monsterObjects[0].hp==frontHp&&slots.monsterObjects[1].steps==1);
 auto reinforcements=group(1);reinforcements.stage=5;reinforcements.wave=14;reinforcements.configureGroup(ENEMY_MAMMOTH,1);
 for(int turn=0;turn<24;++turn){reinforcements.completeCounterEffects();unsigned occupied=0;for(const auto& e:reinforcements.monsterObjects){assert(e.steps>=1&&e.steps<=2);assert(!(occupied&(1u<<e.steps)));occupied|=1u<<e.steps;}}
 assert(reinforcements.monsterObjects.size()==2);const auto reinforcedHp=reinforcements.monsterObjects[0].hp;
 reinforcements.monsterObjects[0].steps=3;reinforcements.monsterObjects[1].steps=0;reinforcements.normalizeMonsterSeats();assert(reinforcements.monsterObjects[0].hp==reinforcedHp&&reinforcements.monsterObjects[0].steps!=reinforcements.monsterObjects[1].steps);
 auto ownParts=group(1);ownParts.configureGroup(ENEMY_SHIP,3);assert(ownParts.groupCount==1&&ownParts.monsterObjects.empty()&&ownParts.monsterHealth()==3000);
 auto ship=group(1);ship.configureMonster(ENEMY_SHIP);assert(ship.ship.active&&ship.ship.health()==ship.enemyHp);
 const long long budget=ship.enemyHp,hull=ship.ship.hull;
 for(int part=0;part<4;++part){assert(ship.ship.target()==part);const auto hp=ship.ship.cannon[part];ship.hurtMonster(budget);assert(ship.enemyHp==ship.ship.health()&&ship.ship.hull==hull&&ship.ship.cannon[part]==0);assert(hp>0);Run restored;assert(restored.decode(ship.encode())&&restored.encode()==ship.encode());}
 assert(ship.ship.target()==4&&ship.enemyHp==hull);ship.hurtMonster(budget);assert(ship.enemyHp==0&&ship.ship.hull==0);
 auto pendingShip=group(1);pendingShip.configureMonster(ENEMY_SHIP);assert(pendingShip.fireCannon(st,30));assert(pendingShip.planContact(0));assert(pendingShip.contactTargets.size()==5);const auto queued=pendingShip.contactTargets;Run resumedShip;assert(resumedShip.decode(pendingShip.encode())&&resumedShip.encode()==pendingShip.encode());resumedShip.deliverContact(resumedShip.contactDamage,0,&queued);assert(resumedShip.ship.health()==resumedShip.enemyHp&&resumedShip.ship.hull==pendingShip.ship.hull);
 std::puts("PASS 1000 group count bands, first snail solo, conserved HP/attack budgets, real single/AOE/contact damage, all-member victory, exact resume and legacy four-body migration");
}

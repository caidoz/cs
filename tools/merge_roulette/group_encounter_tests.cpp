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
 std::puts("PASS 1000 group count bands, first snail solo, conserved HP/attack budgets, real single/AOE/contact damage, all-member victory, exact resume and legacy four-body migration");
}

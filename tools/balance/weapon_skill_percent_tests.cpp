#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/SkillContactPresentation.h"
#include <cassert>
#include <cstdio>
#include <fstream>
using namespace MergeRoulette;
static Block tile(int family,int x,int y,int level=1,int crew=-1){Block b;b.family=family;b.x=x;b.y=y;b.level=level;b.crew=crew;b.geometryExplicit=true;b.visualW=1;b.visualH=family==Sword||family<Roles?2:1;return b;}
static Run battle(){Run r;r.choosing=false;r.setBattleShape(0);r.setVitals(1000,100);r.enemyHp=r.enemyMax=1000000;return r;}
static void roundtrip(const Run& r){Run copy;const auto wire=r.encode();const bool valid=copy.decode(wire);if(!valid||copy.encode()!=wire){std::ofstream f("output/weapon-skill-percent-20261229/failed-wire.txt");f<<wire;printf("roundtrip valid=%d actual=%lld display=%lld contact=%d\n",valid,r.contactDamage,r.contactDisplayTargets.empty()?-1:r.contactDisplayTargets.back(),r.contactShot);fflush(stdout);}assert(valid&&copy.encode()==wire);}
int main(){
 assert(HeroCallBalance::percentBps(200,100,0)==20000);
 assert(HeroCallBalance::percentBps(200,119,0)==23800);
 assert(HeroCallBalance::percentBps(200,119,10)==26180);
 int cases=0;
 for(int c=0;c<64;++c)if(Run::linkFamily(c)==Sword)for(int training:{100,119,300,1000})for(int pct:{100,200,500,3200}){
  Stats st;st.weapon=9999;st.weaponBy[0]=100;st.weaponBy[1]=150;
  auto& cs=st.crew[c];cs.heroSkill=true;cs.casterHero=0;cs.power=9999999;cs.weaponPercentBps=HeroCallBalance::percentBps(pct,training,0);
  Run r=battle();auto weak=tile(Sword,0,1),strong=tile(Sword,2,1,2),caller=tile(MergeTrees::Role(c),1,1,MergeTrees::Star(c),c);r.board={weak,strong,caller};assert(r.boardResolved()&&r.linkCount(caller)==2);
  Effects a,b;const auto low=r.evaluate(caller,st,a,&weak).damage,high=r.evaluate(caller,st,b,&strong).damage;
  assert(low==HeroCallBalance::damage(100,cs.weaponPercentBps)*65/100);
  assert(high==HeroCallBalance::damage(150,cs.weaponPercentBps)*65/100&&high>low);
  r.board.push_back(tile(Gloves,2,0));Effects boosted;assert(r.evaluate(caller,st,boosted,&strong).damage>high);
  // Fixed owned identity overrides the formation-wide header value.
  strong.ownedId=123;strong.ownedPower=1;strong.ownedW=1;strong.ownedH=2;strong.ownedDetail=0;st.ownedWeaponDamage={{123,250}};r.board[1]=strong;Effects owned;assert(r.evaluate(caller,st,owned,&strong).damage>high);
  assert(r.attack(st));int casts=0;for(const auto& shot:r.shots)if(shot.block.crew==c&&shot.skillActive)++casts;if(casts!=2){printf("crew=%d casts=%d links=%d\n",c,casts,r.linkCount(caller));for(const auto& q:r.shots)printf("family=%d crew=%d active=%d dmg=%lld link=%d,%d\n",q.block.family,q.block.crew,q.skillActive,q.damage,q.linkX,q.linkY);fflush(stdout);}assert(casts==2);roundtrip(r);++cases;
 }
 // A linked skill inherits each recipient's siege/debuff multiplier once.
 {Stats st;st.weapon=100;st.crew[3].heroSkill=true;st.crew[3].casterHero=0;st.crew[3].weaponPercentBps=20000;Run r=battle();r.configureMonster(ENEMY_TREE);r.encounterRules=1;r.siegeDamageMultiplier=3;r.heroDebuff[0]=1;auto w=tile(Sword,0,1),c=tile(MergeTrees::Role(3),1,1,1,3);r.board={w,c};Effects normal,skill;const auto base=r.evaluate(w,st,normal).damage;assert(r.evaluate(c,st,skill,&w).damage==base*2);r.board={c};Effects detached;assert(!r.evaluate(c,st,detached).skillActive);}
 {FieldBattle::State field;FieldBattle::Enemy enemy;enemy.hp=7;assert(field.hurt(enemy,200,false)==7&&enemy.hp==0);assert(field.events.back().amount==7&&field.events.back().displayDamage==200);}
 for(bool piercing:{false,true})for(int hp:{1,7,80,100000})for(int shield:{0,30}){
  Run full=battle();full.configureMonster(ENEMY_TREE);full.enemyHp=full.enemyMax=100000;full.enemyGuard=shield;full.attacking=true;Shot shot;shot.block=tile(Sword,0,0);shot.damage=200;shot.piercing=piercing;full.shots={shot};full.board={shot.block};full.equipmentLinks=full.spatialCrewOrder=true;
  Run low=full;low.enemyHp=hp;assert(full.planContact(0)&&low.planContact(0));
  assert(low.contactDamage==std::min((long long)hp,full.contactDamage));
  assert(low.contactDisplayTargets==full.contactDisplayTargets);roundtrip(low);
  long long shown=0,settled=0;const auto visual=low.contactDisplayTargets.back(),actual=low.contactDamage;
  for(int i=0;i<8;++i){shown+=SkillContactPresentation::share(visual,i,8);const auto share=SkillContactPresentation::share(actual,i,8);settled+=share;low.deliverContact(share,SkillContactPresentation::share(low.contactGuard,i,8));}
  assert(shown==visual&&settled==actual&&low.enemyHp==hp-actual);roundtrip(low);
  low.clearContacts();roundtrip(low);
 }
 {Run group=battle();group.configureGroup(ENEMY_SNAIL,3);group.enemyHp=2;for(auto& e:group.monsterObjects)e.hp=2;group.attacking=true;Shot s;s.block=tile(Sword,0,0);s.damage=500;s.area=true;group.shots={s};group.board={s.block};group.equipmentLinks=group.spatialCrewOrder=true;assert(group.planContact(0));assert(group.contactTargets.size()==group.contactDisplayTargets.size());for(size_t i=0;i<group.contactTargets.size();++i)assert(group.contactDisplayTargets[i]>=group.contactTargets[i]);roundtrip(group);}
 puts("PASS recipient-specific weapon percentages, training/facility factors, owned IDs, support, replacement counts, overkill display vs capped settlement, multi-hit, groups and every pending codec");
 printf("percentage_cases=%d\n",cases);
}

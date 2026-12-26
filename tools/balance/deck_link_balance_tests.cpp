#include "../../Classes/CrewStrategyTutorial.h"
#include <cassert>
#include <cstdio>
#include <set>
using namespace MergeRoulette;
static Block tile(int family,int x,int y,int crew=-1,int level=1){Block b;b.family=family;b.crew=crew;b.level=crew<0?level:MergeTrees::Star(crew);b.x=x;b.y=y;b.visualW=1;b.visualH=family<Roles?2:1;b.geometryExplicit=true;return b;}
static Run battle(){Run r;r.choosing=false;r.setBattleShape(0);r.setVitals(10000,0);r.lives=5000;r.monsterNpc=ENEMY_SNAIL;r.enemyHp=r.enemyMax=1000000000;r.enemyAttack=100;return r;}
static void saved(Run& r){Run next;auto text=r.encode();assert(next.decode(text)&&next.encode()==text);r=next;}
int main(){
 Stats st;st.weapon=1000;st.realVitals=true;for(auto& g:st.armor)for(auto& n:g)n=100;
 for(int c=0;c<64;++c){st.crew[c].power=10000;st.crew[c].trait=(Trait)MergeTrees::Trait(c);}
 const int positions[6][2]={{3,1},{3,2},{1,1},{1,2},{2,0},{2,3}};
 puts("crew,star,links,casts,skill_damage,healing,shield");
 for(int c=0;c<64;++c){long long single=0;
  for(int n=1;n<=6;++n){Run r=battle();r.board={tile(MergeTrees::Role(c),2,1,c)};
   for(int i=0;i<n;++i)r.board.push_back(tile(Run::linkFamily(c),positions[i][0],positions[i][1]));
   assert(r.boardResolved()&&r.linkCount(r.board[0])==n);auto wire=r.encode();const auto predicted=r.preview(st);assert(r.encode()==wire);assert(r.attack(st));
   long long damage=0;int casts=0;std::set<int> recipients;
   for(const auto& shot:r.shots)if(shot.block.crew==c){assert(shot.skillActive);damage+=shot.damage;++casts;recipients.insert(shot.linkY*Width+shot.linkX);}
   assert(casts==n&&(int)recipients.size()==n);if(n==1)single=damage;else assert(damage<=single*150/100+n);
   assert(r.effects.healing<=r.maxLives*DeckLinkBalance::HealCapBps/10000);
   assert(r.effects.charge<=r.maxLives*DeckLinkBalance::ShieldCapBps/10000+n*100);
   printf("%d,%d,%d,%d,%lld,%lld,%lld\n",c,MergeTrees::Star(c),n,casts,damage,r.effects.healing,r.effects.charge);
   saved(r);const auto hp=r.monsterHealth();while(r.step())saved(r);if(hp-r.monsterHealth()!=predicted)fprintf(stderr,"mismatch c=%d n=%d before=%lld actual=%lld predicted=%lld npc=%d tactical=%d\n",c,n,hp,hp-r.monsterHealth(),predicted,r.monsterNpc,r.tactical());assert(hp-r.monsterHealth()==predicted);r.finish();saved(r);
  }
 }
 for(int level=1;level<=6;++level){
  Run r=battle();auto sword=tile(Sword,2,1),armor=tile(Armor,2,1);Effects e;
  r.board={sword};const auto plain=r.evaluate(sword,st,e).damage;r.board.push_back(tile(Gloves,3,1,-1,level));e=Effects();assert(r.evaluate(sword,st,e).damage==plain*(100+DeckLinkBalance::glovePct(level))/100);
  r.board[1].x=4;e=Effects();assert(r.evaluate(sword,st,e).damage==plain);
  r.board={armor};const auto guard=r.armorOf(armor,st);r.board.push_back(tile(Helm,3,1,-1,level));assert(r.armorOf(armor,st)==guard*(100+DeckLinkBalance::helmPct(level))/100);
  assert(r.armorOf(r.board[1],st)==20);r.board[1].family=Pants;assert(r.armorMitigation()==DeckLinkBalance::pantsPct(level));
  r.board={tile(MergeTrees::Role(2),1,1,2),armor};e=Effects();r.gatherSupport(e);auto healing=e.healing;r.board.push_back(tile(Boots,3,1,-1,level));e=Effects();r.gatherSupport(e);assert(e.healing>=healing&&e.healing<=r.maxLives*DeckLinkBalance::HealCapBps/10000);
 }
 {Run r=battle();r.board={tile(Armor,2,1)};for(int i=0;i<12;++i)r.board.push_back(tile(Pants,3,1,-1,6));assert(r.armorMitigation()==20);assert(r.minorBasePct(Pants,10)==10);}
 {Run r=battle();r.board={tile(Sword,2,0),tile(Armor,2,0)};const auto wire=r.encode();assert(!r.attack(st)&&!r.fireCannon(st,100)&&!r.passTurn(st)&&!r.canSpin()&&r.encode()==wire);}
 {Run r=battle();r.configureMonster(ENEMY_SNAIL);r.equipmentLinks=true;r.encounterRules=1;r.enemyDebuff[3]=1;assert(r.counterUnitsPct()>0);
  int c=0;for(;c<64&&(MergeTrees::Trait(c)!=Chill||Run::linkFamily(c)!=Sword);++c){}assert(c<64);r.board={tile(MergeTrees::Role(c),1,0,c),tile(Sword,2,0)};assert(r.attack(st));r.monsterNpc=-1;assert(r.effects.skip==0&&!r.effects.half&&r.effects.controlPct>0&&r.counterHit()>0);
 }
 {Run r=battle();r.board={tile(Gloves,0,0),tile(Sword,2,0)};
  auto seen=CrewStrategyTutorial::SaveMask&~CrewStrategyTutorial::bit(CrewStrategyTutorial::EquipmentLesson);
  auto plan=CrewStrategyTutorial::choose(r,st,seen);assert(plan.lesson==CrewStrategyTutorial::EquipmentLesson&&!plan.ready);r.board[plan.source].x=plan.x;r.board[plan.source].y=plan.y;assert(CrewStrategyTutorial::choose(r,st,seen).ready);
 }
 {Run r=battle();r.board={tile(MergeTrees::Role(0),0,0,0),tile(Sword,2,0),tile(Sword,2,1)};
  auto seen=CrewStrategyTutorial::SaveMask&~CrewStrategyTutorial::bit(CrewStrategyTutorial::MultiLinkLesson);
  auto plan=CrewStrategyTutorial::choose(r,st,seen);assert(plan.lesson==CrewStrategyTutorial::MultiLinkLesson&&!plan.ready);r.board[plan.source].x=plan.x;r.board[plan.source].y=plan.y;assert(r.linkCount(r.board[plan.source])==2);
 }
 {Run base=battle();base.configureGroup(ENEMY_SNAIL,3);base.enemyHp=base.enemyMax=100000;for(auto& e:base.monsterObjects)e.hp=e.maxHp=100000;
  std::reverse(base.monsterObjects.begin(),base.monsterObjects.end());assert(base.frontMonsterSeat()==2);
  Shot hit;hit.block=tile(Sword,0,0);hit.damage=1000;base.shots={hit};base.attacking=true;base.nextShot=0;
  Run front=base;assert(front.planContact(0));assert(front.contactTargets[0]==0&&front.contactTargets[1]>0&&front.contactTargets[2]==0);
  Run none=base;assert(none.planContact(0,0)&&none.contactDamage==0);
  long long totals=0;for(int seat=0;seat<3;++seat){Run one=base;assert(one.planContact(0,1u<<seat));totals+=one.contactDamage;int changed=0;for(auto v:one.contactTargets)changed+=v>0;assert(changed==1);}
  Run all=base;assert(all.planContact(0,7)&&all.contactDamage==totals);for(auto v:all.contactTargets)assert(v>0);
  for(auto& e:base.monsterObjects)if(e.steps==2)e.hp=0;assert(base.frontMonsterSeat()==1);Run dead=base;assert(dead.planContact(0,4)&&dead.contactDamage==0);
 }
 puts("PASS all 64 x 6 recipient counts; six equipment tiers; caps; exact delivered totals; pending saves; tutorial placement");
}

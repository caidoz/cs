#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/MergeWaveCurve.h"
#include "../../Classes/QACannonTactics.h"
#include "../../Classes/MergeStatusView.h"
#include "../../Classes/NormalEncounterGroups.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Run fight(int stage,int wave,int npc=-1){
 Run r;r.choosing=false;r.stage=stage;r.wave=wave;r.enemyHp=r.enemyMax=100000;r.enemyAttack=20;
 r.setVitals(100000,0);r.lives=r.maxLives;r.guard=0;r.configureGroup(npc<0?RegionalEncounter::npc(stage,wave):npc,RegionalEncounter::count(stage,wave));return r;
}
static long long hit(Run r,bool fire=false,bool pierce=false,int element=0){
 const auto before=r.monsterHealth();assert(r.fireCannon(1000));r.shots[0].fire=fire;r.shots[0].piercing=pierce;r.shots[0].element=element;assert(r.step());return before-r.monsterHealth();
}
static Block weapon(){Block b;b.family=Sword;b.x=b.y=0;return b;}
int main(){
 for(int wave=0;wave<3;++wave){assert(RegionalEncounter::count(0,wave)==1);assert(RegionalEncounter::npc(0,wave)==(wave==2?ENEMY_TREE:ENEMY_SNAIL));}
 for(int count=1;count<=3;++count)assert(NormalEncounterGroups::scale(count)==1.f);
 for(int tier=0;tier<=3;++tier)assert(NormalEncounterGroups::monsterZoom(tier)==(tier?BOSSZOOM:MONSTERZOOM)*WorldActorScale::Multiplier);
 assert(NormalEncounterGroups::rearOffset(1,86)==86&&NormalEncounterGroups::rearOffset(2,86)==43&&NormalEncounterGroups::rearOffset(3,86)==0);
 {auto r=fight(0,0,ENEMY_FOGRA);const auto all=(1u<<r.monsterLoadout().weaponCount)-1;
  assert(r.counterHit(all)==r.counterHit()&&r.monsterAbsorption(all)==r.monsterAbsorption());
  const auto hp=r.lives;r.takeCounter(0);assert(r.lives==hp&&r.counterHit(0)==0);
  r=fight(0,0,ENEMY_FOGRA);r.setCastleHealth(100);r.lives=0;r.takeCounter(0);assert(r.castleHealth==100);
  r=fight(0,0,ENEMY_FOGRA);const auto total=r.counterHit();assert(r.counterHit(1)<=total&&r.counterHit(2)<=total);
  auto laser=r;laser.setVitals(100000,0);laser.guard=0;const auto laserHp=laser.lives,quote=laser.counterDamage(~0u,300);laser.takeCounter(~0u,300);assert(laserHp-laser.lives==quote&&quote==laser.counterHit()*3);
  auto miss=r;const auto untouched=miss.lives;miss.takeCounter(0,300);assert(miss.lives==untouched);
 }
 assert(RegionalEncounter::npc(0,4)==ENEMY_SNAIL_BLACK);
 assert(RegionalEncounter::npc(0,9)==ENEMY_SNAIL_GREEN);
 assert(RegionalEncounter::npc(0,14)==ENEMY_FROG);
 {auto r=fight(1,3,ENEMY_LARVA);r.enemyHp-=17;r.monsterActionTurn=5;r.enemyDebuff[2]=2;const auto hp=r.monsterHealth();const int count=r.groupCount;r.configureMonster(RegionalEncounter::npc(1,3));assert(!RegionalEncounter::bossOnly(r.monsterNpc)&&r.monsterHealth()==hp&&r.monsterActionTurn==5&&r.enemyDebuff[2]==2&&r.groupCount==count);Run saved;assert(saved.decode(r.encode())&&saved.encode()==r.encode());}
 for(int w=0;w<15;++w)for(int m=0;m<RegionalEncounter::count(0,w);++m){const int n=RegionalEncounter::npc(0,w,m);assert(n==ENEMY_SNAIL||n==ENEMY_TREE||n==ENEMY_TREE_RED||n==ENEMY_SNAIL_BLACK||n==ENEMY_SNAIL_GREEN||n==ENEMY_FROG);}
 {auto old=fight(0,4);std::string wire=old.encode();for(int i=0;i<(wire.substr(4,2)=="29"?16:15);++i)wire.erase(wire.find_last_of(' '));wire.replace(4,2,"27");Run legacy;assert(legacy.decode(wire)&&legacy.encounterRules==0&&legacy.enemyHp==old.enemyHp&&legacy.monsterNpc==old.monsterNpc);const auto saved=legacy.encode();legacy.configureGroup(old.monsterNpc,3);assert(legacy.encode()==saved&&legacy.groupCount==1);}
 auto shell=fight(0,4);assert(shell.shellClosed());assert(hit(shell)==1&&hit(shell,false,true)==1000);
 shell.monsterActionTurn=2;assert(!shell.shellClosed()&&hit(shell)>1);
 shell.monsterActionTurn=3;assert(!shell.shellClosed()&&hit(shell)>1);shell.monsterActionTurn=4;assert(shell.shellClosed());
 // With five supply, two closed preparation turns must leave two real attack windows.
 {Stats starter;auto r=fight(0,4);auto opened=r;opened.monsterActionTurn=2;r.enemyHp=r.enemyMax=hit(opened)+1;assert(r.passTurn(starter));r.spendBattleEnergy();while(r.step()){}r.finish();assert(r.passTurn(starter));r.spendBattleEnergy();while(r.step()){}r.finish();for(int i=0;i<2;++i){assert(!r.shellClosed()&&r.fireCannon(1000));r.spendBattleEnergy();while(r.step()){}r.finish();}assert(r.wave==5&&r.battleEnergy>=1);}

 auto plain=fight(0,0);assert(!plain.shellClosed()&&hit(plain)>1);
 auto tree=fight(0,2);assert(hit(tree,true)==hit(tree));assert(hit(tree,false,false,CombatElement::Thunder)==hit(tree)*2);
 auto green=fight(0,9);green.enemyHp=green.enemyMax/2;assert(green.monsterHealing()==12000);
 green.enemyDebuff[2]=2;assert(green.monsterHealing()==6000);green.enemyDebuff[4]=2;assert(green.monsterHealing()==0);green.enemyHp=0;assert(green.monsterHealing()==0);
 assert(CombatElement::skillPierces(1,12)&&!CombatElement::skillPierces(0,12)&&!CombatElement::skillPierces(2,12));
 assert(CombatElement::skillElement(1,13)==CombatElement::Physical&&CombatElement::skillElement(0,13)==CombatElement::Physical);
 assert(CombatElement::percent(ENEMY_SNOWMAN,CombatElement::Fire)==200);
 assert(CombatElement::percent(ENEMY_IFRIT,CombatElement::Frost)==200);
 assert(CombatElement::percent(ENEMY_FROG,CombatElement::Thunder)==100);
 assert(CombatElement::percent(ENEMY_SNAIL,CombatElement::Physical)==100);
 assert(CombatElement::weapon(0,10)==CombatElement::Fire&&CombatElement::weapon(1,13)==CombatElement::Frost&&CombatElement::weapon(2,12)==CombatElement::Thunder);
 Stats st;st.weapon=50;st.weaponDetail[0]=10;
 {auto r=fight(0,4);r.board={weapon()};Stats proc=st;proc.weaponPiercePct=100;proc.weaponProc[1]=100;proc.weaponStunPct=100;const auto wire=r.encode();const auto quote=r.preview(proc);assert(r.encode()==wire&&r.attack(proc));assert(r.shots[0].piercing&&r.shots[0].element==CombatElement::Frost&&r.shots[0].status==3);while(r.step()){}assert(100000-r.monsterHealth()==quote);}

 tree.board={weapon()};const auto before=tree.encode();const auto quote=tree.preview(st);assert(tree.encode()==before);
 assert(tree.attack(st)&&tree.shots[0].fire);const auto hp=tree.monsterHealth();assert(tree.planContact(0));
 assert(tree.monsterHealth()==hp&&tree.contactDamage==quote);
 Run pending;assert(pending.decode(tree.encode())&&pending.encode()==tree.encode());
 pending.deliverContact(pending.contactDamage,pending.contactGuard);assert(hp-pending.monsterHealth()==quote);
 // New statuses are committed only on the physical hit, and survive restart.
 auto poison=fight(0,9);poison.board={weapon()};assert(poison.attack(st));poison.shots[0].status=2;
 assert(poison.planContact(0));assert(poison.enemyDebuff[2]==0);poison.deliverContact(poison.contactDamage,poison.contactGuard);assert(poison.enemyDebuff[2]==2);
 Run resumed;assert(resumed.decode(poison.encode())&&resumed.enemyDebuff[2]==2&&resumed.shots[0].statusApplied);
 // Every legacy species status exists in the normal roster and is delivered by a penetrating counter.
 const int carriers[]={ENEMY_SNOWMAN,ENEMY_FLAME,ENEMY_FROG,ENEMY_GOLEM,ENEMY_DARKGIANT};
 for(int k=0;k<5;++k){auto r=fight(0,0,carriers[k]);r.monsterActionTurn=2;r.takeCounter();if(!r.heroDebuff[k])std::fprintf(stderr,"missing status=%d npc=%d native=%d hp=%lld max=%lld counter=%lld rules=%d\n",k,carriers[k],EnemyStatusIdentity::get(carriers[k]).status,r.lives,r.maxLives,r.counterHit(),r.encounterRules);assert(r.heroDebuff[k]>0);Run saved;assert(saved.decode(r.encode())&&saved.heroDebuff[k]>0);}
 for(int k=0;k<5;++k){auto r=fight(0,0,carriers[k]);r.statusImmuneMask=1<<k;r.monsterActionTurn=2;r.takeCounter();assert(r.heroDebuff[k]==0);r.statusImmuneMask=0;r.statusResistPct=100;r.monsterActionTurn=2;r.takeCounter();assert(r.heroDebuff[k]==0);}
 auto blinded=fight(0,0);blinded.board={weapon()};const auto raw=blinded.preview(st);blinded.heroDebuff[1]=2;assert(blinded.preview(st)<raw);blinded.heroDebuff[3]=1;assert(blinded.preview(st)==0);
 // A single-target ailment belongs to the struck escort; area control affects each hit body.
 {auto r=fight(0,14);r.board={weapon()};assert(r.attack(st));r.shots[0].status=2;assert(r.planContact(0));r.deliverContact(r.contactDamage,r.contactGuard);assert(r.enemyDebuff[2]==0&&r.monsterObjects[0].debuff[2]==2&&r.monsterObjects[1].debuff[2]==0);Run saved;assert(saved.decode(r.encode())&&saved.encode()==r.encode());const auto hp=r.monsterObjects[0].hp,leader=r.enemyHp;r.beginTacticsAction();assert(r.monsterObjects[0].hp<hp&&r.enemyHp==leader);r.monsterObjects[0].debuff[3]=1;assert(r.counterUnitsPct()==200&&r.counterHit()>0);}
 {auto r=fight(0,14);r.board={weapon()};assert(r.attack(st));r.shots[0].status=3;r.shots[0].area=true;assert(r.planContact(0));r.deliverContact(r.contactDamage,r.contactGuard);assert(r.enemyDebuff[3]==1);for(const auto& e:r.monsterObjects)assert(e.debuff[3]==1);assert(r.counterUnitsPct()==0&&r.counterHit()==0);Run saved;assert(saved.decode(r.encode())&&saved.encode()==r.encode());}
 // Turn lifecycle: a newly received stun survives this counter, consumes exactly
 // the next paid action, and never consumes time while only inspecting a board.
 {auto r=fight(0,0,ENEMY_GOLEM);r.board={weapon()};r.monsterActionTurn=2;
  assert(r.attack(st));while(r.step()){}r.finish();assert(r.heroDebuff[3]==1);
  const auto frozen=r.encode();for(int frame=0;frame<600;++frame){const auto view=MergeStatusView::self(r,st,-1);assert(!view.empty());}assert(r.encode()==frozen);
  assert(r.preview(st)==0&&r.attack(st));while(r.step()){}r.finish();assert(r.heroDebuff[3]==0&&r.preview(st)>0);
 }
 // Cannon and pass also consume one status turn; board edits do not.
 for(int action=0;action<2;++action){auto r=fight(0,0);r.heroDebuff[3]=1;r.board={weapon()};
  if(action==0)assert(r.fireCannon(st,10));else assert(r.passTurn(st));
  while(r.step()){}r.finish();assert(r.heroDebuff[3]==0);
 }
 // Poison is committed on contact, ticks at the next action boundary, survives
 // two subsequent turns, and cannot grow past two turns by repeated contacts.
 {auto r=fight(0,0);r.board={weapon()};assert(r.attack(st));r.shots[0].status=2;
  assert(r.planContact(0));r.deliverContact(r.contactDamage,r.contactGuard);
  assert(r.enemyDebuff[2]==2);r.finish();assert(r.enemyDebuff[2]==2);
  for(int turn=0;turn<2;++turn){const auto before=r.enemyHp;assert(r.passTurn(st));
   assert(r.enemyHp==before-std::max(1LL,r.enemyMax*3/100));while(r.step()){}r.finish();assert(r.enemyDebuff[2]==1-turn);
  }
 }
 // Simultaneous statuses coexist; the same status refreshes rather than adds.
 {auto r=fight(0,0);r.board={weapon()};assert(r.attack(st));auto& q=r.shots[0];
  q.status=2;r.applyShotStatus(q);q.statusTargets=0;r.applyShotStatus(q);assert(r.enemyDebuff[2]==2);
  q.status=3;q.statusTargets=0;r.applyShotStatus(q);assert(r.enemyDebuff[3]==1);
  const auto view=MergeStatusView::enemy(r,st,-1);assert(view.size()==2&&r.counterHit()==0);
  Run saved;assert(saved.decode(r.encode())&&saved.encode()==r.encode());
 }
 // The play policy must count living escorts even after the leader is dead.
 {auto r=fight(0,14);r.enemyHp=0;r.board={weapon()};const auto wire=r.encode();const auto a=QACannonTactics::forecast(r,st,100,false);assert(a.legal&&!a.lethal&&a.remaining>0&&a.damage>0&&r.encode()==wire);}
 // Entire 19-castle/15-region route: all 285 waves preserve forecast, contact and resume.
 bool regions[15]={};int cases=0;
 std::puts("stage,region,wave,leader,escort1,escort2,count,pattern,forecast,damage");
 for(int stage=0;stage<19;++stage)for(int wave=0;wave<15;++wave){
  auto r=fight(stage,wave);regions[RegionalEncounter::region(stage)]=true;r.board={weapon()};
  const int count=RegionalEncounter::count(stage,wave);assert(count>=1&&count<=3&&r.livingMonsters()==count);
  for(int member=0;member<count;++member)assert(!RegionalEncounter::bossOnly(RegionalEncounter::npc(stage,wave,member))||(member==0&&RegionalEncounter::boss(wave)));
  const auto wire=r.encode();Run copy;assert(copy.decode(wire)&&copy.encode()==wire);
  const auto hp=r.monsterHealth(),predicted=r.preview(st);assert(r.encode()==wire&&r.attack(st));while(r.step()){}
  const auto delivered=hp-r.monsterHealth();assert(delivered==predicted);
  std::printf("%d,%d,%d,%d,%d,%d,%d,%d,%lld,%lld\n",stage,RegionalEncounter::region(stage),wave+1,r.monsterNpc,count>1?r.memberNpc(1):-1,count>2?r.memberNpc(2):-1,count,(int)r.encounterPattern(),predicted,delivered);++cases;
 }
 for(bool seen:regions)assert(seen);
 std::fprintf(stderr,"PASS shell/open/pierce, regeneration/poison/curse, fire/tree/ice, five native statuses, delayed contact, resume, all %d authored waves and 15 regions\n",cases);
}

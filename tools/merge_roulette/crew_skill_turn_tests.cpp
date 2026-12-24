#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/Data/MergeTreeData.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Run battle(int crew){Run r;r.choosing=false;r.setBattleShape(0);r.setVitals(1000000,0);r.enemyHp=r.enemyMax=1000000000;r.enemyAttack=1;r.families[0]=MergeTrees::Role(crew);Block b;b.family=r.families[0];b.crew=crew;b.level=MergeTrees::Star(crew);b.x=b.y=0;r.board={b};return r;}
static void end(Run& r){while(r.step()){}r.finish();assert(!r.attacking);}
static void roundtrip(Run& r){Run next;next.roster=r.roster;const auto wire=r.encode();assert(next.decode(wire)&&next.encode()==wire);r=next;}
int main(){
 const int previous[64]={4,3,3,4,4,2,3,3,4,3,4,3,4,3,3,3,4,3,3,3,3,3,4,3,3,3,4,4,3,3,3,3,3,3,4,4,3,3,3,5,3,3,4,5,4,4,3,5,3,4,4,3,4,3,6,5,4,5,4,5,4,6,6,6};
 for(int c=0;c<64;++c){
  if(c==3){assert(CrewSkillTurns::PotencyPct[c]==100&&CrewSkillTurns::interval(c)==3);continue;}
  // Frequency compensation stays within rounding error of the previous
  // sustained budget; faster turns must not double companion throughput.
  const int difference=CrewSkillTurns::PotencyPct[c]*previous[c]-100*CrewSkillTurns::interval(c);
  assert(difference>=-previous[c]&&difference<=previous[c]);
 }
 Stats st;for(auto& c:st.crew){c.power=100;c.trait=Strike;}
 for(int c=0;c<64;++c){auto r=battle(c);const int n=CrewSkillTurns::interval(c);assert(n>=1&&n<=3);
  for(int turn=0;turn<n*3;++turn){const auto before=r.encode();r.preview(st);r.forecast(st);assert(before==r.encode());
   assert(r.attack(st));assert(r.shots.size()==1&&r.shots[0].skillActive==(turn%n==0));
   roundtrip(r);while(r.step())roundtrip(r);r.finish();roundtrip(r);
   assert(r.crewCooldown[c]==n-1-turn%n);const int left=r.crewCooldown[c];r.finish();assert(r.crewCooldown[c]==left);
  }
 }
 {auto r=battle(0);Block duplicate=r.board[0];duplicate.x=1;r.board.push_back(duplicate);assert(r.attack(st));assert(r.shots[0].skillActive&&!r.shots[1].skillActive&&r.shots[1].damage==0);roundtrip(r);end(r);}
 {auto r=battle(61);assert(r.attack(st));end(r);int remaining=r.crewCooldown[61];assert(remaining>1);
  assert(r.passTurn(st));roundtrip(r);r.finish();assert(r.crewCooldown[61]==remaining-1);remaining--;
  assert(r.fireCannon(st,1));end(r);assert(r.crewCooldown[61]==remaining-1);
 }
 {auto r=battle(2);r.monsterNpc=ENEMY_SNAIL;r.lives=500000;assert(r.attack(st));assert(r.effects.healing>0);end(r);assert(r.crewCooldown[2]>0);assert(r.passTurn(st));assert(r.effects.healing==0);r.finish();}
 {auto r=battle(13);r.monsterNpc=ENEMY_SNAIL;r.heroDebuff[2]=2;r.crewCooldown[13]=1;assert(r.attack(st));assert(!r.shots[0].skillActive);assert(r.step()&&r.heroDebuff[2]==2);}
 {auto r=battle(3);r.crewCooldown[3]=2;Roster roster;roster.add(MergeTrees::Role(3),2,11);r.roster=&roster;Block b=r.board[0];b.x=1;r.board.push_back(b);assert(r.place(false,0,1,0));assert(r.board.size()==1&&r.board[0].crew==11&&r.crewCooldown[11]==2);}
 {auto r=battle(20);Effects e;Stats buffs=st;buffs.crew[20].trait=buffs.crew[33].trait=Expose;
  Block a=r.board[0],b=a;b.crew=33;b.level=4;r.evaluate(a,buffs,e);r.evaluate(b,buffs,e);
  assert(e.expose==std::max(CrewSkillTurns::scale(a.crew,MergeBoard::ExposePct(a.level)),CrewSkillTurns::scale(b.crew,MergeBoard::ExposePct(b.level))));
  e=Effects();a.crew=12;b.crew=25;buffs.crew[12].trait=buffs.crew[25].trait=Chill;r.evaluate(a,buffs,e);r.evaluate(b,buffs,e);assert(e.skip==1);
 }
 {auto r=battle(2);r.monsterNpc=ENEMY_SNAIL;r.lives=500000;Block b=r.board[0];b.crew=35;b.level=4;b.x=1;r.board.push_back(b);Effects e;r.gatherSupport(e);
  const auto best=std::max(CrewSkillTurns::scale(2,100*BattleStrategy::healPct(r.board[0].level)),CrewSkillTurns::scale(35,100*BattleStrategy::healPct(4)));
  assert(e.healing==r.maxLives*std::min((long long)STRAT_HEAL_CAP_PCT*100,best)/10000);
 }
 {int engineer=-1;for(int c=0;c<64;++c)if(BattleStrategy::engineer(c))engineer=c;assert(engineer>=0);
  auto r=battle(engineer);Stats power=st;power.crew[engineer].cannonSupportPct=5;assert(r.cannonQuote(power,100)>100);
  assert(r.fireCannon(power,r.cannonQuote(power,100)));end(r);assert(r.crewCooldown[engineer]>0&&r.cannonQuote(power,100)==100);
 }
 {auto invalid=battle(0);invalid.crewCooldown[0]=7;Run original;const auto before=original.encode();assert(!original.decode(invalid.encode())&&original.encode()==before);}
 {auto r=battle(3);r.effects.inspire=175;roundtrip(r);assert(r.effects.inspire==175);
  auto wire=r.encode();wire.replace(0,6,"MR3 33");Run old;assert(!old.decode(wire));
  r.effects.inspire=2;r.crewCooldown[3]=1;wire=r.encode();wire.replace(0,6,"MR3 33");assert(old.decode(wire)&&old.effects.inspire==2);
 }
 puts("PASS all 64 intervals, same-crew sharing, no forecast/free reset, paid pass/cannon ticks, per-shot save/restart, heal/cleanse gates and merge inheritance");
}

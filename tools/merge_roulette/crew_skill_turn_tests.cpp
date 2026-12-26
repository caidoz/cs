#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Block tile(int family,int x,int y,int crew=-1){Block b;b.family=family;b.crew=crew;b.x=x;b.y=y;b.visualW=1;b.visualH=family<Roles?2:1;b.level=crew>=0?MergeTrees::Star(crew):1;b.geometryExplicit=true;return b;}
static Run battle(){Run r;r.choosing=false;r.setBattleShape(0);r.setVitals(1000000,0);r.enemyHp=r.enemyMax=1000000000;r.enemyAttack=1;r.monsterNpc=ENEMY_SNAIL;return r;}
static void end(Run& r){while(r.step()){}r.finish();assert(!r.attacking);}
static void roundtrip(Run& r){Run n;auto wire=r.encode();assert(n.decode(wire));assert(n.encode()==wire);r=n;}
int main(){
 Stats st;for(auto& c:st.crew){c.power=100;c.trait=Strike;}
 for(int c=0;c<64;++c){
  Run r=battle();Block crew=tile(MergeTrees::Role(c),1,1,c);crew.skillCooldown=3;r.crewCooldown[c]=3;
  r.board={crew};Effects e;assert(!r.evaluate(crew,st,e).skillActive);
  Block gear=tile(Run::linkFamily(c),2,1);r.board.push_back(gear);assert(r.crewReady(crew));
  r.board[1].x=2;r.board[1].y=3;assert(!r.crewReady(crew)); // diagonal
  r.board[1]=gear;
  Block duplicate=crew;duplicate.x=3;r.board.push_back(duplicate);
  for(int turn=0;turn<4;++turn){
   auto wire=r.encode();r.forecast(st);r.preview(st);assert(r.encode()==wire);
   assert(r.attack(st));int active=0;for(const auto& s:r.shots)if(s.block.family<Roles){assert(s.skillActive);++active;}assert(active==2);
   roundtrip(r);while(r.step())roundtrip(r);r.finish();roundtrip(r);assert(r.cooldown(r.board[0])==0);
  }
  assert(r.attack(st));std::reverse(r.shots.begin(),r.shots.end());auto legacy=r.encode();roundtrip(r);assert(r.encode()==legacy);end(r);
  r.board[1].x=4;r.board[1].y=3;assert(!r.crewReady(r.board[0]));
 }
 {Run r=battle();auto c=tile(0,0,0,0),g=tile(Sword,2,0);g.visualW=2;g.visualH=2;g.cells=1; // only lower left occupied
  assert(!Run::touching(c,g));c.x=1;c.y=1;assert(Run::touching(c,g));SetTurns(g,1);assert(!Run::touching(c,g));
 }
 for(int c=0;c<64;++c)if(BattleStrategy::healer(c)||BattleStrategy::shielder(c)){
  Run r=battle();r.lives=r.maxLives/2;auto crew=tile(MergeTrees::Role(c),1,1,c);r.board={crew,tile(Sword,2,1)};Effects off;r.gatherSupport(off);assert(off.healing==0&&off.charge==0);
  r.board[1].family=Armor;Effects on;r.gatherSupport(on);assert(on.healing+on.charge>0);
  auto duplicate=crew;duplicate.x=3;r.board.push_back(duplicate);Effects twice;r.gatherSupport(twice);assert(twice.healing==std::min(r.maxLives*DeckLinkBalance::HealCapBps/10000,on.healing*2)&&twice.charge==std::min(r.maxLives*DeckLinkBalance::ShieldCapBps/10000,on.charge*2));
 }
 {Run r=battle();int c=3;st.crew[c].trait=Inspire;auto crew=tile(MergeTrees::Role(c),1,1,c);r.board={crew,tile(Sword,2,1),tile(Sword,4,3)};
  Effects e;auto buff=r.evaluate(r.board[1],st,e);e=Effects();auto plain=r.evaluate(r.board[2],st,e);assert(buff.damage>plain.damage);
  auto order=r.ordered();int found=0;for(int i=1;i<(int)order.size();++i)if(order[i].crew==c){assert(order[i-1].family==Sword&&order[i-1].x==2);++found;}assert(found==1);
  r.board.push_back(tile(Sword,0,1));assert(r.linkCount(crew)==2); // every adjacent recipient
 }
 puts("PASS 64 companions: adjacency, no cooldown, duplicate casts, saves, support caps, local weapon buffs");
}

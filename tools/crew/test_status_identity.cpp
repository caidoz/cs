#include "../../Classes/EnemyStatusIdentity.h"
#include "../../Classes/MergeStatusView.h"
#include <cassert>
#include <cstdio>
#include <fstream>
using namespace BattleStatusView;
static bool has(const List& list,int kind){for(const auto& e:list)if(e.kind==kind)return true;return false;}
static MergeRoulette::Block card(int c,int x){MergeRoulette::Block b;b.crew=c;b.family=MergeTrees::Role(c);b.level=MergeTrees::Star(c);b.x=x;return b;}
int main(int argc,char** argv){
 using namespace MergeRoulette;
 for(int c:{8,18,19,21,32,38,41,60})assert(MergeTrees::Trait(c)!=Chill);
 for(int c:{27,30,52})assert(MergeTrees::Trait(c)!=Burn);
 Stats st;for(int c=0;c<64;++c){st.crew[c].power=100;st.crew[c].trait=(Trait)MergeTrees::Trait(c);}
 for(int c:{15,29,40,48,54,26,58}){
  Run r;r.choosing=false;r.setBattleShape(0);r.enemyHp=r.enemyMax=1000000;r.board={card(c,1)};
  assert(r.attack(st));assert(r.shots.size()==1&&r.shots[0].dot>0);
  assert(MergeStatusView::enemy(r,st,-1).empty());
  const int expected=c==15||c==29||c==40?Poisoned:c==48||c==54?Bleeding:Burning;
  const auto list=MergeStatusView::enemy(r,st,0);assert(has(list,expected));
  if(expected!=Burning)assert(!has(list,Burning));
 }
 {Run r;r.choosing=false;r.setBattleShape(0);r.board={card(12,1)};assert(r.attack(st));
  const auto list=MergeStatusView::enemy(r,st,0);assert(has(list,Delayed)&&!has(list,Chilled)&&!has(list,Stunned));}
 for(int base=3;base<=53;++base)for(int palette=0;palette<7;++palette){
  const int type=base+51*palette;const auto a=EnemyStatusIdentity::get(type),b=EnemyStatusIdentity::get(base);
  assert(EnemyStatusIdentity::species(type)==base&&a.status==b.status&&a.chancePct==b.chancePct);
  assert(a.status>=-1&&a.status<=4);
 }
 for(int c:{18,19,20,41}){
  assert(EnemyStatusIdentity::get(c).status==3);
  assert(EnemyStatusIdentity::chance(c,100)==35&&EnemyStatusIdentity::chance(c,20)==20);
  assert(EnemyStatusIdentity::frames(c,600,60)==21&&EnemyStatusIdentity::frames(c,10,60)==10);
 }
 assert(EnemyStatusIdentity::get(8).status==2&&EnemyStatusIdentity::get(36).status==2);
 assert(EnemyStatusIdentity::get(15).status==0&&EnemyStatusIdentity::get(16).status==0);
 assert(EnemyStatusIdentity::get(47).status==4&&EnemyStatusIdentity::get(39).status==1);
 assert(EnemyStatusIdentity::get(6).status==-1&&EnemyStatusIdentity::get(9).status==-1);
 for(int c:{-1,0,2,360,417,418})assert(EnemyStatusIdentity::species(c)<0&&EnemyStatusIdentity::status(c,4)==4);
 const short poses[]={101,102,0,0,0};assert(EnemyStatusIdentity::attackPose(101,poses)&&EnemyStatusIdentity::attackPose(102,poses));
 assert(!EnemyStatusIdentity::attackPose(0,poses)&&!EnemyStatusIdentity::attackPose(3,poses)&&!EnemyStatusIdentity::attackPose(999,poses));
 if(argc>1){std::ofstream out(argv[1]);out<<"id\tstatus\tchance\tmax_ms\treason\n";
  for(int c=3;c<=53;++c){const auto p=EnemyStatusIdentity::get(c);out<<c<<'\t'<<p.status<<'\t'<<p.chancePct<<'\t'<<p.maxMs<<'\t'<<p.reason<<'\n';}}
 std::puts("PASS real crew DOT/contact views, rope vs frost, removed unrelated afflictions, all 357 species variants, electric chance/duration caps and NPC fallback");
}

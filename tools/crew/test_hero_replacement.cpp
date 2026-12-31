#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
constexpr int Elder=3;
static Block sword(int x,int y){Block b;b.family=Sword;b.x=x;b.y=y;b.visualW=1;b.visualH=2;b.geometryExplicit=true;return b;}
static Block elder(int x,int y){Block b;b.family=MergeTrees::Role(Elder);b.crew=Elder;b.x=x;b.y=y;return b;}
static Run board(){Run r;r.choosing=false;r.setBattleShape(0);r.setVitals(1000,100);r.enemyHp=r.enemyMax=100000;return r;}
static int attacks(const Run& r){int n=0;for(const auto& s:r.shots)if(s.skillActive&&s.damage>0)++n;return n;}
int main(){
 Stats st;st.weapon=100;st.crew[Elder].heroSkill=true;st.crew[Elder].casterHero=0;st.crew[Elder].power=300;
 Run plain=board();plain.board={sword(0,0),sword(4,0)};assert(plain.attack(st)&&attacks(plain)==2);
 Run linked=board();linked.board={sword(0,0),sword(4,0),elder(0,2)};const auto before=linked.encode();
 assert(linked.preview(st)==400&&linked.encode()==before);assert(linked.attack(st));
 assert(attacks(linked)==2&&linked.shots.size()==3);
 assert(linked.shots[0].block.family==Sword&&linked.shots[0].skillActive&&linked.shots[0].block.x==4);
 assert(linked.shots[1].block.family==Sword&&!linked.shots[1].skillActive);
 assert(linked.shots[2].block.crew==Elder&&linked.shots[2].damage==300);
 while(true){Run saved;assert(saved.decode(linked.encode()));assert(saved.nextShot==linked.nextShot&&saved.shots.size()==linked.shots.size());if(!linked.step())break;}
 assert(linked.damageDone==400);
 // One elder touches both swords: two skill activations replace two normals.
 Run both=board();both.board={sword(0,0),sword(2,0),elder(1,0)};assert(both.attack(st)&&attacks(both)==2);
 int skill=0,normal=0;for(const auto& s:both.shots)if(s.skillActive&&s.damage>0){skill+=s.block.family<Roles;normal+=s.block.family==Sword;}
 assert(skill==2&&normal==0);
 Run detached=board();detached.board={sword(0,0),sword(4,0),elder(2,2)};assert(detached.attack(st)&&attacks(detached)==2);
 // Duplicate instances remain independent; never deduplicate by crew identity.
 Run duplicates=board();duplicates.board={sword(2,0),elder(1,0),elder(3,0)};assert(duplicates.attack(st));skill=0;
 for(const auto& s:duplicates.shots)skill+=s.skillActive&&s.block.crew==Elder;assert(skill==2);
 // A paid v36 queue keeps its already-committed extra normal and exact order.
 Run legacy=board();legacy.equipmentLinks=true;legacy.board={sword(0,0),sword(4,0),elder(0,2)};
 Effects effects;Block target;bool has=false;
 for(const auto& b:legacy.ordered()){if(b.family>=Roles){target=b;has=Run::primary(b.family);}legacy.shots.push_back(legacy.evaluate(b,st,effects,b.family<Roles&&has?&target:nullptr));}
 legacy.effects=effects;legacy.attacking=true;const auto old=legacy.encode();assert(old.find("MR3 36 ")==0);
 Run restored;assert(restored.decode(old)&&!restored.spatialCrewOrder&&attacks(restored)==3);
 assert(restored.encode()==old);
 // A skipped living weapon needs a real active linked call in its journal.
 Run forged=plain;const auto identity=forged.shots[0].block;forged.shots[0]=Shot();forged.shots[0].block=identity;forged.shots[0].skillActive=false;
 Run reject;assert(!reject.decode(forged.encode()));
 puts("PASS two swords => two attacks; linked normal replaced at elder turn; multi-link and duplicate instances preserved; forecast and every in-flight save roundtrip; legacy v36 untouched");
}

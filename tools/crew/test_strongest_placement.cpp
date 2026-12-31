#include "../../Classes/CrewStrategyTutorial.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Block gear(int family,int x,int y,int w,int h,long long id=0){
 Block b;b.family=family;b.x=x;b.y=y;b.level=1;b.visualW=w;b.visualH=h;b.geometryExplicit=true;
 if(id){b.ownedId=id;b.ownedPower=100;b.ownedDetail=1;b.ownedW=w;b.ownedH=h;}
 return b;
}
int main(){
 Run r;r.choosing=false;r.setBattleShape(0);r.setVitals(1000,100);
 Stats stats;stats.ownedWeaponDamage={{41,900},{42,100}};
 Block elder;elder.family=MergeTrees::Role(0);elder.crew=0;elder.x=2;elder.y=2;
 auto strong=gear(Sword,0,0,2,2,41),weak=gear(Sword,3,0,2,2,42);weak.level=6;
 r.board={weak,strong,elder};assert(r.boardResolved());const auto before=r.encode();
 auto p=CrewStrategyTutorial::weaponPlacement(r,stats,2);
 assert(p.source==2&&p.recipient==1&&!p.ready&&r.encode()==before);
 r.board[2].x=p.x;r.board[2].y=p.y;
 assert(r.boardResolved()&&r.linkedTo(r.board[2],r.board[1]));
 p=CrewStrategyTutorial::weaponPlacement(r,stats,2);assert(p.ready&&p.recipient==1);
 // Strongest has no free adjacent footprint: keep a valid weaker connection.
 r.board={weak,strong,elder,gear(Armor,2,0,1,2),gear(Gloves,0,2,1,2),gear(Helm,1,2,1,2)};
 r.board[2].x=3;r.board[2].y=2;assert(r.boardResolved());
 p=CrewStrategyTutorial::weaponPlacement(r,stats,2);assert(p.ready&&p.recipient==0);
 // Party weapons use their actual owner's attack rather than captain attack.
 r.board={weak,strong,elder};r.board[0].ownedId=0;r.board[0].weaponHero=1;stats.partyAttack[0]=1200;
 p=CrewStrategyTutorial::weaponPlacement(r,stats,2);assert(p.recipient==0);
 r.board={elder};assert(CrewStrategyTutorial::weaponPlacement(r,stats,0).source<0);
 puts("PASS strongest actual weapon attack, legal full footprints, blocked fallback, party owner stats, ready state and read-only planning");
}

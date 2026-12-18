#include "../../Classes/SiegeFormation.h"
#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <cstdio>
int main(){
 using namespace SiegeFormation;
 assert(living(300,300,7)==7);
 assert(living(200,300,7)==6&&front(6)==1&&seat(6,1)==0&&seat(6,2)==1);
 assert(living(100,300,7)==4&&front(4)==2&&seat(4,2)==0);
 assert(living(0,300,7)==0&&front(0)==-1);
 assert(living(150,300,5)==4&&seat(4,2)==0);
 assert(living(1,1,7)==7&&living(0,1,7)==0);
 for(int turn=1;turn<=30;++turn)assert(damageMultiplier(turn)==1+(turn-1)/5);
 using namespace MergeRoulette;
 Run r;r.choosing=false;r.enemyHp=r.enemyMax=100000;r.setVitals(1000,0);
 Stats stats;stats.weapon=100;stats.partyAttack[0]=50;stats.partyAttack[1]=25;
 Block captain;captain.family=Sword;captain.level=1;captain.x=0;captain.y=0;
 Block gunner=captain;gunner.weaponHero=1;gunner.x=1;
 r.board={captain,gunner};r.livingHeroMask=6;
 Effects e;assert(!r.evaluate(captain,stats,e).skillActive);
 assert(r.evaluate(gunner,stats,e).damage==50);
 r.siegeDamageMultiplier=2;e=Effects();assert(r.evaluate(gunner,stats,e).damage==100);
 assert(r.preview(stats)==150);assert(r.attack(stats));while(r.step()){}assert(r.damageDone==150);
 r=Run();r.choosing=false;r.setVitals(1000,0);r.livingHeroMask=0;r.resting=true;
 e=Effects();assert(!r.evaluate(gunner,stats,e).skillActive);
 // Castle fire remains available after every hero falls.
 assert(r.fireCannon(123));while(r.step()){}assert(r.damageDone==123);
 puts("PASS both-side formation health segments, dead caster exclusion, compact seats, round 5/10 escalation and castle artillery");
}

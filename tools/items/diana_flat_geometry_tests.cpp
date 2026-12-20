#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <iostream>
using namespace MergeRoulette;
static EquipmentFootprint::Shape previous(int n){
 if(n<=5)return {1,2,0x11};if(n<=10)return {1,3,0x111};if(n<=15)return {2,2,0x33};
 if(n<=20)return {2,3,0x133};if(n<=25)return {2,3,0x333};if(n<=30)return {2,4,0x1333};return {2,4,0x3333};
}
static EquipmentFootprint::Shape expected(int n){
 if(n<=10)return {1,2,0};if(n<=15)return {1,3,0};if(n<=22)return {2,2,0x33};if(n<=29)return {2,3,0};return {2,4,0};
}
int main(){
 assert(SaveVersion==35);
 for(int n=1;n<=35;++n){
  const auto actual=EquipmentFootprint::of(1,n-1),want=expected(n);
  assert(actual.w==want.w&&actual.h==want.h&&actual.cells==want.cells);
  auto turned=actual;
  for(int turn=0;turn<4;++turn){
   assert(EquipmentFootprint::count(turned)==EquipmentFootprint::count(actual));turned=EquipmentFootprint::turn(turned);
   Run pending;pending.choosing=false;pending.setBattleShape(0);pending.rng=444;pending.spins=7;pending.battleEnergy=3;
   pending.setVitals(100,20);pending.lives=91;pending.crewCooldown[2]=2;
   const auto old=previous(n);Block b;b.family=Sword;b.level=3;b.ownedId=100+n;b.ownedDetail=n-1;b.ownedGrade=2;b.ownedPower=123;
   b.ownedW=old.w;b.ownedH=old.h;b.geometryExplicit=true;b.cells=old.cells;SetTurns(b,turn);b.x=b.y=0;pending.board.push_back(b);
   assert(pending.fits(b,0,-1,true));pending.enemyHp=pending.enemyMax=100000;Stats stats;stats.weapon=1;stats.weaponHero=1;assert(pending.attack(stats));
   auto author=[](const Block& card){return EquipmentFootprint::of(1,card.ownedDetail);};
   const auto frozen=pending.encode();assert(!pending.restoreFootprints(author)&&pending.encode()==frozen);
   Run loaded;assert(loaded.decode(frozen)&&loaded.encode()==frozen);
   Run control=pending;while(control.step()){}control.finish();while(loaded.step()){}loaded.finish();assert(loaded.encode()==control.encode());
   loaded.restoreFootprints(author);assert(loaded.board.size()+loaded.tray.size()==1);
   const auto& kept=loaded.board.empty()?loaded.tray.front():loaded.board.front();
   assert(kept.ownedId==100+n&&kept.weaponHero==0&&kept.ownedDetail==n-1&&kept.ownedGrade==2&&kept.ownedPower==123&&kept.level==3);
   assert(QuarterTurns(kept)==turn&&kept.ownedW==actual.w&&kept.ownedH==actual.h&&kept.cells==actual.cells);
   assert(loaded.rng==control.rng&&loaded.spins==control.spins&&loaded.battleEnergy==control.battleEnergy&&loaded.lives==control.lives&&loaded.crewCooldown[2]==control.crewCooldown[2]);
   const auto wire=loaded.encode();Run restored;assert(restored.decode(wire)&&restored.encode()==wire);
  }
  assert(turned.w==actual.w&&turned.h==actual.h&&turned.cells==actual.cells);
 }
 for(int expansion=0;expansion<=4;++expansion){const auto s=BattleShape(0,expansion);assert(s.width==5+expansion&&s.height==4);}
 std::cout<<"PASS35 star-aligned gun shapes;140 frozen old queued-action/save/rotation migrations;ownership and paid clocks;20..36 board capacity\n";
}

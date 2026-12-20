#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <iostream>
using namespace MergeRoulette;
static EquipmentFootprint::Shape previous(int n){if(n<=3)return {1,2,0x11};if(n<=20)return {2,2,0x33};if(n<=29)return {2,3,0x333};return {3,3,0x777};}
static int countFor(int n){return n<=10?2:n<=15?3:n<=22?4:n<=29?6:8;}
int main(){
 assert(SaveVersion==35);int holes=0;
 for(int n=1;n<=35;++n){
  const auto actual=EquipmentFootprint::of(2,n-1);assert(EquipmentFootprint::count(actual)==countFor(n));auto turned=actual;
  for(int turn=0;turn<4;++turn){
   assert(EquipmentFootprint::count(turned)==countFor(n));turned=EquipmentFootprint::turn(turned);
   Run pending;pending.choosing=false;pending.setBattleShape(0);pending.rng=444;pending.spins=7;pending.battleEnergy=3;pending.setVitals(100,20);pending.lives=91;pending.crewCooldown[2]=2;
   const auto old=previous(n);Block b;b.family=Sword;b.level=3;b.ownedId=100+n;b.ownedDetail=n-1;b.ownedGrade=2;b.ownedPower=123;b.ownedW=old.w;b.ownedH=old.h;b.geometryExplicit=true;b.cells=old.cells;SetTurns(b,turn);b.x=b.y=0;pending.board.push_back(b);
   assert(pending.fits(b,0,-1,true));pending.enemyHp=pending.enemyMax=100000;Stats stats;stats.weapon=1;stats.weaponHero=2;assert(pending.attack(stats));
   auto author=[](const Block& card){return EquipmentFootprint::of(2,card.ownedDetail);};const auto frozen=pending.encode();assert(!pending.restoreFootprints(author)&&pending.encode()==frozen);
   Run loaded;assert(loaded.decode(frozen)&&loaded.encode()==frozen);Run control=pending;while(control.step()){}control.finish();while(loaded.step()){}loaded.finish();assert(loaded.encode()==control.encode());loaded.restoreFootprints(author);
   assert(loaded.board.size()+loaded.tray.size()==1);const auto& kept=loaded.board.empty()?loaded.tray.front():loaded.board.front();
   assert(kept.ownedId==100+n&&kept.ownedDetail==n-1&&kept.ownedGrade==2&&kept.ownedPower==123&&kept.level==3&&QuarterTurns(kept)==turn);
   assert(kept.ownedW==actual.w&&kept.ownedH==actual.h&&kept.cells==actual.cells);
   assert(loaded.rng==control.rng&&loaded.spins==control.spins&&loaded.battleEnergy==control.battleEnergy&&loaded.lives==control.lives&&loaded.crewCooldown[2]==control.crewCooldown[2]);
   const auto wire=loaded.encode();Run restored;assert(restored.decode(wire)&&restored.encode()==wire);
   // Starting hunter weapons use the distinct non-owned support save route.
   Run support;support.choosing=false;support.setBattleShape(0);Block p;p.family=Sword;p.weaponHero=2;p.level=1;p.visualW=old.w;p.visualH=old.h;p.cells=old.cells;p.geometryExplicit=true;SetTurns(p,turn);p.x=p.y=0;support.board={p};
   const auto sw=support.encode();Run supportCopy;assert(supportCopy.decode(sw)&&supportCopy.encode()==sw);
   supportCopy.restoreFootprints([&](const Block&){return actual;});const auto& s=supportCopy.board.empty()?supportCopy.tray.front():supportCopy.board.front();assert(s.weaponHero==2&&s.ownedId==0&&QuarterTurns(s)==turn&&s.visualW==actual.w&&s.visualH==actual.h&&s.cells==actual.cells);
  }
  assert(turned.w==actual.w&&turned.h==actual.h&&turned.cells==actual.cells);
  Run probe;probe.choosing=false;probe.setBattleShape(0,4);Block item;item.family=Sword;item.ownedId=1000+n;item.ownedDetail=n-1;item.ownedW=actual.w;item.ownedH=actual.h;item.cells=actual.cells;item.geometryExplicit=true;item.x=item.y=0;probe.board={item};
  for(int y=0;y<actual.h;++y)for(int x=0;x<actual.w;++x){Block cell;cell.family=Armor;cell.visualW=cell.visualH=1;cell.geometryExplicit=true;cell.x=x;cell.y=y;const bool occupied=EquipmentFootprint::at(actual,x,y);assert(probe.fits(cell)==!occupied);holes+=!occupied;}
  if(EquipmentFootprint::count(actual)<actual.w*actual.h){
   probe.board[0].x=2;bool used=false;
   for(int turn=0;turn<2&&!used;++turn)for(int y=0;y<4&&!used;++y)for(int x=0;x<9&&!used;++x){
    Block real;real.family=Armor;real.visualW=1;real.visualH=2;real.geometryExplicit=true;real.x=x;real.y=y;SetTurns(real,turn);
    bool touchesHole=false;for(int dy=0;dy<Tall(real);++dy)for(int dx=0;dx<Wide(real);++dx){const int hx=x+dx-2,hy=y+dy;if(hx>=0&&hx<actual.w&&hy>=0&&hy<actual.h&&!EquipmentFootprint::at(actual,hx,hy))touchesHole=true;}
    used=touchesHole&&probe.fits(real);
   }
   assert(used); // A real current two-cell body card can use the opening.
  }
 }
 assert(holes>0);for(int expansion=0;expansion<=4;++expansion){const auto s=BattleShape(0,expansion);assert(s.width==5+expansion&&s.height==4);}
 std::cout<<"PASS35 boomerang star counts;140 frozen paid-save migrations;140 support saves;real holes;four rotations;20..36 capacity unchanged\n";
}

#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <iostream>
#include <fstream>
using namespace MergeRoulette;

static EquipmentFootprint::Shape expected(int n){
 if(n<=10)return {1,2,0};if(n<=15)return {1,3,0};
 if(n==18)return {1,4,0};if(n==21)return {3,3,0x722};
 if(n<=22)return {2,2,0x33};if(n==26)return {1,5,0};
 if(n<=29)return {2,3,0};return {2,4,0};
}
static EquipmentFootprint::Shape previous(int n){
 if(n<=5)return {1,2,0x11};if(n<=10)return {1,3,0x111};
 if(n<=15)return {2,2,0x33};if(n==18||n==26)return {2,4,0x1333};
 if(n==21)return {3,3,0x722};if(n<=20)return {2,3,0x133};
 if(n<=27)return {2,3,0x333};if(n<=30)return {2,4,0x1333};return {2,4,0x3333};
}
int main(){
 const int legacyCooldown[35]={2,2,2,2,3,2,2,2,2,3,3,3,3,3,3,3,3,4,3,3,3,3,3,3,3,4,3,3,3,4,4,4,4,4,4};
 assert(SaveVersion==35);
 for(int n=1;n<=35;++n){
  const auto want=expected(n),actual=EquipmentFootprint::of(0,n-1);
  assert(actual.w==want.w&&actual.h==want.h&&actual.cells==want.cells);
  assert(GetSwordGrowthDetail(n-1)==n-1&&swordLegacyCooldownRows[n-1]==legacyCooldown[n-1]);
  auto turned=actual;const int count=EquipmentFootprint::count(actual);
  for(int turn=0;turn<4;++turn){
   assert(EquipmentFootprint::count(turned)==count);turned=EquipmentFootprint::turn(turned);
   const auto old=previous(n);
   Run pending;pending.choosing=false;pending.setBattleShape(0);pending.rng=444;pending.spins=7;pending.battleEnergy=3;
   pending.setVitals(100,20);pending.lives=91;pending.crewCooldown[2]=2;
   Block b;b.family=Sword;b.level=3;b.ownedId=100+n;b.ownedDetail=n-1;b.ownedGrade=2;b.ownedPower=123;
   b.ownedW=old.w;b.ownedH=old.h;b.geometryExplicit=true;b.cells=old.cells;SetTurns(b,turn);b.x=b.y=0;pending.board.push_back(b);
   assert(pending.fits(b,0,-1,true));pending.enemyHp=pending.enemyMax=100000;
   Stats stats;stats.weapon=1;assert(pending.attack(stats));
   auto author=[](const Block& card){return EquipmentFootprint::of(0,card.ownedDetail);};
   const auto frozen=pending.encode();assert(!pending.restoreFootprints(author)&&pending.encode()==frozen);
   Run loaded;const bool decoded=loaded.decode(frozen);
   if(!decoded||loaded.encode()!=frozen){std::cerr<<"old checkpoint n="<<n<<" turn="<<turn<<" decoded="<<decoded<<"\n";std::ofstream("output/sword-approved-runtime-20261220/failed-old-save.txt")<<frozen;std::ofstream("output/sword-approved-runtime-20261220/failed-decoded-save.txt")<<loaded.encode();}
   assert(decoded&&loaded.encode()==frozen);
   Run control=pending;while(control.step()){}control.finish();
   while(loaded.step()){}loaded.finish();assert(loaded.encode()==control.encode());
   loaded.restoreFootprints(author);
   assert(loaded.board.size()+loaded.tray.size()==1);
   const auto& kept=loaded.board.empty()?loaded.tray.front():loaded.board.front();
   assert(kept.ownedId==100+n&&kept.ownedDetail==n-1&&kept.ownedGrade==2&&kept.ownedPower==123&&kept.level==3);
   assert(QuarterTurns(kept)==turn&&kept.ownedW==actual.w&&kept.ownedH==actual.h&&kept.cells==actual.cells);
   assert(loaded.rng==control.rng&&loaded.spins==control.spins&&loaded.battleEnergy==control.battleEnergy&&loaded.lives==control.lives&&loaded.crewCooldown[2]==control.crewCooldown[2]);
   assert(loaded.shape.width==5&&loaded.shape.height==4);
   const auto wire=loaded.encode();Run roundtrip;assert(roundtrip.decode(wire)&&roundtrip.encode()==wire);
  }
  assert(turned.w==actual.w&&turned.h==actual.h&&turned.cells==actual.cells);
 }
 // Full-rectangle zero masks keep the fifth cell through all four rotations,
 // without widening the save format's historical16-bit irregular masks.
 Run pole;pole.choosing=false;pole.setBattleShape(0);
 Block longSword;longSword.family=Sword;longSword.level=5;longSword.ownedId=999;longSword.ownedDetail=25;longSword.ownedGrade=4;
 longSword.ownedW=1;longSword.ownedH=5;longSword.geometryExplicit=true;longSword.cells=0;
 for(int turn=0;turn<4;++turn){Block form=longSword;SetTurns(form,turn);assert(EquipmentFootprint::count(Footprint(form))==5);
  form.x=form.y=0;assert(pole.fits(form)==bool(turn&1));pole.tray={form};pole.tray[0].x=pole.tray[0].y=-1;
  Run restored;assert(restored.decode(pole.encode()));assert(EquipmentFootprint::count(Footprint(restored.tray[0]))==5);
 }
 // Square cards retain four artwork rotations despite unchanged occupied cells.
 Run square;square.choosing=false;square.setBattleShape(0);
 Block compact;compact.family=Sword;compact.level=4;compact.ownedId=997;compact.ownedDetail=15;compact.ownedGrade=3;
 compact.ownedW=compact.ownedH=2;compact.geometryExplicit=true;compact.cells=0x33;compact.x=compact.y=0;square.board={compact};
 for(int turn=1;turn<=4;++turn){assert(square.rotate(0));assert(QuarterTurns(square.board[0])==turn%4&&EquipmentFootprint::count(Footprint(square.board[0]))==4);}
 // T-tree holes remain usable by another actual card, not just transparent art.
 Run holes;holes.choosing=false;holes.setBattleShape(0);
 Block tree;tree.family=Sword;tree.level=4;tree.ownedId=998;tree.ownedDetail=20;tree.ownedGrade=3;tree.ownedW=tree.ownedH=3;tree.cells=0x722;tree.geometryExplicit=true;tree.x=tree.y=0;
 holes.board={tree};Block side;side.family=Armor;side.level=1;side.visualW=1;side.visualH=2;side.geometryExplicit=true;side.x=0;side.y=1;
 assert(holes.fits(side));side.x=2;assert(holes.fits(side));side.x=1;assert(!holes.fits(side));
 for(int expansion=0;expansion<=4;++expansion){const auto s=BattleShape(0,expansion);assert(s.width==5+expansion&&s.height==4);}
 std::cout<<"PASS35 exact approved sword shapes;140 rotation/pending/save migrations;1x5 rotation and MR3 roundtrips;usable T holes;old cooldowns and20..36 board capacity unchanged\n";
}

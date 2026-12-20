#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <iostream>
using namespace MergeRoulette;
int main(){
 const int oldW[35]={1,1,1,2,1,2,2,2,2,2,2,2,2,2,2,2,2,1,2,2,3,2,2,2,2,2,2,2,2,2,2,2,2,2,2};
 const int oldH[35]={2,2,2,2,3,2,2,2,2,3,3,3,3,3,3,3,3,4,3,3,3,3,3,3,3,4,3,3,3,4,4,4,4,4,4};
 bool seen[35]={};int previous=0;
 for(int rank=0;rank<35;++rank){
  const int detail=GetSwordGrowthDetail(rank);assert(detail>=0&&detail<35&&!seen[detail]);seen[detail]=true;
  assert(swordLegacyCooldownRows[detail]==oldH[detail]);
  auto shape=EquipmentFootprint::of(0,detail);const int cells=EquipmentFootprint::count(shape);assert(cells>=previous);previous=cells;
  if(detail==20)assert(cells==5&&shape.cells==0x722);
  if(detail==17||detail==25)assert(cells==7&&shape.w==2&&shape.h==4);
  assert(cells==2+rank/5);
  for(int turn=0;turn<4;++turn){
   Run run;run.choosing=false;run.setBattleShape(0);run.rng=444;run.spins=7;run.battleEnergy=3;run.setVitals(100,0);run.lives=91;run.crewCooldown[2]=2;
   Block b;b.family=Sword;b.level=3;b.x=b.y=0;b.ownedId=100+detail;b.ownedDetail=detail;b.ownedGrade=2;b.ownedPower=123;
   b.ownedW=oldW[detail];b.ownedH=oldH[detail];b.geometryExplicit=true;b.cells=detail==20?0x722:0;SetTurns(b,turn);run.board.push_back(b);
   auto author=[](const Block& item){return EquipmentFootprint::of(0,item.ownedDetail);};
   run.attacking=true;const auto pending=run.encode();assert(!run.restoreFootprints(author)&&run.encode()==pending);
   run.attacking=false;run.restoreFootprints(author);
   assert(run.board.size()+run.tray.size()==1);const auto& kept=run.board.empty()?run.tray[0]:run.board[0];
   assert(kept.ownedId==100+detail&&kept.ownedDetail==detail&&kept.ownedGrade==2&&kept.ownedPower==123&&kept.level==3&&QuarterTurns(kept)==turn);
   assert(kept.ownedW==shape.w&&kept.ownedH==shape.h&&kept.cells==shape.cells);
   assert(run.rng==444&&run.spins==7&&run.battleEnergy==3&&run.lives==91&&run.crewCooldown[2]==2);
   Run loaded;const auto wire=run.encode();assert(loaded.decode(wire)&&loaded.encode()==wire);
  }
 }
 assert(previous==8);std::cout<<"PASS35 sword growth counts and140 owned/pending-action/rotation/save migrations; identities and paid resources preserved\n";
}

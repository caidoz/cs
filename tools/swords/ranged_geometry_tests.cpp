#include "../../Classes/Data/RangedWeaponGrowth.h"
#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <iostream>
using namespace MergeRoulette;
int main(){
 for(int type=1;type<=2;++type){
 const int oldW[2][35]={{2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2},{2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,3,3,3,3,3,3}};
 const int oldH[2][35]={{2,2,2,2,2,2,2,2,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,4,4,4,4,4,4},{2,2,2,2,2,2,2,2,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3}};
 const int oldMask[2][35]={{51,51,51,51,51,51,51,51,51,51,819,819,819,819,819,819,819,819,819,819,819,819,819,819,819,819,819,819,819,13107,13107,13107,13107,13107,13107},{50,19,51,51,19,19,50,51,51,51,819,819,819,819,819,803,819,819,819,819,819,819,819,819,819,819,819,819,819,1911,1911,626,1911,1911,1911}};
 bool seen[35]={};int previous=0;
 for(int rank=0;rank<35;++rank){
  const int detail=type==1?RangedWeaponGrowth::GunOrder[rank]:RangedWeaponGrowth::BoomerangOrder[rank];assert(detail>=0&&detail<35&&!seen[detail]);seen[detail]=true;
  auto shape=EquipmentFootprint::of(type,detail);const int cells=EquipmentFootprint::count(shape);assert(cells>=previous);previous=cells;
  if(type==1)assert(cells==2+rank/5);
  for(int turn=0;turn<4;++turn){
   Run run;run.choosing=false;run.setBattleShape(0);run.rng=444;run.spins=7;run.battleEnergy=3;run.setVitals(100,0);run.lives=91;run.crewCooldown[2]=2;
   Block b;b.family=Sword;b.level=3;b.x=b.y=0;b.ownedId=100+detail;b.ownedDetail=detail;b.ownedGrade=2;b.ownedPower=123;
   b.ownedW=oldW[type-1][detail];b.ownedH=oldH[type-1][detail];b.geometryExplicit=true;b.cells=oldMask[type-1][detail];SetTurns(b,turn);run.board.push_back(b);
   auto author=[type](const Block& item){return EquipmentFootprint::of(type,item.ownedDetail);};
   run.attacking=true;const auto pending=run.encode();assert(!run.restoreFootprints(author)&&run.encode()==pending);
   run.attacking=false;run.restoreFootprints(author);
   assert(run.board.size()+run.tray.size()==1);const auto& kept=run.board.empty()?run.tray[0]:run.board[0];
   assert(kept.ownedId==100+detail&&kept.ownedDetail==detail&&kept.ownedGrade==2&&kept.ownedPower==123&&kept.level==3&&QuarterTurns(kept)==turn);
   assert(kept.ownedW==shape.w&&kept.ownedH==shape.h&&kept.cells==shape.cells);
   assert(run.rng==444&&run.spins==7&&run.battleEnergy==3&&run.lives==91&&run.crewCooldown[2]==2);
   Run loaded;const auto wire=run.encode();assert(loaded.decode(wire)&&loaded.encode()==wire);
  }
 }
 assert(previous==(type==1?8:9));}
std::cout<<"PASS70 ranged growth counts and280 owned/pending-action/rotation/save migrations; identities and paid resources preserved\n";
}

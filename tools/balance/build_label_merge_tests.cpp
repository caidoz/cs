#include "runtime_profiles.h"
#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
static Block card(int family,int x,int y){Block b;b.family=family;b.level=3;b.x=x;b.y=y;return b;}
int main(){
 BalanceQA::configureCaptainShapes();
 Stats st;bool okay=true;
 for(int grid:{0,4})for(int mainFamily:{Sword,Armor,Helm,Pants}){
  Run r;r.setBattleShape(0,grid);r.choosing=false;r.board={card(mainFamily,0,0),card(mainFamily,2,0),card(mainFamily==Sword?Armor:Sword,3,mainFamily==Sword?3:0)};assert(r.boardResolved());
  const int before=r.buildType(st);assert(r.place(false,1,0,0,false));assert(r.boardResolved());const int after=r.buildType(st);
  std::printf("capacity=%d family=%d before=%d after=%d\n",16+4*grid,mainFamily,before,after);okay=okay&&before==after&&after==(mainFamily==Sword?2:0);
 }
 std::fflush(stdout);assert(okay);std::puts("PASS unchanged gear investment preserves the inferred strategy across a real merge");
}

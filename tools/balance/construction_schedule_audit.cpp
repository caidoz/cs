// Read-only runtime quote export: no account, wallet or receipt writes.
#include "../../Classes/CastleConstructionModel.h"
#include "../../Classes/CastleRoomGrowth.h"
#include <cassert>
#include <cstdio>
int main(){
 CastleMenuModel::Progress p={};p.version=4;p.owned=1;
 std::puts("stage,kind,part,from_level,seconds");
 for(int c=0;c<19;++c){
  for(int level=0;level<5;++level){
   for(int r=0;r<CastleMenuModel::ActualRoomCount(c);++r){
    if(CastleMenuModel::ActualRoomLevel(p,c,r)>level)continue;
    const int seconds=CastleConstruction::quotedSeconds(CastleConstruction::Room,c,level,p);assert(seconds>0);
    std::printf("%d,room,%d,%d,%d\n",c,r,level,seconds);CastleMenuModel::ActualRoomSlot(p,r)=level+1;
   }
   const int seconds=CastleConstruction::quotedSeconds(CastleConstruction::Turret,c,level,p);assert(seconds>0);
   std::printf("%d,turret,24,%d,%d\n",c,level,seconds);CastleMenuModel::Turret(p,c)=level+1;
  }
  if(c<18){
   std::printf("%d,expansion,0,0,%d\n",c,CastleConstruction::quotedSeconds(CastleConstruction::Expansion,c,0,p));
   long long gold=1000000000;assert(CastleMenuModel::Advance(p,c,gold,1));
  }
 }
}

// Compiled quote matrix and a labeled passive-production scheduling model.
#include "../../Classes/MaterialEconomy.h"
#include "../../Classes/CastleConstructionModel.h"
#include "../../Classes/CastleRoomGrowth.h"
#include <cstdio>
#include <cstring>
static MaterialEconomy::Quote quote(int castle,int part,int level){
 const bool turret=part==24;
 return MaterialEconomy::castle(castle,level,turret?CastleRoomGrowth::TurretDamage:CastleRoomGrowth::Room(castle,part).effect,turret);
}
int main(int argc,char** argv){
 if(argc>1&&std::strcmp(argv[1],"simulate")==0){
  int levels[25]={},spent[4]={},active=-1,until=0,jobs=0;
  levels[0]=1; // The already-completed actual onboarding room; no account is written.
  const int rooms=CastleMenuModel::ActualRoomCount(0);
  for(int now=0;now<=86400;++now){
   if(active>=0){if(now<until)continue;++levels[active];++jobs;active=-1;}
   bool complete=levels[24]==5;for(int r=0;r<rooms;++r)complete&=levels[r]==5;
   if(complete){std::printf("{\"seconds\":%d,\"minutes\":%.2f,\"rooms\":%d,\"jobs\":%d,\"iron\":%d,\"leather\":%d,\"cloth\":%d,\"wood\":%d,\"scope\":\"Model: first room already level 1, regular production collection, gold omitted, no expedition/loot/paid supplies, real construction formulas\"}\n",now,now/60.,rooms,jobs,spent[0],spent[1],spent[2],spent[3]);return 0;}
   int selected=-1,best=6;
   for(int r=-1;r<rooms;++r){const int part=r<0?24:r,level=levels[part];if(level>=5||level>best)continue;const auto q=quote(0,part,level);bool ready=true;
    for(auto m:q.materials)ready&=MaterialEconomy::production(m.family,1).count*(now/MaterialEconomy::ProductionSeconds)-spent[m.family]>=m.count;
    if(ready){selected=part;best=level;}
   }
   if(selected>=0){for(auto m:quote(0,selected,levels[selected]).materials)spent[m.family]+=m.count;active=selected;until=now+CastleConstruction::seconds(selected==24?CastleConstruction::Turret:CastleConstruction::Room,0,levels[selected]);}
  }return 2;
 }
 std::puts("castle,part,level,gold,iron,leather,cloth,wood,seconds");
 for(int c=0;c<19;++c)for(int r=-1;r<CastleMenuModel::ActualRoomCount(c);++r)for(int level=0;level<5;++level){
  const int part=r<0?24:r;int amounts[4]={};for(auto m:quote(c,part,level).materials)amounts[m.family]+=m.count;
  const long long gold=r<0?CastleMenuModel::UpgradeCost(c,level,false):CastleMenuModel::ActualRoomCost(c,level);
  std::printf("%d,%d,%d,%lld,%d,%d,%d,%d,%d\n",c,part,level,gold,amounts[0],amounts[1],amounts[2],amounts[3],CastleConstruction::seconds(r<0?CastleConstruction::Turret:CastleConstruction::Room,c,level));
 }
}

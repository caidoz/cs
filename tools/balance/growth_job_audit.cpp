// Read-only per-job costs, timer and partial income from the compiled runtime.
#include "../../Classes/CastleConstructionModel.h"
#include "../../Classes/CastleRoomGrowth.h"
#include "../../Classes/MaterialEconomy.h"
#include "../../Classes/BalancePacing.h"
#include "../../Classes/Config/BalanceConfig.h"
#include <cassert>
#include <cstdio>
#include <cstring>

static long long rate(const CastleMenuModel::Progress& p,int c){
 return BalancePacing::incomeHour(c,std::min(64,2+c*3))*(100+CastleRoomGrowth::Bonus(p,c,CastleRoomGrowth::Income))/100;
}
static long long cap(const CastleMenuModel::Progress& p,int c){
 return BalancePacing::incomeCapacity(rate(p,c),CastleRoomGrowth::Bonus(p,c,CastleRoomGrowth::Storage));
}
int main(int argc,char** argv){
 if(argc>1){
  assert(argc==2&&!std::strcmp(argv[1],"--constants"));
  std::printf("{\"material_seconds\":%d,\"material_ticks\":%d,\"gold_income_max_seconds\":%d,\"material_rates\":[%d,%d,%d,%d]}\n",MaterialEconomy::ProductionSeconds,MaterialEconomy::ProductionTicks,INCOME_MAX_SEC,MaterialEconomy::production(0,1).count,MaterialEconomy::production(1,1).count,MaterialEconomy::production(2,1).count,MaterialEconomy::production(3,1).count);
  return 0;
 }
 CastleMenuModel::Progress p={};p.version=4;p.owned=1;
 std::puts("stage,kind,part,from_level,seconds,gold,iron,leather,cloth,wood,before_rate,before_cap,after_rate,after_cap");
 for(int c=0;c<19;++c){
  for(int level=0;level<5;++level)for(int part=0;part<=CastleMenuModel::ActualRoomCount(c);++part){
   const bool turret=part==CastleMenuModel::ActualRoomCount(c);
   if(!turret&&CastleMenuModel::ActualRoomLevel(p,c,part)>level)continue;
   const long long beforeRate=rate(p,c),beforeCap=cap(p,c);
   const int effect=turret?CastleRoomGrowth::TurretDamage:CastleRoomGrowth::Room(c,part).effect;
   auto materials=MaterialEconomy::castle(c,level,effect,turret);int counts[4]={};
   for(auto stack:materials.materials)counts[stack.family]+=stack.count;
   const int seconds=CastleConstruction::quotedSeconds(turret?CastleConstruction::Turret:CastleConstruction::Room,c,level,p);
   const long long gold=turret?CastleMenuModel::UpgradeCost(c,level,false):CastleMenuModel::ActualRoomCost(c,level);
   if(turret)CastleMenuModel::Turret(p,c)=level+1;else CastleMenuModel::ActualRoomSlot(p,part)=level+1;
   std::printf("%d,%s,%d,%d,%d,%lld,%d,%d,%d,%d,%lld,%lld,%lld,%lld\n",c,turret?"turret":"room",turret?24:part,level,seconds,gold,counts[0],counts[1],counts[2],counts[3],beforeRate,beforeCap,rate(p,c),cap(p,c));
  }
  if(c<18){
   const auto beforeRate=rate(p,c),beforeCap=cap(p,c);
   const int seconds=CastleConstruction::quotedSeconds(CastleConstruction::Expansion,c,0,p);
   const int price=CastleMenuModel::GoldPrice(c+1);long long wallet=1000000000;
   assert(CastleMenuModel::Advance(p,c,wallet,1)&&wallet==1000000000-price);
   std::printf("%d,expansion,0,0,%d,%d,0,0,0,0,%lld,%lld,%lld,%lld\n",c,seconds,price,beforeRate,beforeCap,rate(p,c+1),cap(p,c+1));
  }
 }
}

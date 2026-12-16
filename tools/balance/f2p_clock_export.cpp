// Read-only export for accelerated calendar scenarios. No game/account writes.
#include "../../Classes/CastleConstructionModel.h"
#include "../../Classes/CastleRoomGrowth.h"
#include "../../Classes/MaterialEconomy.h"
#include "../../Classes/AttendanceCalendar.h"
#include "../../Classes/DailySupplyModel.h"
#include "../../Classes/GrowthJourney.h"
#include "../../Classes/HeroFragmentPacing.h"
#include "../../Classes/HeroFragmentGrowth.h"
#include "../../Classes/AccountLevelModel.h"
#include "../../Classes/SeasonPass.h"
#include "../../Classes/Config/BalanceConfig.h"
#include <cstdio>
#include <cassert>
static void reward(const Progression::Reward& r){std::printf("{\"gold\":%lld,\"gems\":%lld,\"energy\":%lld,\"fragments\":%d}",r.gold,r.gems,r.energy,r.heroFragments);}
static void bonuses(const CastleMenuModel::Progress& p,int c){
 std::printf("[");for(int e=0;e<12;++e)std::printf("%s%d",e?",":"",CastleRoomGrowth::Bonus(p,c,e));std::printf("]");
}
int main(){
 std::printf("{\"energy_base\":%d,\"energy_castle\":%d,\"energy_amount\":%d,\"energy_seconds\":600,\"energy_room_max\":%d,\"income_max_seconds\":%d,\"entry\":5,\"refund\":%d,\"material_seconds\":%d,\"material_ticks\":%d,",HEART_MAX_BASE,HEART_MAX_PER_CASTLE,HEART_REGEN_BASE,HEART_ROOM_CAPACITY_MAX,INCOME_MAX_SEC,BalancePacing::StageClearEnergy,MaterialEconomy::ProductionSeconds,MaterialEconomy::ProductionTicks);
 std::printf("\"season_start\":%lld,\"season_seconds\":%lld,",SeasonPass::Start,SeasonPass::Duration);
 const auto daily=DailySupply::Daily(false,false);
 std::printf("\"daily\":{\"gold\":%lld,\"energy\":%lld},\"attendance\":[",daily.gold,daily.energy);
 for(int d=1;d<=30;++d){if(d>1)std::printf(",");reward(AttendanceCalendar::reward(d,30));}
 std::printf("],\"passes\":[");for(int p=0;p<3;++p){std::printf("%s[",p?",":"");for(int t=0;t<20;++t){std::printf("%s{\"goal\":%d,\"reward\":",t?",":"",Progression::threshold(p,t));reward(Progression::reward(p,t,false));std::printf("}");}std::printf("]");}
 std::printf("],\"grid_costs\":[%d,%d,%d],\"journey\":[",Progression::gridCost(0),Progression::gridCost(1),Progression::gridCost(2));
 for(int n=0;n<GrowthJourney::Milestones;++n)std::printf("%s{\"day\":%d,\"gems\":%d}",n?",":"",GrowthJourney::milestoneDay(n),GrowthJourney::gems(n));
 std::printf("],\"fragment_chest\":[%d,%d,%d],\"fragment_region\":[%d,%d,%d],\"account_floors\":[",HeroFragmentPacing::dailyChest(0),HeroFragmentPacing::dailyChest(1),HeroFragmentPacing::dailyChest(2),HeroFragmentPacing::regionClear(0),HeroFragmentPacing::regionClear(1),HeroFragmentPacing::regionClear(2));
 for(int n=0;n<=99;++n)std::printf("%s%lld",n?",":"",AccountLevel::floor(n));
 std::printf("],\"captain_region_fragments\":%d,\"hero_growth_daily\":%d,\"hero_growth_region\":%d,\"hero_costs\":[",HERO_GROWTH_CAPTAIN_REGION_FRAGMENTS,HERO_GROWTH_DAILY_FRAGMENTS,HERO_GROWTH_REGION_FRAGMENTS);for(int n=1;n<HeroFragmentGrowth::MaxLevel;++n)std::printf("%s[%d,%lld]",n>1?",":"",HeroFragmentGrowth::fragments(n),HeroFragmentGrowth::gold(n));
 std::printf("],\"encounter_gold\":[");for(int c=0;c<19;++c)std::printf("%s%d",c?",":"",BalancePacing::encounterGold(c));
 std::printf("],\"jobs\":[");
 CastleMenuModel::Progress p={};p.version=4;p.owned=1;bool first=true;
 for(int c=0;c<19;++c){
  for(int level=0;level<5;++level)for(int part=0;part<=CastleMenuModel::ActualRoomCount(c);++part){
   const bool turret=part==CastleMenuModel::ActualRoomCount(c);
   if(!turret&&CastleMenuModel::ActualRoomLevel(p,c,part)>level)continue;
   const int effect=turret?CastleRoomGrowth::TurretDamage:CastleRoomGrowth::Room(c,part).effect;
   auto q=MaterialEconomy::castle(c,level,effect,turret);int mats[4]={};for(auto m:q.materials)mats[m.family]+=m.count;
   const int seconds=CastleConstruction::quotedSeconds(turret?CastleConstruction::Turret:CastleConstruction::Room,c,level,p);
   const long long price=turret?CastleMenuModel::UpgradeCost(c,level,false):CastleMenuModel::ActualRoomCost(c,level);
   std::printf("%s{\"stage\":%d,\"kind\":\"%s\",\"part\":%d,\"level\":%d,\"effect\":%d,\"seconds\":%d,\"gold\":%lld,\"materials\":[%d,%d,%d,%d],\"before\":",first?"":",",c,turret?"turret":"room",part,level,effect,seconds,price,mats[0],mats[1],mats[2],mats[3]);first=false;bonuses(p,c);
   if(turret)CastleMenuModel::Turret(p,c)=level+1;else CastleMenuModel::ActualRoomSlot(p,part)=level+1;
   std::printf(",\"after\":");bonuses(p,c);std::printf("}");
  }
  if(c<18){
   std::printf(",{\"stage\":%d,\"kind\":\"expansion\",\"part\":0,\"level\":0,\"effect\":-1,\"seconds\":%d,\"gold\":%d,\"materials\":[0,0,0,0],\"before\":",c,CastleConstruction::quotedSeconds(CastleConstruction::Expansion,c,0,p),CastleMenuModel::GoldPrice(c+1));bonuses(p,c);
   long long gold=1000000000;assert(CastleMenuModel::Advance(p,c,gold,1));
   std::printf(",\"after\":");bonuses(p,c+1);std::printf("}");
  }
 }
 std::puts("]}");
}

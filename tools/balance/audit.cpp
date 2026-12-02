#include "../../Classes/CastleRoomGrowth.h"
#include "../../Classes/MaterialEconomy.h"
#include "../../Classes/ProgressionEconomy.h"
#include "../../Classes/MergeWaveCurve.h"
#include "../../Classes/BossRaidShop.h"
#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/AttendanceCalendar.h"
#include "../../Classes/DailySupplyModel.h"
#include "../../Classes/Config/ShopConfig.h"
#include <cstdio>
int main(){
 CastleMenuModel::Progress progress={};progress.version=4;progress.owned=1;
 std::puts("castle,rooms,upgrade_gold,expansion_gold,iron,leather,cloth,wood,enemy_first,enemy_final,income_bonus,storage_bonus,income_hour,income_cap,encounter_gold,clear_gold");
 for(int c=0;c<19;++c){
  long long gold=0;int mats[4]={};
  for(int level=0;level<5;++level){
   gold+=CastleMenuModel::UpgradeCost(c,level,false);
   auto turret=MaterialEconomy::castle(c,level,5,true);
   for(auto m:turret.materials)mats[m.family]+=m.count;
   for(int r=0;r<CastleRoomGrowth::Count(c);++r){
    if(level<CastleMenuModel::ActualRoomLevel(progress,c,r))continue;
    gold+=CastleMenuModel::ActualRoomCost(c,level);
    auto q=MaterialEconomy::castle(c,level,CastleRoomGrowth::Room(c,r).effect,false);
    for(auto m:q.materials)mats[m.family]+=m.count;
   }
  }
  for(int r=0;r<CastleRoomGrowth::Count(c);++r)CastleMenuModel::ActualRoomSlot(progress,r)=5;
  CastleMenuModel::Turret(progress,c)=5;
  const int income=CastleRoomGrowth::Bonus(progress,c,0),storage=CastleRoomGrowth::Bonus(progress,c,1);
  const long long rate=BalancePacing::incomeHour(c,2+c*3)*(100+income)/100;
  MergeRoulette::Run awards;awards.stage=c;awards.setVitals(1,0);for(int w=0;w<15;++w){awards.attacking=true;awards.enemyHp=0;awards.finish();}
  std::printf("%d,%d,%lld,%d,%d,%d,%d,%d,%lld,%lld,%d,%d,%lld,%lld,%d,%lld\n",c+1,CastleRoomGrowth::Count(c),gold,c<18?CastleMenuModel::GoldPrice(c+1):0,mats[0],mats[1],mats[2],mats[3],MergeWave::waveHp(c,0,81),MergeWave::waveHp(c,14,81),income,storage,rate,BalancePacing::incomeCapacity(rate,storage),BalancePacing::encounterGold(c),awards.reward);
  if(c<18){long long bank=1000000000;CastleMenuModel::Advance(progress,c,bank,0);}
 }
 for(int p=0;p<3;++p){long long gold=0,gems=0;for(int t=0;t<20;++t){auto r=Progression::reward(p,t,false);gold+=r.gold;gems+=r.gems;}std::printf("pass,%d,%d,%lld,%lld\n",p,Progression::threshold(p,19),gold,gems);}
 double freeDaily=DailySupply::Daily(false,false).gold;
 for(int d=1;d<=30;++d)freeDaily+=AttendanceCalendar::reward(d,30).gold/30.0;
 for(int p=0;p<3;++p)for(int t=0;t<20;++t)freeDaily+=Progression::reward(p,t,false).gold/30.0;
 const auto& box=ShopTreasure::LootFor(0);freeDaily+=(box.goldMin+box.goldMax)*.5*box.goldRate/100.;
 std::printf("free_daily,%.2f\n",freeDaily);
 double passDaily=0;for(int p=0;p<3;++p)for(int t=0;t<20;++t){const auto r=Progression::reward(p,t,false);passDaily+=r.gold/30.0;std::printf("pass_tier,%d,%d,%d,%lld\n",p,t,Progression::threshold(p,t),r.gold);}
 std::printf("base_daily,%.2f\n",freeDaily-passDaily);
 for(int weapon:{27,54,108}){BossRaid::State s;s.begin({},weapon,60,0,0);BossShop::Shop shop;shop.begin(s,{},4,123);std::printf("raid,%d,%lld,%lld,%.1f\n",weapon,s.boss()->hp,s.minionHp,shop.heroDps());}
}

#include "../../Classes/AccountLevelModel.h"
#include "../../Classes/HeroLevelModel.h"
#include "../../Classes/CastleConstructionModel.h"
#include "../../Classes/ProgressionEconomy.h"
#include "../../Classes/MaterialEconomy.h"
#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <climits>
#include <cstring>
#include <cstdio>
int main(){
 for(int level=-5;level<105;++level){
  assert(AccountLevel::advance(level,LLONG_MAX)==99);
  assert(AccountLevel::energyBonus(level)>=0&&AccountLevel::energyBonus(level)<=99);
 }
 int calls=0;auto threshold=[&](int lv){++calls;assert(lv>=1&&lv<99);return lv*100LL;};
 assert(HeroLevel::advance(1,LLONG_MAX,threshold)==99&&calls==98);
 assert(HeroLevel::advance(99,LLONG_MAX,threshold)==99&&calls==98);
 assert(HeroLevel::addExperience(INT_MAX,INT_MAX)==INT_MAX&&HeroLevel::addExperience(100,-10)==100);
 using namespace CastleMenuModel;Progress castle={};int old[4]={};Migrate(castle,0,old);long long gold=1000000000;
 for(int c=0;c<19;++c){
  for(int r=0;r<ActualRoomCount(c);++r){
   while(ActualRoomLevel(castle,c,r)<5)assert(UpgradeActualRoom(castle,c,r,gold));
   auto wallet=gold;assert(!UpgradeActualRoom(castle,c,r,gold)&&gold==wallet);
  }
  while(TurretLevel(castle,c)<5)assert(Upgrade(castle,c,3,false,gold));
  const auto wallet=gold;assert(!Upgrade(castle,c,3,false,gold)&&gold==wallet);
  if(c<18)assert(Advance(castle,c,gold,19));
 }
 const auto saved=castle;const auto wallet=gold;
 assert(!Advance(castle,18,gold,19)&&gold==wallet&&!memcmp(&saved,&castle,sizeof castle));
 CastleConstruction::State job;assert(!CastleConstruction::start(job,CastleConstruction::Expansion,18,0,0,100,1000));
 assert(!CastleConstruction::start(job,CastleConstruction::Room,18,0,5,100,1000));
 for(int pass=-1;pass<=3;++pass)for(int tier=-1;tier<=20;++tier){
  const bool valid=pass>=0&&pass<3&&tier>=0&&tier<20;
  assert(Progression::canClaim(INT_MAX,0,pass,tier,true)==valid);
  if(!valid){const auto reward=Progression::reward(pass,tier,true);assert(!reward.gold&&!reward.gems&&!reward.boxes);}
 }
 assert(Progression::gridLevel(3,1)==4&&Progression::gridCost(3)==0&&Progression::gridCost(4)==0);
 assert(MaterialEconomy::equipment(0,0,6,6).gold==0&&MaterialEconomy::equipment(0,0,6,-1).gold==0);
 assert(MaterialEconomy::ticks(LLONG_MAX)==48&&MaterialEconomy::ticks(-1)==0);
 // The nineteenth region clears to a completion sentinel, not a twentieth content lookup.
 MergeRoulette::Run r;r.choosing=false;r.stage=18;r.wave=14;r.enemyHp=0;r.enemyMax=1;r.attacking=true;
 r.finish();assert(r.stage==19&&r.wave==0&&RaidRegionScenery::sceneForStage(r.stage)==18);
 MergeRoulette::Run resumed;assert(resumed.decode(r.encode())&&resumed.stage==19);
 puts("PASS account/hero caps, saturating EXP, 19 castle terminal spends, construction, invalid pass indices, paid grid, production and final-stage save");
}

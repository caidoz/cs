#include "SeasonPass.h"
#include "AttendanceCalendar.h"
bool RewardReadyReview(const char* path){
 if(!getenv("CS_REWARD_READY_REVIEW"))return false;
 using namespace LiveOpsUi;
 static int tick=0;static bool pending=false,done=false;
 if(pending||done)return true;++tick;
 const auto trace=[&](const char* message){FILE* f=fopen((std::string(path)+"phases.log").c_str(),"a");if(f){fprintf(f,"%s\n",message);fclose(f);}};
 const auto capture=[&](const char* file){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;},std::string(path)+file);};
 if(tick==1){
  NewGame();CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  if(DebugControlsOpen())DebugControlsToggle();active=false;titleLobbyClock=-1;resumePromptChecked=true;resumePromptOpen=entryChoiceOpen=false;
  const auto now=MC_knlCurrentTimeStamp();SeasonPass::sync(robin.progression,now);
  robin.progression[SeasonPass::AdventureBase]=robin.progression[SeasonPass::CollectionBase]=robin.progression[SeasonPass::BossBase]=0;
  robin.progression[Progression::Adventure]=robin.progression[Progression::WaveWins]=6;
  robin.progression[SeasonPass::CollectionCards]=20;robin.progression[Progression::Boss]=robin.progression[Progression::BossWins]=2;
  for(int p=0;p<3;++p){robin.progressionOwned[p]=0;robin.progression[Progression::FreeClaims+p]=robin.progression[Progression::PaidClaims+p]=0;}
  robin.progressionOwned[3]=1;robin.charData[0].exps=0;robin.progression[Progression::HeroClaims]=0;
  robin.growthPassTs=robin.heartPassTs=now+86400;for(int& day:robin.dailySupplyClaimDay)day=0;
  first[0]=0;first[1]=3;selected=-1;
 }
 if(tick==18){
  int before[32];std::copy(robin.progression,robin.progression+32,before);
  bool good=Claimable(0,0)&&Claimable(0,1)&&Claimable(0,2)&&Claimable(0,3)&&Claimable(1,3)&&Claimable(1,4)&&Claimable(1,5)&&Claimable(1,14)&&Claimable(1,13)&&!Claimable(1,0);
  trace(good?"PASS claimable attendance passes growth supplies and free chest light up":"FAIL claimable predicates");
  trace(!memcmp(before,robin.progression,sizeof(before))?"PASS availability queries do not modify claim state":"FAIL query mutates rewards");
  robin.progression[Progression::FreeClaims]=(1<<20)-1;
  trace(!ProgressionHasClaimable(0)?"PASS locked paid pass does not glow":"FAIL locked premium glow");
  robin.progressionOwned[0]=SeasonPass::id(MC_knlCurrentTimeStamp());
  trace(ProgressionHasClaimable(0)?"PASS owned premium retroactive reward lights up":"FAIL paid reward availability");
  robin.progressionOwned[0]=0;robin.progression[Progression::FreeClaims]=0;
 }
 if(tick==24)capture("ready-a.png");
 if(tick==38)capture("ready-b.png");
 if(tick==50){
  for(int p=0;p<3;++p){ProgressionOpen(p);ProgressionTouch(TOUCH_FUNC_PROGRESSION+40);ProgressionTouch(TOUCH_FUNC_PROGRESSION+41);}
  const auto c=AttendanceCalendar::month(MC_knlCurrentTimeStamp());ProgressionOpen(7);ProgressionTouch(TOUCH_FUNC_PROGRESSION+159+c.date);
  ProgressionOpen(3);ProgressionTouch(TOUCH_FUNC_PROGRESSION+90);
  ProgressionOpen(8);ProgressionTouch(TOUCH_FUNC_PROGRESSION+120);SharedRewardClose();
  trace(ShopMonthlyClaim()?"PASS supply is claimed through its real transaction":"FAIL supply claim");
  ProgressionOpen(-1);while(popUpCnt)ClosePopUp();GotoLobby();titleLobbyClock=-1;first[0]=0;first[1]=3;selected=-1;
 }
 if(tick==58){bool none=true;for(int e=0;e<4;++e)none=none&&!Claimable(0,e);
  for(int e:{3,4,5,13,14})none=none&&!Claimable(1,e);
  trace(none?"PASS real claims immediately turn all reward indicators off":"FAIL stale claimed indicator");}
 if(tick==64)capture("claimed.png");
 if(tick==72){trace("DONE reward ready review");done=true;}
 return true;
}

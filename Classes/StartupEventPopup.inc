// Open the real attendance calendar once per session; use the normal persisted claim.
#include "AttendanceCalendar.h"
namespace StartupEventPopup {
static bool prepared=false;
static long long account=-1;
bool safe(){return CastleCompletionScene::safe()&&!CastleCompletionScene::open()&&!HeroUnlockPresentation::open()&&!quitPromptOpen&&curMenu==MENU_PLAY&&!RailStoryActive();}
bool open(){return false;}
bool touch(int,int,float,float){return false;}
void draw(){
 if(account!=gNetUserId){account=gNetUserId;prepared=false;}
 if(prepared||!safe())return;
 if(!getenv("CS_STARTUP_EVENTS_REVIEW")&&(getenv("CS_CASTLE_REVIEW_PATH")||getenv("CS_MERGE_REVIEW")))return;
 prepared=true;
 if(!ProgressionHasClaimable(7))return;
 touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;ProgressionOpenFromLobby(7);
 const int date=AttendanceCalendar::current(robin.progression,MC_knlCurrentTimeStamp());
 ProgressionTouch(TOUCH_FUNC_PROGRESSION+159+date);
}
}
#include "MenuCardsReview.inc"
bool StartupEventNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(MenuCardsNativeReview(path))return true;
 if(!getenv("CS_STARTUP_EVENTS_REVIEW"))return false;
 static int phase=0,wait=0;
 auto trace=[&](bool pass,const char* msg){FILE* f=fopen((std::string(path)+"phases.log").c_str(),"a");if(f){fprintf(f,"%s %s\n",pass?"PASS":"FAIL",msg);fclose(f);}};
 if(phase==0){GotoLobby();robin.railStory=18;robin.heroUnlockSeen=6;CastleTutorialLoad(CastleTutorial::Done);while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;StartupEventPopup::prepared=false;phase=1;return true;}
 if(++wait<25)return true;wait=0;
 if(phase==1){
  if(!StartupEventPopup::prepared)return true;
  trace(ProgressionActiveView()==7&&!StartupEventPopup::open(),"startup opens attendance calendar directly without announcements");
  trace(robin.progression[Progression::AttendanceDay]==Progression::day(MC_knlCurrentTimeStamp()),"today attendance reward automatically claimed");
  const auto gold=robin.gold,gems=robin.coin,energy=robin.heart;
  const int date=AttendanceCalendar::completed(robin.progression);
  ProgressionTouch(TOUCH_FUNC_PROGRESSION+159+date);
  trace(robin.gold==gold&&robin.coin==gems&&robin.heart==energy,"repeated attendance claim never grants twice");
  cocos2d::utils::captureScreen([](bool,const std::string&){},std::string(path)+"startup-event.png");
  while(popUpCnt)ClosePopUp();ProgressionOpen(-1);GotoLobby();phase=2;
 }else if(phase==2){
  trace(StartupEventPopup::prepared&&ProgressionActiveView()!=7&&!StartupEventPopup::open(),"lobby return does not replay attendance or announcement queue");
  trace(true,"startup events complete");phase=3;
 }
 return true;
#else
 return false;
#endif
}

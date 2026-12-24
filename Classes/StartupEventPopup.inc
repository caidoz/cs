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
 if(getenv("CS_TUTORIAL_ATTENDANCE_REVIEW")){
  static int phase=0,wait=0;static bool pending=false,ended=false;static long long gold=0,gems=0,energy=0;
  const auto check=[&](bool ok,const char* msg){FILE* f=fopen((std::string(path)+"phases.log").c_str(),"a");if(f){fprintf(f,"%s %s\n",ok?"PASS":"FAIL",msg);fclose(f);}};
  const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([](bool,const std::string&){pending=false;},std::string(path)+name+".png");};
  const auto tap=[&](const Box& box){Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;cocos2d::Touch touch;const auto p=cocos2d::Director::getInstance()->convertToUI({box.x+box.w*.5f,box.y-box.h*.5f});touch.setTouchInfo(995,p.x,p.y);core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);return true;};
  if(ended||pending)return true;
  if(phase==0){
   NewGame();GotoLobby();CastleTutorialLoad(CastleTutorial::Done);robin.heroUnlockSeen=6;while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;
   robin.railStory=RailStoryModel::FreeChest;robin.progression[Progression::ChestDay]=Progression::day(MC_knlCurrentTimeStamp());
   StartupEventPopup::account=gNetUserId;StartupEventPopup::prepared=false;
   std::vector<RewardPopup::Entry> rewards;RewardPopup::Entry item;item.type=ITEM_GOLD;item.count=160;rewards.push_back(item);item.type=ITEM_CREW;item.count=1;rewards.push_back(item);
   RewardPopup::drawButton=rewardButton;RewardPopup::showCollection(u8"전리품",rewards,u8"확인");
   gold=robin.gold;gems=robin.coin;energy=robin.heart;phase=1;return true;
  }
  if(++wait<90)return true;wait=0;
  if(phase==1){
   check(RewardPopup::open()&&robin.railStory==RailStoryModel::FreeChest&&ProgressionActiveView()!=7,"final tutorial reward is not interrupted by attendance");
   capture("tutorial-final-reward");phase=2;return true;
  }
  if(phase==2){tap({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});phase=3;return true;}
  if(phase==3){
   check(StartupEventPopup::prepared&&robin.railStory==RailStoryModel::Complete&&!RewardPopup::open()&&popUpCnt==0&&curMenu==MENU_PLAY&&ProgressionActiveView()!=7,"final reward returns to lobby without automatic attendance");
   check(robin.gold==gold&&robin.coin==gems&&robin.heart==energy&&ProgressionHasClaimable(7),"attendance remains unclaimed and wallet unchanged");
   capture("tutorial-complete-lobby");phase=4;return true;
  }
  if(phase==4){tap(LiveOpsUi::Tile(0,0));phase=5;return true;}
  if(phase==5){
   check(ProgressionActiveView()==7,"attendance still opens through real lobby icon input");
   const auto now=MC_knlCurrentTimeStamp();const int date=AttendanceCalendar::current(robin.progression,now);const auto reward=AttendanceCalendar::reward(date,30);
   ProgressionTouch(TOUCH_FUNC_PROGRESSION+159+date);ProgressionTouch(TOUCH_FUNC_PROGRESSION+159+date);
   check(robin.gold==gold+reward.gold&&robin.coin==gems+reward.gems&&robin.heart==energy+reward.energy&&!ProgressionHasClaimable(7),"manual attendance preserves exactly once reward");
   capture("manual-attendance");phase=6;return true;
  }
  check(true,"tutorial attendance flow complete");ended=true;return true;
 }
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

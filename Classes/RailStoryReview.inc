// Real pointer/command actions drive the complete fresh-account sequence.
namespace RailStoryReview {
static const char* directory=nullptr;static bool pending=false,started=false,done=false;
static int previous=-1,wait=0;static std::set<int> captured;
static void trace(const char* line){if(!directory)return;FILE* f=fopen((std::string(directory)+"phases.log").c_str(),"a");if(f){fprintf(f,"%s\n",line);fclose(f);}}
static void capture(const char* name){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;trace(ok?"PASS story capture":"FAIL story capture");},std::string(directory)+name+".png");}
static bool tap(int command){Box box;if(!RailStory::find(command,&box))return false;const float x=box.x+box.w*.5f,y=box.y-box.h*.5f;
 const bool blocked=RailStoryTouch(0,991,x,y);const bool ended=RailStoryTouch(2,991,x,y);
 if(blocked||ended)return command==1900000600||command==1900000601;
 ExecTouchFunc(x,y);PlayKey(PLAYER);systemKey=0;return gTouchHitFunc==command;
}
}
bool RailStoryNativeReview(const char* directory){
 if(!getenv("CS_RAIL_STORY_REVIEW"))return false;
 using namespace RailStoryReview;RailStoryReview::directory=directory;
 if(done||pending)return true;
 if(!started){NewGame();GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;started=true;return true;}
 const int step=robin.railStory;
 if(step!=previous){previous=step;wait=0;char line[64];snprintf(line,sizeof(line),"INFO story step %d",step);trace(line);}++wait;
 if(step==RailStoryModel::Battle){MergeTutorialReviewDrive(trace,capture,-1);return true;}
 if(RewardPopup::open()){
  if(!RewardPopup::chestOpened&&RewardPopup::age>=RewardPopup::DropFrames+14)RewardPopup::advance();
  else if(RewardPopup::chestOpened){if(!RewardPopup::ready())RewardPopup::advance();else {const int x=RewardPopup::bx+RewardPopup::bw/2,y=RewardPopup::by-RewardPopup::bh/2;RewardPopup::touch(x,y,0,990);RewardPopup::touch(x,y,2,990);}}
  return true;
 }
 const bool dialogue=RailStoryModel::dialogue(step);
 if(wait==18&&!captured.count(step)){captured.insert(step);char name[64];snprintf(name,sizeof(name),"story-%02d",step);capture(name);
  const char *title="",*text="";RailStory::words(&title,&text);const float scale=DX/640.f,zoom=(RailStoryModel::intro(step)?1.2f:1.35f)*scale;
  trace(UiWrappedTextHeight(text,DX-(int)(64*scale),zoom)<=2*UiTextLineHeight(zoom)+1?"PASS story caption fits two lines":"FAIL story caption wraps past two lines");
  if(RailStoryModel::intro(step))trace(!RailStory::find(TOUCH_FUNC_GOTOBATTLE,&RailStory::nextBox)?"PASS synopsis precedes lobby controls":"FAIL lobby shown behind synopsis");
  return true;
 }
 if(wait<24)return true;
 if(step==RailStoryModel::Complete){
  const auto id=robin.railStoryGear;const int day=robin.progression[Progression::ChestDay];
  bool ok=RailStory::worn()&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0)>0&&day==Progression::day(MC_knlCurrentTimeStamp());
  ok=ok&&NetCastleRepairRoundtripSelfTest()&&robin.railStory==RailStoryModel::Complete&&robin.railStoryGear==id;
  trace(ok?"PASS real equip room upgrade free chest and story persistence":"FAIL story completion state");
  const Box siege=lobbyPvp(layout()),boss=BossRaidScene::lobbyBox();trace(boss.x==siege.x&&boss.y<siege.y-siege.h?"PASS boss badge below siege with aligned hitbox":"FAIL boss badge layout");
  trace("DONE rail story review");done=true;return true;
 }
 if(dialogue){if(!tap(1900000600))trace("FAIL dialogue next input");wait=0;return true;}
 const int command=RailStory::target();Box box;if(!command||!RailStory::find(command,&box)){
  if(wait>240){trace("FAIL story target absent");done=true;}return true;}
 const int before=robin.railStory;const auto gold=robin.gold;
 const bool blocked=RailStoryTouch(0,992,0,DY);RailStoryTouch(2,992,0,DY);
 trace(blocked&&robin.railStory==before&&robin.gold==gold?"PASS wrong tutorial target cannot advance or spend":"FAIL story input gate");
 if(!tap(command))trace("FAIL real story action input");else trace("PASS actual story target action");wait=0;return true;
}

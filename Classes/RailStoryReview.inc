// Real pointer/command actions drive the complete fresh-account sequence.
namespace RailStoryReview {
static const char* directory=nullptr;static bool pending=false,started=false,done=false;
static int previous=-1,wait=0;static std::set<int> captured;
static void trace(const char* line){if(!directory)return;FILE* f=fopen((std::string(directory)+"phases.log").c_str(),"a");if(f){fprintf(f,"%s\n",line);fclose(f);}}
static void capture(const char* name){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;trace(ok?"PASS story capture":"FAIL story capture");},std::string(directory)+name+".png");}
static bool tap(int command){Box box;if(!RailStory::find(command,&box))return false;const float x=box.x+box.w*.5f,y=box.y-box.h*.5f;
 if(robin.railStory==RailStoryModel::EquipmentCard&&command>=TOUCH_FUNC_ITEMDETAIL&&command<TOUCH_FUNC_ITEMDETAIL+INVENTORY_COMMAND_RANGE){
  Core* layer=nullptr;for(auto node:curScene->getChildren())if((layer=dynamic_cast<Core*>(node)))break;
  if(!layer)return false;
  cocos2d::Touch touch;auto move=[&](float px,float py){const auto p=cocos2d::Director::getInstance()->convertToUI({px,py});touch.setTouchInfo(991,p.x,p.y);};
  move(x,y);layer->onTouchBegan(&touch,nullptr);
  move(x,y-18);layer->onTouchMoved(&touch,nullptr);layer->onTouchEnded(&touch,nullptr);
  trace(menuDepth==0?"PASS real equipment drag does not open details":"FAIL equipment drag opens details");
  move(x,y);layer->onTouchBegan(&touch,nullptr);
  trace(menuDepth==0?"PASS equipment pointer down defers action":"FAIL equipment opens on pointer down");
  move(x+1,y-1);layer->onTouchMoved(&touch,nullptr);layer->onTouchEnded(&touch,nullptr);
  const bool opened=menuDepth==1&&menuItem==command-TOUCH_FUNC_ITEMDETAIL;
  trace(opened?"PASS real Core pointer release opens guided equipment without manual key dispatch":"FAIL guided equipment tap lost");return opened;
 }
 const bool blocked=RailStoryTouch(0,991,x,y);const bool ended=RailStoryTouch(2,991,x,y);
 if(blocked||ended)return command==1900000600||command==1900000601;
 ExecTouchFunc(x,y);PlayKey(PLAYER);systemKey=0;return gTouchHitFunc==command;
}
}
bool RailStoryNativeReview(const char* directory){
 if(!getenv("CS_RAIL_STORY_REVIEW"))return false;
 using namespace RailStoryReview;RailStoryReview::directory=directory;
 if(done||pending)return true;
 if(!started){NewGame();GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;
  if(getenv("CS_RAIL_STORY_LEGACY")){
   robin.railStory=RailStoryModel::Legacy;CastleTutorialLoad(CastleTutorial::Done);robin.gold=2000;CastleMenuModel::ActualRoomSlot(robin.castleProgress,0)=1;
   auto before=std::unique_ptr<ROBINDATA>(new ROBINDATA(robin));
   Run pending;pending.choosing=false;pending.drafted=true;Block block;block.family=Sword;block.level=1;block.x=block.y=0;pending.board.push_back(block);const auto encoded=pending.encode();
   snprintf(robin.mergeRouletteRun,sizeof(robin.mergeRouletteRun),"%s",encoded.c_str());robin.railStory=RailStoryModel::Warning;RailStory::set(RailStoryModel::Battle);
   trace(robin.railStory==RailStoryModel::Complete&&encoded==robin.mergeRouletteRun?"PASS returning player keeps an unfinished battle after the event":"FAIL saved battle overwritten by opening");
   robin=*before;
   const auto gold=robin.gold;const auto castle=robin.castle;const auto count=robin.count;
   RailStoryUpdate();
   trace(robin.railStory==RailStoryModel::Ruins&&gCastleTutorialStep==CastleTutorial::Done&&robin.gold==gold&&robin.castle==castle&&robin.count==count&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0)==1?"PASS existing account starts synopsis on first lobby without losing progress":"FAIL legacy opening migration");
   trace(NetCastleRepairRoundtripSelfTest()&&robin.railStory==RailStoryModel::Ruins?"PASS migrated opening persists across account reload":"FAIL migrated story persistence");
  }
  bool loot=true;for(int c=0;c<19;++c)for(int hero=0;hero<3;++hero)for(int trial=0;trial<8;++trial){const int type=ITEM_SWORD+hero;const int d=StageClearWeaponDetail(type,c);loot=loot&&GetItemStar(type,d,0)==BalancePacing::clearWeaponStar(c);}
  trace(loot?"PASS stage-clear weapon quality follows nineteen castle bands without direct six-star drops":"FAIL stage-clear weapon curve");
  started=true;return true;}
 const int step=robin.railStory;
 if(step!=previous){previous=step;wait=0;char line[64];snprintf(line,sizeof(line),"INFO story step %d",step);trace(line);}++wait;
 if(step==RailStoryModel::Battle){
  if(step==RailStoryModel::Battle&&!captured.count(101)){
   if(RewardPopup::open()){
    captured.insert(101);bool noEntryEnergy=true,gold=false;
    for(const auto& e:RewardPopup::entries){if(e.type==ITEM_HEART)noEntryEnergy=false;if(e.type==ITEM_GOLD&&e.count==BalancePacing::encounterGold(robin.castle)+10*(robin.castle+1))gold=true;}
    trace(noEntryEnergy&&gold?"PASS encounter uses paced gold without legacy entry-energy refill":"FAIL encounter economy");
   }
  }
  MergeTutorialReviewDrive(trace,capture,-1);return true;
 }
 if(RewardPopup::open()){
  if(!RewardPopup::chestOpened&&RewardPopup::age>=RewardPopup::DropFrames+14)RewardPopup::advance();
  else if(RewardPopup::chestOpened){if(!RewardPopup::ready())RewardPopup::advance();else {const int x=RewardPopup::bx+RewardPopup::bw/2,y=RewardPopup::by-RewardPopup::bh/2;RewardPopup::touch(x,y,0,990);RewardPopup::touch(x,y,2,990);}}
  return true;
 }
 const bool dialogue=RailStoryModel::dialogue(step);
 if(step==RailStoryModel::Evening&&!captured.count(99)&&std::chrono::duration<float>(std::chrono::steady_clock::now()-RailStory::openingEntered).count()>=14.6f){
  captured.insert(99);capture("opening-parked");return true;
 }
 if(step==RailStoryModel::Evening&&!captured.count(100)&&std::chrono::duration<float>(std::chrono::steady_clock::now()-RailStory::openingEntered).count()>=16.5f){
  captured.insert(100);capture("opening-disembark");trace("PASS disembark precedes camp dialogue");return true;
 }
 if(wait==18&&!captured.count(step)){captured.insert(step);char name[64];snprintf(name,sizeof(name),"story-%02d",step);capture(name);
  const char *title="",*text="";RailStory::words(&title,&text);const float scale=DX/640.f,zoom=(RailStoryModel::intro(step)?1.2f:1.35f)*scale;
  trace(UiWrappedTextHeight(text,DX-(int)(64*scale),zoom)<=2*UiTextLineHeight(zoom)+1?"PASS story caption fits two lines":"FAIL story caption wraps past two lines");
  if(RailStoryModel::camp(step))trace(campStoryNpc==NPC_SEBASTIAN&&campStoryHero&&campDrawnCrewCount==0&&campResidentIds().empty()?"PASS opening camp has only hero and minister NPC":"FAIL opening camp cast");
  if(RailStoryModel::dialogue(step)&&!RailStoryModel::intro(step))trace(RailConversationCamera::zoom>1.1f&&campStoryNpc==NPC_SEBASTIAN?"PASS conversation camera follows visible speaker without spotlight":"FAIL conversation camera target");
  if(RailStoryModel::intro(step)){
   Box box;
   trace(!RailStory::find(TOUCH_FUNC_GOTOBATTLE,&box)?"PASS synopsis precedes lobby controls":"FAIL lobby shown behind synopsis");
   trace(!RailStory::find(1900000600,&box)&&!RailStory::find(1900000601,&box)?"PASS opening controls hidden without invisible touch targets":"FAIL opening controls remain interactive");
  }
  return true;
 }
 if(wait<24)return true;
 if(step==RailStoryModel::Complete){
  if(RailConversationCamera::visible())return true;
  trace(campStoryNpc==-1&&RailConversationCamera::zoom==1.f?"PASS conversation camera returns and temporary speaker leaves":"FAIL conversation camera restoration");
  const auto id=robin.railStoryGear;const int day=robin.progression[Progression::ChestDay];
  bool ok=RailStory::worn()&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0)>0&&day==Progression::day(MC_knlCurrentTimeStamp());
  const int target=robin.railStoryRoomLevel;ok=ok&&target==(getenv("CS_RAIL_STORY_LEGACY")?2:1)&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,0)==target;
  ok=ok&&NetCastleRepairRoundtripSelfTest()&&robin.railStory==RailStoryModel::Complete&&robin.railStoryGear==id&&robin.railStoryRoomLevel==target;
  RailStoryUpdate();ok=ok&&robin.railStory==RailStoryModel::Complete;
  trace(ok?"PASS real equip room upgrade free chest and story persistence":"FAIL story completion state");
  const Box siege=lobbyPvp(layout()),boss=BossRaidScene::lobbyBox();trace(boss.x==siege.x&&boss.y<siege.y-siege.h?"PASS boss badge below siege with aligned hitbox":"FAIL boss badge layout");
  trace("DONE rail story review");done=true;return true;
 }
 if(RailStoryModel::intro(step))return true; // Hidden opening controls advance by narration time.
 if(dialogue){if(!tap(1900000600))trace("FAIL dialogue next input");wait=0;return true;}
 if(step==RailStoryModel::CastleConfirm&&CastleConstructionBusy())return true;
 const int command=RailStory::target();Box box;if(!command||!RailStory::find(command,&box)){
  if(wait>240){trace("FAIL story target absent");done=true;}return true;}
 const int before=robin.railStory;const auto gold=robin.gold;
 const bool blocked=RailStoryTouch(0,992,0,DY);RailStoryTouch(2,992,0,DY);
 trace(blocked&&robin.railStory==before&&robin.gold==gold?"PASS wrong tutorial target cannot advance or spend":"FAIL story input gate");
 if(!tap(command))trace("FAIL real story action input");else trace("PASS actual story target action");wait=0;return true;
}

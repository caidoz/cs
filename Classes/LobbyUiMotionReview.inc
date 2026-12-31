// Disposable native playback: real renderer, real Core taps, normal paid entry.
static bool LobbyUiMotionReviewCapture(const char* directory){
#ifdef GAMEDEBUG
 if(!getenv("CS_LOBBY_UI_MOTION_REVIEW"))return false;
 if(drawHandle==MD_LOGO)return false;
 static bool initialized=false,pending=false,recording=true,done=false;
 static int phase=0,sample=0;static float idle=0;
 static float lastCapturedExit=-1;
 static long long energy=0,gold=0,gems=0;static std::string before;
 static std::chrono::steady_clock::time_point began,last;
 const auto trace=[&](const std::string& line){std::ofstream out(std::string(directory)+"motion-review.log",std::ios::app);out<<line<<'\n';};
 const auto check=[&](bool value,const char* line){trace(std::string(value?"PASS ":"FAIL ")+line);if(!value)done=true;return value;};
 const auto tap=[](const Box& box){Core* core=nullptr;for(auto* n:curScene->getChildren())if((core=dynamic_cast<Core*>(n)))break;if(!core)return;
  cocos2d::Touch touch;touch.setTouchInfo(981,box.x+box.w*.5f,DY-box.y+box.h*.5f);core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);};
 if(done)return false;
 if(!initialized){
  initialized=true;NewGame();robin.nickname="UiMotionReview";robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;robin.mergeStageCleared=1;robin.heroUnlockSeen=6;
  CastleTutorialLoad(CastleTutorial::Done);gCastleTutorialHints|=CastleTutorial::HintCrewMenu;
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  StartupEventPopup::account=gNetUserId;StartupEventPopup::prepared=true;
  review=false;active=false;titleCampOnly=false;lobbyDepartureAge=-1;
  entryChoiceOpen=resumePromptOpen=quitPromptOpen=false;resumePromptChecked=true;
  titleEntranceClock=3;BeginTitleLobbyMotion();configure();
  for(int view=0;view<10;++view)ProgressionHasClaimable(view);
  energy=robin.heart;gold=robin.gold;gems=robin.coin;before=QAAccountSnapshot();
  began=last=std::chrono::steady_clock::now();cocos2d::Director::getInstance()->setDisplayStats(false);
  check(energy>=5,"isolated fresh account has normal entry energy without funding");return false;
 }
 const auto now=std::chrono::steady_clock::now();const double elapsed=std::chrono::duration<double>(now-began).count();
 const bool actionFrame=(phase==1&&idle>=.45f)||(phase==2&&idle>=.30f)||(phase==4&&lastCapturedExit>=LobbyUiMotion::Duration);
 if(recording&&!pending&&!actionFrame&&(sample==0||std::chrono::duration<double>(now-last).count()>=1./8.)){
  last=now;char name[48];snprintf(name,sizeof(name),"ui-%03d.png",sample++);pending=true;
  const auto upper=GetLobbyUiMotion(LobbyUiMotion::Upper),lower=GetLobbyUiMotion(LobbyUiMotion::Lower),castle=GetLobbyUiMotion(LobbyUiMotion::CastleName),region=GetLobbyUiMotion(LobbyUiMotion::Region),side=GetLobbyUiMotion(LobbyUiMotion::Side);
  lastCapturedExit=lobbyUiExitClock;
  std::ofstream audit(std::string(directory)+"motion-frames.tsv",std::ios::app);
  audit<<name<<'\t'<<elapsed<<'\t'<<phase<<'\t'<<lobbyUiEntryClock<<'\t'<<lobbyUiExitClock<<'\t'<<upper.y<<'\t'<<lower.y<<'\t'<<castle.x<<'\t'<<region.x<<'\t'<<side.y<<'\t'<<side.scale<<'\t'<<side.alpha<<'\n';
  cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;if(!ok){done=true;std::ofstream out(std::string(getenv("CS_PHONE_CAPTURE_PATH"))+"motion-review.log",std::ios::app);out<<"FAIL native motion capture\n";}},std::string(directory)+name);
 }
 if(phase==0&&titleLobbyClock<0&&lobbyUiEntryClock<0){
  if(!check(QAAccountSnapshot()==before,"UI arrival preserves wallet ownership inventory and receipts"))return false;
  phase=1;idle=0;
 }
 if(phase==1){
  idle+=std::min(.05f,cocos2d::Director::getInstance()->getDeltaTime());
  if(idle>=.45f&&!pending){tap(lobbyStart(layout()));phase=2;idle=0;}
 }else if(phase==2){
  idle+=std::min(.05f,cocos2d::Director::getInstance()->getDeltaTime());
  if(idle>=.30f&&!pending){if(!check(SupplyScene::open&&SupplyScene::admitted&&robin.heart==energy-5,"actual Core start preserves the normal paid preparation admission"))return false;phase=4;}
 }else if(phase==4){
  if(lastCapturedExit>=LobbyUiMotion::Duration&&!pending)recording=false;
  if(!recording&&SupplyScene::open&&lobbyUiExitClock<0&&!pending){
   for(const auto& target:SupplyScene::targets)if(target.command==2){tap(target.box);phase=6;return false;}
  }
 }else if(phase==6){
  // Do not cut a paid phase short: finish the existing preparation and wait for its save.
  if(active&&!SupplyScene::open){
   if(!check(robin.heart==energy-5&&robin.gold==gold&&robin.coin==gems&&robin.mergeRouletteRun[0],"normal entry charges five once and saves the admitted run without extra grants"))return false;
   phase=5;idle=0;
  }
 }else if(phase==5){
  idle+=std::min(.05f,cocos2d::Director::getInstance()->getDeltaTime());
  if(idle>=.15f){std::ofstream out(std::string(directory)+"paid-boundary.json");out<<"{\"energy_before\":"<<energy<<",\"energy_after\":"<<robin.heart<<",\"gold\":"<<robin.gold<<",\"gems\":"<<robin.coin<<",\"normal_native_entry\":true,\"funding\":false}";trace("DONE native lobby UI motion review");done=true;}
 }
 return false;
#else
 (void)directory;return false;
#endif
}

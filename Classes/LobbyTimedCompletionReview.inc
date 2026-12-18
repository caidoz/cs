bool LobbyTimedCompletionNativeReview(const char* path){
 if(!getenv("CS_TIMED_COMPLETION_REVIEW"))return false;
 static bool init=false,pending=false,done=false,banner=false,reentered=false;
 static std::vector<int> shown;static long long gold=0,gems=0,energy=0;static int idle=0;
 if(pending||done)return true;
 const auto trace=[&](const char* text){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<text<<'\n';};
 const auto capture=[&](const char* file){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);f<<(ok?"PASS timed completion capture":"FAIL timed completion capture")<<'\n';},std::string(path)+file);};
 if(!init){
  NewGame();robin.railStory=RailStoryModel::Complete;CastleTutorialLoad(CastleTutorial::Done);robin.demoSeen[DEMO_TUTORIAL_END]=true;GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  active=false;drawHandle=MD_LOBBY;titleCampOnly=false;titleLobbyClock=lobbyDepartureAge=-1;resumePromptOpen=entryChoiceOpen=false;resumePromptChecked=true;LobbyCastleDamage::selected=-1;
  CastleCompletionScene::restoreFacility();CastleCompletionScene::age=-1;CastleCompletionScene::repairPart=-1;
  const bool made=CastleConstructionReviewPrepare(CastleConstruction::Room,4,true,2);
  CastleRepairUpdate();
  const long long now=MC_knlCurrentTimeStamp();robin.castleIncomeTs=now-601;robin.castleRepair.materialIncomeTs=now-MaterialEconomy::ProductionSeconds-1;
  robin.castleRepair.until[0]=-(now-20);robin.castleRepair.damage[0]=0;
  robin.castleRepair.until[CastleRepair::Turret]=now-10;robin.castleRepair.damage[CastleRepair::Turret]=25;
  CastleRepairUpdate();gold=robin.gold;gems=robin.coin;energy=robin.heart;
  const auto repair=robin.castleRepair;CastleRepair::normalize(robin.castleRepair,4);
  trace(made&&robin.castleRepair.until[0]==repair.until[0]&&CastleRepair::completed(robin.castleRepair,0)&&CastleRepair::completed(robin.castleRepair,24)&&sizeof(CastleRepair::State)==269?"PASS offline repair completions survive normalization without changing save layout":"FAIL durable repair receipts");
  trace(NetCastleRepairRoundtripSelfTest()&&robin.castleRepair.until[0]==repair.until[0]&&robin.castleRepair.until[24]==repair.until[24]?"PASS all pending completions survive account transport":"FAIL pending completion transport");
  active=true;drawHandle=MD_PLAY;trace(!CastleCompletionScene::draw()&&!CastleCompletionScene::open()?"PASS completion queue waits for lobby and never interrupts battle":"FAIL completion queue battle gating");active=false;drawHandle=MD_LOBBY;
  starterInteriorReveal=0;starterInteriorFinger=portraitCameraFinger=-1;LobbyTimedAppeal::enter();init=true;return true;
 }
 if(CastleCompletionScene::age>=1.5f&&CastleCompletionScene::age<3.8f){
  const int key=CastleCompletionScene::repairPart>=0?CastleCompletionScene::repairPart:1000+robin.castleConstruction.part;
  if(std::find(shown.begin(),shown.end(),key)==shown.end()){
   shown.push_back(key);const int expected[]={0,24,1002};
   trace(shown.size()<=3&&key==expected[shown.size()-1]&&robin.gold==gold?"PASS completed repairs and construction are focused in deadline order without grants":"FAIL timed completion order");
   capture(key==0?"repair-room-complete.png":key==24?"repair-turret-complete.png":"construction-complete.png");return true;
  }
 }
 const bool cleared=shown.size()==3&&!CastleCompletionScene::open()&&!CastleConstructionBusy()&&!CastleRepair::completed(robin.castleRepair,0)&&!CastleRepair::completed(robin.castleRepair,24);
 if(cleared&&LobbyTimedAppeal::active==0&&LobbyTimedAppeal::age>=.6f&&!banner){
  const auto before=robin.castleRepair;int progression[Progression::StateCount];std::copy(robin.progression,robin.progression+Progression::StateCount,progression);
  for(int i=0;i<100;++i)LobbyTimedAppeal::ready();
  trace(robin.gold==gold&&robin.coin==gems&&robin.heart==energy&&!memcmp(progression,robin.progression,sizeof(progression))&&!memcmp(&before,&robin.castleRepair,sizeof(before))?"PASS readiness appeals inspect real sources without claiming resources or changing flags":"FAIL readiness grants");
  banner=true;capture("ready-sources.png");return true;
 }
 if(cleared&&banner&&LobbyTimedAppeal::active<0&&LobbyTimedAppeal::queue.empty()){
  if(++idle==20){
   trace(robin.gold==gold&&robin.coin==gems&&robin.heart==energy?"PASS completed queue drains once and readiness never auto-claims":"FAIL drained queue mutation");
   GotoLobby();reentered=true;
  }
 }
 if(reentered&&LobbyTimedAppeal::active>=0&&LobbyTimedAppeal::age>.4f){
  trace(!CastleCompletionScene::open()&&!CastleConstructionBusy()&&robin.castleRepair.until[0]==0&&robin.castleRepair.until[24]==0?"PASS returning lobby reoffers unclaimed sources without replaying acknowledged completions":"FAIL lobby completion replay");
  done=true;trace("DONE timed completion review");
 }
 return true;
}

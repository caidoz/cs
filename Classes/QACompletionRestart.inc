// Completion fixtures only; acknowledgement uses the real scene and Core pointer.
static bool QACompletionRestart(const char* path){
 const char* mode=getenv("CS_COMPLETION_RESTART");if(!mode)return false;
 static bool init=false,seen=false,done=false;static int steps=0;if(done)return true;++steps;
 const int kind=std::atoi(mode);const bool repair=kind==4,reload=getenv("CS_COMPLETION_RELOAD")!=nullptr;
 const auto trace=[&](const std::string& message){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<message<<'\n';};
 const auto check=[&](bool ok,const char* message){trace((ok?"PASS ":"FAIL ")+std::string(message));};
 const auto state=[](){std::string value=QAAccountSnapshot()+"|castle="+std::to_string(robin.castle)+","+std::to_string(robin.castleProgress.owned)+","+std::to_string(CastleMenuModel::TurretLevel(robin.castleProgress,robin.castle));for(int r=0;r<CastleMenuModel::ActualRoomCount(robin.castle);++r)value+=","+std::to_string(CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,r));return value;};
 if(!init){
  const char* account=getenv("CS_QA_ACCOUNT_PATH");if(!account||std::string(account).find("/output/completion-restart/")==std::string::npos){check(false,"completion QA requires isolated account");done=true;return true;}
  if(reload){std::ifstream f(std::string(path)+"expected.txt");std::string expected;std::getline(f,expected);
   std::ofstream actual(std::string(path)+"actual.txt");actual<<state()<<'\n';trace("OBS reload construction_busy="+std::to_string(CastleConstructionBusy())+" repair_receipt="+std::to_string(robin.castleRepair.until[0]));
   check((repair?!CastleRepair::completed(robin.castleRepair,0):!CastleConstructionBusy())&&!expected.empty()&&state()==expected,"acknowledged completion stays dismissed and preserves all assets after immediate termination");trace("DONE completion restart");done=true;return true;}
  NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  active=false;drawHandle=MD_LOBBY;titleCampOnly=false;titleLobbyClock=lobbyDepartureAge=-1;resumePromptOpen=entryChoiceOpen=false;resumePromptChecked=true;starterInteriorFinger=portraitCameraFinger=-1;
  if(repair){robin.castleRepair={};CastleRepairUpdate();CastleMenuModel::ActualRoomSlot(robin.castleProgress,0)=3;const auto now=MC_knlCurrentTimeStamp();robin.castleIncomeTs=robin.castleRepair.materialIncomeTs=now+3600;
   robin.castleRepair.damage[0]=25;robin.castleRepair.until[0]=now-1;CastleRepairUpdate();check(CastleRepair::completed(robin.castleRepair,0),"fixture stores completed repair receipt");}
  else check(CastleConstructionReviewPrepare(kind,0,true),"fixture commits paid completed construction without replay grants");
  SaveGame();NetSuspend();CastleCompletionScene::age=-1;init=true;return true;
 }
 if(CastleCompletionScene::open())seen=true;
 if(kind==CastleConstruction::Expansion&&CastleCompletionScene::age>=19){
  for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==1900000300){Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
   if(core){cocos2d::Touch finger;finger.setTouchInfo(982,touchRect[i][0]+touchRect[i][2]*.5f,DY-touchRect[i][1]+touchRect[i][3]*.5f);core->onTouchBegan(&finger,nullptr);core->onTouchEnded(&finger,nullptr);check(!CastleConstructionBusy(),"Core acknowledges actual completed castle curtain scene");}break;}
 }
 if(seen&&(repair?!CastleRepair::completed(robin.castleRepair,0):!CastleConstructionBusy())){
  std::ofstream f(std::string(path)+"expected.txt");f<<state()<<'\n';trace("PASS actual scene acknowledged its completion receipt");trace("DONE completion checkpoint");done=true;
 }
 return true;
}

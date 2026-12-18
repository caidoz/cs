// Explicit funded native fixture; never used by the F2P campaign.
bool CrewChestUnlockNativeReview(const char* path){
 if(!getenv("CS_CREW_CHEST_UNLOCK_REVIEW"))return false;
 const auto trace=[](const char* text){FILE* f=fopen((std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log").c_str(),"a");if(f){fprintf(f,"%s\n",text);fclose(f);}};
 const char* account=getenv("CS_QA_ACCOUNT_PATH");
 if(!getenv("CS_DEBUG_LOCAL_SAVE")||!account||std::string(account).find("/output/crew-chest-unlocks-native-")==std::string::npos){trace("FAIL requires isolated crew chest fixture");return true;}
 static int tick=0,scenario=0;static bool pending=false,captured=false,done=false;static long long gold=0;static int inventory=0;
 if(pending||done)return true;++tick;
 if(tick==1){
  NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);robin.railStory=RailStoryModel::Finish;
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);active=false;titleCampOnly=false;titleLobbyClock=lobbyDepartureAge=-1;resumePromptOpen=entryChoiceOpen=false;resumePromptChecked=true;
  trace(robin.crewChestUnlock.version==1&&!robin.crewChestUnlock.legacyCatalog?"PASS NewGame starts with castle-gated catalog":"FAIL fresh catalog initialization");
  trace(CrewChestLootReview()?"PASS real paid free shared and encounter rolls all castles heroes cache changes and legacy fallback":"FAIL actual chest eligibility");
  trace(NetCrewChestRoundtripSelfTest()?"PASS flag24 fresh legacy roundtrip wallet and energy preserved":"FAIL flag24 roundtrip");
 }
 if(tick==20){
  trace(CastleConstructionReviewPrepare(3,0,true)?"PASS actual paid expansion commit":"FAIL expansion prepare");
  CastleCompletionScene::age=-1;gold=robin.gold;inventory=robin.count;return true;
 }
 if(tick<=20)return true;
 if(!captured&&CastleCompletionScene::age>=19.1f){
  pending=true;captured=true;const std::string name=scenario?"late-castle-unlocks.png":"first-castle-unlocks.png";
  cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;FILE* f=fopen((std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log").c_str(),"a");if(f){fprintf(f,"%s\n",ok?"PASS native unlock capture":"FAIL native unlock capture");fclose(f);}},std::string(path)+name);return true;
 }
 if(captured&&!pending){
  Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
  bool clicked=false;for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==1900000300&&core){
   cocos2d::Touch touch;touch.setTouchInfo(987,touchRect[i][0]+touchRect[i][2]/2,DY-(touchRect[i][1]-touchRect[i][3]/2));
   core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);clicked=true;break;
  }
  trace(clicked&&!CastleConstructionBusy()&&!CastleCompletionScene::open()&&robin.gold==gold&&robin.count==inventory?"PASS Core confirmation closes receipt without inventory grant or second charge":"FAIL reveal confirmation");
  if(scenario==0){
   scenario=1;captured=false;trace(CastleConstructionReviewPrepare(3,17,true)?"PASS late expansion committed resume fixture":"FAIL late expansion");
   CastleCompletionScene::age=-1;gold=robin.gold;inventory=robin.count;
  }else{trace("DONE crew chest unlock native review");done=true;}
 }
 return true;
}

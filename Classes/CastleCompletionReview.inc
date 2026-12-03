bool CastleCompletionNativeReview(const char* path){
 if(!getenv("CS_CONSTRUCTION_REVIEW"))return false;
 static int scenario=-1,shot=0;static bool pending=false,done=false;
 auto trace=[&](const char* t){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<t<<'\n';};
 if(done||pending)return true;
 if(scenario<0){
  NewGame();robin.railStory=RailStoryModel::Complete;CastleTutorialLoad(CastleTutorial::Done);robin.demoSeen[DEMO_TUTORIAL_END]=true;
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);active=false;titleCampOnly=false;titleLobbyClock=lobbyDepartureAge=-1;resumePromptOpen=entryChoiceOpen=false;resumePromptChecked=true;
  trace(CastleConstructionTransactionReview()?"PASS paid once delayed stats network roundtrip all 19 castles":"FAIL construction transactions");
  trace(EncounterLootNativeReview()?"PASS 10260 native encounter drops all classes and regions without grants":"FAIL encounter drop rules");
  scenario=0;trace(CastleConstructionReviewPrepare(3,0,false)?"PASS begin full castle construction":"FAIL full construction start");
  active=true;drawHandle=MD_PLAY;const bool deferred=!CastleCompletionScene::draw()&&!CastleCompletionScene::open();active=false;drawHandle=MD_LOBBY;
  trace(deferred?"PASS completed castle presentation never interrupts combat":"FAIL battle deferral");
  CastleCompletionScene::age=-1;return true;
 }
 const float t=CastleCompletionScene::age;
 static const float times[]={.7f,2.2f,11.2f,13.f,15.5f,19.1f};
 if(scenario<2&&shot<6&&t>=times[shot]){
  char name[64];snprintf(name,sizeof(name),"castle-%d-phase-%d.png",scenario,shot++);pending=true;
  cocos2d::utils::captureScreen([&](bool ok,const std::string&){pending=false;std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);f<<(ok?"PASS construction capture":"FAIL construction capture")<<'\n';},std::string(path)+name);return true;
 }
 if(scenario<2&&shot==6&&t>=19.2f){
  const auto gold=robin.gold;const int expected=scenario==0?1:18;
  bool ok=robin.castle==expected&&robin.castleConstruction.committed&&CastleConstructionCommit()&&robin.gold==gold;
  const float s=DX/640.f;CastleCompletionScene::touch(0,996,DX/2,56*s);CastleCompletionScene::touch(2,996,DX/2,56*s);
  ok=ok&&!CastleConstructionBusy()&&!CastleCompletionScene::open();trace(ok?"PASS reveal acknowledged with no repeated grant":"FAIL reveal acknowledgement");
  ++scenario;shot=0;
  if(scenario==1){trace(CastleConstructionReviewPrepare(3,17,true)?"PASS resume committed late castle":"FAIL resume fixture");CastleCompletionScene::age=-1;}
  else {trace(CastleConstructionReviewPrepare(1,0,true)?"PASS room completion fixture":"FAIL room fixture");CastleCompletionScene::age=-1;}
 }
 if(scenario==2&&shot==0&&t>=1.f){pending=true;shot=1;
  cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);f<<(ok?"PASS construction capture":"FAIL room capture")<<'\n';},std::string(path)+"room-completion.png");
 }
 if(scenario==2&&shot==1&&!CastleConstructionBusy()){trace("DONE construction review");done=true;}
 return true;
}

#include "QACompletionRestart.inc"
bool CastleCompletionNativeReview(const char* path){
 if(QACompletionRestart(path))return true;
 if(!getenv("CS_CONSTRUCTION_REVIEW")&&!getenv("CS_REGION_UNLOCK_REVIEW"))return false;
 static int scenario=-1,shot=0;static bool pending=false,done=false;
 auto trace=[&](const char* t){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<t<<'\n';};
 if(done||pending)return true;
 if(scenario<0){
  NewGame();robin.railStory=RailStoryModel::Complete;CastleTutorialLoad(CastleTutorial::Done);robin.demoSeen[DEMO_TUTORIAL_END]=true;
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);active=false;titleCampOnly=false;titleLobbyClock=lobbyDepartureAge=-1;resumePromptOpen=entryChoiceOpen=false;resumePromptChecked=true;
  bool clothOk=true;
  for(float h:{250.f,472.f,650.f})for(int tick=0;tick<=3000;++tick){
   const float seconds=tick*.005f;const auto cloth=CastleRevealCurtain::sample(seconds,h);
   for(int i=0;i<CastleRevealCurtain::Panels;++i)clothOk=clothOk&&cloth.seam[i+1]>=cloth.seam[i]&&cloth.seam[i]>=0&&cloth.seam[i+1]<=h+.01f;
   if(seconds>=2&&seconds<=12)clothOk=clothOk&&std::abs(cloth.seam[0])<.01f&&std::abs(cloth.seam[CastleRevealCurtain::Panels]-h)<.01f&&cloth.alpha==1;
   if(seconds>=12)clothOk=clothOk&&std::abs(cloth.seam[CastleRevealCurtain::Panels]-h)<.01f;
   if(seconds>=14.2f)clothOk=clothOk&&cloth.alpha<.001f;
  }
  const auto opening=CastleRevealCurtain::sample(.9f,472);
  clothOk=clothOk&&opening.seam[1]>60&&opening.seam[7]-opening.seam[6]<10;
  const auto heap=CastleRevealCurtain::sample(13.2f,472);
  clothOk=clothOk&&heap.phase==CastleRevealCurtain::Piled&&heap.seam[0]>400&&heap.alpha==1;
  trace(clothOk?"PASS seven sequential cloth folds cover during construction and fall into a grounded pile before fading":"FAIL curtain motion contract");
  trace(CastleConstructionTransactionReview()?"PASS paid once delayed stats network roundtrip all 19 castles":"FAIL construction transactions");
  if(!getenv("CS_REGION_UNLOCK_REVIEW"))trace(EncounterLootNativeReview()?"PASS 10260 native encounter drops all classes and regions without grants":"FAIL encounter drop rules");
  scenario=0;trace(CastleConstructionReviewPrepare(3,getenv("CS_REGION_UNLOCK_REVIEW")?1:0,false)?"PASS begin full castle construction":"FAIL full construction start");
  active=true;drawHandle=MD_PLAY;const bool deferred=!CastleCompletionScene::draw()&&!CastleCompletionScene::open();active=false;drawHandle=MD_LOBBY;
  trace(deferred?"PASS completed castle presentation never interrupts combat":"FAIL battle deferral");
  CastleCompletionScene::age=-1;return true;
 }
 const float t=CastleCompletionScene::age;
 if(t>=15.1f&&scenario==0){static bool checked=false;if(!checked){checked=true;trace(CastleCompletionScene::celebrationSounds==31?"PASS expansion fireworks at reveal 12s and cheer 12.12s dispatched once":"FAIL expansion celebration sound timing");}}
 if(scenario==0&&getenv("CS_CURTAIN_MOTION_REVIEW")){
  static float next=0;static int motionShot=0;
  if(next>2.21f&&next<12)next=12;
  if(next<=14.41f&&t>=next){
   next+=.1f;char name[64];snprintf(name,sizeof(name),"motion-%03d.png",motionShot++);pending=true;
   cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);f<<(ok?"PASS curtain motion capture":"FAIL curtain motion capture")<<'\n';},std::string(path)+name);return true;
  }
 }
 static const float times[]={.3f,.8f,1.35f,2.3f,11.2f,12.35f,12.85f,13.2f,13.75f,14.4f,15.5f,19.1f};
 static const char* names[]={"bundled","unfold-1","unfold-2","covered","countdown","falling","landing","heap","fade","clear","celebration","return"};
 constexpr int shots=sizeof(times)/sizeof(times[0]);
 if(scenario<2&&shot<shots&&t>=times[shot]){
  char name[64];snprintf(name,sizeof(name),"castle-%d-%s.png",scenario,names[shot++]);pending=true;
  cocos2d::utils::captureScreen([&](bool ok,const std::string&){pending=false;std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);f<<(ok?"PASS construction capture":"FAIL construction capture")<<'\n';},std::string(path)+name);return true;
 }
 if(scenario<2&&shot==shots&&t>=19.2f){
  const auto gold=robin.gold;const int expected=scenario==0?(getenv("CS_REGION_UNLOCK_REVIEW")?2:1):18;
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

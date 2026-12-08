bool CastleFacilityCompletionNativeReview(const char* path){
 if(!getenv("CS_FACILITY_COMPLETION_REVIEW"))return false;
 static bool initialized=false,pending=false,done=false,opened=false;
 static int scenario=0,shot=0,rest=0;static long long gold=0;
 if(pending||done)return true;
 const auto trace=[&](const char* text){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<text<<'\n';};
 const auto prepare=[&](){
  CastleCompletionScene::restoreFacility();CastleCompletionScene::age=-1;
  const int kind=scenario?CastleConstruction::Turret:CastleConstruction::Room;
  trace(CastleConstructionReviewPrepare(kind,4,true,2)?"PASS paid facility completes before presentation":"FAIL facility completion fixture");
  gold=robin.gold;robin.castleIncomeTs=MC_knlCurrentTimeStamp()+3600;robin.castleRepair.materialIncomeTs=robin.castleIncomeTs;
  starterInteriorReveal=0;starterInteriorFinger=-1;portraitCameraFinger=-1;portraitCameraY=0;
  active=true;drawHandle=MD_PLAY;trace(!CastleCompletionScene::draw()&&!CastleCompletionScene::open()?"PASS facility focus waits for safe lobby entry":"FAIL facility focus interrupted battle");active=false;drawHandle=MD_LOBBY;
  opened=false;shot=rest=0;
 };
 if(!initialized){
  NewGame();robin.railStory=RailStoryModel::Complete;CastleTutorialLoad(CastleTutorial::Done);robin.demoSeen[DEMO_TUTORIAL_END]=true;GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  active=false;drawHandle=MD_LOBBY;titleCampOnly=false;titleLobbyClock=lobbyDepartureAge=-1;resumePromptOpen=entryChoiceOpen=false;resumePromptChecked=true;LobbyCastleDamage::selected=-1;
  prepare();initialized=true;return true;
 }
 const float t=CastleCompletionScene::age;opened|=t>=0;
 const float times[]={.35f,1.6f,4.6f};
 if(shot<3&&t>=times[shot]){
  if(shot==1){
   trace(CastleCompletionScene::celebrationSounds==3?"PASS facility firework at 1.00s and cheer at 1.12s dispatched once":"FAIL facility celebration sound timing");
   const auto& b=CastleCompletionScene::facilityAnchor;const float z=CastleCompletionScene::facilityZoom,dx=CastleCompletionScene::facilityDx,dy=CastleCompletionScene::facilityDy,s=DX/640.f;
   const float wantedY=(DY-std::min((float)DY,850*s))*.5f+480*s;
   bool ok=z>1.3f&&std::abs((b.x+b.w*.5f)*z+dx-DX*.5f)<1&&std::abs((b.y-b.h*.5f)*z+dy-wantedY)<1&&robin.gold==gold;
   float hx=7,hy=9;TransformConversationScenePoint(hx,hy);ok=ok&&hx==7&&hy==9;
   ok=ok&&(scenario?robin.castleConstruction.part==CastleRepair::Turret&&CastleMenuModel::TurretLevel(robin.castleProgress,4)==1:robin.castleConstruction.part==2&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,4,2)==1&&starterInteriorReveal==1);
   trace(ok?"PASS camera centers and magnifies exact upgraded world facility without spending":"FAIL world facility focus");
   trace(NetCastleRepairRoundtripSelfTest()&&robin.castleConstruction.committed?"PASS unacknowledged focus survives save transport":"FAIL completion save transport");
  }
  static const char* phases[]={"enter","focus","return"};char file[100];snprintf(file,sizeof(file),"%s-%s.png",scenario?"turret":"room",phases[shot++]);pending=true;
  cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);f<<(ok?"PASS facility focus capture":"FAIL facility focus capture")<<'\n';},std::string(path)+file);return true;
 }
 if(opened&&!CastleConstructionBusy()){
  const bool restored=!CastleCompletionScene::open()&&CastleCompletionScene::facilityZoom==1&&starterInteriorReveal==0&&robin.gold==gold;
  if(rest++==0)trace(restored?"PASS camera and interior restore before acknowledging once":"FAIL facility focus restoration");
  if(rest==18){
   trace(!CastleCompletionScene::open()&&!CastleConstructionBusy()&&robin.gold==gold?"PASS completed facility focus never replays or grants":"FAIL repeated completion focus");
   if(scenario++==0)prepare();else{done=true;trace("DONE facility completion focus review");}
  }
 }
 return true;
}

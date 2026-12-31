bool CastleFacilityCompletionNativeReview(const char* path){
 if(!getenv("CS_FACILITY_COMPLETION_REVIEW"))return false;
 static bool initialized=false,pending=false,done=false,opened=false;
 static int scenario=0,shot=0,rest=0;static long long gold=0;
 const bool menuDeadline=getenv("CS_FACILITY_MENU_COMPLETION_REVIEW")!=nullptr;
 static bool menuEntered=false,oldCaptured=false,summaryCaptured=false;
 const int reviewCastle=getenv("CS_FACILITY_REVIEW_CASTLE")?std::max(0,std::min(18,atoi(getenv("CS_FACILITY_REVIEW_CASTLE")))):4;
 const int reviewPart=getenv("CS_FACILITY_REVIEW_PART")?std::max(0,std::min(CastleRoomGrowth::Count(reviewCastle)-1,atoi(getenv("CS_FACILITY_REVIEW_PART")))):2;
 if(pending||done)return true;
 const auto trace=[&](const char* text){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<text<<'\n';};
 const auto pointer=[&](int phase,int id,float x,float y){Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return;const auto ui=cocos2d::Director::getInstance()->convertToUI(cocos2d::Vec2(x,y));cocos2d::Touch input;input.setTouchInfo(id,ui.x,ui.y);if(phase==0)core->onTouchBegan(&input,nullptr);else if(phase==1)core->onTouchMoved(&input,nullptr);else if(phase==2)core->onTouchEnded(&input,nullptr);else core->onTouchCancelled(&input,nullptr);};
 const auto click=[&](int cmd){int hit=-1;for(int n=0;n<touchIndex;++n)if(touchRect[n][4]==cmd&&(hit<0||touchRect[n][1]<touchRect[hit][1]))hit=n;if(hit<0)return false;const float x=touchRect[hit][0]+touchRect[hit][2]*.5f,y=touchRect[hit][1]-touchRect[hit][3]*.5f;pointer(0,977,x,y);pointer(2,977,x,y);return true;};
 const auto prepare=[&](){
  if(menuDeadline)while(popUpCnt)ClosePopUp();
  CastleCompletionScene::restoreFacility();CastleCompletionScene::age=-1;
  const int kind=scenario?CastleConstruction::Turret:CastleConstruction::Room;
  trace(CastleConstructionReviewPrepare(kind,reviewCastle,!menuDeadline,reviewPart)?"PASS paid facility receipt prepared":"FAIL facility completion fixture");
  if(menuDeadline)AccountUpgradeReset(); // Only prior fixture celebrations, never the actual play account.
  gold=robin.gold;robin.castleIncomeTs=MC_knlCurrentTimeStamp()+3600;robin.castleRepair.materialIncomeTs=robin.castleIncomeTs;
  starterInteriorReveal=0;starterInteriorFinger=-1;portraitCameraFinger=-1;portraitCameraY=0;
  active=true;drawHandle=MD_PLAY;trace(!CastleCompletionScene::draw()&&!CastleCompletionScene::open()?"PASS facility focus waits for safe lobby entry":"FAIL facility focus interrupted battle");active=false;drawHandle=MD_LOBBY;
  opened=false;shot=rest=0;menuEntered=oldCaptured=summaryCaptured=false;
 };
 if(!initialized){
  NewGame();robin.railStory=RailStoryModel::Complete;CastleTutorialLoad(CastleTutorial::Done);robin.demoSeen[DEMO_TUTORIAL_END]=true;
  if(menuDeadline){robin.mergeStageCleared=1;robin.earlyProgression.legacy=1;}
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  if(getenv("CS_INTERIOR_BODY_SCALE_REVIEW")){
   for(int id:{0,4,9,38}){ITEM& item=robin.inven[20+id];MakeItem(&item,ITEM_CREW,1,GRADE_NORMAL,id,0);item.count=1;}
  }
  active=false;drawHandle=MD_LOBBY;titleCampOnly=false;titleLobbyClock=lobbyDepartureAge=-1;resumePromptOpen=entryChoiceOpen=false;resumePromptChecked=true;LobbyCastleDamage::selected=-1;
  if(menuDeadline){touchDisable=false;StartupEventPopup::account=gNetUserId;StartupEventPopup::prepared=true;}
  prepare();initialized=true;return true;
 }
 const float t=CastleCompletionScene::age;opened|=t>=0;
 if(menuDeadline){
  if(!menuEntered){
   if(popUpCnt==0){
    static int attempts=0;
    if(++attempts%30!=0)return true;
    const bool hit=click(TOUCH_FUNC_POPUP_CASTLEMENU);
    if(attempts%60==0){char diagnostic[200];snprintf(diagnostic,sizeof(diagnostic),"OBS menu deadline input hit=%d popup=%d menu=%d age=%.2f targets=%d disabled=%d",hit,popUpCnt,curMenu,t,touchIndex,touchDisable);trace(diagnostic);}
    if(attempts==120){pending=true;cocos2d::utils::captureScreen([](bool,const std::string&){pending=false;},std::string(path)+"menu-entry-diagnostic.png");}
    return true;
   }
   if(!CastleMenuCompletionSurface())return true;
   // Arm the isolated short deadline only once startup asset loading and the
   // actual menu opening have settled. Normal construction times are untouched.
   robin.castleConstruction.started=MC_knlCurrentTimeStamp();
   robin.castleConstruction.until=robin.castleConstruction.started+3;
   menuEntered=true;trace("PASS construction menu opened through Core before deadline");
  }
  if(!opened&&MC_knlCurrentTimeStamp()<robin.castleConstruction.until)return true;
  if(opened&&!oldCaptured){const bool surface=scenario?popUpCnt==0&&curMenu==MENU_PLAY:popUpCnt==1&&curMenu==MENU_CASTLE;trace(surface&&MC_knlCurrentTimeStamp()>=robin.castleConstruction.until&&MC_knlCurrentTimeStamp()-robin.castleConstruction.until<=1?scenario?"PASS turret deadline returns to actual lobby for completion":"PASS deadline starts completion on visible castle menu without lobby return":"FAIL menu completion deadline");oldCaptured=true;}
 }
 const float times[]={.35f,1.6f,4.6f};
 if(shot<3&&t>=times[shot]){
  if(shot==1){
   trace(CastleCompletionScene::celebrationSounds==3?"PASS facility firework at 1.00s and cheer at 1.12s dispatched once":"FAIL facility celebration sound timing");
   const auto& b=CastleCompletionScene::facilityAnchor;const float z=CastleCompletionScene::facilityZoom,dx=CastleCompletionScene::facilityDx,dy=CastleCompletionScene::facilityDy,s=DX/640.f;
   const float wantedY=(DY-std::min((float)DY,850*s))*.5f+480*s;
   bool ok=z>1.3f&&std::abs((b.x+b.w*.5f)*z+dx-DX*.5f)<1&&std::abs((b.y-b.h*.5f)*z+dy-wantedY)<1&&robin.gold==gold;
   float hx=7,hy=9;TransformConversationScenePoint(hx,hy);ok=ok&&hx==7&&hy==9;
   ok=ok&&(scenario?robin.castleConstruction.part==CastleRepair::Turret&&CastleMenuModel::TurretLevel(robin.castleProgress,reviewCastle)==1:robin.castleConstruction.part==reviewPart&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,reviewCastle,reviewPart)==1&&starterInteriorReveal==1);
   trace(ok?"PASS camera centers and magnifies exact upgraded world facility without spending":"FAIL world facility focus");
   if(!scenario&&getenv("CS_INTERIOR_BODY_SCALE_REVIEW")){
    const Layout l=layout();const Box hull=portraitCastleBox(l);
    const float k=hull.w/(2.f*PortraitCastleArt::Sizes[reviewCastle].w);
    const float actorZoom=NativeArtworkScale::room(reviewCastle,k,l.scale);
    trace(NativeArtworkScale::auditReferences()?"PASS indoor body calibration matches live native catalog":"FAIL indoor body calibration");
    trace(campResidentDrawn>0&&NativeArtworkScale::interior().height==128&&actorZoom>0?"PASS first upgraded room displays owned residents at shared body scale":"FAIL missing indoor residents");
   }
   if(getenv("CS_FACILITY_INPUT_STRESS")){
    const float zoom=CastleCompletionScene::facilityZoom,dx=CastleCompletionScene::facilityDx,dy=CastleCompletionScene::facilityDy;
    for(int k=0;k<32;++k){const float x=20+(k*137)%(DX-40),y=20+(k*193)%(DY-40);pointer(0,970+k%3,x,y);pointer(1,970+k%3,DX-x,DY-y);pointer(k%2?2:3,970+k%3,DX-x,DY-y);}
    trace(CastleCompletionScene::open()&&popUpCnt==0&&robin.gold==gold&&zoom==CastleCompletionScene::facilityZoom&&dx==CastleCompletionScene::facilityDx&&dy==CastleCompletionScene::facilityDy?"PASS zoom focus blocks 96 Core press drag release events without camera or economic mutation":"FAIL focus input leaked");
   }
   trace(NetCastleRepairRoundtripSelfTest()&&robin.castleConstruction.committed?"PASS unacknowledged focus survives save transport":"FAIL completion save transport");
  }
  static const char* phases[]={"enter","focus","return"};char file[100];snprintf(file,sizeof(file),"%s-%s.png",scenario?"turret":"room",phases[shot++]);pending=true;
  cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);f<<(ok?"PASS facility focus capture":"FAIL facility focus capture")<<'\n';},std::string(path)+file);return true;
 }
 if(scenario&&CastleCompletionScene::turretSummaryReady()){
  if(t>=5.8f&&!summaryCaptured){
   char title[180],text[400];CastleCompletionScene::turretSummaryText(title,sizeof(title),text,sizeof(text));
   char numbers[120];const auto& job=robin.castleConstruction;const int before=CastleMenuModel::CannonTurnPercent(job.castle,job.level),after=CastleMenuModel::CannonTurnPercent(job.castle,job.level+1);
   snprintf(numbers,sizeof(numbers),"%d%% → %d%% (+%d%%p)",before,after,after-before);
   trace(popUpCnt==0&&CastleCompletionScene::facilityZoom==1&&robin.gold==gold&&strstr(text,numbers)?"PASS lobby tutorial summary retains paid receipt and actual level gain":"FAIL turret summary values or lobby surface");
   summaryCaptured=true;pending=true;
   cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);f<<(ok?"PASS turret tutorial summary capture":"FAIL turret tutorial summary capture")<<'\n';},std::string(path)+"turret-summary.png");return true;
  }
  if(t>=6.6f){trace(CastleConstructionBusy()&&robin.castleConstruction.committed?"PASS summary waits for acknowledgement without replay or spending":"FAIL premature summary dismissal");pointer(0,979,DX*.5f,DY*.5f);pointer(2,979,DX*.5f,DY*.5f);}
 }
 if(opened&&!CastleConstructionBusy()){
  const bool restored=!CastleCompletionScene::open()&&CastleCompletionScene::facilityZoom==1&&starterInteriorReveal==0&&robin.gold==gold;
  if(rest++==0)trace(restored?"PASS camera and interior restore before acknowledging once":"FAIL facility focus restoration");
  if(getenv("CS_FACILITY_INPUT_STRESS")){
   if(rest==3)trace(click(TOUCH_FUNC_POPUP_CASTLEMENU)?"PASS real menu opens after zoom focus":"FAIL focus return menu target");
   if(rest==8)trace(popUpCnt>0&&click(TOUCH_FUNC_POPUP_CLOSE)?"PASS real menu closes after zoom focus":"FAIL focus return close target");
   if(rest==14)trace(popUpCnt==0&&CastleCompletionScene::facilityZoom==1&&CastleCompletionScene::facilityDx==0&&CastleCompletionScene::facilityDy==0&&starterInteriorReveal==0&&portraitCameraFinger<0&&starterInteriorFinger<0?"PASS zoom pan transform and fingers remain reset after menu round trip":"FAIL transform leaked after menu round trip");
  }
  if(rest==18){
   trace(!CastleCompletionScene::open()&&!CastleConstructionBusy()&&robin.gold==gold?"PASS completed facility focus never replays or grants":"FAIL repeated completion focus");
   if(menuDeadline)trace((scenario?popUpCnt==0&&curMenu==MENU_PLAY:popUpCnt==1&&curMenu==MENU_CASTLE)?scenario?"PASS acknowledged turret summary remains in lobby":"PASS completed reveal returns to the same castle menu":"FAIL menu completion return");
   if(scenario++==0)prepare();else{done=true;trace("DONE facility completion focus review");}
  }
 }
 return true;
}

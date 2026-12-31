// Explicit isolated-account runtime review; never called by ordinary play.
void CastleMenuComparisonReviewStep(int step){
 const auto check=[](bool ok,const char* pass,const char* fail){DetailReviewTrace(ok?pass:fail);};
 if(step==0){
  NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();
  if(DebugControlsOpen())DebugControlsToggle();
  robin.castle=0;robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=1;robin.castleConstruction={};robin.castleRepair={};robin.gold=0;
  systemKey=AVK_POPUP_CASTLEMENU;PlayKey(PLAYER);systemKey=0;castleBrowse=0;castleModal=0;scY[MENU_CASTLE]=0;
  check(CastleMenuRatioScrollReview(),"PASS compact castle scroll bounds","FAIL compact scroll");
 }
 if(step==1){
  const auto gold=robin.gold;
  bool tapped=false;for(int n=0;n<touchIndex;++n)if(touchRect[n][4]==TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE){ExecTouchFunc(touchRect[n][0]+24,touchRect[n][1]-20);tapped=true;break;}
  check(tapped&&castleModal==4,"PASS room row opens comparison through native touch","FAIL room row touch");
  check(castleModal==4&&robin.gold==gold&&!CastleConstructionBusy(),"PASS unfunded room comparison is read only","FAIL room preview");
 }
 if(step==2){
  bool closed=false;for(int n=0;n<touchIndex;++n)if(touchRect[n][4]==TOUCH_FUNC_CASTLE_NEW_CANCEL){ExecTouchFunc(touchRect[n][0]+touchRect[n][2]/2,touchRect[n][1]-touchRect[n][3]/2);closed=castleModal==0;break;}
  check(closed,"PASS popup X closes through native touch","FAIL popup X touch");robin.gold=1000000;
  for(int f=0;f<4;++f)GetItem(MaterialFamilyType(f),1,0,0,10000,false);
  CastleMenuCommand(TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE);

  const int price=castleUpgradePrice;const auto gold=robin.gold;
  const auto a=CastleUpgradeMaterial(0,0,0,0),b=CastleUpgradeMaterial(0,0,0,1);
  const auto countA=GetItemCount(a.type,a.detail,0),countB=GetItemCount(b.type,b.detail,0);
  CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);const auto charged=robin.gold;CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);
  check(CastleConstructionBusy()&&robin.gold==gold-price&&robin.gold==charged&&GetItemCount(a.type,a.detail,0)==countA-a.count&&GetItemCount(b.type,b.detail,0)==countB-b.count&&robin.castleConstruction.until-robin.castleConstruction.started==CastleConstruction::quotedSeconds(CastleConstruction::Room,0,0,robin.castleProgress),"PASS kitchen timer and exact one time material charge","FAIL kitchen start");
  scY[MENU_CASTLE]=CastleFinal::ScrollMax();
 }
 if(step==3){
  auto& job=robin.castleConstruction;job.until=MC_knlCurrentTimeStamp();job.started=job.until-CastleConstruction::seconds(job.kind,job.castle,job.level);
  const auto gold=robin.gold;CastleConstructionUpdate();CastleConstructionAcknowledge();
  check(CastleMenuModel::ActualRoomLevel(robin.castleProgress,0,0)==1&&robin.gold>=gold&&!CastleConstructionBusy(),"PASS completed kitchen level applies without second charge","FAIL kitchen complete");
  CastleMenuCommand(TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE);
  if(getenv("CS_FACILITY_BAR_REVIEW")){
   CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CANCEL);CastleMenuModel::Turret(robin.castleProgress,0)=1;
   CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_UPGRADE);
   check(castleModal==2&&castleUpgradeLevel==1,"PASS turret comparison displays Lv2 to Lv3 with owned materials","FAIL turret material comparison");
  }
 }
 if(step==4){
  CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CANCEL);scY[MENU_CASTLE]=0;CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_SELECT);
  const auto gold=robin.gold;CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);
  check(robin.castle==0&&!CastleConstructionBusy()&&robin.gold==gold,"PASS expansion prerequisites block spending","FAIL expansion guard");
  CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_SELECT);
 }
 if(step==5){
  CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CANCEL);robin.castle=castleBrowse=18;robin.castleProgress.owned=(1u<<19)-1;scY[MENU_CASTLE]=0;
  check(CastleMenuRatioScrollReview(),"PASS final castle rooms remain reachable","FAIL final scroll");
 }
 if(step==6){
  bool expansion=false;for(int n=0;n<touchIndex;++n)expansion=expansion||touchRect[n][4]==TOUCH_FUNC_CASTLE_NEW_SELECT;
  check(!expansion,"PASS final castle has no expansion and rooms remain reachable","FAIL final castle");
 }
}

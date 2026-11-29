void CastleMenuTurretReviewPosition(int c,bool focus);
bool MergeRouletteTurretProfileReview();
bool CastleMenuRatioScrollReview();
static bool CastleTurretProgressionReview(const char* path){
 if(!getenv("CS_CASTLE_TURRET_PROGRESSION_REVIEW"))return false;
 static int tick=0,view=0;static bool pending=false,done=false;
 if(pending||done)return true;++tick;
 if(tick==1){
  NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
  GotoLobby();while(popUpCnt>0)ClosePopUp();LoadoutSetOpen(false);
  if(DebugControlsOpen())DebugControlsToggle();
  robin.castle=18;robin.castleProgress={};robin.castleProgress.version=3;robin.castleProgress.owned=(1u<<19)-1;
  robin.gold=1000000;CastleProgressEnsure();cocos2d::Director::getInstance()->setDisplayStats(false);
  for(int c=0;c<19;++c)CastleMenuModel::Turret(robin.castleProgress,c)=(unsigned char)(c%6);
 }
 if(tick==20){touchFunc(TOUCH_FUNC_POPUP_CASTLEMENU);PlayKey(PLAYER);systemKey=0;}
 if(tick==25)CastleReviewTrace(MergeRouletteTurretProfileReview()?"PASS selected turret profile for battle lobby debug and siege":"FAIL selected turret profile");
 if(tick<30)return true;
 const int phase=(tick-30)%5,c=view/2;const bool focus=(view%2)!=0;
 if(phase==0){CastleMenuTurretReviewPosition(c,focus);if(!focus)CastleReviewTrace(CastleMenuRatioScrollReview()?"PASS castle drag bounds footer and fixed header":"FAIL castle drag bounds");}
 if(phase==3){
  char file[80];snprintf(file,sizeof(file),"turret-menu-%02d-%s.png",c+1,focus?"upgrade":"castle");pending=true;
  cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS turret progression menu capture":"FAIL turret menu capture");},std::string(path)+file);
 }
 if(phase==4&&++view==38){done=true;CastleReviewTrace("DONE turret progression menu review");}
 return true;
}

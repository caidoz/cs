void CastleMenuInteriorPartsReviewPosition(int c,int row);
static bool CastleInteriorPartsReview(const char* path){
 if(CastleTurretProgressionReview(path))return true;
 if(!getenv("CS_CASTLE_INTERIOR_PARTS_REVIEW"))return false;
 static int tick=0,c=0,row=0;static bool pending=false,done=false;
 if(pending||done)return true;
 ++tick;
 if(tick==1){
  NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
  GotoLobby();while(popUpCnt>0)ClosePopUp();LoadoutSetOpen(false);
  robin.castle=18;robin.castleProgress={};robin.castleProgress.version=3;robin.castleProgress.owned=(1u<<19)-1;robin.gold=1000000;CastleProgressEnsure();
  cocos2d::Director::getInstance()->setDisplayStats(false);
 }
 if(tick==20){touchFunc(TOUCH_FUNC_POPUP_CASTLEMENU);PlayKey(PLAYER);systemKey=0;}
 if(tick==25){
  bool valid=true;int active=0;
  for(int part=0;part<CastleInteriorParts::Count;++part){const int image=CastleInteriorParts::ImageIndex(part);
   if(CastleInteriorParts::Parts[part].structure)valid=valid&&image<0;
   else{++active;valid=valid&&image>=0&&CastleInteriorParts::PartIndex(image)==part;}}
  CastleReviewTrace(valid&&active==192?"PASS every room retains its image and retired structures cannot load":"FAIL room image remapping");
 }
 if(tick<30)return true;
 const int phase=(tick-30)%5,rows=CastleInteriorParts::Size(c)-1;
 if(phase==0)CastleMenuInteriorPartsReviewPosition(c,row);
 if(phase==3&&(row==0||row==rows-1)){
  pending=true;char file[80];snprintf(file,sizeof(file),"parts-%02d-row-%02d.png",c+1,row);
  cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS interior parts capture":"FAIL interior parts capture");},std::string(path)+file);
 }
 if(phase==4){
  ++row;if(row==rows){row=0;++c;}
  if(c==19){done=true;CastleReviewTrace("DONE castle interior parts review");}
 }
 return true;
}

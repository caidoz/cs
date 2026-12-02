// Isolated native review of nineteen-stage growth and natural-size scrolling.
static bool CastleGrowthReview(const char* path){
 if(!getenv("CS_CASTLE_GROWTH_REVIEW"))return false;
 static int tick=0;static bool pending=false;if(pending)return true;++tick;
 if(tick==1){NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt>0)ClosePopUp();LoadoutSetOpen(false);robin.castle=0;robin.castleProgress={};robin.castleProgress.version=3;robin.castleProgress.owned=1;robin.gold=1000000;}
 if(tick==20){CastleReviewClick(TOUCH_FUNC_POPUP_CASTLEMENU);PlayKey(PLAYER);systemKey=0;}
 if(tick==30||tick==160){bool expand=false;for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==TOUCH_FUNC_CASTLE_NEW_SELECT)expand=true;CastleReviewTrace(!expand?"PASS unavailable expansion button is absent":"FAIL unavailable expansion button visible");}
 if(tick==35)CastleMenuTurretReviewPosition(0,true);
 if(tick==36||tick==39){
  bool found=false;
  for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==TOUCH_FUNC_CASTLE_NEW_UPGRADE){
   found=true;const int x=touchRect[i][0]+touchRect[i][2]/2,y=touchRect[i][1]-touchRect[i][3]/2;
   CastleMenuTouch(0,91,x,y);
   CastleReviewTrace(!CastleMenuBlockPending(-1)?"PASS turret pointer down does not activate":"FAIL turret activated before release");
   if(tick==36)CastleMenuTouch(1,91,x,y+32);
   CastleMenuTouch(2,91,x,y+(tick==36?32:0));
   CastleReviewTrace(CastleMenuBlockPending(-1)==(tick==39)?"PASS release distinguishes scrolling from turret tap":"FAIL turret gesture");
   CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CANCEL);break;
  }
  if(!found)CastleReviewTrace("FAIL turret gesture hit missing");
 }
 if(tick==38)CastleMenuTurretReviewPosition(0,true);
 if(tick==40)CastleMenuTurretReviewPosition(0,false);
 if(tick==43)CastleMenuInteriorPartsReviewPosition(0,0);
 if(tick==45){CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_NEXT);CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_NEXT);CastleReviewTrace(CastleMenuGrowthBrowse()==1&&robin.castle==0?"PASS browse limited to current and next castle":"FAIL stage browsing");}
 if(tick==80)CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_BUY);
 if(tick==100){const auto before=robin.gold;CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);CastleReviewTrace(robin.castle==0&&robin.gold==before?"PASS incomplete rooms block expansion without charging":"FAIL incomplete expansion");CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_PREV);}
 if(tick==120){for(int r=0;r<CastleMenuModel::ActualRoomCount(0);++r)CastleMenuModel::ActualRoomSlot(robin.castleProgress,r)=5;CastleMenuModel::Turret(robin.castleProgress,0)=5;robin.mergeStageCleared=0;CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_SELECT);CastleReviewTrace(CastleMenuGrowthPending()?"PASS growth confirmation without stage clear":"FAIL growth confirmation");}
 if(tick==140){const long long gold=robin.gold;CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);CastleReviewTrace(robin.castle==1&&robin.gold==gold-CastleMenuModel::GoldPrice(1)?"PASS upgrade advances current castle once":"FAIL growth transaction");const long long after=robin.gold;CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);CastleReviewTrace(robin.gold==after?"PASS repeated confirmation cannot charge twice":"FAIL duplicate charge");}
 if(tick==145){CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_PREV);CastleReviewTrace(CastleMenuGrowthBrowse()==1?"PASS previous castle cannot be revisited":"FAIL previous castle browsing");CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_NEXT);}
 if(tick==155){CastleMenuTurretReviewPosition(18,false);robin.castle=18;robin.castleProgress.owned=(1u<<19)-1;CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_SELECT);CastleReviewTrace(!CastleMenuGrowthPending()?"PASS final castle has no expansion":"FAIL final castle expansion");}
 if(tick==170)CastleReviewTrace("DONE castle growth review");
 const char* shot=tick==30?"castle-first.png":tick==37?"castle-turret-upgrade.png":tick==42?"castle-wheel-motion.png":tick==44?"castle-room-upgrade.png":tick==70?"castle-last-top.png":tick==90?"castle-last-scroll.png":tick==110?"castle-interiors.png":tick==130?"castle-growth-confirm.png":tick==150?"castle-next-after-expansion.png":tick==160?"castle-terminal.png":nullptr;
 if(shot){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS growth capture":"FAIL growth capture");},std::string(path)+shot);}
 return true;
}

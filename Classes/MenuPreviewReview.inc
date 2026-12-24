// Interactive native review profile. This path cannot target a live/continuous account.
static bool MenuPreviewNativeReview(const char* path){
 if(!getenv("CS_MENU_PREVIEW_INTERACTIVE"))return false;
 const char* account=getenv("CS_QA_ACCOUNT_PATH");
 if(!getenv("CS_DEBUG_LOCAL_SAVE")||!account||std::string(account).find("menu-preview-account")==std::string::npos)return true;
 static bool prepared=false;
 if(prepared)return true;
 prepared=true;NewGame();robin.nickname="UI REVIEW";robin.railStory=18;robin.mergeStageCleared=1;
 robin.demoSeen[DEMO_TUTORIAL_END]=true;robin.heroUnlockSeen=6;CastleTutorialLoad(CastleTutorial::Done);
 robin.gold=100000;robin.coin=2000;robin.hammer=100;
 GrantHeroFragments(DIANA,100,false);GrantHeroFragments(MAXX,100,false);
 for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type==ITEM_CREW)robin.inven[n]=ITEM{}; // One prepared instance per identity.
 for(int c=0;c<gTotalCrew;++c){ITEM item={};item.type=ITEM_CREW;item.detail=c;item.lv=1;item.count=c%3?1:12;item.id=871000+c;robin.inven[100+c]=item;}
 for(int n=0;n<36;++n){ITEM item;MakeItem(&item,ITEM_SWORD+n%3,1,GRADE_NORMAL,n%35,0);item.count=1;item.id=872000+n;robin.inven[20+n]=item;}
 GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
 if(DebugControlsOpen())DebugControlsToggle();
 cocos2d::Director::getInstance()->setDisplayStats(false);mustRefresh=true;
 CastleReviewTrace("INFO prepared interactive menu review profile; isolated invented stock, no natural acquisition or live purchases");
 return true;
}

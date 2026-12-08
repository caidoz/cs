bool MergeRouletteLiveOpsReview(const char* path){
 if(!std::getenv("CS_LOBBY_LIVEOPS_REVIEW"))return false;
 using namespace LiveOpsUi;static int tick=0,sample=0;static bool pending=false,done=false;
 if(pending||done)return true;++tick;
 const auto trace=[path](const char* text){FILE* f=fopen((std::string(path)+"phases.log").c_str(),"a");if(f){fprintf(f,"%s\n",text);fclose(f);}};
 const auto tap=[](const Box& b){MergeRouletteTouch(0,977,b.x+b.w/2,b.y-b.h/2);MergeRouletteTouch(2,977,b.x+b.w/2,b.y-b.h/2);};
 if(tick==1){NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);if(DebugControlsOpen())DebugControlsToggle();active=false;titleLobbyClock=-1;resumePromptChecked=true;resumePromptOpen=entryChoiceOpen=false;cocos2d::Director::getInstance()->setDisplayStats(false);}
 if(tick==20){
  trace(NetDailySupplySelfTest()?"PASS monthly claim days survive save reload and legacy saves start unclaimed":"FAIL monthly save protocol");
  bool painted=true;
  for(const char* name:{"res/lobby-event-icons.png","res/lobby-package-icons.png"}){
   const auto full=cocos2d::FileUtils::getInstance()->fullPathForFilename(name);
   auto* texture=cocos2d::Director::getInstance()->getTextureCache()->getTextureForKey(full);
   painted=painted&&texture&&texture->getContentSizeInPixels().width==384&&texture->getContentSizeInPixels().height==192;
  }
  trace(painted?"PASS both lobby rails render painted 64px atlases":"FAIL missing painted lobby rail");
 }
 if(tick<30)return true;
 const int phase=(tick-30)%6;
 const int total=LobbyLiveOps::Count(0)+LobbyLiveOps::Count(1);
 if(sample<total){const int c=sample>=LobbyLiveOps::Count(0),i=c?sample-LobbyLiveOps::Count(0):sample;
  if(phase==0){column=c;selected=-1;first[c]=std::min(i,LobbyLiveOps::Count(c)-Slots());const Box b=LiveOpsUi::Tile(c,i-first[c]);tap(b);trace(selected==i?"PASS liveops icon opens correct detail":"FAIL liveops icon");}
  if(phase==3){char file[80];std::snprintf(file,sizeof(file),"liveops-%02d.png",sample);pending=true;cocos2d::utils::captureScreen([](bool,const std::string&){pending=false;},std::string(path)+file);}
  if(phase==5){tap(Close());trace(selected<0?"PASS liveops modal closes":"FAIL liveops close");
   tap(LiveOpsUi::Tile(c,i-first[c]));const auto route=c?LobbyLiveOps::Shop:LobbyLiveOps::At(c,i).route;
   if(c&&(i==3||i==4)){
    const long long gold=robin.gold,energy=robin.heart;const bool claimed=ShopMonthlyClaim();
    trace((i==3?claimed&&robin.gold==gold+300&&robin.heart==energy+5:!claimed)&&!ShopMonthlyClaim()?"PASS monthly free supply cannot be claimed twice":"FAIL monthly claim");
    const long long gems=robin.coin;robin.growthPassTs=MC_knlCurrentTimeStamp()+86400;
    if(i==3)trace(ShopMonthlyClaim()&&robin.coin==gems+300&&robin.gold==gold+1000&&!ShopMonthlyClaim()?"PASS pass bought after free supply grants only premium topup":"FAIL monthly topup");
    Navigate();
   }else tap(Go());
   trace(selected<0&&(route==LobbyLiveOps::Expedition?entryChoiceOpen:popUpCnt>0)?"PASS liveops related menu navigation":"FAIL liveops navigation");
   entryChoiceOpen=false;while(popUpCnt)ClosePopUp();GotoLobby();titleLobbyClock=-1;++sample;}
 }else if(sample==total){
  first[0]=first[1]=0;const Box b=LiveOpsUi::Tile(0,0);const float x=b.x+b.w/2,y=b.y-b.h/2;
  const float camera=portraitCameraY,reveal=starterInteriorReveal;
  MergeRouletteTouch(0,977,x,y);MergeRouletteTouch(1,977,x,y+216*DX/640.f);MergeRouletteTouch(2,977,x,y+216*DX/640.f);
  trace(first[0]==2&&selected<0&&portraitCameraY==camera&&starterInteriorReveal==reveal?"PASS liveops swipe isolated from castle and click":"FAIL liveops swipe");
  MergeRouletteTouch(0,977,x,y);MergeRouletteTouch(3,977,x,y);trace(selected<0?"PASS cancelled liveops gesture":"FAIL cancelled gesture");
  for(int c=0;c<2;++c){first[c]=0;const Box r=Rail(c);const float px=r.x+r.w*.75f,py=r.y-10*DX/640.f;
   MergeRouletteTouch(0,977,px,py);MergeRouletteTouch(2,977,px,py);
   trace(first[c]==Slots()?"PASS independent rail page button":"FAIL rail page button");}
  const Box pvp=lobbyPvp(layout());trace(!Rail(1).has(pvp.x+pvp.w/2,pvp.y-pvp.h/2)?"PASS rail clears PVP input":"FAIL rail covers PVP");
  first[0]=first[1]=0;++sample;
 }else if(sample==total+1){pending=true;cocos2d::utils::captureScreen([](bool,const std::string&){pending=false;},std::string(path)+"lobby-icons.png");++sample;}
 else if(sample==total+2){column=1;selected=3;robin.growthPassTs=robin.heartPassTs=0;for(int i=0;i<3;++i)robin.dailySupplyClaimDay[i]=0;++sample;}
 else if(sample==total+3){
  bool found=false;const long long gold=robin.gold,energy=robin.heart;
  for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==TOUCH_FUNC_SHOP_MONTHLY_CLAIM){tap({touchRect[i][0],touchRect[i][1],touchRect[i][2],touchRect[i][3]});found=true;break;}
  trace(found&&robin.gold==gold+300&&robin.heart==energy+5&&!ShopMonthlyClaim()?"PASS native monthly popup claim button grants exactly once":"FAIL native monthly touch");++sample;
 }
 else if(sample==total+4){Navigate();scY[MENU_SHOP]=(int)(274*DX/640.f);++sample;}
 else if(sample==total+5){pending=true;cocos2d::utils::captureScreen([](bool,const std::string&){pending=false;},std::string(path)+"monthly-shop.png");++sample;}
 else{trace("DONE lobby liveops review");done=true;}
 return true;
}

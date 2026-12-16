// Local screenshot fixture using actual title/lobby/battle renderers.
void TitlePhoneViewportDraw();
bool PhoneViewportCaptureDraw(){
#ifdef GAMEDEBUG
 const char* directory=getenv("CS_PHONE_CAPTURE_PATH");
 if(!directory||!getenv("CS_QA_ACCOUNT_PATH")||!getenv("CS_DEBUG_LOCAL_SAVE"))return false;
 static int scene=0,hold=0;static bool initialized=false,pending=false,done=false;
 if(!initialized&&drawHandle==MD_LOGO){
  cocos2d::Director::getInstance()->setDisplayStats(false);
  static bool splashCaptured=false;
  if(frame>=35&&!splashCaptured){splashCaptured=true;
   cocos2d::utils::captureScreen([](bool ok,const std::string& path){std::ofstream out(std::string(getenv("CS_PHONE_CAPTURE_PATH"))+"capture.log",std::ios::app);out<<(ok?"PASS ":"FAIL ")<<path<<'\n';},std::string(directory)+"bigpixel.png");
  }
  return false;
 }
 if(done)return true;
 if(!initialized){
  initialized=true;NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;
  CastleTutorialLoad(CastleTutorial::Done);while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  robin.gold=2207;robin.coin=50;robin.heart=30;robin.castle=gMobileCastleVisual=getenv("CS_PHONE_MAX_CASTLE")?18:0;
  if(getenv("CS_PHONE_MAX_CASTLE"))robin.castleProgress.owned=(1u<<19)-1;
  review=true;active=false;configure();titleEntranceClock=3;titleLobbyClock=-1;lobbyDepartureAge=-1;
  entryChoiceOpen=resumePromptOpen=quitPromptOpen=false;resumePromptChecked=true;
  cocos2d::Director::getInstance()->setDisplayStats(false);
 }
 if(hold==0){
  if(scene==0){active=false;drawHandle=MD_TITLE;keyHandle=MK_TITLE;curMenu=MENU_LOGIN;}
  if(scene==1){active=false;GotoLobby();titleLobbyClock=-1;lobbyDepartureAge=-1;entryChoiceOpen=resumePromptOpen=false;resumePromptChecked=true;}
  if(scene==2){
   active=false;drawHandle=MD_TITLE;MergeRouletteBegin(false);
   if(getenv("CS_PHONE_MAX_CASTLE")){run.stage=18;run.setShape(BattleShape(18,0));}
   run.choosing=false;run.board.clear();run.tray.clear();run.battleEnergy=heartDisplay=5;
   pendingPass=false;refillPending=false;run.spinPending=false;partySortieAge=heroSortieAge=-1;
   entryElapsed=introElapsed=startEventElapsed=-1;animation=0;automaticMerge=AutomaticMerge();
   run.enemyHp=run.enemyMax=800;run.lives=run.maxLives=stats.heroHealth;
   // Prepared review board; not a claim of naturally acquired companions.
   for(int i=0;i<3;++i){Block b;b.family=i==0?Sword:i-1;b.level=1;b.x=i;b.y=0;
    if(i)b.crew=MergeTrees::CrewAt(i-1,1,0);
    else{const ITEM& worn=robin.charData[0].equip[EQUIP_WEAPON];b.ownedId=worn.id;b.ownedDetail=worn.detail;b.ownedGrade=worn.grade;b.ownedW=1;b.ownedH=2;}
    if(run.fits(b))run.board.push_back(b);reelSymbols[i]=b;
   }
   hasReelSymbols=true;heroHealthDisplay.set(run.lives);enemyHealthDisplay.set(run.enemyHp);
  }
 }
 if(scene==0)TitlePhoneViewportDraw();
 else if(scene==1)MergeRouletteLobbySceneDraw();
 else MergeRouletteDraw();
 mustRefresh=true;++frame;
 if(pending)return true;
 // Exercise real Core pointer callbacks against every owned capacity. This is
 // an isolated screenshot fixture; restore its board before taking evidence.
 if(scene==2&&AdaptiveUi::enabled()&&getenv("CS_GRID_PROJECTION_REVIEW")){
  static Run before;static int sequence=0;
  auto check=[&](bool ok,const char* name){std::ofstream out(std::string(directory)+"grid-input.log",std::ios::app);out<<(ok?"PASS ":"FAIL ")<<name<<" capacity="<<portraitGridCapacity()<<'\n';};
  auto drag=[&](int fromX,int fromY,int toX,int toY){
   Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
   if(!core){check(false,"Core missing");return;}
   const Layout l=layout();const Box from=gridBox(fromX,fromY,1,1,l),to=gridBox(toX,toY,1,1,l);
   const float offset=AdaptiveUi::state().layout.controlsX;
   auto event=[&](int phase,float x,float y){cocos2d::Touch touch;touch.setTouchInfo(978,x+offset,DY-y);if(phase==0)core->onTouchBegan(&touch,nullptr);else if(phase==1)core->onTouchMoved(&touch,nullptr);else core->onTouchEnded(&touch,nullptr);};
   const float x=from.x+from.w*.5f,y=from.y-from.h*.5f,tx=to.x+to.w*.5f,ty=to.y-to.h*.5f;
   event(0,x,y);event(1,(x+tx)*.5f,(y+ty)*.5f);event(1,tx,ty);event(2,tx,ty);
  };
  if(hold==50){before=run;sequence=run.mergeSeq;}
  if(hold>=50&&hold<90){
   const int stage=(hold-50)/8,step=(hold-50)%8;
   if(step==0){run.setShape(BattleShape(18,stage));run.board.clear();run.tray.clear();
    for(int i=0;i<2;++i){Block b;b.family=Sword;b.level=1;b.x=i*2;b.y=i*2;b.ownedW=1;b.ownedH=2;b.rot=(stage%2)!=0;run.board.push_back(b);}
    run.choosing=run.attacking=run.lost=false;animation=0;automaticMerge=AutomaticMerge();picked=finger=-1;
   }
   const int destination=run.shape.width-(stage%2?2:1);
   if(step==1)drag(0,0,destination,0);
   if(step==3)check(run.board.size()==2&&run.board.back().x==destination&&run.board.back().y==0,"Core drag preserves canonical cell");
   if(step==4)drag(destination,0,2,2);
   if(step==6)check(run.board.size()==1&&run.board[0].level==2,"Core drop merges the visible target");
  }
  if(hold==94){run=before;run.mergeSeq=sequence;mergeSeenSeq=sequence;mergeFlash=0;picked=finger=-1;messageTime=0;automaticMerge=AutomaticMerge();}
 }
 if(scene==2&&getenv("CS_PHONE_MAX_CASTLE")){
  if(hold==100)cocos2d::utils::captureScreen([](bool,const std::string&){},std::string(directory)+"battle-4x4.png");
  if(hold==120)run.setShape(BattleShape(18,4));
 }
 if(scene==2&&hold==150&&getenv("CS_ADAPTIVE_HORIZONTAL_FOLD")){
  const auto l=layout();const auto& a=AdaptiveUi::state().layout;
  std::ofstream out(std::string(directory)+"tabletop-checks.log");
  const bool fits=AdaptiveUi::tabletop()&&l.board.y<=a.controlsHeight&&l.slot.y<=a.controlsHeight&&l.heart.y<=a.controlsHeight&&l.cannon.y<=a.controlsHeight&&l.attack.y<=a.controlsHeight&&l.spin.y<=a.controlsHeight;
  out<<(fits?"PASS ":"FAIL ")<<"all combat controls below horizontal fold; canonical grid="<<run.shape.width<<"x"<<run.shape.height<<"\n";
  out<<"INFO Windows injected posture, not Android physical-device certification\n";
 }
#if CC_TARGET_PLATFORM == CC_PLATFORM_WIN32
 if(scene==2&&getenv("CS_ADAPTIVE_HORIZONTAL_FOLD")){
  static std::string beforeFold,foldValue;static long long goldBefore=0;
  if(hold==151){
   beforeFold=run.encode();goldBefore=robin.gold;foldValue=getenv("CS_ADAPTIVE_HORIZONTAL_FOLD");
   const auto l=layout();Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
   if(core){cocos2d::Touch touch;touch.setTouchInfo(979,l.spin.x+l.spin.w*.5f,DY-l.spin.y+l.spin.h*.5f);core->onTouchBegan(&touch,nullptr);}
   _putenv_s("CS_ADAPTIVE_HORIZONTAL_FOLD","0");
  }
  if(hold==160){std::ofstream out(std::string(directory)+"tabletop-checks.log",std::ios::app);out<<(!AdaptiveUi::state().layout.horizontalFold&&run.encode()==beforeFold&&robin.gold==goldBefore?"PASS ":"FAIL ")<<"unfold cancels held control without spending or changing battle\n";_putenv_s("CS_ADAPTIVE_HORIZONTAL_FOLD",foldValue.c_str());}
  if(hold==175){std::ofstream out(std::string(directory)+"tabletop-checks.log",std::ios::app);out<<(AdaptiveUi::state().layout.horizontalFold&&run.encode()==beforeFold&&robin.gold==goldBefore?"PASS ":"FAIL ")<<"refold restores lower controls with the same battle\n";}
 }
#endif

 const int captureAt=scene==2?200:40;
 if(++hold==captureAt){
  static const char* names[]={"title","lobby","battle"};pending=true;
  {
   std::ofstream audit(std::string(directory)+names[scene]+"-touch.json");
   const float dp=AdaptiveUi::state().dpPerLogical;
   audit<<"{\"scope\":\"Native desktop coordinates; density-aware model, not physical-device certification\",\"dpPerLogical\":"<<dp<<",\"targets\":[";
   bool comma=false;const auto target=[&](const char* name,int command,float x,float top,float w,float h){if(comma)audit<<',';comma=true;audit<<"{\"name\":\""<<name<<"\",\"command\":"<<command<<",\"x\":"<<x<<",\"top\":"<<top<<",\"w\":"<<w<<",\"h\":"<<h<<",\"widthDp\":"<<w*dp<<",\"heightDp\":"<<h*dp<<'}';};
   for(int i=0;i<touchIndex;++i)target("registered",touchRect[i][4],touchRect[i][0],touchRect[i][1],touchRect[i][2],touchRect[i][3]);
   if(scene==1){const auto l=layout();const auto manual=[&](const char* name,const Box& b){target(name,0,b.x,b.y,b.w,b.h);};
    manual("battle-start",lobbyStart(l));manual("castle-supply",lobbyUtilityBox(l,0));manual("supply-expedition",lobbyUtilityBox(l,1));manual("social",lobbySocial(l));manual("siege",lobbyPvp(l));manual("boss-raid",BossRaidScene::lobbyBox());
    for(int c=0;c<2;++c)for(int n=0;n<LiveOpsUi::Slots();++n)manual("event-package",LiveOpsUi::Tile(c,n));
   }
   if(scene==2){const auto l=layout();const auto manual=[&](const char* name,const Box& b){target(name,0,b.x,b.y,b.w,b.h);};manual("cannon",l.cannon);manual("formation-attack",l.attack);manual("roulette",l.spin);manual("pause",l.exit);manual("swap-controls",{(int)AdaptiveUi::state().layout.worldX+16,(int)AdaptiveUi::state().layout.height-16,160,AdaptiveUi::switchHeight()});}
   audit<<"]}";
  }

  cocos2d::utils::captureScreen([](bool ok,const std::string& path){pending=false;std::ofstream out(std::string(getenv("CS_PHONE_CAPTURE_PATH"))+"capture.log",std::ios::app);out<<(ok?"PASS ":"FAIL ")<<path<<'\n';},std::string(directory)+names[scene]+".png");
 }
 if(hold>captureAt){hold=0;if(++scene==3){done=true;std::ofstream out(std::string(directory)+"capture.log",std::ios::app);out<<"DONE phone viewport captures\n";}}
 return true;
#else
 return false;
#endif
}

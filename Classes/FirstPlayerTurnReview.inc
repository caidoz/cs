static bool FirstPlayerTurnReviewCapture(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_FIRST_PLAYER_TURN_REVIEW")||drawHandle==MD_LOGO)return false;
 static int phase=0;static bool initialized=false,pending=false,done=false;static long long energy=0,gold=0,gems=0;
 static std::string idleRun,idleAssets;
 const auto trace=[&](const std::string& line){std::ofstream f(std::string(path)+"first-turn.log",std::ios::app);f<<line<<'\n';};
 const auto check=[&](bool ok,const char* label){trace(std::string(ok?"PASS ":"FAIL ")+label);if(!ok)done=true;return ok;};
 const auto tap=[](const Box& b){Core* core=nullptr;for(auto* n:curScene->getChildren())if((core=dynamic_cast<Core*>(n)))break;if(!core)return;
  cocos2d::Touch t;t.setTouchInfo(989,b.x+b.w*.5f,DY-b.y+b.h*.5f);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);};
 const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([saved=std::string(path)](bool ok,const std::string&){pending=false;if(!ok){done=true;std::ofstream f(saved+"first-turn.log",std::ios::app);f<<"FAIL native turn capture\n";}},std::string(path)+name+".png");};
 if(done||pending)return false;
 if(!initialized){
  initialized=true;NewGame();robin.nickname="FirstTurnReview";robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;robin.heroUnlockSeen=6;
  CastleTutorialLoad(CastleTutorial::Done);gCastleTutorialHints|=CastleTutorial::HintCrewMenu;
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  StartupEventPopup::account=gNetUserId;StartupEventPopup::prepared=true;
  review=false;active=false;titleCampOnly=false;lobbyDepartureAge=-1;entryChoiceOpen=resumePromptOpen=quitPromptOpen=false;resumePromptChecked=true;
  titleLobbyClock=lobbyUiEntryClock=-1;energy=robin.heart;gold=robin.gold;gems=robin.coin;
  cocos2d::Director::getInstance()->setDisplayStats(false);return false;
 }
 if(phase==0){tap(lobbyStart(layout()));phase=1;return false;}
 if(phase==1){
  if(SupplyScene::open&&lobbyUiExitClock<0)for(const auto& target:SupplyScene::targets)if(target.command==2){tap(target.box);phase=2;break;}
  return false;
 }
 const bool visible=active&&!entering()&&!introActive()&&!startEventActive()&&!waveTransition.active()&&!bossArrivalVisible()&&!RewardPopup::open()&&combatTurnText.visible()&&combatTurnText.age>=CombatText::Enter+.08f;
 if(phase==2&&visible&&combatTurnText.side==0){
  if(!check(!enemyTurn.started&&!run.attacking&&robin.heart==energy-5&&robin.gold==gold&&robin.coin==gems,"first player banner appears before any combat input with normal admission only"))return false;
  idleRun=run.encode();idleAssets=QAAccountSnapshot();capture("01-first-player-before-input");phase=3;return false;
 }
 if(phase==3&&!combatTurnText.visible()){
  if(!check(run.encode()==idleRun&&QAAccountSnapshot()==idleAssets,"initial turn announcement expires without altering combat or owned assets"))return false;
  tap(layout().spin);trace("OBS real Core spin after the first player announcement");phase=4;return false;
 }
 if(phase==4&&visible&&combatTurnText.side==1){capture("02-enemy-after-spin");trace("PASS actual spin still announces enemy turn");phase=5;return false;}
 if(phase==5&&visible&&combatTurnText.side==0){capture("03-player-after-enemy");trace("PASS actual enemy action still returns to player announcement");phase=6;return false;}
 if(phase==6){
  if(!check(robin.heart==energy-5&&robin.gold==gold&&robin.coin==gems,"turn captions add no energy charge or rewards"))return false;
  MergeRouletteSuspend();NetSuspend();
  if(!check(robin.mergeRouletteRun[0]!=0,"native paid encounter suspends at its existing save boundary"))return false;
  trace("DONE first player turn review");done=true;
 }
 return false;
#else
 (void)path;return false;
#endif
}

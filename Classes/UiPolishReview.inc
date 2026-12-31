#ifdef GAMEDEBUG
// Disposable local account: native render/input checks only, never a live campaign.
static bool UiPolishNativeReview(const char* directory){
 if(!getenv("CS_UI_POLISH_REVIEW"))return false;
 if(drawHandle==MD_LOGO)return false;
 static bool initialized=false,pending=false,done=false;
 static int tick=0,menu=0,step=0,events=0;
 static std::string assets;static long long energy=0;static int quote=0;
 const auto trace=[&](const std::string& text){std::ofstream f(std::string(directory)+"interaction.log",std::ios::app);f<<text<<'\n';};
 const auto check=[&](bool ok,const char* text){trace(std::string(ok?"PASS ":"FAIL ")+text);if(!ok)done=true;return ok;};
 if(done||pending)return false;
 Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
 if(!core)return false;
 const auto point=[&](float x,float y){cocos2d::Touch touch;touch.setTouchInfo(987,x,DY-y);const auto before=robin.heart;core->onTouchBegan(&touch,nullptr);const auto down=robin.heart;core->onTouchEnded(&touch,nullptr);trace("INPUT energy before="+std::to_string(before)+" down="+std::to_string(down)+" up="+std::to_string(robin.heart));events+=2;};
 const auto tap=[&](int command){int found=-1;for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==command&&(found<0||touchRect[i][1]<touchRect[found][1]))found=i;if(found<0)return false;const auto& r=touchRect[found];point(r[0]+r[2]*.5f,r[1]-r[3]*.5f);return true;};
 const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([](bool,const std::string&){pending=false;},std::string(directory)+name+".png");};
 if(!initialized){
  initialized=true;NewGame();robin.nickname="UiPolishReview";robin.railStory=18;robin.mergeStageCleared=1;robin.heroUnlockSeen=6;robin.demoSeen[DEMO_TUTORIAL_END]=true;
  CastleTutorialLoad(CastleTutorial::Done);gCastleTutorialHints|=CastleTutorial::HintCrewMenu|CastleTutorial::HintCrewSkill;
  if(getenv("CS_HERO_UNLOCK_STATUS_REVIEW")){
   HeroFragmentsEnsure();robin.heroFragments[DIANA]=30;robin.heroFragments[MAXX]=0;
   robin.charData[ROBIN].exps=(int)NextExp(6);
  }
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);StartupEventPopup::account=gNetUserId;StartupEventPopup::prepared=true;
  review=false;active=false;titleLobbyClock=lobbyUiEntryClock=-1;lobbyDepartureAge=-1;entryChoiceOpen=resumePromptOpen=quitPromptOpen=false;resumePromptChecked=true;
  cocos2d::Director::getInstance()->setDisplayStats(false);trace("INFO isolated starter account; actual Core callbacks; no funding, live-account changes or receipt retiming");return false;
 }
 if(++tick<45)return false;
 const int commands[]={TOUCH_FUNC_SHOP,TOUCH_FUNC_COLLECTIONS,TOUCH_FUNC_POPUP_CREWLIST,TOUCH_FUNC_POPUP_CASTLEMENU};
 if(menu<4){
  if(step==0){
   if(!check(tap(commands[menu]),"lobby navigation accepts actual Core down/up"))return false;
  }
  if(step==14){
   if(!check(popUpCnt>0&&!MergeRouletteLobbyDockVisible(),"full-screen menu opens and hides lobby dock"))return false;
   if(menu==0)assets=QAAccountSnapshot();
   if(!check(assets==QAAccountSnapshot(),"menu inspection preserves account assets"))return false;
   capture((std::string("menu-")+std::to_string(menu)).c_str());
  }
  if(step==26)if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"menu back accepts actual Core input"))return false;
  if(step==40){
   if(!check(popUpCnt==0&&MergeRouletteLobbyDockVisible(),"back restores lobby and live navigation"))return false;
   ++menu;step=0;return false;
  }
  ++step;return false;
 }
 if(step==0){
  if(lobbyUiEntryClock>=0||titleLobbyClock>=0||lobbyUiExitClock>=0)return false;
  const auto l=layout();const Box a=lobbyStart(l),v=CastleVault::box(),e=lobbyUtilityBox(l,1),nav=lobbyBottomNav();
  bool valid=a.w==(int)(400*l.scale)&&a.h==(int)(72*l.scale)&&v.w==e.w&&v.h==e.h&&v.y==e.y;
  valid=valid&&v.x+v.w<e.x&&v.y-v.h>a.y&&a.y-a.h>nav.y;
  int found=0;for(const auto& b:UiAction::inputBounds())if((b.slot.x==a.x&&b.slot.top==a.y)||(b.slot.x==v.x&&b.slot.top==v.y)||(b.slot.x==e.x&&b.slot.top==e.y)){
   valid=valid&&b.slot.x==b.face.x&&b.slot.top==b.face.top&&b.slot.w==b.face.w&&b.slot.h==b.face.h;++found;
  }
  if(!check(valid&&found>=3,"inline lobby faces retain exact nonoverlapping touch bounds"))return false;
  energy=robin.heart;quote=EarlyBattleEntryCost();point(a.x+a.w*.5f,a.y-a.h*.5f);
 }
 if(step==24){
  trace("OBS entry open="+std::to_string(SupplyScene::open)+" admitted="+std::to_string(SupplyScene::admitted)+" active="+std::to_string(active)+" energy="+std::to_string(robin.heart)+" before="+std::to_string(energy)+" quote="+std::to_string(quote)+" departure="+std::to_string(lobbyDepartureAge));
  if(!check(SupplyScene::open&&SupplyScene::admitted&&robin.heart==energy-quote,"primary action opens real preparation with the unchanged admission quote"))return false;
  capture("entry-preparation");trace("DONE UI polish native Core review events="+std::to_string(events));done=true;
 }
 ++step;return false;
}
#endif

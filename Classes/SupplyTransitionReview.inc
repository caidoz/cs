bool SupplyTransitionNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_SUPPLY_TRANSITION_REVIEW"))return false;
 static int phase=0,frames=0,captures=0;static bool pending=false,done=false;
 static long long energy=0;static int quote=0,entrySpins=0;static unsigned entryRng=0;static float lastGround=0,maxStep=0;
 static Layout prepared={};static std::string board;
 static int setupStock[2]={-1,-1};
 const auto trace=[&](const std::string& s){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<s<<'\n';};
 const auto check=[&](bool ok,const char* s){trace(std::string(ok?"PASS ":"FAIL ")+s);if(!ok)done=true;return ok;};
 const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([](bool,const std::string&){pending=false;},std::string(path)+name+".png");};
 const auto tap=[&](const Box& b){
  Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
  if(!core)return;
  const auto point=cocos2d::Director::getInstance()->convertToUI({b.x+b.w*.5f,b.y-b.h*.5f});
  cocos2d::Touch touch;touch.setTouchInfo(986,point.x,point.y);core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);
 };
 if(done||pending)return true;
 if(!phase){
  NewGame();robin.nickname="SupplyTransitionReview";robin.heroUnlockSeen=6;robin.railStory=RailStoryModel::Complete;robin.demoSeen[DEMO_TUTORIAL_END]=true;robin.mergeStageCleared=1;
  CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  if(getenv("CS_SETUP_REELS_REVIEW"))for(int i=0;i<2;++i){
   int slot=0;while(slot<GetMaxInven()&&robin.inven[slot].type!=EMPTY)++slot;
   if(!check(slot<GetMaxInven(),"isolated support fixture has an actual inventory slot"))return true;
   setupStock[i]=slot;auto& item=robin.inven[slot];MakeItem(&item,ownedGearTypes[(i?Gloves:Armor)-Sword],1,GRADE_NORMAL,0,0);item.count=1;item.id=720100+i;
  }
  titleLobbyClock=lobbyUiEntryClock=-1;resumePromptChecked=true;entryChoiceOpen=false;review=false;
  StartupEventPopup::account=gNetUserId;StartupEventPopup::prepared=true;
  phase=1;frames=0;return true;
 }
 if(phase==1){if(++frames<45)return true;capture("00-lobby");phase=2;return true;}
 if(phase==2){
  energy=robin.heart;quote=EarlyBattleEntryCost();const auto before=layout();
  tap(lobbyStart(before));
  review=false;
  trace("OBS start active="+std::to_string(active)+" supply="+std::to_string(SupplyScene::open)+" admitted="+std::to_string(SupplyScene::admitted)+" departure="+std::to_string(lobbyDepartureAge)+" energy="+std::to_string(robin.heart)+" popup="+std::to_string(popUpCnt)+" join="+std::to_string(supplyCombatAge));
  check(SupplyScene::open&&SupplyScene::admitted&&supplyDeparture&&!active&&robin.heart==energy-quote,"Core lobby start commits one admission before visual departure");
  check(std::abs(layout().ground-before.ground)<=1,"departure begins at the actual lobby ground without a layout snap");
  lastGround=(float)layout().ground;phase=3;return true;
 }
 if(phase==3){
  if(supplyDeparture){
   if(getenv("CS_SUPPLY_TRANSITION_CANCEL_REVIEW")&&lobbyDepartureAge>.25f&&!(captures&8)){
    captures|=8;MergeRouletteRaidBack();
    check(!SupplyScene::open&&!active&&!supplyDeparture&&lobbyDepartureAge<0&&robin.heart==energy-quote,"back during departure cancels only the visual transition and preserves paid entry");
    MergeRouletteLobbySceneDraw();tap(lobbyStart(layout()));review=false;
    check(SupplyScene::open&&SupplyScene::admitted&&supplyDeparture&&robin.heart==energy-quote,"reopening cancelled preparation reuses the same admission");
    lastGround=(float)layout().ground;return true;
   }
   const auto l=layout();maxStep=std::max(maxStep,std::abs(l.ground-lastGround));lastGround=(float)l.ground;
   if(lobbyDepartureAge>.4f&&!(captures&1)){captures|=1;capture("01-boarding");}
   else if(lobbyDepartureAge>2.1f&&!(captures&2)){captures|=2;capture("02-camera-travel");}
   const float clock=lobbyDepartureAge;lobbyDepartureAge=BaseCamp::duration(run.stage);
   const auto endpoint=layout();const auto hull=portraitCastleBox(endpoint);lobbyDepartureAge=clock;
   check(std::abs(endpoint.ground-supplyDepartureGround)<=1&&std::abs(hull.x-supplyDepartureHull.x)<=1&&std::abs(hull.y-supplyDepartureHull.y)<=1&&std::abs(hull.w-supplyDepartureHull.w)<=1,"boarding endpoint matches the actual preparation world geometry");
   return true;
  }
  if(SupplyScene::entryArriving()){
   if(!(captures&32)&&SupplyScene::entryClock>MergeCastleTransition::CoverEnd+.22f){
    const auto before=SupplyScene::formation.encode();const auto wallet=robin.heart;
    tap({DX-200,52,176,48});
    if(!check(SupplyScene::open&&SupplyScene::formation.encode()==before&&robin.heart==wallet,"arrival blocks premature setup input without changing formation or admission"))return true;
    captures|=32;capture("03a-preparation-arriving");
   }
   return true;
  }
  prepared=SupplyScene::sceneLayout().world;
  check(!monsterDrawn&&!enemyBodyKnown&&!run.attacking,"preparation hides enemies and active attacks");
  check(robin.heart==energy-quote&&SupplyScene::admitted&&!active,"boarding changes no paid journal ownership or entry cost");
  capture("03-preparation");phase=4;frames=0;return true;
 }
 if(phase==4){
  if(!check(!monsterDrawn&&!enemyBodyKnown&&!run.attacking,"preparation remains enemy-free while choosing supplies"))return true;
  if(getenv("CS_SETUP_REELS_REVIEW")&&frames==0){
   for(int i=0;i<2;++i){
    Block card;bool placed=false;SupplyScene::grabX=SupplyScene::grabY=0;SupplyScene::dragTurns=0;
    if(SupplyScene::itemBlock(setupStock[i],card))for(int y=0;y<SupplyScene::formation.shape.height&&!placed;++y)for(int x=0;x<SupplyScene::formation.shape.width&&!placed;++x){
     card.x=x;card.y=y;if(!SupplyScene::formation.fits(card))continue;
     const auto box=SupplyScene::cardBox(card,SupplyScene::sceneLayout().grid);
     placed=SupplyScene::drop(setupStock[i],-1,box.x+1,box.y-1);
    }
    if(!check(placed,"isolated owned support card uses real supply drop validation"))return true;
   }
  }
  if(++frames<45)return true;
  Box button={};for(const auto& t:SupplyScene::targets)if(t.command==2)button=t.box;
  if(!check(button.w>0,"preparation completion has a live native input target"))return true;
  board=SupplyScene::formation.encode();entryRng=run.rng;entrySpins=run.spins;tap(button);
  review=false;
  check(active&&!SupplyScene::open&&supplyCombatAge>=0&&!entering()&&introElapsed<0&&startEventElapsed<0,"Core completion joins combat without replaying travel or grid assembly");
  const auto l=layout();check(std::abs(l.ground-prepared.ground)<=1&&std::abs(l.board.y-prepared.board.y)<=1,"first combat frame retains preparation rail and grid positions");
  check(entryReelPreview&&animation==0&&!pendingPass,"first appearance uses its own visual reel clock without a paid spin");
  check(waveTransition.active()&&!waveTransition.incomingVisible(),"setup confirmation queues enemy materialization after the visual join");
  lastGround=(float)l.ground;capture("04-combat-handoff");phase=5;return true;
 }
 if(phase==5){
  const auto l=layout();maxStep=std::max(maxStep,std::abs(l.ground-lastGround));lastGround=(float)l.ground;
  if(combatHudEntry>=0){
   if(combatHudEntry>.65f&&!(captures&128)){captures|=128;check(entryReelPreview&&animation==0&&!run.spinPending,"visible first-appearance scroll is independent of paid spin state");capture("05b-initial-reels-rolling");return true;}
   if(!(captures&64)&&heartDisplay>0&&heartDisplay<run.battleEnergy){
    const auto before=run.encode();const auto wallet=robin.heart;
    tap(l.attack);tap(l.cannon);tap(l.spin);
    check(run.encode()==before&&robin.heart==wallet&&!run.attacking,"HUD entry and energy fill block actions without granting or spending energy");
    captures|=64;capture("05a-combat-energy-filling");
   }
   return true;
  }
  if(supplyCombatAge>=0){if(supplyCombatAge>.18f&&!(captures&4)){captures|=4;capture("05-combat-join");}return true;}
  check(heartDisplay==run.battleEnergy&&combatHudRecoveryPlayed,"entry energy display reaches actual balance with recovery sound");
  check(robin.heart==energy-quote&&!run.spinPending&&run.rng==entryRng&&run.spins==entrySpins&&hasReelSymbols&&run.hasLastReels,"combat joins the same paid run with populated reels and no second debit or automatic roulette");
  trace("OBS sparse capture sample ground step="+std::to_string(maxStep));phase=6;return true;
 }
 if(phase==6){
  if(!waveTransition.incomingVisible()){check(!monsterDrawn,"enemy stays hidden until its spawn phase");return true;}
  if(!(captures&16)){captures|=16;capture("06-enemy-arrival");return true;}
  if(waveTransition.active())return true;
  check(monsterDrawn&&enemyBodyKnown,"enemy appears after completed setup and normal materialization");
  check(robin.heart==energy-quote&&!run.attacking,"enemy arrival does not charge admission again or attack automatically");
  check(reelResultDrawn[0]&&reelResultDrawn[1]&&reelResultDrawn[2],"all three reels remain visibly populated after preparation");
  bool matches=run.hasLastReels&&hasReelSymbols&&!entryReelPreview;
  for(int i=0;i<3&&matches;++i){const auto& expected=run.lastReels[i];const auto& shown=reelSymbols[i];
   matches=shown.family==expected.family&&shown.level==1&&shown.crew==expected.crew;
   for(int j=0;j<i;++j)matches&=shown.family!=reelSymbols[j].family;
  }
  check(matches,"initial random reels settle into three distinct persisted equipment icons");
  Run restored;restored.roster=&roster;check(restored.decode(run.encode())&&restored.hasLastReels&&restored.lastReels[0].family==reelSymbols[0].family&&restored.lastReels[2].family==reelSymbols[2].family,"stopped first-appearance icons survive native journal reload");
  capture("07-combat-ready");trace("DONE supply transition native review");done=true;return true;
 }
#endif
 return false;
}

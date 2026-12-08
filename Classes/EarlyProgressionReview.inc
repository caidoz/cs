// Isolated timing/state fixture. Real Core pointers own every departure input;
// no battle finish or reward is fabricated as evidence of normal growth.
void MergeRouletteEarlyProgressionReview(){
 static int phase=0,frames=0;static bool failed=false;
 if(reviewCapturePending||phase<0)return;
 const auto check=[&](bool ok,const char* text){reviewTrace((std::string(ok?"PASS ":"FAIL ")+text).c_str());failed|=!ok;};
 const auto tap=[&](const Box& b){Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core){check(false,"Core pointer layer exists");return;}cocos2d::Touch t;t.setTouchInfo(998,b.x+b.w/2,DY-b.y+b.h/2);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);};
 if(phase==0){
  if(const char* language=getenv("CS_EARLY_REVIEW_LANGUAGE"))option.language=(unsigned char)std::max(0,std::min(11,atoi(language)));
  // Keep loaded render resources: this fixture changes only pacing/entry state.
  active=false;robin.earlyProgression=EarlyProgression::State();EarlyProgression::initialize(robin.earlyProgression,false);robin.railStory=18;CastleTutorialLoad(CastleTutorial::Done);while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  cocos2d::Director::getInstance()->setDisplayStats(false);titleLobbyClock=-1;starterInteriorReveal=0;entryChoiceOpen=resumePromptOpen=quitPromptOpen=false;resumePromptChecked=true;
  if(DebugControlsOpen())DebugControlsToggle();
  // Generic battle review skips DrawLoading's second texture-loading pass.
  // Run that normal bootstrap pass before exercising legacy lobby controls.
  for(int image=0;image<BUFFER_CARDFRAME_IMG;++image)if(RuntimeImageAvailable(image)&&!texture[image])LoadTexture(image);
  robin.heart=0;robin.heartTimeStamp=MC_knlCurrentTimeStamp();robin.earlyProgression.seconds=14399;robin.earlyProgression.legacy=0;
  check(EarlyBattleEntryCost()==0,"zero-wallet fresh profile quotes free entry before four hours");phase=1;frames=0;
 }
 if(!active){drawHandle=MD_LOBBY;curMenu=MENU_PLAY;MergeRouletteLobbySceneDraw();}
 else {const bool savedReview=review;review=false;MergeRouletteDraw();review=savedReview;}
 if(++frames>1200){check(false,"departure timing fixture completes");phase=-1;return;}
 if(phase==1&&frames>8){tap(lobbyStart(layout()));check(entryChoiceOpen&&!lobbyExpeditionMode,"Core opens actual normal-battle preparation");phase=2;frames=0;return;}
 if(phase==2&&frames>5){reviewCapture("free-entry-quote");phase=3;frames=0;return;}
 if(phase==3&&frames>5){tap(entryChoiceBox(1));char diagnostic[160];snprintf(diagnostic,sizeof(diagnostic),"OBS departure=%.2f energy=%lld entryCost=%d popup=%d entryOpen=%d",lobbyDepartureAge,robin.heart,robin.earlyProgression.lastEntryCost,popUpCnt,entryChoiceOpen);reviewTrace(diagnostic);check(lobbyDepartureAge>=0&&robin.heart==0&&robin.earlyProgression.lastEntryCost==0,"Core confirms free cinematic departure without a wallet charge");robin.earlyProgression.seconds=14400;phase=4;frames=0;return;}
 if(phase==4&&active&&lobbyDepartureAge<0){check(robin.heart==0&&robin.earlyProgression.lastEntryCost==0&&EarlyProgression::refund(robin.earlyProgression)==0,"four-hour boundary during departure stays free and cannot farm refunds");reviewCapture("free-entry-boundary");phase=5;frames=0;return;}
 if(phase==5&&frames>5){
  active=false;siegeActive=false;BossRaidScene::open=false;drawHandle=MD_LOBBY;robin.mergeRouletteRun[0]=0;resumePromptChecked=true;titleLobbyClock=-1;entryChoiceOpen=false;
  robin.heart=5;robin.earlyProgression.seconds=14400;MergeRouletteLobbySceneDraw();tap(lobbyStart(layout()));check(entryChoiceOpen&&!lobbyExpeditionMode&&EarlyBattleEntryCost()==5,"next Core departure after protection quotes five energy");phase=6;frames=0;return;
 }
 if(phase==6&&frames>5){reviewCapture("paid-entry-quote");phase=7;frames=0;return;}
 if(phase==7&&frames>5){tap(entryChoiceBox(1));check(lobbyDepartureAge>=0&&robin.heart==5,"paid energy is reserved until the actual departure commits");phase=8;frames=0;return;}
 if(phase==8&&active&&lobbyDepartureAge<0){check(robin.heart==0&&robin.earlyProgression.lastEntryCost==5&&EarlyProgression::refund(robin.earlyProgression)==2,"paid departure charges once and retains the paid-clear refund quote");reviewCapture("paid-entry-committed");phase=9;frames=0;return;}
 if(phase==9){
  {const int version=robin.heroFragmentVersion;int fragments[3];memcpy(fragments,robin.heroFragments,sizeof(fragments));const int receipt=robin.earlyProgression.regionClears,proof=robin.castleRepair.raidProofDay;
   const auto gold=robin.gold,coin=robin.coin,energy=robin.heart;
   robin.heroFragmentVersion=1;robin.heroFragments[1]=robin.heroFragments[2]=0;robin.earlyProgression.regionClears=0;
   for(int n=0;n<3;++n)check(GrantRegionClearHeroFragments()>=1,"runtime regional fragment receipt permits first three actual grants");
   check(HeroFragmentCount(1)+HeroFragmentCount(2)==9&&GrantRegionClearHeroFragments()==-1,"runtime fourth regional clear cannot farm hero fragments");
   check(NetEarlyProgressionRoundtripSelfTest()&&GrantRegionClearHeroFragments()==-1,"full save dump roundtrip retains exhausted regional receipt");
   check(robin.gold==gold&&robin.coin==coin&&robin.heart==energy&&robin.castleRepair.raidProofDay==proof,"regional fragment cap never consumes raid proof or another wallet");
   robin.heroFragmentVersion=version;memcpy(robin.heroFragments,fragments,sizeof(fragments));robin.earlyProgression.regionClears=receipt;}
  check(NetEarlyProgressionRoundtripSelfTest(),"cloud/cache dump roundtrip preserves early seconds, entry receipt, wallet and rejects partial flags");
  active=false;siegeActive=false;BossRaidScene::open=false;robin.earlyProgression.seconds=0;robin.earlyProgression.legacy=0;robin.progression[Progression::WaveWins]=0;
  check(!EarlyModeUnlocked(EarlyProgression::Expedition)&&!EarlyModeUnlocked(EarlyProgression::Raid)&&!EarlyModeUnlocked(EarlyProgression::Siege),"new profiles keep advanced modes locked before their milestones");
  MergeRouletteBeginSiege();check(!siegeActive,"direct siege entry enforces the same unlock gate");
  BossRaidScene::start();check(!BossRaidScene::open,"direct raid entry enforces the same unlock gate");
  const auto energy=robin.heart;check(!runExpedition()&&robin.heart==energy,"locked expedition cannot spend energy or grant loot");
  robin.progression[Progression::WaveWins]=45;check(EarlyModeUnlocked(EarlyProgression::Siege)&&EarlyModeUnlocked(EarlyProgression::Raid)&&EarlyModeUnlocked(EarlyProgression::Expedition),"actual wave wins can unlock modes before their time targets");
  robin.earlyProgression=EarlyProgression::State();EarlyProgressionEnsure();check(robin.earlyProgression.legacy&&EarlyModeUnlocked(EarlyProgression::Siege)&&EarlyBattleEntryCost()==5,"established saves migrate without relocking modes or resetting the free timer");
  robin.earlyProgression=EarlyProgression::State();EarlyProgression::initialize(robin.earlyProgression,false);robin.progression[Progression::WaveWins]=0;message.clear();phase=10;frames=0;return;
 }
 if(phase==10&&frames>8){message.clear();tap(lobbyPvp(layout()));check(!active&&!siegeActive&&message==EarlyModeRequirement(EarlyProgression::Siege),"actual Core PVP shortcut reaches locked-mode guidance without entering");phase=11;frames=0;return;}
 if(phase==11&&frames>8){message.clear();tap(BossRaidScene::lobbyBox());check(!BossRaidScene::open&&message==EarlyModeRequirement(EarlyProgression::Raid),"actual Core raid shortcut reaches locked-mode guidance without entering");phase=12;frames=0;return;}
 if(phase==12&&frames>8){tap(lobbyModeBox(layout(),1));check(entryChoiceOpen&&lobbyExpeditionMode,"actual Core opens expedition preparation before gate confirmation");phase=13;frames=0;return;}
 if(phase==13&&frames>5){const auto energy=robin.heart,gold=robin.gold;message.clear();tap(entryChoiceBox(2));check(entryChoiceOpen&&!active&&!RewardPopup::open()&&robin.heart==energy&&robin.gold==gold&&message==EarlyModeRequirement(EarlyProgression::Expedition),"actual Core locked expedition confirmation cannot charge or reveal loot");reviewTrace(failed?"FAIL early progression review":"DONE early progression review");phase=-1;}
}

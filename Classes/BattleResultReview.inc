bool BattleResultNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_BATTLE_RESULT_REVIEW"))return false;
 static int phase=0;static bool pending=false,done=false;static std::string assets;
 const auto trace=[&](const std::string& s){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<s<<'\n';};
 const auto check=[&](bool ok,const char* s){trace(std::string(ok?"PASS ":"FAIL ")+s);if(!ok)done=true;return ok;};
 const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([](bool,const std::string&){pending=false;},std::string(path)+name+".png");};
 const auto tap=[&](float x,float y){Core* core=nullptr;for(auto n:curScene->getChildren())if((core=dynamic_cast<Core*>(n)))break;if(!core)return;cocos2d::Touch t;const auto p=cocos2d::Director::getInstance()->convertToUI({x,y});t.setTouchInfo(979,p.x,p.y);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);};
 if(done||pending)return true;
 if(!phase){
  NewGame();robin.nickname="BattleResultReview";robin.railStory=RailStoryModel::Complete;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=lobbyUiEntryClock=-1;resumePromptChecked=true;
  StartupEventPopup::account=gNetUserId;StartupEventPopup::prepared=true;
  run=Run();run.roster=&roster;run.campaignStage=getenv("CS_RESULT_CAMPAIGN")?atoi(getenv("CS_RESULT_CAMPAIGN")):11;run.stage=1;run.wave=0;run.choosing=false;
  robin.adventureCleared=run.campaignStage+1;run.pendingRegionClear=true;run.pendingChest=BOX_REWARD0+EncounterLoot::skin(14);run.pendingExperience=120;
  Run::PendingCard gold;gold.type=ITEM_GOLD;gold.count=777;run.pendingRewards.push_back(gold);
  Run::PendingCard sword;sword.type=ITEM_SWORD;sword.detail=34;sword.lv=1;sword.count=1;run.pendingRewards.push_back(sword);
  Run::PendingCard fragment;fragment.fragmentHero=1;fragment.count=3;run.pendingRewards.push_back(fragment);
  gold.count=4321;run.earnedRewards.push_back(gold);run.earnedRewards.push_back(fragment);
  Run::PendingCard ore;ore.type=ITEM_IRON;ore.count=8;run.earnedRewards.push_back(ore);
  for(int d:{1,1,7,13,19,25,31,34}){sword.detail=d;run.earnedRewards.push_back(sword);}
  assets=QAAccountSnapshot();showPendingEncounterReward();capture("00-chest");phase=1;return true;
 }
 if(phase==1){
  if(!RewardPopup::chestOpened){if(RewardPopup::ticks()>=RewardPopup::ChestReadyFrame)tap(DX/2,GachaChestBaseY()+112*DX/640.f);return true;}
  if(RewardPopup::waitingForNext()){const int before=RewardPopup::released;tap(DX/2,DY/2);check(RewardPopup::released==before+1,"each native tap releases only one chest card");return true;}
  if(!RewardPopup::ready()||!RewardPopup::combatSummary.started)return true;
  auto& result=RewardPopup::combatSummary;
  check(result.enabled&&result.totals.size()==12,"final overview contains committed run totals plus growth stars");
  check(result.totals[0].count==4321,"overview uses the accumulated gold total without adding the last chest twice");
  check(result.totals[3].detail==1&&result.totals[4].detail==1,"duplicate gear stays as two separate cards");
  check(assets==QAAccountSnapshot(),"chest and result presentation grant no extra rewards");
  if(run.campaignStage==99)check(result.regionCleared==0&&result.current.find(u8"스테이지 1")!=std::string::npos,"region boundary points to the next region first stage");
  if(run.campaignStage==1499)check(result.regionCleared==100&&result.current==u8"모든 지역 클리어","final campaign has no invented stage 1501");
  capture("01-overview");phase=2;return true;
 }
 if(phase==2){
  tap(DX/2,DY/2);check(RewardPopup::open(),"overview background does not dismiss the result");
  const auto l=RewardPopup::viewLayout();if(l.maximum>0){RewardPopup::touch(DX/2,(l.top+l.bottom)/2,0,978);RewardPopup::touch(DX/2,(l.top+l.bottom)/2+3000,1,978);RewardPopup::touch(DX/2,(l.top+l.bottom)/2+3000,2,978);check(RewardPopup::scroll==l.maximum,"overview scroll reaches every accumulated reward");}
  capture("02-last-row");phase=3;return true;
 }
 if(phase==3){
  showPendingEncounterReward();RewardPopup::finishReveal();check(assets==QAAccountSnapshot(),"reopening a paid result cannot grant rewards again");phase=4;return true;
 }
 if(phase==4){
  if(!RewardPopup::combatSummary.started)return true;
  tap(RewardPopup::bx+RewardPopup::bw/2.f,RewardPopup::by-RewardPopup::bh/2.f);
  check(!RewardPopup::open()&&!active&&drawHandle==MD_LOBBY,"one confirm returns to lobby without a second reward popup");
  check(assets==QAAccountSnapshot(),"result acknowledgement preserves the real inventory and balances");trace("DONE battle result native review");done=true;return true;
 }
#endif
 return false;
}

bool HudZoomNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_HUD_ZOOM_REVIEW"))return false;
 static int phase=0,wait=0;static bool pending=false,done=false;
 const auto trace=[&](const char* s){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<s<<'\n';};
 const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([](bool,const std::string&){pending=false;},std::string(path)+name+".png");};
 if(done||pending)return true;
 if(!phase){NewGame();robin.nickname="HudZoomReview";robin.railStory=RailStoryModel::Complete;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();lobbySkipDeparture=true;MergeRouletteBeginMode(TURNRPG,false);lobbySkipDeparture=false;
  entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;waveTransition=MergeCombat::WaveTransition();run.choosing=false;run.wave=4;run.tray.clear();animation=0;pendingPass=false;resetCastleSorties(true);review=false;
  Block sword;sword.family=Sword;sword.level=1;sword.x=sword.y=0;run.stampGeometry(sword);run.board={sword};
  CrewStrategyGuide::reset();
  for(auto& r:deckReveal)r.age=MergeCombat::ResidentReveal::Duration;
  combatFocusGain=0;cuteCameraAge=100;worldDrawing=true;hitZoom=1.25f;phase=1;wait=8;return true;}
 if(phase==1){combatFocusGain=0;cuteCameraAge=100;worldDrawing=true;hitZoom=1.25f;if(--wait>0)return true;capture("00-world-normal");phase=2;wait=8;return true;}
 if(phase==2){combatFocusGain=.18f;cuteCameraAge=100;cuteCameraX=DX*.6f;cuteCameraY=layout().ground+80*DX/640.f;worldDrawing=true;hitZoom=1.25f;if(--wait>0)return true;capture("01-world-zoomed");phase=3;return true;}
 trace("DONE HUD zoom native review");done=true;
#endif
 return false;
}

// Two-process isolated account review. Uses the real save and resume input.
if(getenv("CS_QA_TUTORIAL_RECOVERY")){
 static int phase=0,wait=0;static bool ended=false;static long long paidEnergy=0;static unsigned paidSeed=0;static long long paidHp=0;
 if(ended||pending)return true;
 const auto check=[&](bool ok,const char* message){trace((std::string(ok?"PASS ":"FAIL ")+message).c_str());if(!ok)ended=true;return ok;};
 if(!getenv("CS_QA_TUTORIAL_RECOVERY_RESTART")){
  if(phase==0){
   if(!NetServerUrl()[0])NetInit();NewGame();robin.nickname="TutorialRecovery";GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
   robin.railStory=RailStoryModel::Battle;CastleTutorialLoadSaved(CastleTutorial::Version,CastleTutorial::Depart,0);
   active=false;drawHandle=MD_LOBBY;titleLobbyClock=lobbyDepartureAge=-1;resumePromptOpen=entryChoiceOpen=false;resumePromptChecked=true;
   const long long energy=robin.heart;const int quote=EarlyBattleEntryCost();
   if(!check(MergeRouletteContinueNormalSortie()&&robin.heart==energy-quote,"recovery fixture pays actual native admission exactly once"))return true;
   lobbyDepartureAge=-1;supplyDeparture=false;SupplyScene::admitted=SupplyScene::open=SupplyScene::ready=false;
   run.wave=CastleTutorial::CompletionWave;run.configureMonster(run.encounterNpc(run.wave));run.enemyHp=run.enemyMax=run.plannedHealthBudget(run.wave);
   run.board.clear();run.tray.clear();Block weapon=run.starter(Sword);weapon.x=weapon.y=0;run.board.push_back(weapon);
   Block caller;caller.family=MergeTrees::Role(CREW_GRANDFA);caller.crew=CREW_GRANDFA;caller.level=1;caller.x=1;caller.y=0;run.board.push_back(caller);
   run.spins=SpinLimit-1;run.battleEnergy=3;run.attacking=false;run.spinPending=false;
   CastleTutorialLoadSaved(CastleTutorial::Version,CastleTutorial::CrewSkill,0);save();
   active=false;drawHandle=MD_LOBBY;resumePromptChecked=true;resumePromptOpen=false;
   phase=1;return true;
  }
  if(phase==1){
   const auto journal=std::string(robin.mergeRouletteRun);const auto energy=robin.heart;
   if(!check(MergeTutorialResumable(),"valid tutorial journal survives a closed already-checked resume prompt"))return true;
   CastleTutorialUpdate();if(!check(gCastleTutorialStep==CastleTutorial::CrewSkill&&std::string(robin.mergeRouletteRun)==journal&&robin.heart==energy,"lobby update retains exact unfinished lesson without resetting or charging"))return true;
   robin.mergeRouletteRun[0]=0;SupplyScene::admitted=true;
   if(!check(MergeTutorialResumable(),"admitted preparation retains its tutorial across hidden screens"))return true;
   SupplyScene::admitted=false;gCastleTutorialHints|=CastleTutorial::HintCrewMenu;CastleTutorialUpdate();
   if(!check(gCastleTutorialStep==CastleTutorial::Depart,"abandoned unfinished lesson returns to departure instead of silently completing"))return true;
   snprintf(robin.mergeRouletteRun,sizeof(robin.mergeRouletteRun),"%s",journal.c_str());
   CastleTutorialLoadSaved(CastleTutorial::Version,CastleTutorial::CrewSkill,0);paidEnergy=robin.heart;paidSeed=run.rng;paidHp=run.enemyHp;SaveGame();
   if(!check(NetCheckpoint(),"interrupted lesson synchronously checkpoints the isolated native account"))return true;
   std::ofstream expected(std::string(directory)+"recovery-expected.txt");expected<<paidEnergy<<' '<<paidSeed<<' '<<paidHp;expected.close();
   trace("READY tutorial recovery cold restart");ended=true;return true;
  }
  return true;
 }
 if(phase==0){
  if(robin.nickname!="TutorialRecovery"){if(++wait>1800)check(false,"cold restart loads the isolated saved tutorial account");return true;}
  std::ifstream expected(std::string(directory)+"recovery-expected.txt");expected>>paidEnergy>>paidSeed>>paidHp;
  if(!check(robin.mergeRouletteRun[0]&&gCastleTutorialStep==CastleTutorial::CrewSkill,"cold restart restores actual paid journal and tutorial step"))return true;
  while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);active=false;drawHandle=MD_LOBBY;titleLobbyClock=lobbyDepartureAge=-1;resumePromptChecked=false;resumePromptOpen=false;entryChoiceOpen=false;
  phase=1;wait=0;return true;
 }
 if(phase==1){
  if(!resumePromptOpen){if(++wait>1800)check(false,"native resume prompt reopens for interrupted lesson");return true;}
  if(++wait<90)return true;
  tapBox(resumeChoiceBox(1));
  char diagnostic[400];snprintf(diagnostic,sizeof(diagnostic),"OBS resume active=%d energy=%lld/%lld seed=%u/%u wave=%d hp=%lld/%lld step=%d disabled=%d",active,(long long)robin.heart,paidEnergy,run.rng,paidSeed,run.wave,(long long)run.enemyHp,paidHp,gCastleTutorialStep,touchDisable);trace(diagnostic);
  if(!check(active&&robin.heart==paidEnergy&&run.rng==paidSeed&&run.wave==CastleTutorial::CompletionWave&&run.enemyHp==paidHp&&gCastleTutorialStep==CastleTutorial::CrewSkill,"Core continue restores boss lesson without new admission reset reroll or damage"))return true;
  phase=2;wait=0;return true;
 }
 if(phase==2){
  if(MergeTutorial::animating()||IsTurnPhaseAnnouncementActive())return true;
  if(++wait<45)return true;
  const char* title=nullptr;const char* text=nullptr;
  if(!check(MergeTutorialCaption(&title,&text)&&text&&*text,"resumed tutorial caption is visible again at its saved action"))return true;
  capture("tutorial-boss-resumed");phase=3;return true;
 }
 if(phase==3){
  CastleTutorialLoadSaved(CastleTutorial::Version,CastleTutorial::CrewSupply,0);run.tray={run.starter(Sword),run.starter(Armor),run.starter(Gloves)};MergeTutorial::afterSpin();
  int companions=0;for(const auto& b:run.tray)if(b.family<Roles){++companions;if(!check(b.crew==CREW_GRANDFA&&b.level==1,"boss teaching reel uses the authored one-star companion"))return true;}
  if(!check(companions==1,"first tutorial boss supply guarantees exactly one teaching companion"))return true;
  robin.railStory=RailStoryModel::Battle;robin.railStoryDeferredSupplies=false;std::vector<RewardPopup::Entry> rewards;
  const auto ownedCount=[](){long long n=0;for(int i=0;i<GetMaxInven();++i){const auto& it=robin.inven[i];if(it.type==ITEM_CREW&&it.detail==CREW_GRANDFA&&it.lv>0)n+=it.count;}return n;};
  const auto gold=robin.gold,energy=robin.heart;const auto before=ownedCount();
  if(!check(RailStoryGrantGuidedSupplies(false,rewards,true)&&ownedCount()==before+1&&CrewFeatureUnlocked()&&robin.gold==gold&&robin.heart==energy,"earned boss receipt recruits that companion once without currency grants"))return true;
  const auto account=QAAccountSnapshot();rewards.clear();
  if(!check(RailStoryGrantGuidedSupplies(false,rewards,true)&&rewards.empty()&&account==QAAccountSnapshot(),"repeating boss completion cannot duplicate the companion receipt"))return true;
  trace("DONE tutorial recovery and companion review");ended=true;return true;
 }
 return true;
}

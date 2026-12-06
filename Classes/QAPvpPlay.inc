// Actual PVP matches: no target/gear/stat/timer injection and no forced finish.
static bool pvpPlayTour(){
 static int phase=0,hold=0,match=0,operations=0,lastTurn=-1,consecutiveGrowth=0,entryAttempts=0;
 static int spins=0,attacks=0,cannons=0,merges=0,discards=0,foeTurns=0;static std::string assets;
 static int waitingAction=-1,spinsBefore=0;
 static long long previousOwn=-1,previousEnemy=-1;static int stagnant=0;
 static bool entryProbeStarted=false,entryProbeDone=false;
 static SiegeOpponent::Mind playerMind;
 const bool tactical=getenv("CS_QA_PVP_POLICY")&&std::string(getenv("CS_QA_PVP_POLICY"))=="tactical";
 static std::set<int> shown;static auto began=std::chrono::steady_clock::now();
 const auto withoutEnergy=[](){auto v=QAAccountSnapshot();size_t a=v.find(',');a=v.find(',',a+1);const auto b=v.find(',',a+1);v.replace(a+1,b-a-1,"natural-energy");return v;};
 if(stepVisibleDrag())return false;if(hold-->0)return false;hold=10;
 if(phase==0){
  const char* path=getenv("CS_QA_ACCOUNT_PATH");if(!path||std::string(path).find("debug-pvp-play-account")==std::string::npos){trace("FAIL real PVP requires isolated named account");return true;}
  if(robin.railStory!=18){trace("FAIL real PVP account must finish opening");return true;}
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;phase=1;return false;
 }
 if(phase==1){
  if(CastleConstructionPresentationActive()){if(CastleCompletionScene::age>=19)tap(1900000300);return false;}
  if(CastleConstructionBusy())return false;
  if(HeroUnlockPresentation::open()){if(HeroUnlockPresentation::age>=80)tap(HeroUnlockPresentation::Confirm);return false;}
  if(popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}
  if(resumePromptOpen){tapBox(resumeChoiceBox(0));return false;}
  if(getenv("CS_QA_PVP_ENTRY_PROBE")&&!entryProbeDone){
   if(entryProbeStarted)return false;entryProbeStarted=true;
   Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
   if(!core){trace("FAIL PVP entry Core missing");return true;}
   const auto box=lobbyPvp(layout());cocos2d::Touch pointer;pointer.setTouchInfo(996,box.x+box.w/2,DY-box.y+box.h/2);
   core->onTouchBegan(&pointer,nullptr);
   if(active||siegeActive){trace("FAIL PVP enters on pointer down before release");return true;}
   core->onTouchCancelled(&pointer,nullptr);
   const auto camera=portraitCameraY,reveal=starterInteriorReveal;
   queueVisibleDrag(box,{box.x+32,box.y,box.w,box.h},[camera,reveal](){
    entryProbeDone=true;
    trace(!active&&!siegeActive&&portraitCameraY==camera&&starterInteriorReveal==reveal?"PASS PVP HUD down cancel drag leave castle gestures unchanged":"FAIL PVP HUD cancellation changes battle or world gestures");
   });return false;
  }
  playerMind.begin(1009u+match);assets=withoutEnergy();spins=attacks=cannons=merges=discards=operations=foeTurns=consecutiveGrowth=0;lastTurn=-1;previousOwn=previousEnemy=-1;stagnant=0;shown.clear();began=std::chrono::steady_clock::now();tapBox(lobbyPvp(layout()));phase=5;return false;
 }
 if(phase==5){
  if(active&&siegeActive){entryAttempts=0;phase=2;return false;}
  if(++entryAttempts>12){capture("qa-pvp-entry-blocked");phase=6;return false;}
  trace("OBS retry PVP lobby entry after unaccepted deferred touch");phase=1;return false;
 }
 if(phase==6){
  char gates[200];snprintf(gates,sizeof(gates),"OBS PVP gates story=%d tutorial=%d liveops=%d selected=%d raid=%d repair=%d event=%d entry=%d resume=%d",RailStoryActive(),MergeTutorial::live(),LiveOpsUi::Visible(),LiveOpsUi::selected,BossRaidScene::open,LobbyCastleDamage::popupOpen(),defenseEventAvailableId,entryChoiceOpen,resumePromptOpen);trace(gates);
  char out[260];const auto b=lobbyPvp(layout());snprintf(out,sizeof(out),"OBS blocked PVP entry draw=%d active=%d siege=%d menu=%d popups=%d loadout=%d construction=%d presentation=%d title=%.2f departure=%.2f box=%d,%d,%d,%d",drawHandle,active,siegeActive,curMenu,popUpCnt,LoadoutOpen(),CastleConstructionBusy(),CastleConstructionPresentationActive(),titleLobbyClock,lobbyDepartureAge,b.x,b.y,b.w,b.h);trace(out);
  trace("FAIL actual PVP lobby entry remains unavailable after deferred Core dispatch");return true;
 }
 if(phase==2){
  // Exercise quit/cancel on both sides through the rendered Core controls.
  // No battle state, inventory, target HP or RNG is injected by this probe.
  if(getenv("CS_QA_PVP_REENTRY")){
   static int exits=0,probe=0,pausedTicks=0,pausedAction=0,pausedTimer=0,pausedEnergy=0;
   static bool pausedSwap=false;static std::string pausedMine,pausedFoe;
   if(exits<2){
    const bool ready=active&&siegeActive&&Siege::phase==0&&!entering()&&!introActive()&&!spinFlying()&&!deckArriving()&&!automaticMerge.active()&&!animation&&Siege::bannerAge>=Siege::BannerEnd;
    if(probe==0){
     if(!ready||SiegeGuide::session.running()){
      if(SiegeGuide::session.running()&&SiegeGuide::session.readable())tapBox({DX/2-8,DY/2+8,16,16});
      return false;
     }
     const bool fresh=!Siege::swapped&&Siege::turnNo==1&&hero.type==ROBIN&&run.battleEnergy==5&&run.lives==run.maxLives&&run.enemyHp==run.enemyMax&&siegeHullStage==robin.castle&&!siegeDrawingOwnCastle;
     if(!fresh){trace("FAIL PVP reentry retains previous battle state");capture("qa-pvp-reentry-stale");return true;}
     trace("PASS PVP reentry starts captain castle turn energy and HP fresh");
     if(exits==1){
      const bool resolved=run.boardResolved();const int energy=run.battleEnergy;
      if(!resolved){trace("FAIL reentry probe requires a resolved entry board before cannon");capture("qa-pvp-reentry-overlap");return true;}
      tapBox(layout().cannon);
      if(!run.attacking||run.battleEnergy!=energy-1){
       char gates[240];snprintf(gates,sizeof(gates),"FAIL reentry cannon rejected phase=%d banner=%d finger=%d energy=%d resolved=%d",Siege::phase,Siege::bannerAge,finger,run.battleEnergy,resolved);trace(gates);capture("qa-pvp-reentry-cannon-rejected");return true;
      }
      trace("PASS reentry cannon accepted once through Core after player turn ready");probe=6;return false;
     }
     tapBox(layout().exit);probe=1;return false;
    }
    if(probe==6){
     if(!Siege::swapped&&Siege::turnNo>1&&ready&&!run.attacking){tapBox(layout().cannon);return false;}
     if(!Siege::swapped||Siege::step!=Siege::Attacking||!run.attacking||action.time.elapsed<=action.time.release)return false;
     tapBox(layout().exit);probe=1;return false;
    }
    if(probe==1){
     if(!quitPromptOpen){trace("FAIL PVP quit prompt absent");return true;}
     pausedMine=run.encode();pausedFoe=Siege::foe.encode();pausedTicks=ticks;pausedAction=action.time.elapsed;pausedTimer=Siege::timer;pausedSwap=Siege::swapped;pausedEnergy=run.battleEnergy;
     capture(exits?"qa-pvp-opponent-interrupted":"qa-pvp-player-interrupted");probe=2;hold=40;return false;
    }
    if(probe==2){
     if(run.encode()!=pausedMine||Siege::foe.encode()!=pausedFoe||ticks!=pausedTicks||action.time.elapsed!=pausedAction||Siege::timer!=pausedTimer||Siege::swapped!=pausedSwap){trace("FAIL PVP quit prompt advances combat");return true;}
     trace(exits?"PASS PVP opponent attack freezes during quit prompt":"PASS PVP player turn freezes during quit prompt");
     tapBox(resumeChoiceBox(1));probe=3;return false;
    }
    if(probe==3){
     if(!active||!siegeActive||quitPromptOpen||run.battleEnergy!=pausedEnergy){trace("FAIL PVP cancel loses battle or charges energy");return true;}
     trace("PASS PVP cancel keeps battle and energy");tapBox(layout().exit);probe=4;return false;
    }
    if(probe==4){if(!quitPromptOpen){trace("FAIL second PVP quit prompt absent");return true;}tapBox(resumeChoiceBox(0));probe=5;return false;}
    if(probe==5){
     if(active||siegeActive||siegeHullStage!=-1||drawHandle!=MD_LOBBY||quitPromptOpen||withoutEnergy()!=assets){trace("FAIL PVP abandon leaves state or changes owned assets");return true;}
     trace("PASS PVP abandon clears battle and preserves owned assets");++exits;probe=0;phase=1;return false;
    }
   }
  }
  if(!active||!siegeActive)return false;
  if(run.attacking&&action.planned&&!action.heroMotion.empty()&&action.caster.currentSkill<0&&action.caster.type>=DIANA&&action.caster.type<=MAXX){
   const int key=1000+Siege::turnNo*100+action.index*2+(Siege::swapped?1:0);
   if(shown.insert(key).second){
    int contacts=0;for(const auto& f:nativeSkillFrames)contacts=std::max(contacts,f.collisions);
    char out[180];snprintf(out,sizeof(out),"OBS actual PVP party contact side=%s hero=%d hull=%d contacts=%d",Siege::swapped?"opponent":"player",action.caster.type,Siege::down(Siege::swapped),contacts);trace(out);
    if(!contacts){trace("FAIL actual PVP automatic hero has no native physical contact");capture("qa-pvp-missing-party-contact");return true;}
    if(action.caster.type==MAXX&&!nativeSkillFrames.empty()&&(!nativeSkillFrames.back().objects.empty()||nativeSkillFrames.back().elapsed>=action.heroStart+action.heroPlayback+3*FPS)){
     trace("FAIL actual PVP basic boomerang fails to return before playback timeout");capture("qa-pvp-boomerang-timeout");return true;
    }
   }
  }
  // The shared result intentionally waits 70 frames after the final hit.
  // Wait for it rather than treating the consumed result-delay tap as an attack.
  if((run.lost||Siege::phase==2)&&!Siege::resultShown())return false;
  if(!Siege::swapped&&Siege::phase==0&&Siege::bannerAge<Siege::BannerEnd)return false;
  if(SiegeGuide::session.running()&&SiegeGuide::ready()){
   if(SiegeGuide::session.readable()){char out[96];snprintf(out,sizeof(out),"OBS Core reads PVP first-entry guide page=%d",SiegeGuide::session.page);trace(out);waitingAction=-1;tapBox({DX/2-8,DY/2+8,16,16});}return false;
  }
  if(waitingAction>=0){
   const bool accepted=waitingAction==0?(animation>0||spinFlying()||run.spins<spinsBefore||Siege::swapped):(run.attacking||Siege::swapped||Siege::resultShown());
   if(!accepted){char out[240];snprintf(out,sizeof(out),"OBS rejected PVP action=%d pending=%d phase=%d finger=%d banner=%d energy=%d tray=%d resolved=%d",waitingAction,pendingPass,Siege::phase,finger,Siege::bannerAge,run.battleEnergy,(int)run.tray.size(),run.boardResolved());trace(out);trace("FAIL real PVP Core action absent after rendered input dispatch");return true;}
   if(tactical)playerMind.remember(waitingAction==0?SiegeOpponent::Grow:waitingAction==2?SiegeOpponent::Cannon:SiegeOpponent::Attack);
   if(waitingAction==0){++spins;++consecutiveGrowth;}else{if(waitingAction==2)++cannons;else ++attacks;consecutiveGrowth=0;}waitingAction=-1;
  }
  if(!shown.count(0)&&!Siege::swapped){
   if(Siege::turnNo!=1||run.battleEnergy!=5||run.lives!=run.maxLives||run.enemyHp!=run.enemyMax||hero.type!=ROBIN||siegeHullStage!=robin.castle||siegeDrawingOwnCastle){trace("FAIL consecutive PVP entry has stale captain castle turn energy or HP");return true;}
   trace("PASS consecutive PVP entry starts clean");
   char quote[200];snprintf(quote,sizeof(quote),"OBS PVP opening castle=%d pool=%lld cannon=%lld opponent_cannon=%lld weapon=%lld",robin.castle,Siege::sideHp(false),Siege::playerCannonDamage,Siege::foeCannonDamage,stats.weapon);trace(quote);
   if(getenv("CS_QA_PVP_LOSS_PROBE")){
    run.lives=Siege::foe.enemyHp=1;run.guard=0;
    trace("FIXTURE isolated defeat-boundary target own HP=1 and guard=0; subsequent Core/AI actions remain native, not natural match balance");
   }
   shown.insert(0);capture(("qa-real-pvp-start-"+std::to_string(match)).c_str());return false;
  }
  if(Siege::resultShown()){
   const bool win=Siege::phase==2;
   char out[280];snprintf(out,sizeof(out),"OBS actual PVP match=%d castle=%d win=%d turns=%d player_spins=%d attacks=%d cannon=%d merges=%d discards=%d seconds=%.1f remaining_hp=%lld",match,robin.castle,win,Siege::turnNo,spins,attacks,cannons,merges,discards,std::chrono::duration<double>(std::chrono::steady_clock::now()-began).count(),Siege::sideHp(true));trace(out);
   trace(withoutEnergy()==assets?"PASS real PVP outcome preserves owned assets without practice rewards":"FAIL real PVP changes owned assets");capture(("qa-real-pvp-result-"+std::to_string(match)).c_str());phase=3;return false;
  }
  if(Siege::swapped){
   if(Siege::step==Siege::Attacking&&action.index>=0){int key=Siege::selectedAction==ChoiceCannon?3:2;if(shown.insert(key).second){capture(("qa-real-pvp-foe-"+std::to_string(key)+"-"+std::to_string(match)).c_str());return false;}}
   return false;
  }
  if(Siege::phase!=0||entering()||introActive()||spinFlying()||deckArriving()||automaticMerge.active()||run.attacking||animation)return false;
  if(hero.type!=ROBIN){trace("FAIL real PVP lost protagonist captain");return true;}
  if(Siege::turnNo!=lastTurn){
   lastTurn=Siege::turnNo;operations=0;++foeTurns;
   stagnant=run.lives==previousOwn&&run.enemyHp==previousEnemy?stagnant+1:0;previousOwn=run.lives;previousEnemy=run.enemyHp;
   const auto hit=SiegeOpponent::forecast(run,stats,cannonShell(),false),shell=SiegeOpponent::forecast(run,stats,cannonShell(),true);
   char out[400];snprintf(out,sizeof(out),"OBS PVP stable turn=%d own_hp=%lld enemy_hp=%lld cards=%d tray=%d free=%d spins=%d guard=%lld enemy_guard=%lld attack_hp=%lld attack_guard=%lld cannon_hp=%lld cannon_guard=%lld unchanged=%d",lastTurn,run.lives,run.enemyHp,(int)run.board.size(),(int)run.tray.size(),run.freeCells(),run.spins,Siege::guardOf(run,stats),run.enemyGuard,hit.health,hit.shield,shell.health,shell.shield,stagnant);trace(out);
   if(stagnant==3||lastTurn==100){
    const auto profile=[&](const char* name,const Run& state,const Stats& st){
     trace((std::string("OBS PVP stalled ")+name+" run "+state.encode()).c_str());
     std::ostringstream values;values<<"OBS PVP stalled "<<name<<" stats "<<st.realVitals<<' '<<st.heroHealth<<' '<<st.heroArmor<<' '<<st.weapon<<' '<<st.partyAttack[0]<<' '<<st.partyAttack[1];
     for(const auto& row:st.armor)for(const auto value:row)values<<' '<<value;
     for(const auto& crew:st.crew)values<<' '<<crew.power<<' '<<(int)crew.trait<<' '<<crew.summon;
     trace(values.str().c_str());
    };
    profile("player",run,stats);profile("opponent",Siege::foe,Siege::foeStats);
    capture(("qa-pvp-stalled-"+std::to_string(match)+"-"+std::to_string(lastTurn)).c_str());
   }
   hold=20;return false;
  }
  if(Siege::turnNo>100||++operations>100){trace("FAIL real PVP cannot progress within bounded turns or board operations");return true;}
  const auto l=layout();
  for(int a=0;a<(int)run.board.size();++a)for(int b=a+1;b<(int)run.board.size();++b){Block merged;const auto from=visibleCell(a,l),to=visibleCell(b,l);if(from.w&&to.w&&run.mergedPreview(b,run.board[a],a,merged)){const int seq=run.mergeSeq;queueVisibleDrag(from,to,[seq](){if(run.mergeSeq!=seq)++merges;else trace("OBS planned PVP merge was not accepted");});return false;}}
  if(!run.boardResolved()){
   for(int i=0;i<(int)run.board.size();++i)if(!run.fits(run.board[i],i)){
    const auto source=visibleCell(i,l);if(!source.w)continue;
    for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x){auto b=run.board[i];b.x=x;b.y=y;if(run.fits(b,i)){const int gx=(source.x-l.board.x)/l.cell-run.board[i].x,gy=(l.board.y-source.y)/l.cellH-run.board[i].y;queueVisibleDrag(source,{l.board.x+(x+gx)*l.cell,l.board.y-(y+gy)*l.cellH,l.cell,l.cellH});return false;}}
   }
   int remove=-1;for(int i=0;i<(int)run.board.size();++i)if(visibleCell(i,l).w&&(remove<0||run.board[i].level<run.board[remove].level))remove=i;
   if(remove>=0){const int before=(int)run.board.size();queueVisibleDrag(visibleCell(remove,l),rouletteTrash(l),[before](){if((int)run.board.size()==before-1)++discards;else trace("OBS PVP overflow discard was not accepted");});return false;}
  }
  if(!run.tray.empty()){
   bool fits=false;for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x){auto b=run.tray[0];b.x=x;b.y=y;fits|=run.fits(b);}
   if(fits)tapBox(slotWindow(l.slot,0));else{queueVisibleDrag(slotWindow(l.slot,0),rouletteTrash(l));++discards;}return false;
  }
  const auto hit=SiegeOpponent::forecast(run,stats,cannonShell(),false);
  const auto shell=SiegeOpponent::forecast(run,stats,cannonShell(),true);
  bool useCannon=layout().cannon.w>0&&shell.legal&&!hit.lethal&&(shell.lethal||!hit.legal||shell.health+shell.shield/2>hit.health+hit.shield/2);
  bool grow=!hit.lethal&&!shell.lethal&&run.canSpin()&&run.freeCells()>=3&&consecutiveGrowth<2&&(run.board.size()<6||std::max(hit.health,shell.health)*5<run.enemyHp);
  if(tactical){const auto decision=SiegeOpponent::decide(run,stats,cannonShell(),Siege::foe.preview(Siege::foeStats),playerMind);grow=decision.action==SiegeOpponent::Grow;useCannon=decision.action==SiegeOpponent::Cannon;}
  if(grow){spinsBefore=run.spins;waitingAction=0;tapBox(l.spin);}
  else if(useCannon){waitingAction=2;tapBox(l.cannon);}
  else{if(run.board.empty()){trace("FAIL real PVP player has no legal formation attack");return true;}waitingAction=1;tapBox(l.attack);}
  return false;
 }
 if(phase==3){tapBox(Siege::resultButton());phase=4;return false;}
 if(phase==4){
  if(active||drawHandle!=MD_LOBBY)return false;trace("PASS actual PVP match finishes and returns through Core result button");
  const int count=getenv("CS_QA_PVP_MATCHES")?std::max(1,atoi(getenv("CS_QA_PVP_MATCHES"))):1;
  if(++match>=count){trace("PASS real PVP play tour");return true;}phase=1;return false;
 }
 return false;
}

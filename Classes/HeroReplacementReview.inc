// Isolated native presentation/input fixture; no acquisition or live-account edits.
static bool heroReplacementReview(){
 if(!review||!getenv("CS_HERO_REPLACEMENT_REVIEW"))return false;
 static int sample=0,phase=0,age=0,lastCheckpoint=-1;static bool skillCaptured=false;
 static std::vector<int> started;static std::string assets;
 const auto check=[](bool ok,const char* label){reviewTrace((std::string(ok?"PASS ":"FAIL ")+label).c_str());};
 const auto capture=[&](const char* label){char name[96];snprintf(name,sizeof(name),"replacement-%d-%s",sample,label);reviewCapture(name);};
 if(sample>=2||reviewCapturePending)return true;
 if(phase==0){
  SetPlayerHero(ROBIN);gCastleTutorialStep=CastleTutorial::Done;
  run=Run();run.roster=&roster;run.choosing=false;run.setBattleShape(0);run.setVitals(1000,100);run.configureGroup(ENEMY_SNAIL,1);
  run.enemyHp=run.enemyMax=1000000;run.enemyAttack=1;
  for(auto& enemy:run.monsterObjects)enemy.hp=enemy.maxHp=1000000;
  stats=Stats();stats.weapon=40;stats.weaponBy[0]=40;stats.weaponBy[1]=80;stats.realVitals=true;
  stats.crew[CREW_GRANDFA]=detailCrewStats(CREW_GRANDFA,1,60,ROBIN);
  Block strong;strong.family=Sword;strong.level=2;strong.x=strong.y=0;run.stampGeometry(strong);
  Block weak;weak.family=Sword;weak.x=run.shape.width-Wide(weak);weak.y=0;run.stampGeometry(weak);
  run.board={strong,weak};
  if(sample){Block elder;elder.family=MergeTrees::Role(CREW_GRANDFA);elder.crew=CREW_GRANDFA;elder.x=0;elder.y=2;run.board.push_back(elder);}
  check(run.boardResolved(),"native replacement uses legal actual weapon footprints");
  if(sample)check(run.linkCount(run.board.back())==1&&stats.crew[CREW_GRANDFA].heroSkill,"elder connects exactly one real weapon");
  entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;waveTransition=MergeCombat::WaveTransition();animation=0;spinFlightFrame=-1;pendingPass=false;
  enemyTurn=EnemyTurn();action=CombatAction();automaticMerge=AutomaticMerge();holdVitals=true;resetCastleSorties(true);updateHeroCostume(false);
  for(auto& shown:deckReveal)shown.age=MergeCombat::ResidentReveal::Duration;
  assets=QAAccountSnapshot();age=0;lastCheckpoint=-1;skillCaptured=false;started.clear();phase=1;return true;
 }
 if(phase==1){if(++age<40||deckArriving())return true;capture("ready");phase=2;return true;}
 if(phase==2){
  Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
  if(!core){check(false,"replacement Core pointer exists");return true;}
  const auto b=layout().attack;Touch t;const auto p=cocos2d::Director::getInstance()->convertToUI({b.x+b.w*.5f,b.y-b.h*.5f});t.setTouchInfo(985,p.x,p.y);
  core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);
  int attacks=0;for(const auto& shot:run.shots)attacks+=shot.skillActive&&shot.damage>0;
  check(run.attacking&&attacks==2,"Core attack queues exactly two weapon activations");
  check(!sample||(run.shots.front().block.family==Sword&&run.shots.front().block.x>0&&run.shots.back().block.crew==CREW_GRANDFA),"elder remains at its board turn rather than promoted first");
  phase=3;age=0;return true;
 }
 if(phase==3){
  if(++age>2400){check(false,"replacement native playback timeout");sample=2;return true;}
  if(run.attacking){
   const int checkpoint=run.nextShot*2+(run.contactShot>=0);
   if(checkpoint!=lastCheckpoint){lastCheckpoint=checkpoint;Run restored;check(restored.decode(run.encode()),"native in-flight replacement journal roundtrips");}
   if(action.index>=0&&action.index<(int)run.shots.size()&&run.shots[action.index].skillActive&&run.shots[action.index].damage>0&&
     std::find(started.begin(),started.end(),action.index)==started.end()){
    started.push_back(action.index);char line[180];snprintf(line,sizeof(line),"OBS native activation sample=%d index=%d crew=%d kind=%d skill=%d home=%.1f cast=%.1f",sample,action.index,run.shots[action.index].block.crew,action.kind,action.skill,action.homeX,action.castX);reviewTrace(line);
   }
   if(sample&&!skillCaptured&&action.index>=0&&action.index<(int)run.shots.size()&&run.shots[action.index].block.crew==CREW_GRANDFA&&action.time.elapsed>=action.heroStart+4){skillCaptured=true;capture("skill");}
   return true;
  }
  check(started.size()==2,"native playback launches two attacks with or without elder");
  check(QAAccountSnapshot()==assets,"replacement preserves account equipment and balances");
  capture("returned");phase=4;return true;
 }
 if(phase==4){if(++sample==2)reviewTrace("DONE hero skill replacement native review");phase=0;return true;}
 return true;
}

// Explicit local marketing capture fixtures; never real acquisition evidence.
void storeCaptureReview(const Layout& l){
 static int phase=0,wait=0;static bool done=false;
 if(done||reviewCapturePending)return;
 const std::string mode=getenv("CS_STORE_CAPTURE_REVIEW");
 if(phase==0){
  cocos2d::Director::getInstance()->setDisplayStats(false);
  HeroFragmentsEnsure();robin.heroFragments[DIANA]=robin.heroFragments[MAXX]=100;
  SetPlayerHero(ROBIN);configure();holdVitals=true;
  robin.castle=mode=="cannon"?18:3;robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=(1u<<(robin.castle+1))-1;
  CastleMenuModel::Turret(robin.castleProgress,robin.castle)=3;
  run=Run();run.roster=&roster;run.setBattleShape(robin.castle);run.stage=robin.castle;run.wave=mode=="cannon"?14:2;run.choosing=false;
  run.setVitals(1200,240);run.lives=1200;run.guard=240;run.battleEnergy=5;run.enemyHp=run.enemyMax=mode=="cannon"?500000:12000;run.enemyAttack=40;
  reviewEnemyNpc=mode=="cannon"?ENEMY_BAHAMUT:ENEMY_SNAIL;
  stats.weapon=120;stats.partyAttack[0]=stats.partyAttack[1]=50;
  auto seat=[&](int family,int level,int crew){Block b;b.family=family;b.level=level;b.crew=crew;
   for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x){b.x=x;b.y=y;if(run.fits(b)){run.board.push_back(b);return;}}
  };
  seat(Sword,2,-1);seat(Armor,1,-1);seat(Boots,1,-1);seat(Gloves,1,-1);
  for(int c:{4,3,6,0,5})seat(MergeTrees::Role(c),MergeTrees::Star(c),c);
  for(const auto& b:run.board)if(b.crew>=0)deckReveal[b.crew].age=MergeCombat::ResidentReveal::Duration;
  action=CombatAction();enemyTurn=EnemyTurn();animation=0;introElapsed=-1;entryElapsed=MergeCastleTransition::Duration;startEventElapsed=-1;
  waveTransition=MergeCombat::WaveTransition();turretFire.age=-1;spinFlightFrame=-1;spinDrops.clear();combatNumbers.clear();
  automaticMerge=AutomaticMerge();pendingPass=false;refillPending=false;heartDisplay=5;spentHeart=-1;portraitCameraY=0;
  entryChoiceOpen=resumePromptOpen=quitPromptOpen=false;resumePromptChecked=true;finger=picked=-1;touchDisable=false;
  heroHealthDisplay=MergeCombat::AnimatedValue();heroHealthDisplay.set(run.lives);heroHealthDisplay.advance(1);
  enemyHealthDisplay=MergeCombat::AnimatedValue();enemyHealthDisplay.set(run.enemyHp);enemyHealthDisplay.advance(1);
  guardDisplay=MergeCombat::AnimatedValue();guardDisplay.set(run.guard);guardDisplay.advance(1);
  updateHeroCostume(false);resetCastleSorties(true);rememberReelSymbols();phase=1;return;
 }
 if(++wait>1800){reviewTrace("FAIL store capture timeout");done=true;return;}
 if(phase==1){
  if(entering()||introActive()||deckArriving()||!enemyBodyKnown||!allyBodyKnown)return;
  if(wait<90)return;
  if(mode=="formation"){reviewCapture("gameplay");reviewTrace("DONE store capture");done=true;return;}
  reviewTap(mode=="cannon"?l.cannon:mode=="reel"?l.spin:l.attack);phase=2;return;
 }
 const bool ready=mode=="cannon"?action.index>=0&&turretFire.age>=turretFire.release+turretFire.flight:
  mode=="reel"?spinFlying()&&spinFlightFrame>=10:
  action.index>=0&&action.heroVisual&&action.contactIndex>0;
 if(ready){reviewCapture("gameplay");reviewTrace("DONE store capture");done=true;}
}

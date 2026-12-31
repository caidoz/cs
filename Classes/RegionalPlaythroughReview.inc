// Prepared gear and vitals, actual Core actions and actual reward confirmation.
// No claim that this is a fresh account's natural acquisition or pacing.
namespace RegionalPlaythroughReview {
static bool ready=false,done=false;static int lastWave=-1,wait=0,actions=0;
static void tap(const Box& b){Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return;cocos2d::Touch t;t.setTouchInfo(992,b.x+b.w/2,DY-(b.y-b.h/2));core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);}
void tick(const Layout& l){
 if(!getenv("CS_REGIONAL_PLAYTHROUGH")||!crewSampleReady||done||reviewCapturePending)return;
 if(!ready){
  reviewEnemyNpc=-1;run=Run();run.choosing=false;run.drafted=true;run.roster=&roster;run.setBattleShape(0,0);
  run.setVitals(100000,0);run.lives=run.maxLives;run.guard=0;
  stats.weapon=150;stats.partyAttack[0]=stats.partyAttack[1]=0;holdVitals=true;ownedDifficultyRoster=Roster();
  run.enemyHp=run.enemyMax=waveHp(0,0);run.enemyAttack=waveAttack(0,0);
  const int families[]={Sword,Sword,Sword,Sword,Boots};
  for(int family:families){Block b;b.family=family;b.level=family==Boots?3:1;bool placed=false;for(int y=0;y<4&&!placed;++y)for(int x=0;x<4&&!placed;++x){b.x=x;b.y=y;if(run.fits(b)){run.board.push_back(b);placed=true;}}if(!placed){reviewTrace("FAIL playthrough fixture packing");done=true;return;}}
  action=CombatAction();enemyTurn=EnemyTurn();ready=true;wait=90;
  reviewTrace("INFO prepared playthrough: four wooden weapons, level-3 boots, no owned crew, weapon power 150, hero HP 100000; no natural acquisition/pacing claim");return;
 }
 if(wait>0){--wait;return;}
 if(run.lost){reviewTrace("FAIL continuous region playthrough lost");done=true;return;}
 if(RewardPopup::open()){
  if(!RewardPopup::chestOpened){tap({DX/2-20,(int)(GachaChestBaseY()+112*DX/640.f)+20,40,40});wait=20;return;}
  if(RewardPopup::waitingForNext()){tap({DX/2-20,DY/2+20,40,40});return;}
  if(!RewardPopup::ready())return;
  reviewCapture(run.pendingRegionClear?"playthrough-region-reward":"playthrough-wave-reward");
  if(run.pendingRegionClear)reviewTrace("PASS continuous playthrough reached all fifteen actual encounters and region reward");
  tap({RewardPopup::bx,RewardPopup::by,RewardPopup::bw,RewardPopup::bh});wait=40;return;
 }
 if(run.attacking||entering()||introActive()||deckArriving()||waveTransition.active()||startEventActive()||automaticMerge.active()||animation)return;
 if(run.wave!=lastWave){lastWave=run.wave;char line[180];snprintf(line,sizeof(line),"PLAYTHROUGH_WAVE wave=%d npc=%d count=%d hp=%lld supply=%d",run.wave+1,combatEnemyNpc(),run.groupCount,run.monsterHealth(),run.battleEnergy);reviewTrace(line);char name[60];snprintf(name,sizeof(name),"playthrough-wave-%02d",run.wave+1);reviewCapture(name);return;}
 for(int i=0;i<(int)run.board.size();++i)for(int j=0;j<(int)run.board.size();++j)if(i!=j&&run.mergeable(run.board[i],run.board[j])){
  Run trial=run;const auto target=run.board[j];if(!trial.place(false,i,target.x,target.y,false)||trial.mergeSeq==run.mergeSeq)continue;
  const Box from=blockBox(run.board[i],l),to=blockBox(run.board[j],l);Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return;
  const auto before=run.mergeSeq;cocos2d::Touch t;t.setTouchInfo(993,from.x+from.w/2,DY-(from.y-from.h/2));core->onTouchBegan(&t,nullptr);t.setTouchInfo(993,to.x+to.w/2,DY-(to.y-to.h/2));core->onTouchMoved(&t,nullptr);core->onTouchEnded(&t,nullptr);
  if(run.mergeSeq==before){reviewTrace("FAIL continuous native merge drag");done=true;return;}reviewTrace("PASS continuous native merge drag");wait=30;return;
 }
 if(++actions>120){reviewTrace("FAIL continuous region exceeds 120 paid actions");done=true;return;}
 if(run.battleEnergy<=0){reviewTrace("FAIL continuous region supply exhausted");done=true;return;}
 Run artillery=run;long long cannon=0;
 if(artillery.fireCannon(stats,cannonShell())){const auto hp=artillery.monsterHealth();while(artillery.step()){}cannon=hp-artillery.monsterHealth();}
 const long long formation=run.preview(stats);
 const bool useCannon=run.battleEnergy>=3&&cannon>formation;
 tap(useCannon?l.cannon:l.attack);
 if(!run.attacking){reviewTrace("FAIL continuous paid Core action");done=true;return;}
 wait=4;
}
}

void nativeVanishStrideReview(const Layout& l){
 static int phase=0,warm=0,shot=0,deadBorn=0;static std::string account,model;
 if(reviewCapturePending||phase==3)return;
 if(phase==0){
  entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;waveTransition=MergeCombat::WaveTransition();combatTurnText.reset();
  if(++warm<60)return;
  bool moving=true;int paths=0;
  for(int wave:{1,4}){run=Run();run.roster=&roster;run.stage=1;run.campaignStage=1;run.wave=wave;run.choosing=false;run.setVitals(1000000,0);run.enemyHp=run.enemyMax=100000;
   run.configureGroup(wave==4?ENEMY_TREE_RED:ENEMY_SNAIL,2);beginEnemyTurn();
   for(const auto& walker:enemyTurn.walkers)for(const auto* path:{&walker.inbound,&walker.outbound})if(path->ticks()){
    ++paths;for(size_t i=1;i+1<path->distance.size();++i)if(path->distance[i]<path->distance.back()-.001f)moving=moving&&path->distance[i]-path->distance[i-1]>=.999f;
   }
  }
  reviewTrace(moving&&paths>0?"PASS real ordinary and slowed boss walk paths advance at least one pixel per moving tick":"FAIL native walk still pauses");
  run=Run();run.roster=&roster;run.stage=1;run.campaignStage=1;run.wave=1;run.choosing=false;run.setVitals(1000000,0);run.enemyHp=run.enemyMax=100;run.configureGroup(ENEMY_SNAIL,2);run.setShape(castleShape(0));
  Block sword;sword.family=Sword;sword.level=1;sword.x=sword.y=0;run.board={sword};run.tray.clear();holdVitals=true;reviewEnemyNpc=-1;
  action=CombatAction();enemyTurn=EnemyTurn();animation=0;refillPending=false;refillElapsed=-1;clearMonsterVanish();account=QAAccountSnapshot();phase=1;warm=0;return;
 }
 if(phase==1){if(++warm<20)return;
  if(warm==20){reviewCapture("native-before-cannon");return;}
  const bool cannon=run.fireCannon(100000);while(run.step()){}captureMonsterVanish();run.attacking=false;run.shots.clear();
  reviewTrace(cannon&&run.monsterHealth()==0&&!monsterVanishPoses.empty()?"PASS cannon lethal settlement retains native VANISHDRAW poses":"FAIL cannon corpse missing");model=run.encode();deadBorn=ticks;phase=2;return;
 }
 const int age=ticks-deadBorn;
 const int at[]={1,8,20,31};
 if(age<at[shot])return;
 reviewTrace(QAAccountSnapshot()==account&&run.encode()==model?"PASS native death rendering preserves settled damage and account":"FAIL death rendering changed settlement");
 reviewTrace(shot==3?monsterVanishDraws==0?"PASS native vanish expires once":"FAIL corpse remains":monsterVanishDraws>0?"PASS existing VANISHDRAW still visible after lethal contact":"FAIL instantaneous corpse disappearance");
 char name[80];snprintf(name,sizeof(name),"native-vanish-%d",shot);reviewCapture(name);
 if(++shot==4){reviewTrace("DONE native vanish stride review");phase=3;}
}

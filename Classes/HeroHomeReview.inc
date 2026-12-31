// Isolated rendering fixtures; ordinary play never enters this review.
void heroHomeReview(const Layout& l){
 static int sample=0,hold=0;static std::string model,account;
 if(reviewCapturePending||sample>=3)return;
 if(hold==0){
  entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;
  waveTransition=MergeCombat::WaveTransition();action=CombatAction();enemyTurn=EnemyTurn();
  animation=0;refillPending=false;refillElapsed=-1;combatTurnText.reset();
  run=Run();run.roster=&roster;run.stage=1;run.campaignStage=1;run.wave=sample==2?4:1;
  run.choosing=run.attacking=run.lost=false;run.setVitals(10000,0);run.enemyHp=run.enemyMax=10000;
  run.configureGroup(sample==2?ENEMY_TREE_RED:ENEMY_SNAIL,sample==1?3:1);
  run.setShape(castleShape(0));run.board.clear();run.tray.clear();
  heroSortieAge=CastleSortieFrames;
  holdVitals=true;reviewEnemyNpc=-1;bossArrivalAge=BossArrivalDuration;
  combatFocusGain=0;account=QAAccountSnapshot();model=run.encode();
 }
 if(++hold<45)return;
 const int home=monsterHeroX(l);
 reviewTrace(home+32*l.scale<=DX*.5f&&combatHeroHomeX(l)==home&&std::abs(drawnPartyX[0]-home)<1.f?
  "PASS resting front hero and shared native return home remain before midpoint":"FAIL hero home crosses midpoint");
 reviewTrace(run.encode()==model&&QAAccountSnapshot()==account?"PASS hero home preserves model and account":"FAIL hero home changes model or account");
 char line[160];snprintf(line,sizeof(line),"HERO_HOME sample=%d requested=%d home=%d drawn=%.1f midpoint=%.1f",sample,requestedMonsterHeroX(l),home,drawnPartyX[0],DX*.5f);reviewTrace(line);
 const char* names[]={"hero-home-single","hero-home-group","hero-home-boss"};reviewCapture(names[sample]);
 hold=0;if(++sample==3)reviewTrace("DONE hero home midpoint review");
}

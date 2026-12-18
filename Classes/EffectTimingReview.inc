// Isolated funded fixture: attack, cannon, paid roulette, with real Core input.
void effectTimingReview(const Layout& l){
 static int phase=0,turn=0,age=0;static long long before=0,expected=0;static bool spun=false;
 if(reviewCapturePending||phase==4)return;
 if(phase==0){
  run=Run();run.roster=&roster;run.choosing=false;run.stage=run.wave=0;run.setBattleShape(0);run.setVitals(1000000,0);run.lives=run.maxLives;run.guard=0;run.setCastleHealth(1000000);
  run.enemyHp=run.enemyMax=1000000000;run.enemyAttack=1;run.configureGroup(ENEMY_SNAIL,1);run.encounterRules=1;
  run.families[0]=MergeTrees::Role(15);run.families[1]=Sword;run.families[2]=Armor;
  Block crew;crew.family=MergeTrees::Role(15);crew.crew=15;crew.level=MergeTrees::Star(15);crew.x=crew.y=0;run.board={crew};
  stats.crew[15]=detailCrewStats(15,1,20,ROBIN);stats.crew[15].element=0;stats.crew[15].status=-1;stats.crew[15].fire=false;
  entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;startEventElapsed=-1;waveTransition=MergeCombat::WaveTransition();animation=0;spinFlightFrame=-1;pendingPass=false;holdVitals=true;
  enemyTurn=EnemyTurn();action=CombatAction();resetCastleSorties(true);deckReveal[15].age=MergeCombat::ResidentReveal::Duration;updateHeroCostume(false);
  phase=1;age=0;return;
 }
 if(phase==1){
  if(++age<35||deckArriving()||spinFlying())return;
  before=run.monsterHealth();Run quote=run;
  if(turn==0){if(!quote.attack(stats)){reviewTrace("FAIL effect attack quote");phase=4;return;}while(quote.step()){}expected=before-quote.monsterHealth();}
  else if(turn==1){if(!quote.fireCannon(stats,cannonShell())){reviewTrace("FAIL effect cannon quote");phase=4;return;}while(quote.step()){}expected=before-quote.monsterHealth();}
  else expected=run.dot;
  const Box button=turn==0?l.attack:turn==1?l.cannon:l.spin;
  Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
  if(!core){reviewTrace("FAIL effect Core missing");phase=4;return;}
  cocos2d::Touch touch;touch.setTouchInfo(995,button.x+button.w/2,DY-(button.y-button.h/2));core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);
  if(turn<2&&!run.attacking){reviewTrace("FAIL effect paid input");phase=4;return;}
  if(turn==2&&animation<=0&&!spinFlying()){reviewTrace("FAIL effect roulette input");phase=4;return;}
  phase=2;age=0;spun=false;return;
 }
 if(phase==2){
  ++age;
  if(turn==2&&(animation>0||spinFlying())){spun=true;if(run.dotTurns!=1){reviewTrace("FAIL effect aged on presentation frames");phase=4;}return;}
  if(run.attacking||pendingPass||deckArriving()||age<3)return;
  const int remaining=turn==0?2:turn==1?1:0;
  char line[220];snprintf(line,sizeof(line),"EFFECT_TURN action=%d remaining=%d expected=%lld actual=%lld energy=%d",turn,run.dotTurns,expected,before-run.monsterHealth(),run.battleEnergy);reviewTrace(line);
  if(expected!=before-run.monsterHealth()||run.dotTurns!=remaining||run.battleEnergy!=Run::BattleEnergyMax-turn-1||(turn==2&&!spun)){reviewTrace("FAIL effect lifetime/contact/paid action");phase=4;return;}
  Run restored;restored.roster=&roster;const auto wire=run.encode();if(!restored.decode(wire)||restored.encode()!=wire){reviewTrace("FAIL effect native save");phase=4;return;}
  reviewTrace("PASS effect native save remaining lifetime");reviewCapture(turn==0?"effects-01-applied-2":turn==1?"effects-02-cannon-1":"effects-03-expired-0");
  ++turn;phase=1;age=0;
  if(turn==3){reviewTrace("PASS effect physical application then cannon and roulette expiry");reviewTrace("DONE effect timing native review");phase=4;}
 }
}

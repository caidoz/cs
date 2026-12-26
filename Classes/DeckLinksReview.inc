// Prepared isolated cards/vitals; this is not natural acquisition evidence.
void deckLinksReview(const Layout& l){
 static int sample=0,phase=0,age=0;static bool transfer=false;static long long before=0,quote=0;
 if(reviewCapturePending||phase==9)return;
 const auto capture=[&](const char* state){char name[96];snprintf(name,sizeof(name),"deck-links-%02d-%s",sample,state);reviewCapture(name);};
 if(phase==0){
  if(sample==5){reviewTrace("DONE deck equipment links native review");phase=9;return;}
  run=Run();run.roster=&roster;run.choosing=false;run.setBattleShape(0);run.setVitals(1000,0);run.lives=500;run.guard=0;run.setCastleHealth(1000);
  run.enemyHp=run.enemyMax=50000;run.enemyAttack=8;run.configureGroup(ENEMY_SNAIL,1);stats.weapon=60;stats.realVitals=true;stats.partyAttack[0]=stats.partyAttack[1]=0;
  for(auto& family:stats.armor)for(auto& n:family)n=20;
  int crew=sample<2?6:2;if(sample==3)for(int c=0;c<64;++c)if(BattleStrategy::shielder(c)){crew=c;break;}
  stats.crew[crew]=detailCrewStats(crew,1,60,hero.type);
  const auto make=[&](int family,int x,int y){Block b;b.family=family;b.x=x;b.y=y;run.stampGeometry(b);
      if(family==Sword&&Tall(b)>Wide(b))SetTurns(b,1);return b;};
  const int family=Run::linkFamily(crew),targetX=family==Sword?1:2;
  const auto primary=make(family,targetX,0);const int row=Tall(primary);
  Block source;source.family=MergeTrees::Role(crew);source.crew=crew;source.level=MergeTrees::Star(crew);source.x=targetX-1;source.y=row-1;
  run.board={source,primary,make(family,targetX,row)};
  const auto support=[&](int part,int preferredX,int preferredY){
      Block b=make(part,preferredX,preferredY);if(run.fits(b)){run.board.push_back(b);return;}
      for(int y=0;y<run.shape.height;++y)for(int x=0;x<run.shape.width;++x){b.x=x;b.y=y;if(run.fits(b)&&run.linkCount(b)){run.board.push_back(b);return;}}
  };
  if(sample<2){support(Gloves,targetX+Wide(primary),0);support(Gloves,targetX+Wide(primary),row);}
  else{support(Boots,targetX+Wide(primary),0);support(Helm,targetX+Wide(primary),row);support(Pants,targetX,row*2);}
  if(sample==0){bool detached=false;for(int y=run.shape.height-Tall(source);y>=0&&!detached;--y)for(int x=run.shape.width-1;x>=0;--x){
      run.board[0].x=x;run.board[0].y=y;if(run.fits(run.board[0],0)&&!run.linkCount(run.board[0])){detached=true;break;}}
      if(!detached){reviewTrace("FAIL no legal detached native layout");phase=9;return;}
  }
  if(sample==4){run.board.back().x=run.board[1].x;run.board.back().y=run.board[1].y;}
  else if(!run.boardResolved()){reviewTrace("FAIL actual equipment footprints overlap");phase=9;return;}
  entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;waveTransition=MergeCombat::WaveTransition();animation=0;spinFlightFrame=-1;pendingPass=false;holdVitals=true;
  enemyTurn=EnemyTurn();action=CombatAction();automaticMerge=AutomaticMerge();resetCastleSorties(true);deckReveal[crew].age=MergeCombat::ResidentReveal::Duration;updateHeroCostume(false);
  phase=1;age=0;transfer=false;return;
 }
 if(phase==1){if(++age<50||deckArriving())return;capture("ready");phase=2;return;}
 if(phase==2){
  if(sample==4){const auto wire=run.encode();reviewTap(l.attack);reviewTap(l.cannon);reviewTap(l.spin);
   if(run.attacking||run.battleEnergy!=5||run.encode()!=wire){reviewTrace("FAIL native overlap action bypass");phase=9;return;}
   reviewTrace("PASS native overlap blocks attack cannon spin and energy spending");capture("blocked");++sample;phase=0;return;
  }
  before=run.monsterHealth();quote=run.preview(stats);reviewTap(l.attack);
  if(!run.attacking){reviewTrace("FAIL deck links actual Core attack");phase=9;return;}
  Run copy;copy.roster=&roster;const auto wire=run.encode();if(!copy.decode(wire)||copy.encode()!=wire){reviewTrace("FAIL deck links recipient queue save");phase=9;return;}
  int casts=0;for(const auto& shot:run.shots)if(shot.block.family<Roles&&shot.skillActive)++casts;
  if(casts!=(sample==0?0:2)){reviewTrace("FAIL deck links all adjacent recipient casts");phase=9;return;}
  phase=3;return;
 }
 if(phase==3){
  if(run.attacking){
   if(!transfer&&action.index>=0&&run.shots[action.index].block.family<Roles&&action.time.elapsed>=12){capture("transfer");transfer=true;}
   return;
  }
  char trace[256];snprintf(trace,sizeof(trace),"DECK_LINK_CASE case=%d expected=%lld delivered=%lld hp=%lld guard=%lld energy=%d",sample,quote,before-run.monsterHealth(),run.lives,run.guard,run.battleEnergy);reviewTrace(trace);
  if(quote!=before-run.monsterHealth()||run.battleEnergy!=4){reviewTrace("FAIL deck links delivered strength or action cost");phase=9;return;}
  capture("result");++sample;phase=0;
 }
}

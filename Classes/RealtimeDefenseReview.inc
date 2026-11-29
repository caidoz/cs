void defenseReview(const Layout& l){
 static int phase=0,captures=0;static bool rolling=false,shot=false,multiple=false,skill=false,cannon=false,regen=false,native=false;
 static float spinStarted=0,pauseTime=0,dragStarted=0;static unsigned mergeBefore=0;static Box dragFrom,dragTo;static long long hp=0;static std::string saved;
 if(reviewCapturePending||phase==9)return;
 auto capture=[&](const char* name){reviewCapture(name);++captures;};
 if(phase==0){
  SetPlayerHero(DIANA);configure();entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;run.choosing=false;
  animation=0;pendingPass=false;automaticMerge=AutomaticMerge();spinFlightFrame=-1;run.board.clear();run.tray.clear();
  for(int c:{0,1}){Block b;b.crew=c;b.family=MergeTrees::Role(c);b.level=MergeTrees::Star(c);b.x=c*2;b.y=0;run.board.push_back(b);stats.crew[c].power=100;deckReveal[c].age=MergeCombat::ResidentReveal::Duration;}
  defenseReset();defense.baseEnemyHp=2000;defense.hp=defense.maxHp=10000;hp=defense.hp;
  saved=robin.mergeRouletteRun;capture("defense-00-ready");phase=1;return;
 }
 if(phase==1){
  if(defense.time<1.3f)return;
  spinStarted=defense.time;reviewTap(l.spin);rolling=animation>0;reviewTrace(rolling?"PASS real spin input while defense runs":"FAIL spin input during defense");phase=2;return;
 }
 if(!shot&&defenseRangedShots>0&&defenseImpacts>0){shot=true;reviewTrace("PASS automatic native crew bullets land without pressing attack");capture("defense-02-auto-hits");return;}
 if(!multiple&&defense.enemies.size()>=3){multiple=true;reviewTrace("PASS multiple enemies advance concurrently");capture("defense-03-multiple-enemies");return;}
 if(phase==2&&rolling&&animation>0&&defense.time>spinStarted+.3f){
  reviewTrace("PASS defense clock advances during roulette animation");capture("defense-01-spin-under-pressure");phase=3;return;
 }
 if(phase==3&&animation==0&&!spinFlying()&&!automaticMerge.active()&&defense.time>5){
  reviewTap(l.attack);skill=defenseCasting;reviewTrace(skill?"PASS manual hero skill starts native motion events":"FAIL hero skill input");capture("defense-04-hero-skill");phase=4;return;
 }
 if(!native&&skill&&nativeSkill.spawned>0){native=true;reviewTrace("PASS hero motion creates original native skill objects during automatic fire");}
 if(phase==4&&defense.time>8&&animation==0&&!spinFlying()&&!automaticMerge.active()){
  run.board.clear();
  for(int c:{0,1}){Block b;b.crew=c;b.family=MergeTrees::Role(c);b.level=MergeTrees::Star(c);b.x=c*2;b.y=0;run.board.push_back(b);}
  for(int x=0;x<2;++x){Block b;b.family=Gloves;b.level=1;b.x=x;b.y=2;run.board.push_back(b);}
  dragFrom=blockBox(run.board[3],l);dragTo=blockBox(run.board[2],l);mergeBefore=run.mergeSeq;dragStarted=defense.time;
  MergeRouletteTouch(0,105,dragFrom.x+dragFrom.w*.5f,dragFrom.y-dragFrom.h*.5f);phase=40;return;
 }
 if(phase==40&&defense.time>dragStarted+.3f){
  MergeRouletteTouch(1,105,dragTo.x+dragTo.w*.5f,dragTo.y-dragTo.h*.5f);
  MergeRouletteTouch(2,105,dragTo.x+dragTo.w*.5f,dragTo.y-dragTo.h*.5f);
  reviewTrace(run.mergeSeq>mergeBefore&&defense.time>dragStarted&&!run.attacking?"PASS real drag merge while enemies keep advancing":"FAIL realtime manual merge");
  capture("defense-05-live-merge");phase=41;return;
 }
 if(phase==41&&animation==0&&!automaticMerge.active()){
  reviewTap(l.cannon);cannon=defense.cannon>0;reviewTrace(cannon?"PASS manual cannon fires on its own cooldown":"FAIL cannon input");capture("defense-06-cannon");phase=5;return;
 }
 if(!regen&&defenseRegens>1){regen=true;reviewTrace("PASS local spin resources regenerate in real time");}
 if(phase==5&&defense.time>15){
  defense.hp=defense.maxHp=10000;run.lost=false;defenseSync();
  RealtimeDefense::Enemy breach;breach.id=defense.nextId++;breach.npc=stageEnemyNpc(0);breach.x=.66f;breach.hp=breach.maxHp=1000000000;defense.enemies.push_back(breach);
  reviewTap(l.exit);pauseTime=defense.time;phase=6;return;
 }
 if(phase==6){
  reviewTrace(quitPromptOpen&&defense.time==pauseTime?"PASS pause prompt freezes defense clock":"FAIL defense pause");
  quitPromptOpen=false;phase=7;return;
 }
 if(phase==7&&(defense.time>17||run.lost)){
  reviewTrace(defense.castleHits>0&&defense.hp<hp?"PASS enemies reaching the line damage castle over time":"FAIL castle breach damage");
  reviewTrace(rolling&&shot&&multiple&&skill&&cannon&&regen&&native&&!run.attacking?"PASS defense continues independently of turn actions":"FAIL defense state isolation");
  reviewTrace(saved==robin.mergeRouletteRun?"PASS experimental battle does not overwrite turn save":"FAIL turn save changed");
  capture("defense-07-breach");phase=8;return;
 }
 if(phase==8){
  defense.enemies.clear();defense.wave=2;defense.spawned=8;defense.hp=defense.maxHp;defense.advance(1.f/60,stageEnemyNpc(0));
  defenseCasting=false;action=CombatAction();defenseSync();phase=10;return;
 }
 if(phase==10){reviewTrace(defense.won?"PASS three-wave defense victory state":"FAIL defense victory");capture("defense-08-victory");phase=11;return;}
 if(phase==11){
  reviewTap(l.attack);reviewTrace(!active||drawHandle==MD_LOBBY?"PASS victory button returns to lobby":"FAIL victory exit");
  reviewTrace("DONE realtime defense review");phase=9;
 }
}

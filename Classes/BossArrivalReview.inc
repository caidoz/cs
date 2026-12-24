// Isolated native presentation fixture. Never used by an ordinary account.
void bossArrivalReview(const Layout& l){
 static int phase=0,sample=0,warmup=0,requests=0,played=0;
 static std::string model,account;static bool captured=false,late=false;
 static float turnAge=-1;
 if(reviewCapturePending||phase==9)return;
 if(phase==0){
  entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;
  waveTransition=MergeCombat::WaveTransition();action=CombatAction();enemyTurn=EnemyTurn();
  if(++warmup<60)return;
  phase=1;
 }
 if(phase==1){
  run=Run();run.roster=&roster;run.stage=0;run.wave=sample==0?1:sample==3?14:4;
  run.choosing=run.attacking=run.lost=false;run.setVitals(10000,0);run.enemyHp=run.enemyMax=10000;holdVitals=true;
  run.setShape(castleShape(0));Block sword;sword.family=Sword;sword.level=1;run.board={sword};run.tray={sword};
  const int npc=sample==0?ENEMY_SNAIL:sample==3?ENEMY_FROG:ENEMY_TREE;run.configureMonster(npc);reviewEnemyNpc=npc;
  action=CombatAction();enemyTurn=EnemyTurn();animation=0;refillPending=false;refillElapsed=-1;
  bossArrivalAge=BossArrivalDuration;combatTurnText.reset();combatTurnText.show(false);
  option.se=sample!=2;StopGameSfx();requests=GameSfxRequestCount();played=GameSfxPlayedCount();
  waveTransition.begin();waveTransition.age=MergeCombat::WaveTransition::EnterStart-1;
  model=run.encode();account=QAAccountSnapshot();captured=late=false;turnAge=-1;phase=2;return;
 }
 if(phase==2){
  const bool boss=sample>0;
  if(boss&&bossArrivalVisible()&&turnAge<0)turnAge=combatTurnText.age;
  if(!captured&&(boss?bossArrivalVisible()&&bossArrivalAge>=.50f:waveTransition.age>=MergeCombat::WaveTransition::EnterStart+20)){
   const bool correct=boss?bossArrivalVisible()&&!bossArrivalName.empty():!bossArrivalVisible();
   reviewTrace(correct?"PASS boss-only arrival and actual enemy name":"FAIL boss arrival eligibility or name");
   reviewTrace(GameSfxRequestCount()-requests==(boss?2:1)?"PASS one warning plus summon cue; no repeated draw sound":"FAIL boss arrival sound count");
   if(sample==2)reviewTrace(GameSfxPlayedCount()==played?"PASS muted boss arrival plays no voice":"FAIL boss arrival ignored SFX mute");
   else if(boss)reviewTrace(GameSfxPlayedCount()-played==2&&audioID[M_EMERGENCY]>=0&&AudioEngine::getDuration(audioID[M_EMERGENCY])>1.f?"PASS dedicated boss warning decoded and playing":"FAIL boss warning decode or voice count");
   if(boss)reviewTrace(combatTurnText.age==turnAge?"PASS turn presentation waits behind boss banner":"FAIL overlapping boss and turn clocks");
   char name[64];snprintf(name,sizeof(name),"boss-arrival-%d-hold",sample);reviewCapture(name);captured=true;return;
  }
  if(boss&&!late&&bossArrivalAge>=1.60f&&bossArrivalVisible()){
   char name[64];snprintf(name,sizeof(name),"boss-arrival-%d-late",sample);reviewCapture(name);late=true;return;
  }
  if(captured&&!waveTransition.active()&&(!boss||!bossArrivalVisible())){
   if(boss&&combatTurnText.age<=turnAge)return;
   if(boss)reviewTrace(combatTurnText.visible()?"PASS turn banner resumes after boss warning":"FAIL lost turn banner after boss warning");
   reviewTrace(model==run.encode()&&account==QAAccountSnapshot()?"PASS boss presentation preserves combat and ownership":"FAIL boss presentation changed model or account");
   if(boss)reviewTrace(GameSfxRequestCount()-requests==2?"PASS boss warning emitted exactly once":"FAIL repeated boss warning");
   if(sample==1){reviewCapture("boss-arrival-expired");phase=3;return;}
   phase=3;
  }
 }
 if(phase==3){
  if(++sample<4){phase=1;return;}
  holdVitals=false;reviewEnemyNpc=-1;option.se=true;reviewTrace("DONE boss arrival review");phase=9;
 }
}

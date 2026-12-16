// Declared presentation fixture. No proc RNG, save, ownership or battle rewards.
namespace BattleStatusReview {
static int phase=0,frames=0,captureCount=0;static bool pending=false,done=false;
static std::string account;
void prepare(){
 if(!review||!getenv("CS_BATTLE_STATUS_REVIEW")||!crewSampleReady||done)return;
 if(account.empty())account=QAAccountSnapshot();
 std::memset(hero.debuf,0,sizeof(hero.debuf));std::memset(hero.debufRemainTurn,0,sizeof(hero.debufRemainTurn));
 if(phase==1){hero.debuf[STUN]=FPS*10;hero.debufRemainTurn[STUN]=2;}
 if(phase==2){hero.debuf[SLOW]=FPS*10;hero.debufRemainTurn[SLOW]=3;}
 if(phase==3)for(int i=0;i<5;++i){hero.debuf[i]=FPS*10;hero.debufRemainTurn[i]=3;}
 if(phase>=6){
  static bool tacticalReady=false;
  if(!tacticalReady){
   run=Run();run.choosing=false;run.drafted=true;run.stage=0;run.wave=14;
   run.setShape(castleShape(0));run.setVitals(100000,0);run.lives=run.maxLives;
   run.enemyHp=run.enemyMax=90000;run.enemyAttack=0;run.configureGroup(ENEMY_FROG,3);
   reviewEnemyNpc=ENEMY_FROG;stats.partyAttack[0]=stats.partyAttack[1]=0;
   holdVitals=true;enemyTurn=EnemyTurn();action=CombatAction();animation=0;
   entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;startEventElapsed=-1;
   heroSortieAge=CastleSortieFrames;waveTransition=MergeCombat::WaveTransition();
   tacticalReady=true;
  }
  for(auto& n:run.heroDebuff)n=0;for(auto& n:run.enemyDebuff)n=0;
  for(auto& unit:run.monsterObjects)for(auto& n:unit.debuff)n=0;
  if(phase==6)run.heroDebuff[3]=1;
  if(phase==7)run.heroDebuff[2]=2;
  if(phase==8){run.enemyDebuff[2]=2;for(auto& unit:run.monsterObjects)unit.debuff[2]=2;}
  if(phase==9)for(int i=0;i<5;++i){run.heroDebuff[i]=run.enemyDebuff[i]=i==3?1:2;for(auto& unit:run.monsterObjects)unit.debuff[i]=i==3?1:2;}
 }
}
void capture(const char* name){reviewCapture(name);++captureCount;}
void draw(){
 if(!review||!getenv("CS_BATTLE_STATUS_REVIEW")||!crewSampleReady||done)return;
 if(reviewCapturePending)return;
 if(phase==4){
  BattleStatusView::List all;for(int i=0;i<BattleStatusView::Count;++i)BattleStatusView::add(all,i,i+1,i%4);
  const int idle=std::max(0,GetHeroLoopMotion(hero.cmf,HEROLOOP_NEUTRAL,0));
  const float head=drawnPartyY[0]+BattleStatusHeadOffset(hero,idle,drawnBattleHeroZoom);
  DrawBattleStatusHud(all,drawnPartyX[0],head,DX/640.f,ticks);
 }
 ++frames;if(frames<24)return;
 if(phase==0){capture("status-clear-before");phase=1;frames=0;}
 else if(phase==1){
  if(frames==24)capture("status-stun-a");
  else if(frames>=24+MOTIONDIV*2){capture("status-stun-b");phase=2;frames=0;}
 }else if(phase==2){capture("status-petrified");phase=3;frames=0;}
 else if(phase==3){capture("status-native-all");phase=4;frames=0;}
 else if(phase==4){capture("status-atlas-all");phase=5;frames=0;}
 else if(phase==5){
  capture("status-clear-after");
  reviewTrace(ObjectBattleStatuses(hero).empty()?"PASS cleared object has no stale status head icons":"FAIL stale status icons");
  reviewTrace(QAAccountSnapshot()==account?"PASS status drawing preserves account wallets and inventory":"FAIL status drawing mutates account");
  phase=6;frames=0;
 }else if(phase==6){
  if(frames==24)capture("status-turn-stun-a");
  else if(frames>=24+MOTIONDIV*2){capture("status-turn-stun-b");phase=7;frames=0;}
 }else if(phase==7){capture("status-turn-hero-poison");phase=8;frames=0;
 }else if(phase==8){capture("status-turn-monsters-poison");phase=9;frames=0;
 }else if(phase==9){capture("status-turn-stacked-party");phase=10;frames=0;
 }else if(phase==10){
  capture("status-turn-clear");
  reviewTrace(MergeStatusView::self(run,stats,-1).empty()&&MergeStatusView::enemy(run,stats,-1).empty()?"PASS tactical icons clear with model statuses":"FAIL stale tactical icons");
  reviewTrace(QAAccountSnapshot()==account?"PASS tactical status fixture preserves account":"FAIL tactical status fixture account mutation");
  reviewTrace(captureCount==13?"PASS thirteen native status presentation frames":"FAIL status capture count");
  reviewTrace("DONE battle status presentation");done=true;
 }
}
}

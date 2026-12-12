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
  reviewTrace(captureCount==7?"PASS seven native status presentation frames":"FAIL status capture count");
  reviewTrace("DONE battle status presentation");done=true;
 }
}
}

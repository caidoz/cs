// Isolated CS_RAID_REVIEW fixture. Does not run the continuous F2P account.
void invasionReviewRun(){
 static int phase=0,wait=0;static long long hp=0,gold=0,realGold=0,deadline=0;static bool done=false;
 if(done||reviewCapturePending)return;
 const auto check=[&](bool ok,const char* text){reviewTrace((std::string(ok?"PASS ":"FAIL ")+text).c_str());if(!ok)done=true;return ok;};
 const auto tap=[](const Box& b){lobbyTouch(0,976,b.x+b.w/2,b.y-b.h/2);lobbyTouch(2,976,b.x+b.w/2,b.y-b.h/2);};
 active=false;drawHandle=MD_LOBBY;titleLobbyClock=-1;resumePromptOpen=false;entryChoiceOpen=false;
 if(++wait>900){check(false,"invasion review timeout");return;}
 if(phase==0){
  clearSave();robin.bossInvasion={};robin.mergeStageCleared=4;robin.railStory=18;
  robin.heart=35;run.stage=4;resumeChecked=true;resumeAsk=false;
  MergeRouletteLobbySceneDraw();
  if(!check(!EarlyModeUnlocked(EarlyProgression::Raid),"raid locked before stage five"))return;
  reviewCapture("invasion-01-locked");phase=1;wait=0;return;
 }
 if(phase==1){
  robin.mergeStageCleared=5;MergeRouletteLobbySceneDraw();
  if(!check(invasionLive()&&robin.heart==35,"lobby arrival unlocks invasion without spending energy"))return;
  invasionAge=1.4f;MergeRouletteLobbySceneDraw();reviewCapture("invasion-02-arrival");phase=2;return;
 }
 if(phase==2){invasionAge=-1;MergeRouletteLobbySceneDraw();reviewCapture("invasion-03-silhouette");phase=3;return;}
 if(phase==3){
  tap(lobbyBox());MergeRouletteLobbySceneDraw();
  if(!check(entryAsk&&!open&&robin.heart==35,"raid button opens energy confirmation"))return;
  reviewCapture("invasion-04-confirm");phase=4;return;
 }
 if(phase==4){
  tap(dialogButton(0,2));if(!check(!entryAsk&&robin.heart==35,"cancel preserves energy"))return;
  robin.heart=29;tap(lobbyBox());tap(dialogButton(1,2));
  if(!check(!open&&entryAge<0&&robin.heart==29,"insufficient energy cannot admit or charge"))return;
  robin.heart=35;deadline=robin.bossInvasion.value[BossInvasion::Deadline];
  tap(lobbyBox());tap(dialogButton(1,2));entryAge=.34f;
  MergeRouletteLobbySceneDraw();reviewCapture("invasion-05-departure");phase=5;wait=0;return;
 }
 if(phase==5){
  MergeRouletteLobbySceneDraw();if(!open)return;
  guide.stop();raidUiAge=1;
  if(!check(robin.heart==5&&state.boss(),"first admission consumes exactly 30 of 35 energy"))return;
  state.boss()->x=state.bossStop;state.boss()->walking=false;
  state.boss()->hp=std::max(1LL,state.boss()->maxHp/2);hp=state.boss()->hp;
  handle({BossRaid::Hit,BossRaid::HeroSourceBase,state.boss()->id,1230});gold=robin.bossInvasion.value[BossInvasion::Gold];
  if(!check(gold==123,"boss hit awards actual damage divided by ten"))return;
  draw();reviewCapture("invasion-06-gold");phase=6;return;
 }
 if(phase==6){
  for(int i=0;i<240&&!coins.empty();++i)advanceCoins(1.f/60);
  if(!check(coins.empty()&&coinArrivals>0&&robin.bossInvasion.value[BossInvasion::Gold]==gold,"coins land then fly into the top counter without changing earned value"))return;
  draw();reviewCapture("invasion-07-collected");phase=60;return;
 }
 if(phase==60){
  state.lost=true;close();
  if(!check(!open&&robin.bossInvasion.value[BossInvasion::Hp]==hp&&robin.bossInvasion.value[BossInvasion::Gold]==gold,"defeat retains boss HP and escrow gold"))return;
  robin.heart=35;start();guide.stop();
  if(!check(open&&state.boss()->hp==hp&&robin.heart==5&&robin.bossInvasion.value[BossInvasion::Deadline]==deadline,"paid retry restores boss HP without extending the deadline"))return;
  close(true);start(true);guide.stop();
  if(!check(open&&state.boss()->hp==hp&&robin.heart==5,"suspended battle resumes without another charge"))return;
  draw();reviewCapture("invasion-08-retry");phase=7;return;
 }
 if(phase==7){
  if(!check(NetBossInvasionRoundtripSelfTest(),"account table roundtrip and missing-field migration"))return;
  for(auto& e:state.enemies)if(e.boss)e.hp=0;state.won=true;invasionSnapshot();
  realGold=robin.gold;close();
  if(!check(!open&&robin.bossInvasion.value[BossInvasion::Status]==BossInvasion::Cleared&&robin.gold>=realGold+gold,"victory settles gold and grants the second shop chest"))return;
  if(!check(RewardPopup::open()&&RewardPopup::chestDetail==BOX_PAID1,"victory presents the actual second shop chest"))return;
  RewardPopup::age=RewardPopup::ChestReadyFrame;
  MergeRouletteLobbySceneDraw();reviewCapture("invasion-09-chest");phase=8;return;
 }
 if(phase==8){
  RewardPopup::finishReveal();MergeRouletteLobbySceneDraw();reviewCapture("invasion-10-loot");phase=9;return;
 }
 if(phase==9){
  realGold=robin.gold;const auto count=robin.count;
  if(!check(!invasionClaim()&&robin.gold==realGold&&robin.count==count,"reward cannot be claimed twice"))return;
  BossInvasion::begin(robin.bossInvasion,invasionNow()-BossInvasion::Duration,4,0);
  robin.bossInvasion.value[BossInvasion::Gold]=9999;const auto energy=robin.heart;invasionUpdate();
  if(!check(robin.bossInvasion.value[BossInvasion::Status]==BossInvasion::Expired&&robin.bossInvasion.value[BossInvasion::Gold]==0&&robin.gold==realGold&&robin.heart==energy,"deadline forfeits only raid gold and never refunds energy"))return;
  reviewTrace("DONE invasion review");done=true;
 }
}

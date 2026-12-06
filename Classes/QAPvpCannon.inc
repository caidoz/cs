static bool pvpCannonTour(){
 static int phase=0,hold=0,energy=0;static long long expected=0;static bool spent=false;static std::string owned;
 if(hold-->0)return false;hold=phase>=3?0:5;
 if(phase==0){const char* p=getenv("CS_QA_ACCOUNT_PATH");if(!p||std::string(p).find("debug-pvp-melee-account")==std::string::npos){trace("FAIL isolated cannon account required");return true;}GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;phase=1;return false;}
 if(phase==1){if(resumePromptOpen){tapBox(resumeChoiceBox(0));return false;}tapBox(lobbyPvp(layout()));phase=2;return false;}
 if(phase==2){
  if(!active||!siegeActive||Siege::phase!=0||Siege::swapped||entering()||introActive()||spinFlying()||deckArriving()||automaticMerge.active()||run.attacking||animation||Siege::bannerAge<Siege::BannerEnd)return false;
  if(SiegeGuide::session.running()){if(SiegeGuide::session.readable())tapBox({DX/2-8,DY/2+8,16,16});return false;}
  if(getenv("CS_QA_PVP_OWNER_SNAPSHOT")){
   trace(siegeOwnerSnapshotVerified?"PASS PVP rendered hull and physical muzzle keep entry castle when owner index changes":"FAIL PVP owner change shifts hull or physical muzzle");
   if(!siegeOwnerSnapshotVerified)return true;
  }
  const auto l=layout();capture("qa-pvp-player-cannon-entry");
  if(l.cannon.w<=0||l.cannon.h<=0){trace("FAIL PVP player lacks the cannon action available to opponent");return true;}
  Run probe=run;if(!probe.fireCannon(stats,cannonShell())){trace("FAIL PVP cannon quote invalid");return true;}while(probe.step()){}expected=probe.enemyHp;
  energy=run.battleEnergy;owned=QAAccountSnapshot();tapBox(l.cannon);phase=3;return false;
 }
 if(phase==3){
  if(run.attacking&&!Siege::swapped){
   spent=run.battleEnergy==energy-1;
   if(action.index>=0&&action.time.elapsed>=action.time.release&&action.time.elapsed<action.time.impact){capture("qa-pvp-player-cannon-flight");phase=4;return false;}
  }
  if(Siege::swapped){trace("FAIL PVP cannon flight capture or energy charge absent");return true;}
 }
 if(phase==4){
  if(!Siege::swapped&&!Siege::resultShown())return false;
  const long long actual=Siege::sideHp(false);char out[180];snprintf(out,sizeof(out),"OBS Core PVP cannon model_hp=%lld actual_hp=%lld charged_one=%d",expected,actual,spent);trace(out);
  trace(spent&&actual==expected&&QAAccountSnapshot()==owned?"PASS actual PVP player cannon charges once matches quote and hands over turn without owned asset changes":"FAIL PVP cannon model energy or ownership mismatch");return true;
 }return false;
}

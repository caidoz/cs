static bool pvpGuideStartTour(){
 static int phase=0,hold=0,beforeSpins=0,beforeEnergy=0,pages=0;
 if(hold-->0)return false;hold=0;
 if(phase==0){const char* p=getenv("CS_QA_ACCOUNT_PATH");if(!p||std::string(p).find("debug-pvp-melee-account")==std::string::npos){trace("FAIL isolated PVP guide account required");return true;}GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;phase=1;return false;}
 if(phase==1){if(resumePromptOpen){tapBox(resumeChoiceBox(0));return false;}tapBox(lobbyPvp(layout()));phase=2;return false;}
 if(phase==2){
  if(!active||!siegeActive||Siege::phase!=0||Siege::swapped||entering()||introActive()||spinFlying()||deckArriving()||automaticMerge.active()||animation)return false;
  if(CastleTutorialHintSeen(CastleTutorial::HintSiege)||Siege::bannerAge>=Siege::BannerEnd){trace("FAIL guide test did not reach unseen first turn before banner ended");return true;}
  beforeSpins=run.spins;beforeEnergy=run.battleEnergy;tapBox(layout().spin);phase=3;hold=3;return false;
 }
 if(phase==3){
  char out[160];snprintf(out,sizeof(out),"OBS early PVP guide banner=%d spin=%d/%d energy=%d/%d running=%d",Siege::bannerAge,run.spins,beforeSpins,run.battleEnergy,beforeEnergy,SiegeGuide::session.running());trace(out);
  if(run.spins!=beforeSpins||run.battleEnergy!=beforeEnergy||animation>0){trace("FAIL first PVP action starts before its unseen mode guide");return true;}
  capture("qa-pvp-guide-early-input");phase=4;return false;
 }
 if(phase==4){
  if(SiegeGuide::session.running()){if(SiegeGuide::ready()&&SiegeGuide::session.readable()){tapBox({DX/2-8,DY/2+8,16,16});++pages;hold=3;}return false;}
  if(!CastleTutorialHintSeen(CastleTutorial::HintSiege))return false;
  trace(pages==5?"PASS all five PVP guide pages use Core before battle actions":"FAIL PVP guide skipped pages");tapBox(layout().spin);phase=5;hold=4;return false;
 }
 if(phase==5){trace(run.spins==beforeSpins-1&&run.battleEnergy==beforeEnergy-1&&animation>0?"PASS first PVP guide gates early input then allows exactly one real spin":"FAIL completed PVP guide does not restore legal input");return true;}
 return false;
}

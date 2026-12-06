static bool pvpPartyTour(){
 static int phase=0,hold=0;
 if(hold-->0)return false;hold=4;
 if(phase==0){const char* p=getenv("CS_QA_ACCOUNT_PATH");if(!p||std::string(p).find("debug-pvp-melee-account")==std::string::npos||!IsGetHero(DIANA)||!IsGetHero(MAXX)){trace("FAIL isolated unlocked party required");return true;}GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;phase=1;return false;}
 if(phase==1){if(resumePromptOpen){tapBox(resumeChoiceBox(0));return false;}tapBox(lobbyPvp(layout()));phase=2;return false;}
 if(phase==2){
  if(!active||!siegeActive||Siege::phase!=0||Siege::swapped||entering()||introActive()||spinFlying()||deckArriving()||automaticMerge.active()||run.attacking||animation||Siege::bannerAge<Siege::BannerEnd)return false;
  if(SiegeGuide::session.running()){if(SiegeGuide::session.readable())tapBox({DX/2-8,DY/2+8,16,16});return false;}
  capture("qa-pvp-player-party");phase=3;return false;
 }
 if(phase==3){tapBox(layout().spin);phase=4;return false;}
 if(phase==4){if(!Siege::swapped||Siege::phase!=1||introActive()||Siege::boardArriving())return false;
  capture("qa-pvp-opponent-party");phase=5;return false;}
 if(phase==5){
  char out[160];snprintf(out,sizeof(out),"OBS PVP opponent captain=%d visible=%d,%d,%d",hero.type,drawnPartyVisible[0],drawnPartyVisible[1],drawnPartyVisible[2]);trace(out);
  bool correct=hero.type==ROBIN;for(int h=0;h<3;++h)correct=correct&&drawnPartyVisible[h];
  for(int h=1;h<3;++h)correct=correct&&std::abs((drawnPartyX[h]-drawnPartyX[0])/(DX/640.f)-64*h)<1.f;
  trace(correct?"PASS PVP opponent shows three unique heroes at mirrored shared formation offsets":"FAIL PVP opponent hides or duplicates automatic heroes");return true;
 }return false;
}

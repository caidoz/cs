static bool pvpCaptainTour(){
 static int phase=0,hold=0,inspected=1,captain=-1,seenPhase=-1,wait=0;static std::string assets;
 if(hold-->0)return false;hold=12;
 if(seenPhase!=phase){seenPhase=phase;wait=0;char state[160];snprintf(state,sizeof(state),"OBS captain inspection phase=%d menu=%d popups=%d resume=%d acquisition=%d",phase,curMenu,popUpCnt,resumePromptOpen,HeroUnlockPresentation::open());trace(state);}
 if(++wait>300){capture("qa-pvp-captain-blocked");trace("FAIL captain inspection phase never becomes available");return true;}
 if(phase==0){
  const char* path=getenv("CS_QA_ACCOUNT_PATH");if(!path||std::string(path).find("debug-pvp-inspection-account")==std::string::npos){trace("FAIL PVP captain requires isolated fork");return true;}
  inspected=atoi(getenv("CS_QA_PVP_CAPTAIN"));if(inspected<1||inspected>2||!IsGetHero(inspected)||robin.railStory!=18){trace("FAIL unlocked completed account required");return true;}
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;assets=QAAccountSnapshot();phase=1;return false;
 }
 if(phase==1){
  if(resumePromptOpen){tapBox(resumeChoiceBox(0));trace("OBS captain probe declines copied unfinished sortie through Core");return false;}
  if(HeroUnlockPresentation::open()){if(HeroUnlockPresentation::age>=80)tap(HeroUnlockPresentation::Confirm);return false;}
  if(CastleConstructionBusy()||CastleConstructionPresentationActive())return false;
  if(popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}
  if(tap(TOUCH_FUNC_COLLECTIONS))phase=2;return false;
 }
 if(phase==2){if(tap(TOUCH_FUNC_SELECT_HERO+inspected))phase=3;return false;}
 if(phase==3){if(curHero!=inspected){trace("FAIL Core hero inspection selection");return true;}capture("qa-pvp-inspected-hero");phase=4;return false;}
 if(phase==4){if(tap(TOUCH_FUNC_POPUP_CLOSE))phase=5;return false;}
 if(phase==5){tapBox(lobbyPvp(layout()));phase=6;return false;}
 if(phase==6){if(!active||!siegeActive)return false;captain=hero.type;capture("qa-pvp-captain-entry");phase=7;return false;}
 if(phase==7){
  char text[160];snprintf(text,sizeof(text),"OBS PVP entry inspected=%d captain=%d current=%d party_gunner=%lld party_hunter=%lld",inspected,captain,curHero,stats.partyAttack[0],stats.partyAttack[1]);trace(text);
  trace(captain==ROBIN&&stats.partyAttack[0]>0&&stats.partyAttack[1]>0?"PASS PVP keeps protagonist captain after equipment inspection":"FAIL equipment inspection replaces PVP protagonist captain");
  trace(QAAccountSnapshot()==assets?"PASS PVP navigation preserves all owned assets":"FAIL PVP navigation changes assets");return true;
 }
 return false;
}

static bool pvpMeleeTour(){
 static int phase=0,hold=0,contacts=0,partyContacts[3]={};static long long expectedHp=0,originalHp=0;
 const bool castleProbe=getenv("CS_QA_PVP_CASTLE_CONTACT")!=nullptr;
 static bool defenderPartyShown=false;
 if(stepVisibleDrag())return false;if(hold-->0)return false;hold=phase>=4?0:8;
 if(phase==0){const char* p=getenv("CS_QA_ACCOUNT_PATH");if(!p||std::string(p).find("debug-pvp-melee-account")==std::string::npos){trace("FAIL isolated melee account required");return true;}GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;phase=1;return false;}
 if(phase==1){if(resumePromptOpen){tapBox(resumeChoiceBox(0));return false;}tapBox(lobbyPvp(layout()));phase=2;return false;}
 if(phase==2){
  if(!active||!siegeActive||Siege::phase!=0||Siege::swapped||entering()||introActive()||spinFlying()||deckArriving()||automaticMerge.active()||run.attacking||animation)return false;
  if(Siege::bannerAge<Siege::BannerEnd)return false;
  if(SiegeGuide::session.running()){if(SiegeGuide::session.readable())tapBox({DX/2-8,DY/2+8,16,16});return false;}
  for(int i=0;i<(int)run.board.size();++i)if(run.board[i].family!=Sword){queueVisibleDrag(visibleCell(i,layout()),rouletteTrash(layout()));return false;}
  if(run.board.empty()){trace("FAIL no starting sword for melee check");return true;}
  if(castleProbe){
   if(!IsGetHero(DIANA)||!IsGetHero(MAXX)){trace("FAIL castle contact fixture requires unlocked trio");return true;}
   run.enemyHp=Siege::foe.lives=Siege::castleMax;run.enemyGuard=0;
   trace("FIXTURE defender hero already down, castle HP retained and guard zero; native Core attack, no owned assets granted; not natural match balance");
  }
  Run probe=run;originalHp=run.enemyHp;probe.attack(stats);while(probe.step()){}expectedHp=probe.enemyHp;
  tapBox(layout().attack);phase=3;return false;
 }
 if(phase==3){
  if(!run.attacking||action.index<0||!action.planned||action.caster.type!=ROBIN)return false;
  contacts=0;for(const auto& f:nativeSkillFrames)contacts=std::max(contacts,f.collisions);
  if(action.time.elapsed<action.heroStart+action.heroPlayback/2)return false;
  defenderPartyShown=Siege::defenderPartyVisible[DIANA]&&Siege::defenderPartyVisible[MAXX];
  capture("qa-pvp-melee-native-contact");phase=4;return false;
 }
 if(phase==4){
  if(castleProbe&&run.attacking&&action.caster.type>=0&&action.caster.type<3)
   for(const auto& f:nativeSkillFrames)partyContacts[action.caster.type]=std::max(partyContacts[action.caster.type],f.collisions);
  if(!Siege::swapped&&!Siege::resultShown())return false;
  const long long actual=Siege::sideHp(false);char text[200];snprintf(text,sizeof(text),"OBS PVP melee native_contacts=%d original_hp=%lld model_hp=%lld actual_hp=%lld",contacts,originalHp,expectedHp,actual);trace(text);
  if(castleProbe){snprintf(text,sizeof(text),"OBS PVP castle party contacts=%d,%d,%d defender_supports_visible=%d",contacts,partyContacts[DIANA],partyContacts[MAXX],defenderPartyShown);trace(text);trace(contacts>0&&partyContacts[DIANA]>0&&partyContacts[MAXX]>0&&actual==expectedHp&&defenderPartyShown?"PASS actual PVP castle party contacts match modeled damage":"FAIL PVP castle party shots visibility or model damage");}
  else trace(contacts>0&&actual==expectedHp?"PASS actual PVP sword contacts match modeled damage":"FAIL PVP sword lacks physical contacts or mismatches model damage");return true;
 }
 return false;
}

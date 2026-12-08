// Actual in-process Core handoff: PVP foe turn -> normal -> raid -> PVP.
static bool modeHandoffTour(){
 static int phase=0,hold=0,seenPhase=-1,wait=0,mask=1,entryQuote=0;static long long entryEnergy=0;
 static std::string assets,raidBytes;
 const auto withoutEnergy=[](){auto v=QAAccountSnapshot();size_t a=v.find(',');a=v.find(',',a+1);const auto b=v.find(',',a+1);v.replace(a+1,b-a-1,"natural-energy");return v;};
 const auto raidFile=[](){std::ifstream input(BossRaidScene::savePath(),std::ios::binary);std::ostringstream out;out<<input.rdbuf();return out.str();};
 const auto pass=[](bool ok,const char* yes,const char* no){trace(ok?yes:no);return ok;};
 if(hold-->0)return false;hold=10;
 if(seenPhase!=phase){seenPhase=phase;wait=0;}
 if(++wait>400){char message[180];snprintf(message,sizeof(message),"FAIL mode handoff timeout phase=%d active=%d siege=%d swapped=%d raid=%d prompt=%d",phase,active,siegeActive,Siege::swapped,BossRaidScene::open,quitPromptOpen);trace(message);capture("qa-mode-handoff-timeout");return true;}
 if(phase==0){
  const char* path=getenv("CS_QA_ACCOUNT_PATH");if(!path||std::string(path).find("debug-mode-handoff-account")==std::string::npos){trace("FAIL mode handoff requires isolated account");return true;}
  if(robin.railStory!=18){trace("FAIL mode handoff needs completed onboarding");return true;}
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;assets=withoutEnergy();
  for(int h=1;h<3;++h)if(IsGetHero(h))mask|=1<<h;phase=1;return false;
 }
 if(phase==1){
  if(CastleConstructionBusy()||CastleConstructionPresentationActive())return false;
  if(resumePromptOpen){tapBox(resumeChoiceBox(0));return false;}
  if(popUpCnt){tap(TOUCH_FUNC_POPUP_CLOSE);return false;}
  tapBox(lobbyPvp(layout()));phase=2;return false;
 }
 if(phase==2||phase==16){
  if(!active||!siegeActive)return false;
  if(SiegeGuide::session.running()){if(SiegeGuide::session.readable())tapBox({DX/2-8,DY/2+8,16,16});return false;}
  if(entering()||introActive()||spinFlying()||deckArriving()||animation||automaticMerge.active()||Siege::bannerAge<Siege::BannerEnd||SiegeGuide::blocking())return false;
  // Both mirrored opening reels must finish before asserting player-entry
  // invariants. On tall viewports the opponent intro can outlive the banner.
  if(Siege::phase!=0){
   static int logged=-1;if(logged!=Siege::phase){logged=Siege::phase;char state[240];snprintf(state,sizeof(state),"OBS handoff waits for player phase=%d swapped=%d turn=%d energy=%d hp=%lld/%lld enemy=%lld/%lld banner=%d",Siege::phase,Siege::swapped,Siege::turnNo,run.battleEnergy,(long long)run.lives,(long long)run.maxLives,(long long)run.enemyHp,(long long)run.enemyMax,Siege::bannerAge);trace(state);}
   return false;
  }
  if(!pass(hero.type==ROBIN&&!Siege::swapped&&Siege::turnNo==1&&run.battleEnergy==Run::BattleEnergyMax&&run.lives==run.maxLives&&run.enemyHp==run.enemyMax&&siegeHullStage==robin.castle,"PASS cross-mode PVP entry starts captain castle HP turn and energy fresh","FAIL cross-mode PVP entry retains previous mode state"))return true;
  if(phase==16){if(!pass(raidFile()==raidBytes,"PASS PVP entry preserves suspended BR7 bytes","FAIL PVP entry changes suspended raid"))return true;capture("qa-mode-pvp-return");tapBox(layout().exit);phase=17;return false;}
  const int beforeEnergy=run.battleEnergy;tapBox(layout().cannon);
  if(!pass(run.attacking&&run.battleEnergy==beforeEnergy-1,"PASS cross-mode cannon accepted once after actual player phase ready","FAIL cross-mode cannon rejected or charges incorrectly"))return true;
  phase=3;return false;
 }
 if(phase==3){
  if(Siege::phase==0&&!Siege::swapped&&Siege::turnNo>1&&!run.attacking&&!animation&&!spinFlying()&&!deckArriving()&&Siege::bannerAge>=Siege::BannerEnd){const int beforeEnergy=run.battleEnergy;tapBox(layout().cannon);if(!pass(run.attacking&&run.battleEnergy==beforeEnergy-1,"PASS cross-mode cannon accepted once after actual player phase ready","FAIL cross-mode cannon rejected or charges incorrectly"))return true;return false;}
  if(!Siege::swapped||Siege::step!=Siege::Attacking||!run.attacking||action.time.elapsed<=action.time.release)return false;
  tapBox(layout().exit);phase=4;return false;
 }
 if(phase==4){if(!quitPromptOpen)return false;tapBox(resumeChoiceBox(0));phase=5;return false;}
 if(phase==5){
  if(active||drawHandle!=MD_LOBBY)return false;
  if(!pass(!siegeActive&&siegeHullStage==-1&&withoutEnergy()==assets,"PASS foe-side PVP abandon restores lobby and owned profile","FAIL foe-side PVP abandon leaks profile"))return true;
  tapBox(lobbyStart(layout()));phase=6;return false;
 }
 if(phase==6){if(!entryChoiceOpen)return false;entryEnergy=robin.heart;entryQuote=EarlyBattleEntryCost();tapBox(entryChoiceBox(1));phase=7;return false;}
 if(phase==7){
  if(!active||entering()||introActive()||spinFlying()||deckArriving()||animation||automaticMerge.active())return false;
  if(!pass(!siegeActive&&siegeHullStage==-1&&!portraitCastleMirrored()&&hero.type==ROBIN&&portraitCastleBox(layout()).x<DX/2,"PASS normal entry after foe-side PVP uses own captain and left castle","FAIL PVP castle or captain leaks into normal mode"))return true;
  const long long spent=entryEnergy-robin.heart;
  char quote[160];snprintf(quote,sizeof(quote),"OBS actual normal handoff quoted_cost=%d wallet_delta=%lld early_seconds=%d legacy=%d",entryQuote,spent,robin.earlyProgression.seconds,robin.earlyProgression.legacy);trace(quote);
  if(!pass(spent>=entryQuote-1&&spent<=entryQuote,"PASS normal handoff pays one real admission with natural recovery tolerance","FAIL cross-mode normal entry double charges or bypasses admission"))return true;
  capture("qa-mode-normal-entry");tapBox(layout().exit);phase=8;return false;
 }
 if(phase==8){if(!quitPromptOpen)return false;tapBox(resumeChoiceBox(0));phase=9;return false;}
 if(phase==9){if(active||drawHandle!=MD_LOBBY)return false;if(!BossRaidScene::lobbyAllowed())return false;tapBox(BossRaidScene::lobbyBox());phase=10;return false;}
 if(phase==10){
  using namespace BossRaidScene;
  if(resumeAsk){tapBox(dialogButton(1,2));return false;}
  if(!BossRaidScene::open)return false;
  if(guide.running()){const auto& b=guide.skip;if(b[2]>0)tapBox({b[0],b[1],b[2],b[3]});return false;}
  bool ok=!siegeActive&&siegeHullStage==-1&&shop.heroMask==mask&&state.party.size()==3;
  for(int h=0;h<3&&ok;++h)ok=(mask&(1<<h))?state.party[h].hp>0:state.party[h].hpMax==0;
  if(!pass(ok,"PASS raid entry after PVP and normal retains acquired hero mask","FAIL cross-mode raid imports an unowned hero or siege state"))return true;
  capture("qa-mode-raid-entry");tapBox(exitBox());phase=11;return false;
 }
 if(phase==11){if(!BossRaidScene::confirming)return false;tapBox(BossRaidScene::dialogButton(1,3));phase=12;return false;}
 if(phase==12){
  if(BossRaidScene::open)return false;raidBytes=raidFile();
  if(!pass(raidBytes.size()>3&&raidBytes.substr(0,3)=="BR7","PASS cross-mode raid suspension writes readable BR7","FAIL cross-mode raid suspension missing"))return true;
  tapBox(lobbyPvp(layout()));phase=16;return false;
 }
 if(phase==17){if(!quitPromptOpen)return false;tapBox(resumeChoiceBox(0));phase=18;return false;}
 if(phase==18){
  if(active||drawHandle!=MD_LOBBY)return false;
  if(!pass(!siegeActive&&siegeHullStage==-1&&withoutEnergy()==assets&&raidFile()==raidBytes,"PASS cross-mode handoff preserves owned assets and suspended raid","FAIL cross-mode handoff changes ownership or raid"))return true;
  capture("qa-mode-final-lobby");trace("PASS actual Core PVP normal raid PVP handoff");return true;
 }
 return false;
}

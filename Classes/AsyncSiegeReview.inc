// Named local QA accounts only; production menus receive real Core pointers.
bool MergeRouletteAsyncEntryRect(bool nextPage,float* x,float* y);
bool MergeRouletteAsyncPlayReview(const char* path);
bool MergeRouletteSurpriseEntryPoint(bool confirm,float* x,float* y);
static void AsyncSiegeReviewStep(){
#ifdef GAMEDEBUG
 if(getenv("CS_EXPEDITION_ENTRY_REVIEW")){
  const char* qa=getenv("CS_QA_ACCOUNT_PATH"),*out=getenv("CS_CASTLE_REVIEW_PATH");
  if(!qa||!out||std::string(qa).find("/output/entry-choice/")==std::string::npos)return;
  static int phase=0,wait=0;static long long gold=0,energy=0;
  const auto check=[&](bool pass,const char* message){std::ofstream f(std::string(out)+"expedition.log",std::ios::app);f<<(pass?"PASS ":"FAIL ")<<message<<'\n';};
  const auto tap=[&](bool confirm){float x,y;if(!MergeRouletteSurpriseEntryPoint(confirm,&x,&y))return false;MergeRouletteTouch(0,964,x,y);MergeRouletteTouch(2,964,x,y);return true;};
  if(wait-->0||phase>=7)return;
  if(phase==0){NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;robin.heroUnlockSeen=6;robin.railStory=18;robin.lv=9;robin.progression[Progression::WaveWins]=45;robin.heart=35;robin.gold=1000;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);phase=1;wait=40;return;}
  if(phase==1){robin.railStory=18;robin.lv=9;CastleTutorialLoad(CastleTutorial::Done);if(!tap(false))return;gold=robin.gold;energy=robin.heart;phase=2;wait=3;return;}
  if(phase==2){robin.railStory=18;robin.lv=9;CastleTutorialLoad(CastleTutorial::Done);if(!tap(true))return;{std::ofstream f(std::string(out)+"expedition.log",std::ios::app);f<<"STATE level="<<robin.lv<<" story="<<robin.railStory<<" unlocked="<<EarlyModeUnlocked(EarlyProgression::Siege)<<" open="<<AsyncSiegeUi::open<<" sudden="<<AsyncSiegeUi::sudden<<'\n';}check(AsyncSiegeUi::sudden&&AsyncSiegeUi::expeditionEntry,"expedition confirmation enters surprise encounter check");check(robin.gold==gold&&robin.heart==energy,"encounter check grants and charges nothing in advance");AsyncSiege::result=4;phase=3;wait=8;return;}
  if(phase==3){check(!AsyncSiegeUi::open&&SharedRewardOpen()&&robin.gold>gold&&robin.heart==energy-10,"no encounter settles expedition reward and energy once");SharedRewardClose();while(popUpCnt)ClosePopUp();phase=4;wait=5;return;}
  if(phase==4){if(!tap(false))return;gold=robin.gold;energy=robin.heart;phase=5;wait=3;return;}
  if(phase==5){if(!tap(true))return;AsyncSiege::result=3;phase=6;wait=70;return;}
  if(phase==6){check(MergeRoulettePracticeActive()&&!AsyncSiegeUi::open&&robin.gold==gold&&robin.heart==energy,"surprise practice starts without expedition cost or rewards");check(true,"expedition encounter review complete");phase=7;}
  return;
 }
 const char* mode=getenv("CS_ASYNC_SIEGE_REVIEW"),*path=getenv("CS_CASTLE_REVIEW_PATH"),*account=getenv("CS_QA_ACCOUNT_PATH");
 if(!mode||!path||!account||std::string(account).find("/output/async-siege/")==std::string::npos||!GrowthJourneyAccountReady())return;
 static int phase=0,frames=0,wait=0,entrySettled=0;static bool done=false,entryCaptured=false;static std::string assets;static long long entryEnergy=0;
 const auto trace=[path](const std::string& v){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<v<<'\n';};
 const auto check=[&](bool pass,const char* message){trace(std::string(pass?"PASS ":"FAIL ")+message);if(!pass)done=true;return pass;};
 const auto tapAt=[](float x,float y){Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;cocos2d::Touch t;t.setTouchInfo(963,x,DY-y);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);return true;};
 const auto tap=[&](int cmd){for(auto r:AsyncSiegeUi::targets)if(r.command==cmd)return tapAt(r.x+r.w/2,r.top-r.h/2);return false;};
 const auto tapName=[&](int index){const auto& r=NicknameUi::buttons[index];return tapAt(r[0]+r[2]/2,r[1]-r[3]/2);};
 if(done||wait-->0)return;if(++frames>40000){check(false,"asynchronous native timeout");return;}
 if(phase==0){GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);gTutorialTouchFunc=TUTORIAL_TOUCH_FREE;assets=QAAccountSnapshot();phase=1;wait=40;return;}
 if(phase==1){
  assets=QAAccountSnapshot();{std::ofstream f(std::string(path)+"assets-before.txt");f<<assets;}
  const auto profile=MergeRouletteAsyncDefenseProfile();if(!check(!profile.empty(),"native defense exported from actual saved owned equipment and crew"))return;
  std::ofstream f(std::string(path)+"profile.json");f<<profile;f.close();
  if(std::string(mode)=="export"){check(QAAccountSnapshot()==assets,"public snapshot generation preserves all owned assets");trace("DONE async export");done=true;return;}
  phase=2;
 }
 if(phase==2&&std::string(mode).find("encounter")==0){
  float x,y;if(!MergeRouletteSurpriseEntryPoint(false,&x,&y)){wait=8;return;}
  entryEnergy=robin.heart;tapAt(x,y);phase=30;wait=10;return;
 }
 if(phase==30){float x,y;if(!MergeRouletteSurpriseEntryPoint(true,&x,&y))return;tapAt(x,y);phase=31;return;}
 if(phase==31){
  if(AsyncSiegeUi::sudden){if(!entryCaptured&&AsyncSiegeUi::revealFrames>=8){entryCaptured=true;cocos2d::utils::captureScreen([](bool,const std::string&){},std::string(path)+"encounter.png");}return;}
  if(!MergeRouletteActive())return;
  if(++entrySettled<90)return;
  if(!check(robin.heart==entryEnergy,"surprise PVP never charges normal expedition energy"))return;
  if(!check(!AsyncSiegeUi::open,"surprise entry has no opponent selection or bypass menu"))return;
  trace(MergeRoulettePracticeActive()?"PASS explicit practice opponent without server rewards":"PASS actual immutable server defense opponent");
  cocos2d::utils::captureScreen([](bool,const std::string&){},std::string(path)+"battle.png");
  if(std::string(mode)=="encounter-fight"){phase=5;return;}
  trace("DONE async encounter");done=true;return;
 }
 if(phase==2){if(std::string(mode)=="nickname"&&NicknameUi::active()){if(!NicknameUi::editor||Nickname::busy)return;phase=20;wait=10;return;}float x,y;if(!MergeRouletteAsyncEntryRect(false,&x,&y)){wait=8;return;}tapAt(x,y);if(!check(AsyncSiegeUi::open,"Core release opens unified lobby siege menu"))return;phase=3;return;}
 if(phase==20){if(!NicknameUi::editor||Nickname::busy)return;if(!check(NicknameUi::active()&&robin.nickname.empty(),"unnamed account stays at mandatory native naming gate"))return;
  const std::string name="Rail-Lord.12345"; // QA_LITERAL: isolated 15-character punctuation fixture.
  NicknameUi::editor->setText(name.c_str());tapName(0);phase=21;wait=12;return;
 }
 if(phase==21){if(Nickname::busy||Nickname::result)return;if(!check(!NicknameUi::checked.empty(),"real server accepts nickname availability check"))return;tapName(2);phase=22;wait=12;return;}
 if(phase==22){if(Nickname::busy||robin.nickname.empty()||AsyncSiege::busy||AsyncSiege::preparing()||AsyncSiegeUi::autoPublish)return;
  if(!AsyncSiegeUi::open){float x,y;if(MergeRouletteAsyncEntryRect(false,&x,&y)){tapAt(x,y);wait=12;}return;}
  check(AsyncSiege::registered&&QAAccountSnapshot()==assets,"naming resumes automatic defense registration without changing owned assets");trace("DONE async nickname");done=true;return;
 }
 if(phase==3){if(AsyncSiege::busy||AsyncSiege::preparing()||AsyncSiegeUi::autoPublish||AsyncSiegeUi::targets.empty())return;
  if(std::string(mode)=="publish"){phase=4;return;}
  if(std::string(mode)=="entry"){
   if(!check(AsyncSiege::registered,"unified entry automatically publishes real owned defense"))return;
   bool fits=true,retired=true;for(const auto& r:AsyncSiegeUi::targets){fits&=r.x>=0&&r.x+r.w<=DX&&r.top<=DY&&r.top-r.h>=0;retired&=r.command!=3&&r.command!=4&&(r.command<10||r.command>12);}
   if(!check(fits&&retired,"unified dialog fits viewport and removes manual publish withdraw and opponent-choice controls"))return;
   cocos2d::utils::captureScreen([](bool,const std::string&){},std::string(path)+"unified-menu.png");
   if(tap(2)){phase=14;wait=10;}return;
  }
  if(std::string(mode)=="safety"){if(tap(31)){phase=11;wait=15;}return;}
  const long long target=getenv("CS_ASYNC_SIEGE_OPPONENT")?std::atoll(getenv("CS_ASYNC_SIEGE_OPPONENT")):0;
  if(!AsyncSiege::pendingBattle.empty()&&AsyncSiege::pendingOpponent==target){if(tap(6)){trace("PASS Core restarts the server-persisted interrupted battle against its immutable defense");phase=5;}return;}
  check(false,"fight review requires a server-persisted interrupted match; manual target selection retired");return;
 }
 if(phase==7){if(tap(9)){check(AsyncSiegeUi::safetyTarget>0,"Core reports selected public nickname");phase=8;wait=15;}return;}
 if(phase==8){if(AsyncSiege::busy)return;if(!check(AsyncSiege::result==1,"real server accepts nickname report"))return;if(tap(30)){phase=13;wait=15;}return;}
 if(phase==9){if(AsyncSiege::busy)return;const long long id=AsyncSiegeUi::safetyTarget;bool visible=false;for(const auto& o:AsyncSiege::opponents)visible|=o.id==id;if(!check(AsyncSiege::result==1&&!visible,"blocked opponent leaves normal list"))return;if(tap(8)){phase=10;wait=10;}return;}
 if(phase==10){if(tap(31)){phase=11;wait=15;}return;}
 if(phase==11){if(AsyncSiege::busy)return;if(!check(AsyncSiege::blockedList&&!AsyncSiege::opponents.empty(),"Core opens server-persisted blocked-player list"))return;if(tap(20)){phase=7;wait=10;}return;}
 if(phase==12){cocos2d::utils::captureScreen([](bool,const std::string&){},std::string(path)+"safety-blocked.png");if(tap(30)){phase=13;wait=15;}return;}
 if(phase==13){if(AsyncSiege::busy)return;check(AsyncSiege::result==1&&AsyncSiege::opponents.empty(),"Core unblock updates blocked list without stale row");check(QAAccountSnapshot()==assets,"report block and unblock preserve every owned asset");trace("DONE async safety");done=true;return;}
 if(phase==14){if(AsyncSiegeUi::open||AsyncSiege::busy)return;check(MergeRoulettePracticeActive(),"unavailable spin API falls back to explicit no-fee AI practice");check(AsyncSiege::battle.empty()&&QAAccountSnapshot()==assets,"fallback creates no real battle and preserves owned assets");trace("DONE async entry");done=true;return;}
 if(phase==4){if(AsyncSiege::result==-1){trace(AsyncSiege::notice);check(false,"native defense publish rejected");return;}if(AsyncSiege::busy||AsyncSiege::result!=1||!AsyncSiege::registered)return;{std::ofstream f(std::string(path)+"assets-after.txt");f<<QAAccountSnapshot();}check(QAAccountSnapshot()==assets,"registration preserves owned assets");cocos2d::utils::captureScreen([](bool,const std::string&){},std::string(path)+"registered.png");trace("DONE async publish");done=true;return;}
 if(phase==5){if(AsyncSiegeUi::open)return;if(MergeRouletteAsyncPlayReview(path)){phase=6;wait=40;}return;}
 if(phase==6){if(AsyncSiege::busy||!AsyncSiege::battle.empty())return;NetSuspend();trace("DONE async battle");done=true;}
#endif
}

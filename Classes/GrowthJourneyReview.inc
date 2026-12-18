// Native fixtures: paid-day/owned-crew setup is explicit; all play uses Core input.
#include <fstream>
#include "CastleTutorialModel.h"
#include "GameBgm.h"
bool GrowthJourneyAccountReady();
bool NetJourneyCheckpointWindowReview(const std::string& staleJournal);
bool GrowthJourneyNativeReview(const char* path){
#ifndef GAMEDEBUG
 return false;
#else
 const char* setting=getenv("CS_GROWTH_JOURNEY_REVIEW");if(!setting)return false;
 const char* account=getenv("CS_QA_ACCOUNT_PATH");if(!account||std::string(account).find("/output/growth-journey/")==std::string::npos)return false;
 if(!GrowthJourneyAccountReady())return true;
 using namespace JourneyUi;static int phase=0,frames=0,placed=0,heldControl=-1;static bool done=false,pending=false,liveCaptured=false,jumpHeld=false;
 static long long gold=0,gems=0,hammer=0;static int materials=0,heroBefore=0;static std::string expected,beforeActions;
 const int mode=std::atoi(setting),claimIndex=getenv("CS_GROWTH_JOURNEY_CLAIM")?std::atoi(getenv("CS_GROWTH_JOURNEY_CLAIM")):-1;
 const bool reload=getenv("CS_GROWTH_JOURNEY_RELOAD"),final=getenv("CS_GROWTH_JOURNEY_FINAL");
 const auto trace=[location=std::string(path)](const std::string& text){std::ofstream f(location+"phases.log",std::ios::app);f<<text<<'\n';};
 const auto check=[&](bool ok,const char* message){trace(std::string(ok?"PASS ":"FAIL ")+message);if(!ok)done=true;return ok;};
 const auto tapAt=[&](float x,float y,bool down=true,bool up=true,int finger=977){Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;cocos2d::Touch t;t.setTouchInfo(finger,x,DY-y);if(down)core->onTouchBegan(&t,nullptr);if(up)core->onTouchEnded(&t,nullptr);return true;};
 const auto tap=[&](int command){for(auto r:targets)if(r.cmd==command)return tapAt(r.x+r.w/2,r.top-r.h/2);return false;};
 const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([trace](bool ok,const std::string&){pending=false;trace(ok?"PASS journey capture":"FAIL journey capture");},std::string(path)+name+".png");};
 if(done||pending||AdaptiveUi::popupAnimating())return true;
 if(++frames>15000){check(false,"journey native fixture timeout");return true;}
 if(phase==0){
  if(final){std::ifstream f(std::string(path)+"expected-assets.txt");std::getline(f,expected);check(QAAccountSnapshot()==expected,"cold assets exactly match committed journey result");
   if(claimIndex>=0)check(GrowthJourney::hero(claimIndex)>0?!GrowthJourney::claimable(robin.growthJourney,claimIndex):(robin.growthJourney.claims&(1<<claimIndex))!=0,"cold milestone keeps hero goals non-claimable and grid receipts committed");
   else check(robin.growthJourney.rewardDay[mode]==today()&&!robin.journeyChallenge[0],"cold daily challenge receipt and retired journal preserved");
   trace("DONE journey final");done=true;return true;
  }
  if(reload){std::ifstream f(std::string(path)+"expected-run.txt");std::getline(f,expected);if(!check(expected==robin.journeyChallenge,"cold JC1 journal exactly matches production suspend checkpoint"))return true;}
  else {NewGame();robin.railStory=18;robin.nickname="JourneyFixture";CastleTutorialLoad(CastleTutorial::Done);robin.demoSeen[DEMO_TUTORIAL_END]=true;
   GrowthJourney::initialize(robin.growthJourney);robin.growthJourney.activeDays=30;robin.growthJourney.lastActiveDay=today();
   if(mode==1){GetItem(ITEM_CREW,1,3,0,1,false);trace("OBS owned crew fixture: one explicitly funded captain-owned companion, detail 3; not acquisition evidence");}
   if(getenv("CS_GROWTH_JOURNEY_OWNED")){GrantHeroFragments(1,137,false);GrantHeroFragments(2,137,false);robin.heroUnlockSeen=6;robin.growthJourney.claims|=(1<<GrowthJourney::Gunner)|(1<<GrowthJourney::Hunter);trace("OBS legacy owned hero fixture: both heroes have 137 fragments and prior hero claim bits; not acquisition evidence");}
   trace("OBS active-day fixture: thirty qualifying days; not elapsed retention evidence");
  }
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);gTutorialTouchFunc=TUTORIAL_TOUCH_FREE;
  gold=robin.gold;gems=robin.coin;hammer=robin.hammer;materials=GetItemCount(ITEM_IRON,mode==1?5:0,0);heroBefore=claimIndex>=0&&GrowthJourney::hero(claimIndex)>0?HeroFragmentCount(GrowthJourney::hero(claimIndex)):0;phase=1;return true;
 }
 if(phase==1){float x,y;if(!MergeRouletteJourneyEntryRect(false,&x,&y)){if(MergeRouletteJourneyEntryRect(true,&x,&y))tapAt(x,y);return true;}tapAt(x,y);if(!check(open,"Core release opens the journey through the authored event rail"))return true;phase=2;return true;}
 if(phase==2){if(targets.empty())return true;
  if(claimIndex>=0){if(page!=claimIndex){tap(5);return true;}capture("milestone-before");phase=20;return true;}
  capture("challenge-hub");phase=22;return true;
 }
 if(phase==22){if(!tap(10+mode))return true;phase=3;return true;}
 if(phase==3){if(!check(inRun&&run.mode==mode,"Core begins or resumes the selected independent challenge"))return true;
  if(getenv("CS_GROWTH_JOURNEY_LAYOUT")){
   // Prepared visual state only: no inventory grants, rewards or journal edits.
   run.begin(mode,4,today(),1);run.cardCount=6;run.hp=84;run.wave=1;run.foeHp=900;run.turn=19;
   const int gear[]={ITEM_HELM,ITEM_ARMOR,ITEM_GREAVES,ITEM_KILT,ITEM_GUNTLET,ITEM_SWORD},crew[]={3,6,10,11,17,19};
   for(int n=0;n<6;++n){auto& card=run.cards[n];card.type=mode==0?gear[n]:ITEM_CREW;card.detail=mode==0?std::min(2,itemStartCnt[card.type+1]-itemStartCnt[card.type]-1):crew[n];card.grade=0;card.power=8+4*GetItemStar(card.type,card.detail,card.grade);}
   const int board[]={0,1,2,3,1,4,3,-1,-1,-1,-1,-1},levels[]={3,3,0,3,2,0,0,0,0,0,0,0};
   for(int n=0;n<12;++n){run.board[n]=board[n];run.levels[n]=levels[n];}
   trace("OBS prepared tier-five visual fixture; no inventory, currency or victory granted");
   if(paused)tap(2);phase=90;placed=frames+3;return true;
  }
  if(!check(GrowthJourneyCombatRunning()&&MergeRouletteMusicScene()==GameBgm::Stage,"independent challenge keeps the shared combat BGM scene while paused or running"))return true;
  for(int n=0;n<run.cardCount;++n)if(!check(mode==0?run.cards[n].type!=ITEM_CREW:run.cards[n].type==ITEM_CREW,"challenge pool respects actual gear-only or crew-only ownership"))return true;
  if(reload){if(!check(paused,"cold challenge resumes paused without simulating input"))return true;tap(2);phase=5;return true;}
  // Deterministic fixture seed, distinct from ordinary game and practice RNG.
  beforeActions=run.encode();run.rng=1;if(paused)tap(2);phase=4;return true;
 }
 if(phase==4){
  if(!liveCaptured&&(mode==2?run.age>=60:placed==2)){liveCaptured=true;capture("challenge-live");return true;}
  if(mode==2){if(run.age<120)return true;}else if(placed<4){tap(50);tap(100+placed);++placed;return true;}
  if(mode==2){cocos2d::EventKeyboard keyboard(cocos2d::EventKeyboard::KeyCode::KEY_RIGHT_ARROW,true);cocos2d::Director::getInstance()->getEventDispatcher()->dispatchEvent(&keyboard);if(!check(!held.empty(),"native keyboard listener holds movement before the actual Core pause"))return true;}
  if(!tap(1))return true;phase=40;return true;
 }
 if(phase==40){if(NetIsBusy())return true;
  if(!check(NetJourneyCheckpointWindowReview(beforeActions),"local older request cannot overwrite a newer checkpoint even before acknowledgement repair"))return true;
  GrowthJourneySuspend();NetSuspend();std::ofstream f(std::string(path)+"expected-run.txt");f<<robin.journeyChallenge<<'\n';
  check(paused&&!held.size(),"Core pause and production suspend clear held shooter controls");capture("challenge-suspend");phase=6;return true;
 }
 if(phase==6){trace("DONE journey checkpoint");done=true;return true;}
 if(phase==90&&frames>=placed){capture("challenge-layout");phase=91;return true;}
 if(phase==91){trace("DONE journey layout");done=true;return true;}
 if(phase==5){
  if(run.status==2){trace("OBS actual challenge lost with unchanged stats; no victory or reward claimed");capture("challenge-loss");check(false,"tracking and placement controller completes actual challenge without stat injection");return true;}
  if(run.status==1){if(heldControl>=0){for(auto r:targets)if(r.cmd==heldControl)tapAt(r.x+r.w/2,r.top-r.h/2,false,true);heldControl=-1;}capture("challenge-victory");phase=7;return true;}
  if(mode==2){const JourneyChallenge::Enemy* target=nullptr;bool danger=false;for(auto& e:run.enemies)if(e.hp){if(e.y>160&&(!target||e.y<target->y))target=&e;danger|=std::abs(e.x-run.x)<90&&e.y<run.y+160&&e.y>run.y-50;}
   if(danger!=jumpHeld){for(auto r:targets)if(r.cmd==61)tapAt(r.x+r.w/2,r.top-r.h/2,danger,!danger,978);jumpHeld=danger;}
   const int next=target&&std::abs(target->x-run.x)>8?(target->x<run.x?60:62):-1;
   if(next!=heldControl){if(heldControl>=0)for(auto r:targets)if(r.cmd==heldControl)tapAt(r.x+r.w/2,r.top-r.h/2,false,true);heldControl=next;if(next>=0)for(auto r:targets)if(r.cmd==next)tapAt(r.x+r.w/2,r.top-r.h/2,true,false);}return true;
  }
  if(run.power()>=run.foeHp){tap(40);return true;}
  for(int n=0;n<12;++n)if(run.board[n]<0){tap(50);tap(100+n);return true;}
  tap(40);return true;
 }
 if(phase==7){tap(4);if(!check(!inRun&&robin.growthJourney.rewardDay[mode]==today()&&!robin.journeyChallenge[0],"victory commits daily reward receipt and retires only its own journal"))return true;
  check(robin.gold==gold+GrowthJourney::rewardGold(mode,0),"actual challenge grants the quoted gold once");
  check(mode==0?robin.hammer==hammer+1:GetItemCount(ITEM_IRON,mode==1?5:0,0)==materials+1,"actual challenge grants the quoted existing material once");
  const auto wallet=robin.gold;check(JourneyUi::reward()&&robin.gold==wallet,"duplicate settlement reads the daily receipt without another grant");
  NetSuspend();std::ofstream f(std::string(path)+"expected-assets.txt");f<<QAAccountSnapshot()<<'\n';trace("DONE journey reward");done=true;return true;
 }
 if(phase==20){const int hero=GrowthJourney::hero(claimIndex);
  if(hero>0){const int receipt=robin.growthJourney.claims;check(!tap(20+claimIndex)&&!JourneyUi::claim(claimIndex),"hero acquisition target has no claim button or date-based top-up");const float s=DX/640.f;tapAt(520*s,RetroUi::Dialog(DX,DY).top-496*s);check(HeroFragmentCount(hero)==heroBefore&&robin.growthJourney.claims==receipt,"Core pointer at retired claim position cannot grant at thirty active days; legacy fragments and receipts preserved");NetSuspend();std::ofstream f(std::string(path)+"expected-assets.txt");f<<QAAccountSnapshot()<<'\n';trace("DONE journey claim");done=true;return true;}
  if(!tap(20+claimIndex))return true;
  check((robin.growthJourney.claims&(1<<claimIndex))!=0&&robin.coin==gems+GrowthJourney::gems(claimIndex),"Core milestone commits the exact free diamonds and receipt");
  const auto wallet=robin.coin;check(!JourneyUi::claim(claimIndex)&&robin.coin==wallet,"replayed milestone cannot issue diamonds or fragments twice");
  NetSuspend();std::ofstream f(std::string(path)+"expected-assets.txt");f<<QAAccountSnapshot()<<'\n';trace("DONE journey claim");done=true;return true;
 }
 return true;
#endif
}

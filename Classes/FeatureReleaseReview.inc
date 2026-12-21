#include "GrowthJourney.h"
bool FeatureReleaseNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_FEATURE_RELEASE_REVIEW"))return false;
 const char* account=getenv("CS_QA_ACCOUNT_PATH");if(!account||std::string(account).find("/output/")==std::string::npos)return true;
 static int phase=0,wait=0;static bool pending=false,done=false;static std::string assets;
 const auto trace=[&](const std::string& text){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<text<<'\n';};
 const auto check=[&](bool ok,const char* text){trace(std::string(ok?"PASS ":"FAIL ")+text);if(!ok)done=true;return ok;};
 const auto status=[&](bool on){std::string value=on?"true":"false";Mailbox::acceptStatus("{\"features\":{\"schema\":1,\"pvp\":"+value+",\"castle_shooter\":"+value+",\"social_friends\":"+value+",\"product_features\":{\"starter\":[\"pvp\"],\"pass_adventure\":[\"castle_shooter\"]}}}");};
 const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([](bool,const std::string&){pending=false;},std::string(path)+name+".png");};
 if(done||pending)return true;if(wait>0){--wait;return true;}
 if(phase==0){
  NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;robin.railStory=18;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;resumePromptChecked=true;
  assets=QAAccountSnapshot();status(false);phase=1;wait=12;return true;
 }
 if(phase==1){
  status(false);float x=0,y=0;
  check(!MergeRouletteAsyncEntryRect(false,&x,&y)&&!MergeRouletteSocialEntryRect(&x,&y),"closed PVP/social shortcuts expose no input targets");
  AsyncSiegeOpen();SocialHubOpen();MergeRouletteBeginSiege();
  check(!AsyncSiegeIsOpen()&&!SocialHubIsOpen()&&!active&&!AsyncSiege::request("publish")&&!SocialHub::request("friend_request",1),"direct entry and network mutations are blocked while closed");
  check(!GrowthJourneyModeVisible(GrowthJourney::CastleShooter)&&GrowthJourneyModeVisible(0)&&GrowthJourneyModeVisible(1),"shooter hidden while equipment and companion challenges stay available");
  check(!IapProductVisible(IAP_STARTER)&&!IapBuy(IAP_STARTER)&&!LiveOpsUi::OfferVisible(1,0)&&!LiveOpsUi::OfferVisible(0,1),"related products disappear from shop and liveops and reject purchase initiation");
  message.clear();capture("01-closed");phase=2;wait=6;return true;
 }
 if(phase==2){status(true);phase=3;wait=6;return true;}
 if(phase==3){
  float x=0,y=0;
  check(MergeRouletteAsyncEntryRect(false,&x,&y)&&MergeRouletteSocialEntryRect(&x,&y)&&GrowthJourneyModeVisible(2),"server response reopens all three entries without restarting");
  check(IapProductVisible(IAP_STARTER)&&LiveOpsUi::OfferVisible(1,0)&&LiveOpsUi::OfferVisible(0,1),"related merchandise returns on reopen");
  capture("02-reopened");phase=4;wait=6;return true;
 }
 if(phase==4){status(false);phase=5;wait=6;return true;}
 check(!FeatureAvailability::pvp()&&!FeatureAvailability::shooter()&&!FeatureAvailability::social()&&!IapProductVisible(IAP_STARTER)&&assets==QAAccountSnapshot(),"closing again leaves wallet inventory growth and paid journals unchanged");
 if(!done){capture("03-closed-again");trace("DONE release feature native review");done=true;}
 return true;
#else
 (void)path;return false;
#endif
}

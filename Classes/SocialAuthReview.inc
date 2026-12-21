namespace SocialAuth {
bool reviewAccount(){
#ifdef GAMEDEBUG
 const char* root=getenv("CS_CASTLE_REVIEW_PATH"),*account=getenv("CS_QA_ACCOUNT_PATH");
 if(!root||!account||std::string(account).find("/output/store-review/")==std::string::npos)return false;
 static int stage=0,wait=0;static bool done=false;static long long gold=0,gems=0;
 if(done)return true;
 const bool cancelRun=std::string(getenv("CS_QA_ACCOUNT_DELETE"))=="cancel";
 const auto trace=[&](const char* line){std::ofstream file(std::string(root)+"phases.log",std::ios::app);file<<line<<'\n';};
 const auto check=[&](bool ok,const char* name){trace(((ok?"PASS ":"FAIL ")+std::string(name)).c_str());};
 const auto tap=[&](int command,bool drag=false){
  for(int n=0;n<touchIndex;++n)if(touchRect[n][4]==command){Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;
   const float x=touchRect[n][0]+touchRect[n][2]/2,y=DY-touchRect[n][1]+touchRect[n][3]/2;cocos2d::Touch t;t.setTouchInfo(973,x,y);core->onTouchBegan(&t,nullptr);if(drag){t.setTouchInfo(973,x+40,y);core->onTouchMoved(&t,nullptr);}core->onTouchEnded(&t,nullptr);return true;}return false;};
 if(stage==0){robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);gold=robin.gold;gems=robin.coin;stage=1;}
 SetAlpha(32);SetSectionClip(0,DY,DX,DY,true);if(linkView)draw();else OptionDraw(0,0,1);
 if(++wait<20)return true;wait=0;
 if(stage==1){check(tap(Account),"Core opens account settings");stage=2;}
 else if(stage==2){check(tap(DeleteAccount),"Core opens account deletion explanation without scheduling");stage=3;}
 else if(stage==3&&!busy()&&accountDeleteKnown){check(cancelRun?accountDeleteAt>0:accountDeleteAt==0,"real SQL account deletion status matches cold process");if(!cancelRun){check(tap(ConfirmDelete,true)&&accountDeleteAt==0,"drag cannot schedule deletion");stage=4;}else stage=4;}
 else if(stage==4){check(tap(cancelRun?CancelDelete:ConfirmDelete),"Core confirms real server account request");stage=5;}
 else if(stage==5&&!busy()){check(cancelRun?accountDeleteAt==0:accountDeleteAt>MC_knlCurrentTimeStamp(),"actual server schedule or cancellation completes");check(robin.gold==gold&&robin.coin==gems,"account request never grants or spends currencies");
  cocos2d::utils::captureScreen([](bool ok,const std::string&){std::ofstream file(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);file<<(ok?"PASS account deletion capture":"FAIL account deletion capture")<<'\n'<<"DONE account deletion review\n";},std::string(root)+"account-deletion.png");done=true;}
 return true;
#else
 return false;
#endif
}
bool review(int){
 const char* path=getenv("CS_CASTLE_REVIEW_PATH");if(!path)return false;
 static int step=0;static bool pending=false,done=false;static long long wallet=0;
 const bool signingIn=getenv("CS_SOCIAL_SIGNIN_REVIEW")!=nullptr;
 if(pending||done)return true;++step;
 cocos2d::Director::getInstance()->setDisplayStats(false);
 const auto trace=[&](const char* line){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<line<<'\n';};
 const auto check=[&](bool ok,const char* label){trace(((ok?"PASS ":"FAIL ")+std::string(label)).c_str());};
 const auto tap=[&](int command,bool drag=false){
  Box b{0,0,0,0};for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==command)b={touchRect[i][0],touchRect[i][1],touchRect[i][2],touchRect[i][3]};if(!b.w)return false;
  Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;const float x=b.x+b.w/2,y=b.y-b.h/2;cocos2d::Touch t;t.setTouchInfo(975,x,DY-y);core->onTouchBegan(&t,nullptr);if(drag){t.setTouchInfo(975,x+30,DY-y);core->onTouchMoved(&t,nullptr);t.setTouchInfo(975,x,DY-y);core->onTouchMoved(&t,nullptr);}core->onTouchEnded(&t,nullptr);return true;
 };
 if(step==1){const char* account=getenv("CS_SOCIAL_ACCOUNT_PATH");if(!account)return false;cocos2d::FileUtils::getInstance()->setWritablePath(account);NetInit();NewGame();robin.railStory=RailStoryModel::Complete;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);active=false;drawHandle=MD_LOBBY;titleCampOnly=false;titleLobbyClock=lobbyDepartureAge=-1;resumePromptOpen=entryChoiceOpen=false;resumePromptChecked=true;robin.castleConstruction={};robin.castleRepair={};robin.gold=wallet=12345;if(signingIn){GotoTitle();curMenu=MENU_LOGIN;titleEntranceClock=3;titleLobbyClock=-1;}prepareReview();linkView=!signingIn;}
 SetAlpha(32);SetColor(0);SetSectionClip(0,DY,DX,DY,true);ResetRectPoint();if(signingIn){if(drawHandle==MD_TITLE)TitleDraw();else{LobbyDraw();MergeRouletteLobbyDraw();}}else draw();
 if(signingIn){
  if(step==55){check(available(LOGIN_GOOGLE)&&available(LOGIN_APPLE),"title enables configured providers");check(tap(TOUCH_FUNC_TITLE_LOGIN_GOOGLE),"actual Core pointer selects Google login");}
  if(step==75)check(busy()&&gNetUserId==111&&robin.gold==wallet,"login waits for browser proof without replacing local progress");
  if(step==300){char debug[240];std::snprintf(debug,sizeof(debug),"signin state session=%d user=%lld gold=%lld busy=%d request=%d result=%d boot=%d message=%s",session,gNetUserId,robin.gold,busy(),NetLastRequest(),NetLastResult(),NetBootstrapPoll(),message.c_str());trace(debug);check(session&&gNetUserId==222&&robin.gold!=wallet,"verified social login creates fresh account without migrating another guest save");}
  if(step==900){check(session&&gNetUserId==222&&!TitleLoginBusy(),"title completes using authenticated social account");if(const char* mode=getenv("CS_PROFILE_PHOTO_REVIEW")){const std::string expected=mode;check(expected=="default"?profilePicture.empty():SocialProfilePhotoState(profilePicture)==(expected=="valid"?1:-1),"profile photo loads or uses the authored default on missing/failed image");}trace("DONE social signin review");done=true;}
  const char* shot=step==50?"signin-title.png":step==85?"signin-browser-wait.png":step==850?"signin-complete.png":nullptr;
  if(shot){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);f<<(ok?"PASS social capture":"FAIL social capture")<<'\n';},std::string(path)+shot);}
  return true;
 }
 if(step==55){check(available(LOGIN_GOOGLE)&&available(LOGIN_APPLE),"server enables only configured Google and Apple providers");check(tap(Google,true)&&!busy(),"Core drag never starts social login");}
 if(step==65){check(tap(Google)&&busy(),"Core release begins browser authorization for account link");}
 if(step==70){check(gNetUserId==111&&robin.gold==wallet,"starting authorization never replaces account or wallet");}
 if(step==240){check(!busy()&&message.find("Account linked.")!=std::string::npos&&gNetUserId==111&&robin.gold==wallet,"loopback handoff links authenticated account without copying save");}
 if(step==250){check(tap(Apple)&&busy(),"Apple uses same actual browser bridge");}
 if(step==410){check(!busy()&&gNetUserId==111&&robin.gold==wallet&&message.find("another")!=std::string::npos,"already linked social account fails without merging progress");}
 if(step==420){check(tap(Apple)&&busy(),"retry begins independent flow");}
 if(step==435){check(tap(Cancel)&&!busy()&&gNetUserId==111&&robin.gold==wallet,"Core cancel preserves account and does not fall back to guest");}
 if(step==455){check(gNetUserId==111&&robin.gold==wallet,"late callback after cancel cannot switch accounts");expireReview();}
 if(step==480){check(needsReauth()&&tap(Google)&&busy(),"expired social session can reauthenticate with unsaved progress");}
 if(step==680){check(!busy()&&!needsReauth()&&gNetUserId==111&&robin.gold==wallet,"reauthentication preserves dirty wallet and never logs in as guest");}
 if(step==700){trace("DONE social review");done=true;}
 const char* shot=step==50?"account-link.png":step==80?"browser-wait.png":step==245?"account-linked.png":step==415?"link-conflict.png":step==470?"reauthentication.png":nullptr;
 if(shot){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);f<<(ok?"PASS social capture":"FAIL social capture")<<'\n';},std::string(path)+shot);}
 return true;
}
}

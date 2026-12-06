namespace SocialAuth {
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
  if(step==900){check(session&&gNetUserId==222&&!TitleLoginBusy(),"title completes using authenticated social account");trace("DONE social signin review");done=true;}
  const char* shot=step==50?"signin-title.png":step==85?"signin-browser-wait.png":step==850?"signin-complete.png":nullptr;
  if(shot){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;std::ofstream f(std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);f<<(ok?"PASS social capture":"FAIL social capture")<<'\n';},std::string(path)+shot);}
  return true;
 }
 if(step==55){check(available(LOGIN_GOOGLE)&&available(LOGIN_APPLE),"server enables only configured Google and Apple providers");check(tap(Google,true)&&!busy(),"Core drag never starts social login");}
 if(step==65){check(tap(Google)&&busy(),"Core release begins browser authorization for account link");}
 if(step==70){check(gNetUserId==111&&robin.gold==wallet,"starting authorization never replaces account or wallet");}
 if(step==240){check(!busy()&&message.find(u8"완료")!=std::string::npos&&gNetUserId==111&&robin.gold==wallet,"loopback handoff links authenticated account without copying save");}
 if(step==250){check(tap(Apple)&&busy(),"Apple uses same actual browser bridge");}
 if(step==410){check(!busy()&&gNetUserId==111&&robin.gold==wallet&&message.find(u8"다른")!=std::string::npos,"already linked social account fails without merging progress");}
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

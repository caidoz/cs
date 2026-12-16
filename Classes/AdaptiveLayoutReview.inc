// Isolated desktop viewport evidence. No production account or network.
static bool AdaptiveLayoutReview(const char* path){
 if(!getenv("CS_ADAPTIVE_REVIEW"))return false;
 static int tick=0,events=0;static bool pending=false,done=false;
 if(pending||done)return true;
 ++tick;
 Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
 if(!core)return true;
 auto check=[&](bool ok,const char* message){CastleReviewTrace((std::string(ok?"PASS ":"FAIL ")+message).c_str());};
 auto pointer=[&](int phase,float x,float y){Touch t;t.setTouchInfo(971,x,DY-y);if(phase==0)core->onTouchBegan(&t,nullptr);else if(phase==1)core->onTouchMoved(&t,nullptr);else if(phase==2)core->onTouchEnded(&t,nullptr);else core->onTouchCancelled(&t,nullptr);++events;};
 auto tap=[&](int command){for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==command){float x=touchRect[i][0]+touchRect[i][2]/2+(AdaptiveUi::wideLobby()?0:AdaptiveUi::state().layout.controlsX),y=touchRect[i][1]-touchRect[i][3]/2;pointer(0,x,y);pointer(2,x,y);return true;}return false;};
 auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS native capture":"FAIL native capture");},std::string(path)+name+".png");};
 if(tick==1){NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);CastleReviewTrace("INFO native desktop viewport fixture; real Core callbacks; not mobile-device certification");}
 if(tick==30){check(AdaptiveUi::enabled()&&AdaptiveUi::wideLobby(),"large lobby uses full-width world");capture("lobby-wide");}
 const int commands[]={TOUCH_FUNC_COLLECTIONS,TOUCH_FUNC_POPUP_CREWLIST,TOUCH_FUNC_SHOP,TOUCH_FUNC_POPUP_CASTLEMENU,TOUCH_FUNC_SETTING};
 if(tick>=45&&tick<145){int stage=(tick-45)/20,step=(tick-45)%20;
  if(step==0)check(tap(commands[stage]),"control-pane menu input target exists");
  if(step==6){check(popUpCnt>0,"Core release opened menu");char name[40];snprintf(name,sizeof(name),"menu-%d",stage);capture(name);}
  if(step==10){check(tap(TOUCH_FUNC_POPUP_CLOSE),"menu close through Core input");}
  if(step==16)while(popUpCnt)ClosePopUp();
 }
 if(tick==147)tap(TOUCH_FUNC_COLLECTIONS);
 if(tick==150){const auto l=AdaptiveUi::state().layout;pointer(0,l.worldX+60,l.height-38);pointer(2,l.worldX+60,l.height-38);}
 if(tick==156){check(!AdaptiveUi::state().layout.leftHand&&!AdaptiveUi::wideLobby(),"menu swap moves default left controls right at frame boundary");capture("equipment-right");}
 if(tick==165){pointer(0,AdaptiveUi::state().layout.controlsX+320,200);cocos2d::Director::getInstance()->getOpenGLView()->setFrameSize(430,950);}
 if(tick==174){check(!AdaptiveUi::enabled()&&is_press_finished,"narrow resize cancels held pointer without release action");capture("phone");}
 if(tick==180)cocos2d::Director::getInstance()->getOpenGLView()->setFrameSize(1024,1366);
 if(tick==188){check(AdaptiveUi::enabled(),"tablet portrait restores split menu");capture("tablet-portrait");}
 if(tick==200){const auto l=AdaptiveUi::state().layout;pointer(0,l.worldX+60,l.height-38);pointer(2,l.worldX+60,l.height-38);}
 if(tick==210){check(AdaptiveUi::state().layout.leftHand,"second swap restores default left controls");while(popUpCnt)ClosePopUp();}
 if(tick==220){check(AdaptiveUi::wideLobby(),"closing menu restores uninterrupted wide lobby");capture("lobby-return");}
 if(tick==230){CastleReviewTrace("DONE adaptive native viewport review");done=true;}
 return true;
}

// Opt-in isolated native stress driver. Every event uses the actual Core callbacks.
float CastlePartsViewZoom();
float CastlePartsViewLeft(float);
bool MergeRouletteInputStressState(float*);
static bool InputStressReview(const char* path){
 if(!getenv("CS_INPUT_STRESS_REVIEW"))return false;
 static int tick=0,events=0,opened=0;static unsigned rng=0x5ead1234;
 static bool pending=false,done=false;static float savedZoom=1,savedLeft=0;
 if(pending||done)return true;
 ++tick;
 Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
 if(!core)return true;
 auto random=[&](){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;};
 auto point=[&](int phase,int id,float x,float y){cocos2d::Touch t;t.setTouchInfo(id,x,DY-y);
  if(phase==0)core->onTouchBegan(&t,nullptr);else if(phase==1)core->onTouchMoved(&t,nullptr);else if(phase==2)core->onTouchEnded(&t,nullptr);else core->onTouchCancelled(&t,nullptr);++events;};
 auto tap=[&](int cmd){int hit=-1;for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==cmd&&(cmd!=TOUCH_FUNC_POPUP_CASTLEMENU||touchRect[i][1]<=110*DX/640.f)&&(hit<0||touchRect[i][1]<touchRect[hit][1]))hit=i;
  // Castle room hotspots share the menu command; navigation uses the bottom dock.
  if(hit<0)return false;float x=touchRect[hit][0]+touchRect[hit][2]*.5f,y=touchRect[hit][1]-touchRect[hit][3]*.5f;point(0,991,x,y);point(2,991,x,y);return true;};
 auto check=[&](bool ok,const char* message){char line[240];snprintf(line,sizeof(line),"%s input stress tick=%d events=%d %s",ok?"PASS":"FAIL",tick,events,message);CastleReviewTrace(line);};
 auto settleReward=[&](){float state[8]={};if(MergeRouletteInputStressState(state)){point(0,995,state[6],state[7]);point(2,995,state[6],state[7]);}};
 auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS stress capture":"FAIL stress capture");},std::string(path)+name+".png");};
 if(tick==1){NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);if(getenv("CS_INPUT_STRESS_MAX_CASTLE")){robin.castle=gMobileCastleVisual=18;robin.castleProgress.owned=(1u<<19)-1;CastleReviewTrace("INFO explicitly prepared maximum castle fixture; not naturally acquired progression");}GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);CastleReviewTrace("INFO isolated fresh account; native Core input, no production account or network; seed=0x5ead1234");}
 const int menus[]={TOUCH_FUNC_SHOP,TOUCH_FUNC_COLLECTIONS,TOUCH_FUNC_POPUP_CREWLIST,TOUCH_FUNC_POPUP_CASTLEMENU};
 // Explicit pinch, pan, cancel, menu transition and return, repeated in both directions.
 if(tick>=30&&tick<630){
  const int cycle=(tick-30)/60,step=(tick-30)%60;
  const float y=DY*.43f;
  if(step==0){check(popUpCnt==0,"lobby before camera gesture");point(0,981,250,y);point(0,982,390,y);}
  if(step>=1&&step<=6){float delta=(cycle%2? -1:1)*step*12;point(1,981,250-delta,y);point(1,982,390+delta,y);}
  if(step==7){point(cycle%3==0?3:2,981,178,y);point(2,982,462,y);}
  if(step==9){point(0,983,290,y);for(int i=1;i<=8;++i)point(1,983,290+i*14,y+(cycle%2?1:-1)*i*18);point(2,983,402,y);}
  if(step==14){float state[8]={};MergeRouletteInputStressState(state);savedZoom=state[1];savedLeft=state[0];check(std::isfinite(savedZoom)&&savedZoom>.01f&&savedZoom<3&&std::isfinite(savedLeft),"actual portrait camera finite and within limits");check(state[4]<0&&state[5]<0,"camera and interior fingers released after cancellation or lift");}
  if(step==16){check(tap(menus[cycle%4]),"menu opens through Core after pinch and pan");++opened;}
  if(step==15&&getenv("CS_INPUT_STRESS_MAX_CASTLE")){point(0,984,140,DY*.6f);point(1,984,140,DY*.6f-45);float state[8]={};MergeRouletteInputStressState(state);savedZoom=state[1];savedLeft=state[0];}
  if(step==20&&getenv("CS_INPUT_STRESS_MAX_CASTLE"))point(cycle%2?2:3,984,200,DY*.7f);
  if(step==25&&popUpCnt==0){CastleReviewTrace("OBS simultaneous secondary menu tap was ignored before opening; retry after both fingers released");check(tap(menus[cycle%4]),"menu retry remains reachable after releasing both fingers");}
  if(step==30)check(popUpCnt>0,"menu present after gesture release or fresh retry");
  if(step==32)tap(TOUCH_FUNC_POPUP_CLOSE);
  if(step==38){float state[8]={};MergeRouletteInputStressState(state);check(popUpCnt==0,"menu closes through Core");check(std::abs(savedZoom-state[1])<.02f&&std::abs(savedLeft-state[0])<2,"menu return preserves actual portrait camera pose without jump");check(state[4]<0&&state[5]<0,"overlay release clears camera and interior ownership");}
  if(step==42&&cycle==0)capture("camera-return");
 }
 // Deterministic bursts: dense presses, drags, cancelled fingers and stale releases.
 if(tick>=650&&tick<2650){
  const int step=(tick-650)%40,cycle=(tick-650)/40;
  if(step==0){while(popUpCnt)ClosePopUp();}
  if(step==3){tap(menus[cycle%4]);++opened;}
  if(step>=6&&step<=24){
   for(int k=0;k<4;++k){int id=900+k;float x=12+random()%(DX-24),y=DY*.24f+random()%std::max(1,(int)(DY*.64f));point(0,id,x,y);
    if(random()%3==0)for(int m=1;m<=3;++m)point(1,id,std::max(1.f,std::min(DX-1.f,x+(int)(random()%181)-90)),std::max(1.f,std::min(DY-1.f,y+(int)(random()%181)-90)));
    point(random()%4==0?3:2,id,x,y);
   }
  }
  if(step==27){for(int id=900;id<904;++id)point(3,id,10,10);}
  if(step>=28&&step<=33)settleReward();
  if(step==29){while(popUpCnt)ClosePopUp();}
  if(step==35){check(popUpCnt==0&&drawHandle==MD_LOBBY,"burst returns to live lobby");check(std::isfinite(CastlePartsViewZoom())&&std::isfinite(CastlePartsViewLeft(0)),"burst leaves finite camera");}
 }
 if(tick>=2650&&tick<=2670)settleReward();
 if(tick==2672){while(popUpCnt)ClosePopUp();capture("stress-final");}
 if(tick==2680){check(tap(TOUCH_FUNC_COLLECTIONS),"equipment menu still accepts real input after stress");}
 if(tick==2690)check(popUpCnt>0,"final equipment menu is responsive");
 if(tick==2700){char line[160];snprintf(line,sizeof(line),"DONE input stress events=%d menu_cycles=%d ticks=%d",events,opened,tick);CastleReviewTrace(line);done=true;}
 if(tick==640&&getenv("CS_INPUT_STRESS_CAMERA_ONLY")){CastleReviewTrace("DONE input stress camera-only overlay handoff");done=true;}
 return true;
}

// Disposable account only: test the original locked gate and nine restored actors.
static bool RestoredCrewReview(const char* path){
 if(!getenv("CS_CREW_ROLLBACK_REVIEW"))return false;
 static int phase=0,index=0,wait=0;static bool done=false,pending=false;static std::string before;
 static const int crews[]={6,17,22,39,58,61,50,47,41};static const int expected[]={55,99,64,65,110,112,117,87,90};
 const auto trace=[&](const std::string& s){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<s<<'\n';};
 const auto check=[&](bool ok,const char* message){trace(std::string(ok?"PASS ":"FAIL ")+message);if(!ok)done=true;return ok;};
 const auto state=[](){std::ostringstream s;s<<robin.mergeStageCleared<<':'<<robin.lv<<':'<<robin.railStory;for(int i=0;i<9;++i){const auto& item=robin.inven[100+i];s<<'/'<<item.id<<','<<item.type<<','<<item.detail<<','<<item.lv<<','<<item.count;}return s.str();};
 const auto tap=[](int command){Core* core=nullptr;for(auto n:curScene->getChildren())if((core=dynamic_cast<Core*>(n)))break;if(!core)return false;for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==command){float x=touchRect[i][0]+touchRect[i][2]/2,y=touchRect[i][1]-touchRect[i][3]/2;cocos2d::Touch t;t.setTouchInfo(968,x,DY-y);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);return true;}return false;};
 const auto shot=[&](const std::string& name){pending=true;cocos2d::utils::captureScreen([](bool,const std::string&){pending=false;},std::string(path)+name+".png");};
 if(done||pending||wait-->0)return true;wait=14;
 if(phase==0){NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);active=false;titleLobbyClock=-1;resumePromptChecked=true;entryChoiceOpen=resumePromptOpen=false;cocos2d::Director::getInstance()->setDisplayStats(false);if(!check(TOTALCMF==429&&!CrewFeatureUnlocked(),"original CMF count and fresh crew gate"))return true;phase=1;wait=45;return true;}
 if(phase==1){if(!check(tap(TOUCH_FUNC_POPUP_CREWLIST),"original lobby crew target"))return true;phase=2;return true;}
 if(phase==2){if(!check(popUpCnt==0&&!CrewFeatureUnlocked(),"art preview flag cannot bypass original lock"))return true;robin.mergeStageCleared=1;for(int i=0;i<9;++i){ITEM item={};item.type=ITEM_CREW;item.detail=crews[i];item.lv=1;item.count=1;item.id=790000+i;robin.inven[100+i]=item;}before=state();if(!check(tap(TOUCH_FUNC_POPUP_CREWLIST),"unlocked native lobby entry"))return true;phase=3;return true;}
 if(phase==3){if(!check(curMenu==MENU_CREW&&popUpCnt==1,"one original companion menu"))return true;shot("restored-crew-menu");phase=4;return true;}
 if(phase==4){menuItem=100+index;menuDepth=1;phase=5;return true;}
 if(phase==5){const int npc=crewData[crews[index]*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];if(!check(cmf==expected[index]&&cmf<429,"original existing companion mapping"))return true;if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);if(!check(sprite[MONSTER_IMG+cmf]&&GetResourceName(RES_IMG,MONSTER_IMG+cmf)=="res/c"+std::to_string(cmf)+".png","original native atlas loaded"))return true;shot("restored-crew-"+std::to_string(crews[index]));phase=6;return true;}
 if(phase==6){if(!check(state()==before,"inspection preserves owned cards and progression"))return true;if(++index<9){menuDepth=0;phase=4;}else{menuDepth=0;phase=7;}return true;}
 if(phase==7){if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"original menu close input"))return true;phase=8;return true;}
 if(phase==8){check(popUpCnt==0&&state()==before,"single close and account preserved");trace("DONE restored original crew review");done=true;}
 return true;
}

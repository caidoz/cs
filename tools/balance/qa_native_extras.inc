// Native QA input controller. Reads public UI/current board; every mutation is
// dispatched through the actual Core pointer callbacks.
static void QAF2PTrace(const std::string& line){
 const char* path=getenv("CS_CASTLE_REVIEW_PATH");if(!path)return;
 std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<line<<'\n';
}
static bool QAF2PPoint(float x,float y,int id=976,bool down=true,bool up=true){
 Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;
 cocos2d::Touch pointer;pointer.setTouchInfo(id,x,DY-y);
 if(down)core->onTouchBegan(&pointer,nullptr);if(up)core->onTouchEnded(&pointer,nullptr);return true;
}
static bool QAF2PCommand(int cmd){
 for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==cmd)return QAF2PPoint(touchRect[i][0]+touchRect[i][2]*.5f,touchRect[i][1]-touchRect[i][3]*.5f);
 return false;
}
static bool QAF2PJourneyCommand(int cmd,int id=976,bool down=true,bool up=true){
 for(auto t:JourneyUi::targets)if(t.cmd==cmd)return QAF2PPoint(t.x+t.w/2,t.top-t.h/2,id,down,up);
 return false;
}
bool QAF2PExtrasFrame(){
 if(!getenv("CS_QA_NATIVE_EXTRAS")||!netBooted||!QANativeClock::state().running)return false;
 static int phase=0,hold=0,mode=-1,attempts=0,pendingCell=-1,heldMove=0;
 static bool attempted[3]={},done=false,inventory=false;static long long previousGold=0;
 if(done)return true;if(robin.railStory!=RailStoryModel::Complete)return false;
 if(QAF2PStepDrag())return true;
 if(QAF2PCommonModal())return true;
 if(phase==1&&JourneyUi::inRun&&JourneyUi::run.mode==2&&!JourneyUi::paused&&!JourneyUi::run.status){
  const auto& r=JourneyUi::run;const JourneyChallenge::Enemy* target=nullptr;
  for(const auto& e:r.enemies)if(e.hp&&(!target||e.y<target->y))target=&e;
  const int move=target&&std::abs(target->x-r.x)>8?(target->x>r.x?1:-1):0;
  if(move!=heldMove){
   if(heldMove)QAF2PJourneyCommand(heldMove>0?62:60,975,false,true);
   heldMove=move;if(move)QAF2PJourneyCommand(move>0?62:60,975,true,false);
  }
  return true;
 }
 if(hold-->0)return true;hold=18;
 if(phase==0){if(GrowthJourneyIsOpen()){phase=1;return true;}QAF2PJourneyEntry();return true;}
 if(phase==1){
  if(!GrowthJourneyIsOpen()){phase=0;return true;}
  if(JourneyUi::inRun){
   auto& r=JourneyUi::run;
   if(r.status){
    if(heldMove){QAF2PJourneyCommand(heldMove>0?62:60,975,false,true);heldMove=0;}
    if(r.status==1){QAF2PTrace("OBS actual daily challenge won mode="+std::to_string(r.mode)+" tier="+std::to_string(r.tier)+" turns="+std::to_string(r.turn)+" hp="+std::to_string(r.hp));QAF2PJourneyCommand(4);}
    else{QAF2PTrace("OBS actual daily challenge lost mode="+std::to_string(r.mode)+" tier="+std::to_string(r.tier));QAF2PJourneyCommand(3);}
    mode=-1;pendingCell=-1;return true;
   }
   if(JourneyUi::paused){QAF2PJourneyCommand(2);return true;}
   if(pendingCell>=0){QAF2PJourneyCommand(100+pendingCell);pendingCell=-1;return true;}
   int choice=-1,cell=-1,gain=0,count=0;for(int v:r.board)count+=v>=0;
   for(int c=0;c<3;++c)for(int b=0;b<12;++b){auto copy=r;if(copy.place(c,b)&&copy.power()-r.power()>gain){gain=copy.power()-r.power();choice=c;cell=b;}}
   if(r.power()>0&&(r.power()>=r.foeHp||count>=9||r.turn>=36||choice<0)){QAF2PJourneyCommand(40);return true;}
   if(choice>=0){QAF2PJourneyCommand(50+choice);pendingCell=cell;return true;}
   QAF2PTrace("FAIL actual challenge controller has no visible legal action");QANativeClock::freeze();done=true;return true;
  }
  for(int n=0;n<GrowthJourney::Milestones;++n)if(GrowthJourney::claimable(robin.growthJourney,n)){
   if(JourneyUi::page!=n){QAF2PJourneyCommand(5);return true;}
   previousGold=robin.coin;QAF2PJourneyCommand(20+n);QAF2PTrace("OBS actual journey reward milestone="+std::to_string(n)+" gems="+std::to_string(robin.coin-previousGold));return true;
  }
  if(mode<0)for(int m=0;m<3;++m)if(JourneyUi::visibleMode(m)&&!attempted[m]&&GrowthJourney::unlocked(robin.growthJourney,m)&&robin.growthJourney.rewardDay[m]<Progression::day(MC_knlCurrentTimeStamp())){mode=m;attempts=0;break;}
  if(mode>=0){
   const int wanted=GrowthJourney::tier(robin.growthJourney,mode);
   if(JourneyUi::chosenTier[mode]!=wanted){QAF2PJourneyCommand(70+mode);return true;}
   if(++attempts>2){QAF2PTrace("OBS daily challenge unavailable for actual owned roster mode="+std::to_string(mode));attempted[mode]=true;mode=-1;return true;}
   attempted[mode]=true;QAF2PJourneyCommand(10+mode);return true;
  }
  QAF2PJourneyCommand(1);phase=2;return true;
 }
 if(phase==2){
  if(CanUpgradeHero(ROBIN)){
   if(QAF2PCommand(1900001120)){QAF2PTrace("OBS actual captain fragment upgrade level="+std::to_string(HeroGrowthLevel(ROBIN)));return true;}
   if(QAF2PCommand(1900001110))return true;
   if(QAF2PCommand(TOUCH_FUNC_COLLECTIONS)){inventory=true;return true;}
   if(++attempts>120){QAF2PTrace("FAIL actual captain upgrade input unavailable");QANativeClock::freeze();done=true;}return true;
  }
  if(QAF2PCommand(1900001100))return true;
  if(popUpCnt&&QAF2PCommand(TOUCH_FUNC_POPUP_CLOSE))return true;
  phase=3;return true;
 }
 if(phase==3){
  if(QAF2PCommonModal())return true;
  if(QAF2PCommand(TOUCH_FUNC_CASTLE_INCOME)){phase=4;hold=180;QAF2PTrace("OBS actual production collection through Core");return true;}
  phase=4;return true;
 }
 if(phase==4){
  if(QAF2PCommonModal())return true;
  if(GrowthJourneyHasClaimable()){phase=0;return true;}
  SaveGame();NetSuspend();QAF2PTrace("PASS actual journey challenges captain growth and production input phase completes");
  QAF2PTrace("DONE rail story review");QANativeClock::freeze();done=true;return true;
 }
 return true;
}

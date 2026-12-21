#ifdef GAMEDEBUG
// Disposable offline fixtures only; never invoked by normal gameplay.
static bool MenuCardsNativeReview(const char* path){
 if(!getenv("CS_MENU_CARDS_REVIEW"))return false;
 const char* account=getenv("CS_QA_ACCOUNT_PATH");
 if(!account||std::string(account).find("/output/menu-cards-final-")==std::string::npos)return true;
 static int phase=0,wait=0;static bool pending=false,done=false;
 static long long gold=0,gems=0,energy=0;static int fragments=0,target=-1;
 const auto check=[&](bool ok,const char* msg){FILE* f=fopen((std::string(path)+"checks.log").c_str(),"a");if(f){fprintf(f,"%s %s\n",ok?"PASS":"FAIL",msg);fclose(f);}};
 const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([&](bool ok,const std::string&){pending=false;FILE* f=fopen((std::string(getenv("CS_CASTLE_REVIEW_PATH"))+"checks.log").c_str(),"a");if(f){fprintf(f,"%s capture\n",ok?"PASS":"FAIL");fclose(f);}},std::string(path)+name);};
 const auto home=[&](){SharedRewardClose();while(popUpCnt>0)ClosePopUp();ProgressionOpen(-1);GotoLobby();titleLobbyClock=-1;};
 const auto shop=[&](){touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;ShopOpenPackageTab(0);};
 if(done||pending||wait-->0)return true;
 wait=12;
 if(phase==0){
  home();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;robin.heroUnlockSeen=6;CastleTutorialLoad(CastleTutorial::Done);StartupEventPopup::prepared=true;
  HeroFragmentsEnsure();robin.heroFragments[0]=100;robin.heroFragments[1]=6;robin.heroFragments[2]=0;
  for(int h=0;h<3;++h)robin.charData[h].exps=0;
  ++phase;return true;
 }
 if(phase==1){
  const auto now=MC_knlCurrentTimeStamp();robin.progression[AttendanceCalendar::MonthState]=AttendanceCalendar::CycleVersion;
  robin.progression[Progression::AttendanceClaims]=63;robin.progression[Progression::AttendanceDay]=Progression::day(now)-1;
  LiveOpsUi::column=0;LiveOpsUi::selected=0;LiveOpsUi::Navigate();
  check(ProgressionActiveView()==7,"actual lobby calendar icon opens attendance");
  target=HeroFragmentRewardTarget();fragments=HeroFragmentCount(target);gold=robin.gold;gems=robin.coin;energy=robin.heart;
 }else if(phase==2){
  capture("calendar-day7.png");
 }else if(phase==3){
  ProgressionTouch(TOUCH_FUNC_PROGRESSION+166);
  check(robin.gold==gold&&robin.coin==gems&&robin.heart==energy&&HeroFragmentCount(target)==fragments+5,"day 7 grants only five fragments and no currency");
  ProgressionTouch(TOUCH_FUNC_PROGRESSION+166);
  check(HeroFragmentCount(target)==fragments+5,"attendance duplicate claim stays blocked");
  SharedRewardClose();ClosePopUp();
  check(popUpCnt==0&&curMenu==MENU_PLAY&&ProgressionActiveView()<0,"one calendar close returns directly to lobby");
 }else if(phase==4){
  bool ok=true;
  for(int entry=1;entry<=3;++entry){LiveOpsUi::column=0;LiveOpsUi::selected=entry;LiveOpsUi::Navigate();ok=ok&&ProgressionActiveView()==entry-1;ClosePopUp();ok=ok&&popUpCnt==0&&curMenu==MENU_PLAY;}
  for(int entry:{0,5,14}){LiveOpsUi::column=1;LiveOpsUi::selected=entry;LiveOpsUi::Navigate();ok=ok&&ProgressionActiveView()>=0;ProgressionTouch(TOUCH_FUNC_PROGRESSION);ok=ok&&popUpCnt==0&&curMenu==MENU_PLAY;}
  check(ok,"all live direct pass and package icons close to lobby");
  shop();ProgressionOpen(0);ClosePopUp();
  check(popUpCnt==1&&curMenu==MENU_SHOP&&ProgressionActiveView()<0,"shop catalog detail still returns to its catalog");
 }else if(phase==5){
  ShopOpenPackageTab(0);capture("shop-packages-top.png");
 }else if(phase==6){
  bool grid=false;for(int n=0;n<touchIndex;++n)grid|=touchRect[n][4]>=TOUCH_FUNC_PROGRESSION+150&&touchRect[n][4]<=TOUCH_FUNC_PROGRESSION+153;
  check(!grid,"package top has no formation expansion action");scY[MENU_SHOP]=100000;
 }else if(phase==7){capture("shop-packages-bottom.png");
 }else if(phase==8){
  bool grid=false;for(int n=0;n<touchIndex;++n)grid|=touchRect[n][4]>=TOUCH_FUNC_PROGRESSION+150&&touchRect[n][4]<=TOUCH_FUNC_PROGRESSION+153;
  check(!grid,"package bottom has no formation expansion action");
  home();touchFunc(TOUCH_FUNC_POPUP_CREWLIST);PlayKey(PLAYER);systemKey=0;
 }else if(phase==9){capture("companions.png");
 }else if(phase==10){
  bool visible=false;for(int n=0;n<touchIndex;++n)visible|=touchRect[n][4]==TOUCH_FUNC_PROGRESSION+154;
  check(visible,"formation management has a visible companion menu action");
  ProgressionTouch(TOUCH_FUNC_PROGRESSION+154);
  check(ProgressionActiveView()==6,"companion formation management opens existing expansion");
 }else if(phase==11){capture("formation.png");ClosePopUp();
  check(popUpCnt==0&&curMenu==MENU_PLAY,"formation close returns to lobby");
  home();entryChoiceOpen=true;lobbyExpeditionMode=false;
 }else if(phase==12){capture("hero-cards.png");
 }else if(phase==13){entryChoiceOpen=false;home();touchFunc(TOUCH_FUNC_COLLECTIONS);PlayKey(PLAYER);systemKey=0;
 }else if(phase==14){capture("equipment-heroes.png");
 }else if(phase==15){
  home();for(int h=0;h<3;++h){robin.heroFragments[h]=100;robin.charData[h].exps=(int)NextExp(98);}
  check(HeroFragmentRewardTarget()<0,"max-level fixture has no remaining fragment target");
  const auto now=MC_knlCurrentTimeStamp();robin.progression[AttendanceCalendar::MonthState]=AttendanceCalendar::CycleVersion;
  robin.progression[Progression::AttendanceClaims]=63;robin.progression[Progression::AttendanceDay]=Progression::day(now)-1;
  gold=robin.gold;gems=robin.coin;energy=robin.heart;shop();ProgressionOpenFromLobby(7);
 }else if(phase==16){capture("calendar-max-level.png");
 }else if(phase==17){ProgressionTouch(TOUCH_FUNC_PROGRESSION+166);
  check(robin.coin==gems+100&&robin.gold==gold&&robin.heart==energy,"all-max attendance grants the displayed currency fallback");
  home();check(true,"DONE menu cards review");done=true;
 }
 ++phase;return true;
}
#endif

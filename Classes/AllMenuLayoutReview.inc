#include "UiLayoutProbe.h"
#include "TitleLobbyMotion.h"
#include "Mailbox.h"
#include "SocialHub.h"
#include "AsyncSiege.h"
#include "GrowthJourney.h"
#include <fstream>
// Repeated native navigation, only on a named isolated local QA account.
static bool AllMenuLayoutReview(const char* directory){
 if(!getenv("CS_ALL_MENU_REVIEW"))return false;
 const char* account=getenv("CS_QA_ACCOUNT_PATH");
 if(!getenv("CS_DEBUG_LOCAL_SAVE")||!account||std::string(account).find("menu-qa-")==std::string::npos)return true;
 struct ClearProbe {~ClearProbe(){UiLayoutProbe::clear();}} clear;
 struct Case {const char* name;int root,a=0,b=0,c=0;};
 // Negative actions are actual custom-pointer controls or a real scroll.
 static const Case cases[]={
  {"lobby",0},{"equipment",TOUCH_FUNC_COLLECTIONS},
  {"equipment-detail",TOUCH_FUNC_COLLECTIONS,-20},
  {"equipment-merge-preview",TOUCH_FUNC_COLLECTIONS,TOUCH_FUNC_EQUIPTAB_MERGE},
  {"hero-growth",TOUCH_FUNC_COLLECTIONS,1900001110},
  {"locked-gunner-guide",TOUCH_FUNC_COLLECTIONS,TOUCH_FUNC_SELECT_HERO+1},
  {"locked-hunter-guide",TOUCH_FUNC_COLLECTIONS,TOUCH_FUNC_SELECT_HERO+2},
  {"equipment-bottom",TOUCH_FUNC_COLLECTIONS,-2},
  {"crew",TOUCH_FUNC_POPUP_CREWLIST},
  {"crew-detail",TOUCH_FUNC_POPUP_CREWLIST,-20},
  {"crew-bottom",TOUCH_FUNC_POPUP_CREWLIST,-2},
  
  {"shop-treasure",TOUCH_FUNC_SHOP},
  {"shop-packages",TOUCH_FUNC_SHOP,TOUCH_FUNC_SHOP_MAIN_TAB+1},
  {"shop-currency",TOUCH_FUNC_SHOP,TOUCH_FUNC_SHOP_MAIN_TAB+2},
  {"packages-bottom",TOUCH_FUNC_SHOP,TOUCH_FUNC_SHOP_MAIN_TAB+1,-2},
  {"grid-expansion",TOUCH_FUNC_POPUP_CREWLIST,TOUCH_FUNC_PROGRESSION+154},
  {"starter-package",TOUCH_FUNC_SHOP,TOUCH_FUNC_SHOP_MAIN_TAB+1,TOUCH_FUNC_PROGRESSION+19},
  {"captain-growth-package",TOUCH_FUNC_SHOP,TOUCH_FUNC_SHOP_MAIN_TAB+1,TOUCH_FUNC_PROGRESSION+13},
  {"attendance",-30,-35}, {"adventure-pass",-31,-35}, {"collection-pass",-32,-35},
  {"boss-pass",-33,-35}, {"growth-journey",-34,-35},
  {"castle",TOUCH_FUNC_POPUP_CASTLEMENU},
  {"castle-bottom",TOUCH_FUNC_POPUP_CASTLEMENU,-2},
  {"castle-expansion-preview",TOUCH_FUNC_POPUP_CASTLEMENU,TOUCH_FUNC_CASTLE_NEW_SELECT},
  {"castle-facility-preview",TOUCH_FUNC_POPUP_CASTLEMENU,-21},
  {"dock-shop-to-equipment",TOUCH_FUNC_SHOP,TOUCH_FUNC_COLLECTIONS},
  {"dock-equipment-to-crew",TOUCH_FUNC_COLLECTIONS,TOUCH_FUNC_POPUP_CREWLIST},
  {"dock-crew-to-castle",TOUCH_FUNC_POPUP_CREWLIST,TOUCH_FUNC_POPUP_CASTLEMENU},
  {"dock-castle-to-adventure",TOUCH_FUNC_POPUP_CASTLEMENU,TOUCH_FUNC_LOBBY_ADVENTURE},
  {"settings",TOUCH_FUNC_SETTING},
  {"settings-language",TOUCH_FUNC_SETTING,TOUCH_FUNC_OPTION_LANGUAGE},
  {"settings-sound-toggle",TOUCH_FUNC_SETTING,TOUCH_FUNC_OPTION_BGM,TOUCH_FUNC_OPTION_BGM},
  {"settings-language-select",TOUCH_FUNC_SETTING,TOUCH_FUNC_OPTION_LANGUAGE,TOUCH_FUNC_OPTION_LANGUAGE_SELECT+1},
  {"account-level",TOUCH_FUNC_POPUP_LVUPREWARD},
  {"mailbox",1900000800},
  {"social-friends",-40}, {"social-ranking",-40,-50},
  {"social-guild",-40,-51}, {"social-help",-40,-52},
  {"siege-menu",-41},
  
  {"equipment-settings-return",TOUCH_FUNC_COLLECTIONS,TOUCH_FUNC_SETTING,TOUCH_FUNC_POPUP_CLOSE},
  {"castle-settings-return",TOUCH_FUNC_POPUP_CASTLEMENU,TOUCH_FUNC_SETTING,TOUCH_FUNC_POPUP_CLOSE},
  {"title",-60}, {"title-settings",-60,TOUCH_FUNC_TITLE_OPTION}
 };
 static int tick=0,index=0,cycle=0,events=0,retry=0;static bool pending=false,initialized=false,entered=false,finished=false;
 static std::string dockAssets;
 if(finished)return true;
 if(pending)return true;
 Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
 if(!core)return true;
 const auto pointer=[&](int phase,float x,float y){Touch t;t.setTouchInfo(979,x,DY-y);if(phase==0)core->onTouchBegan(&t,nullptr);else if(phase==1)core->onTouchMoved(&t,nullptr);else if(phase==2)core->onTouchEnded(&t,nullptr);else core->onTouchCancelled(&t,nullptr);++events;};
 const auto pointTap=[&](float x,float y){pointer(0,x,y);pointer(2,x,y);};
 const auto tap=[&](int command){for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==command){const float shift=AdaptiveUi::enabled()&&!AdaptiveUi::wideLobby()?AdaptiveUi::state().layout.controlsX:0;pointTap(touchRect[i][0]+touchRect[i][2]*.5f+shift,touchRect[i][1]-touchRect[i][3]*.5f);return true;}return false;};
 const auto log=[&](const char* kind,const char* message){char line[384];snprintf(line,sizeof(line),"%s menu-qa cycle=%d case=%s events=%d %s",kind,cycle,cases[index].name,events,message);CastleReviewTrace(line);};
 const auto reset=[&](){
  for(int n=0;n<3&&SocialHubIsOpen();++n)SocialHubBack();
  AsyncSiegeBack();GrowthJourneyBack();Mailbox::opened=false;
  while(ProgressionBack()){}while(popUpCnt)ClosePopUp();
  MenuRenewalCommand(TOUCH_FUNC_RENEW_DUNGEON_CLOSE);LoadoutSetOpen(false);
  GotoLobby();curEquipTab=EQUIPTAB_GEAR;menuDepth=0;
 };
 if(!initialized){
  if(getenv("CS_ALL_MENU_ONLY_TITLE"))index=(int)(sizeof(cases)/sizeof(cases[0]))-2;
  if(getenv("CS_ALL_MENU_ONLY_EVENTS"))index=18;
  if(getenv("CS_ALL_MENU_ONLY_CASTLE"))index=23;
  if(getenv("CS_ALL_MENU_ONLY_SETTINGS"))index=31;
  NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
  if(getenv("CS_MENU_REDESIGN_REVIEW")||getenv("CS_BUTTON_COLOR_REVIEW_PATH"))robin.mergeStageCleared=1; // Prepared first-stage unlock, never a natural campaign.
  if(getenv("CS_MENU_NAV_LOCK_REVIEW"))robin.mergeStageCleared=0;
  // Prepared list contents test scrolling, never natural acquisition or grants.
  ITEM club={};for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type==ITEM_SWORD&&robin.inven[n].count){club=robin.inven[n];break;}
  for(int n=0;n<30;++n){ITEM item=club;item.id=780000+n;item.count=1;robin.inven[20+n]=item;}
 if(getenv("CS_MENU_REDESIGN_REVIEW"))for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type==ITEM_CREW)robin.inven[n]=ITEM{}; // One prepared instance per identity.
  for(int n=0;n<(getenv("CS_MENU_REDESIGN_REVIEW")?64:16)&&n<gTotalCrew;++n){ITEM item={};item.type=ITEM_CREW;item.detail=n;item.count=1;item.lv=1;item.id=781000+n;robin.inven[100+n]=item;}
  robin.earlyProgression.legacy=1;
  if(getenv("CS_ALL_MENU_MAX_CASTLE")){robin.castle=gMobileCastleVisual=18;robin.castleProgress.owned=(1u<<19)-1;CastleReviewTrace("INFO prepared maximum castle menu fixture; not naturally acquired progression");}
  reset();initialized=true;
  CastleReviewTrace("INFO isolated menu layout fixture; prepared inventory/legacy menu gates, no natural acquisition or physical-device certification");
 }
 const Case& sample=cases[index];
 const auto action=[&](int command){
  if(!command)return;
  bool hit=true;const float offset=AdaptiveUi::enabled()&&!AdaptiveUi::wideLobby()?AdaptiveUi::state().layout.controlsX:0;
  if(getenv("CS_MENU_REDESIGN_REVIEW")&&(command==TOUCH_FUNC_SHOP_MAIN_TAB+1||command==TOUCH_FUNC_SHOP_MAIN_TAB+2)){
   const int target=command==TOUCH_FUNC_SHOP_MAIN_TAB+1?TOUCH_FUNC_PROGRESSION+10:TOUCH_FUNC_SHOP_IAP+IAP_COIN_01;
   bool visible=false;for(const auto& b:UiLayoutProbe::items())if(b.command==target&&b.visibleH>=b.h*.9f)visible=true;
   if(visible){retry=0;log("PASS","shop section reached through real native scroll input");}
   else {retry=command;const float x=offset+DX*.55f,y=DY*.4f;pointer(0,x,y);for(int n=1;n<=8;++n)pointer(1,x,y+std::min(DY*.22f,n*36.f));pointer(2,x,y+DY*.22f);}
  }
  else if(command>0){hit=tap(command);if(hit&&retry==command)retry=0;
   if(!hit&&command>=TOUCH_FUNC_PROGRESSION+10&&command<TOUCH_FUNC_PROGRESSION+154){
    retry=command;const float x=offset+DX*.55f,y=DY*.4f;pointer(0,x,y);for(int n=1;n<=8;++n)pointer(1,x,y+std::min(DY*.35f,n*60.f));pointer(2,x,y+DY*.35f);hit=true;
   }}
  else if(command==-2){const float x=offset+DX*.55f,y=DY*.4f;pointer(0,x,y);for(int i=1;i<=8;++i)pointer(1,x,y+std::min(DY*.35f,i*60.f));pointer(2,x,y+DY*.35f);}
  else if(command==-20){hit=false;for(int n=touchIndex-1;n>=0;--n){const int c=touchRect[n][4];if(c>=TOUCH_FUNC_ITEMDETAIL&&c<TOUCH_FUNC_ITEMDETAIL+INVENTORY_COMMAND_RANGE){hit=tap(c);break;}}}
  else if(command==-21){hit=false;for(int n=0;n<24&&!hit;++n)hit=tap(TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE+n);}
  else if(command>=-34&&command<=-30){float x=0,y=0;hit=MergeRouletteLiveOpsReviewRect(0,-command-30,&x,&y);if(hit){pointTap(x,y);retry=0;}else {if(x>0&&y>0)pointTap(x,y);retry=command;hit=true;}}
  else if(command==-35){float x=0,y=0;if(MergeRouletteLiveOpsReviewRect(0,-3,&x,&y)){pointTap(x,y);entered=true;}else if(sample.root==-34||curMenu==MENU_SHOP&&popUpCnt>0){entered=true;}else if(!entered)hit=false;}
  else if(command==-40||command==-41){float x=0,y=0;hit=command==-40?MergeRouletteSocialEntryRect(&x,&y):MergeRouletteAsyncEntryRect(false,&x,&y);if(hit)pointTap(x,y);}
  else if(command>=-52&&command<=-50){const int tab=-command-49;const auto r=RetroUi::Dialog(DX,DY);pointTap(offset+32+tab*146+69,r.top-66-23);}
  else if(command==-60){drawHandle=MD_TITLE;keyHandle=MK_TITLE;curMenu=MENU_LOGIN;titleEntranceClock=3;titleLobbyClock=-1;touchDisable=false;}
  if(!hit){if(command==TOUCH_FUNC_CASTLE_NEW_SELECT&&robin.castle==18)log("INFO","maximum castle correctly has no expansion action");else if(command==TOUCH_FUNC_TITLE_OPTION&&NetBootstrapPoll()==NETRESULT_NONE)log("INFO","title controls correctly gated by unresolved offline bootstrap; title sizing covered separately");else log("FINDING","navigation target unavailable");}
 };
 // A human cannot act on controls until their opening animation settles.
 // Wait on the real presentation clock, rather than issuing early synthetic taps.
 if(AdaptiveUi::popupAnimating()){
  static bool motionCaptured=false;
  if(getenv("CS_POPUP_MOTION_REVIEW")&&!motionCaptured&&AdaptiveUi::state().popupScale>.3f&&AdaptiveUi::state().popupScale<.8f){
   motionCaptured=true;cocos2d::utils::captureScreen([](bool,const std::string&){},std::string(directory)+"popup-opening-centre.png");
  }
  mustRefresh=true;return true;
 }
 ++tick;mustRefresh=true;
 const int step=(tick-1)%60;
 if(step==0){reset();retry=0;entered=false;dockAssets=QAAccountSnapshot();log("BEGIN","case");}
 if(step==5)action(sample.root);
 if(step>5&&step<34&&retry)action(retry);
 if(step==12&&!(retry&&sample.a==-35))action(sample.a);
 if(step==31&&sample.a==-35&&!retry&&!entered)action(-35);
 if(step==19)action(sample.b);
 if(step==19&&getenv("CS_MENU_NAV_LOCK_REVIEW"))action(TOUCH_FUNC_POPUP_CREWLIST);
 if(step==26)action(sample.c);
 if(step==26&&!std::strcmp(sample.name,"settings-sound-toggle"))action(-2);
 if(step==34){
  if(getenv("CS_EQUIPMENT_NO_SALE_REVIEW")&&!std::strcmp(sample.name,"equipment")){
   const std::string before=QAAccountSnapshot();long long quantity=-1;bool eligible=false,visible=false;
   for(int n=0;n<GetMaxInven();++n)eligible=eligible||EquipmentCanSell(n);
   for(int n=0;n<touchIndex;++n)visible=visible||touchRect[n][4]==TOUCH_FUNC_EQUIPTAB_SELL;
   log(!eligible&&!visible&&EquipmentSaleQuote(&quantity)==0&&quantity==0&&SellNormalItems()==0?"PASS":"FAIL","no equipment sale target, eligibility, quote or payout");
   touchFunc(TOUCH_FUNC_EQUIPTAB_SELL);PlayKey(PLAYER);systemKey=0;
   log(alert!=ALERT_SELL&&QAAccountSnapshot()==before?"PASS":"FAIL","legacy sale command preserves inventory gold and receipts without opening confirmation");
   log(EquipmentMergePreview(quantity)>=0?"PASS":"FAIL","equipment merge preview remains available");
  }

  if(getenv("CS_MENU_NAV_LOCK_REVIEW")){
   log(curMenu==MENU_PLAY&&popUpCnt==0&&!CrewFeatureUnlocked()?"PASS":"FAIL","locked main-menu tap preserves the lobby and does not unlock crew");
   log(QAAccountSnapshot()==dockAssets?"PASS":"FAIL","locked main-menu tap preserves the account");
  }
  if(!std::strcmp(sample.name,"grid-expansion"))log(ProgressionActiveView()==6?"PASS":"FAIL","formation detail reached from the actual crew-menu entry");
  if(!std::strncmp(sample.name,"dock-",5)){
   const bool home=sample.a==TOUCH_FUNC_LOBBY_ADVENTURE;
   const int expected=sample.a==TOUCH_FUNC_COLLECTIONS?MENU_COLLECTIONS:sample.a==TOUCH_FUNC_POPUP_CREWLIST?MENU_CREW:sample.a==TOUCH_FUNC_POPUP_CASTLEMENU?MENU_CASTLE:MENU_PLAY;
   log(curMenu==expected&&popUpCnt==(home?0:1)?"PASS":"FAIL","persistent dock switches to one root page through real Core input");
   log(QAAccountSnapshot()==dockAssets?"PASS":"FAIL","dock switching preserves wallet inventory progression and receipts");
  }
  if(!std::strcmp(sample.name,"settings-sound-toggle"))
   log(scT[MENU_SETTING]==0||scY[MENU_SETTING]>0?"PASS":"FAIL","settings body scroll reaches lower actions when content overflows");
  if(!std::strcmp(sample.name,"settings-language-select"))log(option.language==1?"PASS":"FAIL","real Core language choice changes the saved option");
  const auto quote=[](const std::string& value){std::string result="\"";for(char c:value){if(c=='"'||c=='\\'){result+='\\';result+=c;}else if((unsigned char)c<32)result+=' ';else result+=c;}return result+'"';};
  char stem[100];snprintf(stem,sizeof(stem),"cycle-%03d-%02d-%s",cycle,index,sample.name);
  std::ofstream out(std::string(directory)+stem+".json");const auto& state=AdaptiveUi::state();
  out<<"{\"case\":"<<quote(sample.name)<<",\"cycle\":"<<cycle<<",\"width\":"<<(AdaptiveUi::enabled()?state.layout.width:DX)<<",\"height\":"<<DY<<",\"centeredMenu\":"<<(AdaptiveUi::centeredMenu()?"true":"false")<<",\"split\":"<<(AdaptiveUi::enabled()?"true":"false")<<",\"dpPerLogical\":"<<state.dpPerLogical<<",\"popupCount\":"<<popUpCnt<<",\"menu\":"<<curMenu<<",\"buttons\":[";
  bool comma=false;for(const auto& b:UiLayoutProbe::items()){if(comma)out<<',';comma=true;out<<"{\"x\":"<<b.x<<",\"top\":"<<b.top<<",\"w\":"<<b.w<<",\"h\":"<<b.h<<",\"visibleW\":"<<b.visibleW<<",\"visibleH\":"<<b.visibleH<<",\"command\":"<<b.command<<",\"surface\":"<<b.surface<<",\"enabled\":"<<(b.enabled?"true":"false")<<",\"label\":"<<quote(b.label)<<'}';}
  out<<"],\"targets\":[";for(int i=0;i<touchIndex;++i){if(i)out<<',';out<<"["<<touchRect[i][0]<<','<<touchRect[i][1]<<','<<touchRect[i][2]<<','<<touchRect[i][3]<<','<<touchRect[i][4]<<']';}out<<"]}";
  if(cycle<9||getenv("CS_ALL_MENU_CAPTURE_EVERY_CYCLE")){
   pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS menu-qa capture":"FAIL menu-qa capture");},std::string(directory)+stem+".png");
  }
  if(retry)log("FINDING","target not reached after repeated real scroll gestures");
  if(sample.root>0&&popUpCnt==0&&!Mailbox::opened&&sample.a!=TOUCH_FUNC_LOBBY_ADVENTURE)log("FAIL","root menu missing after actual Core release");
  if(sample.root>0&&AdaptiveUi::enabled()&&!AdaptiveUi::centeredMenu())log("FAIL","large main menu did not use centred viewport");
  log("OBS","native case sampled");
 }
 if(step==44){if(!tap(1900001100)&&!tap(1900000300)&&!tap(1900000100)&&!tap(TOUCH_FUNC_CASTLE_NEW_CANCEL)&&!tap(TOUCH_FUNC_CLOSEALERT)&&!tap(TOUCH_FUNC_POPUP_CLOSE)){if(SocialHubIsOpen())SocialHubBack();else if(AsyncSiegeIsOpen())AsyncSiegeBack();else if(Mailbox::opened)tap(1900000801);else GrowthJourneyBack();}}
 if(step==48)tap(TOUCH_FUNC_POPUP_CLOSE);
 if(step==52){
  // Real release/cancel bursts in the current menu, without targeting purchases.
  const float shift=AdaptiveUi::enabled()&&!AdaptiveUi::wideLobby()?AdaptiveUi::state().layout.controlsX:0;
  for(int n=0;n<4;++n){const float x=shift+8+n*4.f,y=DY*.45f;pointer(0,x,y);pointer(1,x+6,y+30);pointer(n%2?2:3,x+6,y+30);}
 }
 if(step==59){
  if(getenv("CS_MENU_NAV_LOCK_REVIEW")){finished=true;CastleReviewTrace("DONE locked dock native review");return true;}
  ++index;
  if(getenv("CS_EQUIPMENT_NO_SALE_REVIEW")&&index==4){finished=true;CastleReviewTrace("DONE equipment no-sale review");return true;}
  if(getenv("CS_MENU_REDESIGN_REVIEW")&&!std::strcmp(cases[index].name,"settings")){finished=true;CastleReviewTrace("DONE bottom-menu native review");return true;}
  if((getenv("CS_ALL_MENU_ONLY_EVENTS")&&index==23)||(getenv("CS_ALL_MENU_ONLY_CASTLE")&&index==27)||(getenv("CS_ALL_MENU_ONLY_SETTINGS")&&index==35)){finished=true;CastleReviewTrace("DONE all-menu native review");return true;}
  if(index==(int)(sizeof(cases)/sizeof(cases[0]))){index=0;++cycle;log("CYCLE","complete");
   const int profiles[][2]={{480,638},{430,946},{884,981},{1024,923},{1024,1366},{1366,1024},{884,1029},{1024,880},{640,850}};
   const auto& next=profiles[cycle%9];cocos2d::Director::getInstance()->getOpenGLView()->setFrameSize(next[0],next[1]);
   if(getenv("CS_ALL_MENU_ONCE")){finished=true;CastleReviewTrace("DONE all-menu native review");return true;}
  }
 }
 return true;
}

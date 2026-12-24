#include "ProgressionEconomy.h"
namespace ProgressionUi {bool dailyChest(bool reveal);}
#include "QARewardRestart.inc"
#include "QAStoreReview.inc"
static bool MenuSceneReview(const char* path){
 if(QAStoreReview(path))return true;
 if(QARewardRestart(path))return true;
 if(getenv("CS_DAILY_INLINE_REVIEW")){
  static int tick=0,depth=0;static bool pending=false;if(pending)return true;++tick;
  if(tick==1){NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt>0)ClosePopUp();LoadoutSetOpen(false);robin.gold=1000;robin.coin=0;robin.heart=10;robin.growthPassTs=robin.heartPassTs=0;for(int i=0;i<3;++i)robin.dailySupplyClaimDay[i]=0;}
  if(tick==20){touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;}
  if(tick==30){touchFunc(TOUCH_FUNC_SHOP_MAIN_TAB+1);PlayKey(PLAYER);systemKey=0;scY[MENU_SHOP]=100000;depth=popUpCnt;}
  if(tick==70)CastleReviewClick(TOUCH_FUNC_SHOP_MONTHLY_CLAIM);
  if(tick==85){CastleReviewTrace(robin.gold==1300&&robin.heart==15&&popUpCnt==depth?"PASS inline supply grants exact rewards without navigation":"FAIL inline supply grant");ShopMonthlyClaim();CastleReviewTrace(robin.gold==1300&&robin.heart==15?"PASS inline supply cannot double claim":"FAIL duplicate supply");}
  if(tick==50||tick==95){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS inline supply capture":"FAIL supply capture");},std::string(path)+"supply-"+std::to_string(tick)+".png");}
  if(tick==110)CastleReviewTrace("DONE inline supply review");return true;
 }
 if(getenv("CS_SHOP_BACK_REVIEW")){
  static int tick=0,depth=0;static bool pending=false;if(pending)return true;++tick;
  if(tick==1){NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt>0)ClosePopUp();LoadoutSetOpen(false);}
  if(tick==20){touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;}
  if(tick==30){touchFunc(TOUCH_FUNC_SHOP_MAIN_TAB+1);PlayKey(PLAYER);systemKey=0;scY[MENU_SHOP]=80;depth=popUpCnt;}
  if(tick==50||tick==90||tick==130)CastleReviewClick(TOUCH_FUNC_PROGRESSION+10);
  if(tick==70){CastleReviewClick(TOUCH_FUNC_POPUP_CLOSE);PlayKey(PLAYER);systemKey=0;}
  if(tick==110){systemKey=AVK_CLR;PlayKey(PLAYER);systemKey=0;}
  if(tick==150)CastleReviewClick(TOUCH_FUNC_PROGRESSION);
  if(tick==78||tick==118||tick==158){
   bool packages=false;for(int i=0;i<touchIndex;++i)packages|=touchRect[i][4]==TOUCH_FUNC_PROGRESSION+10;
   CastleReviewTrace(popUpCnt==depth&&curMenu==MENU_SHOP&&scY[MENU_SHOP]==80&&packages?"PASS back restores package catalog and scroll":"FAIL shop back navigation");
   pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS shop back capture":"FAIL shop back capture");},std::string(path)+"back-"+std::to_string(tick)+".png");
  }
  if(tick==170){CastleReviewClick(TOUCH_FUNC_POPUP_CLOSE);PlayKey(PLAYER);systemKey=0;}
  if(tick==180){CastleReviewTrace(popUpCnt==depth-1?"PASS catalog back exits shop":"FAIL catalog exit");CastleReviewTrace("DONE shop back review");}
  return true;
 }
 if(getenv("CS_GRID_OFFER_REVIEW")){
  static int tick=0;static bool pending=false;if(pending)return true;++tick;
  if(tick==1){NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt>0)ClosePopUp();LoadoutSetOpen(false);robin.coin=3000;robin.progression[Progression::Grid]=0;robin.progressionOwned[6]=0;}
  if(tick==20){touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;}
  if(tick==30){touchFunc(TOUCH_FUNC_SHOP_MAIN_TAB+1);PlayKey(PLAYER);systemKey=0;}
  if(tick==40)scY[MENU_SHOP]=2000;
  if(tick==80)CastleReviewClick(TOUCH_FUNC_PROGRESSION+150);
  if(tick==120)ProgressionTouch(TOUCH_FUNC_PROGRESSION+153);
  if(tick==130)CastleReviewTrace(robin.coin==3000&&ProgressionGridLevel()==0?"PASS grid preview never spends currency":"FAIL grid preview charged");
  if(tick==150)ProgressionTouch(TOUCH_FUNC_PROGRESSION+150);
  if(tick==170)CastleReviewClick(TOUCH_FUNC_PROGRESSION+100);
  if(tick==180){ProgressionTouch(TOUCH_FUNC_PROGRESSION+100);CastleReviewTrace(robin.coin==0&&ProgressionGridLevel()==1?"PASS exact 3000 gems unlock four cells once":"FAIL grid purchase amount or duplicate");}
  if(tick==210){robin.progression[Progression::Grid]=3;ProgressionOpen(6);}
  if(tick==250){ProgressionTouch(TOUCH_FUNC_PROGRESSION+103);CastleReviewTrace(ProgressionGridLevel()==3&&!robin.progressionOwned[6]?"PASS cash-only final tier requires actual entitlement":"FAIL cash grid granted without entitlement");}
  const char* name=tick==60?"grid-shop-placement.png":tick==100?"grid-first-upgrade.png":tick==140?"grid-future-preview.png":tick==190?"grid-upgrade-complete.png":tick==230?"grid-final-cash-tier.png":nullptr;
  if(name){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS grid offer capture":"FAIL grid capture");},std::string(path)+name);}
  if(tick==270)CastleReviewTrace("DONE grid offer review");return true;
 }
 if(getenv("CS_MONTHLY_LAYOUT_REVIEW")){
  static int tick=0,position=0;static bool pending=false;if(pending)return true;++tick;
  if(tick==1){NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt>0)ClosePopUp();LoadoutSetOpen(false);}
  if(tick==20){touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;}
  if(tick==30){touchFunc(TOUCH_FUNC_SHOP_MAIN_TAB+1);PlayKey(PLAYER);systemKey=0;}
  if(tick==40)scY[MENU_SHOP]=100000;
  if(tick==60)position=scY[MENU_SHOP];
  if(tick==80)CastleReviewClick(TOUCH_FUNC_PROGRESSION+130);
  if(tick==120)ProgressionTouch(TOUCH_FUNC_PROGRESSION);
  if(tick==140){CastleReviewTrace(scY[MENU_SHOP]==position?"PASS monthly back restores catalog offset":"FAIL monthly catalog offset");CastleReviewClick(TOUCH_FUNC_PROGRESSION+131);}
  const char* name=tick==60?"monthly-compact-list.png":tick==100?"monthly-growth-detail.png":tick==160?"monthly-energy-detail.png":nullptr;
  if(name){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS monthly layout capture":"FAIL monthly capture");},std::string(path)+name);}
  if(tick==170)CastleReviewTrace("DONE compact monthly review");return true;
 }
 if(getenv("CS_REWARD_TILE_REVIEW")){
  static int tick=0;static bool pending=false;if(pending)return true;++tick;
  if(tick==1){NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt>0)ClosePopUp();LoadoutSetOpen(false);}
  if(tick==20){touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;}
  if(tick==35){touchFunc(TOUCH_FUNC_SHOP_MAIN_TAB+1);PlayKey(PLAYER);systemKey=0;scY[MENU_SHOP]=680;}
  if(tick==90)ProgressionOpen(0);
  if(tick==130)ProgressionOpen(7);
  const char* name=tick==70?"product-reward-tiles.png":tick==110?"pass-reward-tiles.png":tick==150?"attendance-reward-tiles.png":nullptr;
  if(name){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS rounded reward tile capture":"FAIL reward tile capture");},std::string(path)+name);}
  if(tick==160)CastleReviewTrace("DONE rounded reward tiles review");return true;
 }
 if(getenv("CS_SHOP_PACKAGE_LAYOUT_REVIEW")){
  static int tick=0;static bool pending=false;if(pending)return true;++tick;
  if(tick==1){NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt>0)ClosePopUp();LoadoutSetOpen(false);}
  if(tick==20){touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;}
  if(tick==30){touchFunc(TOUCH_FUNC_SHOP_MAIN_TAB+1);PlayKey(PLAYER);systemKey=0;}
  if(tick==50){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"DONE compact package layout capture":"FAIL package capture");},std::string(path)+"compact-packages.png");}
  return true;
 }
 if(getenv("CS_SHOP_TREASURE_REVIEW")){
  static int tick=0;static bool pending=false;if(pending)return true;++tick;
  if(tick==1){NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt>0)ClosePopUp();LoadoutSetOpen(false);}
  if(tick==20){touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;}
  if(tick==40||tick==80){
#if CC_TARGET_PLATFORM != CC_PLATFORM_ANDROID
   bool ads=false;for(int i=0;i<touchIndex;++i)ads|=touchRect[i][4]>=TOUCH_FUNC_PROGRESSION+121&&touchRect[i][4]<=TOUCH_FUNC_PROGRESSION+123;
   CastleReviewTrace(!ads?"PASS unsupported ads have no controls":"FAIL unsupported ad controls");
#endif
   bool free=false,paid=false;int chests=0;
   for(int i=0;i<touchIndex;++i){free|=touchRect[i][4]==TOUCH_FUNC_PROGRESSION+120;paid|=touchRect[i][4]==TOUCH_FUNC_SHOP_BUYBOX1;chests+=touchRect[i][4]>=TOUCH_FUNC_SHOP_BUYBOX1&&touchRect[i][4]<=TOUCH_FUNC_SHOP_BUYBOX6;}
   CastleReviewTrace(tick==40?(free&&!paid?"PASS first bronze is free":"FAIL free chest action"):(paid&&!free?"PASS claimed bronze becomes gold purchase":"FAIL paid chest action"));
   CastleReviewTrace(chests>=2?"PASS three chest columns reachable":"FAIL chest columns");
   if(getenv("CS_FREE_CHEST_WIDTH_REVIEW")){
    int first=-1,second=-1;
    for(int i=0;i<touchIndex;++i){if(touchRect[i][4]==(tick==40?TOUCH_FUNC_PROGRESSION+120:TOUCH_FUNC_SHOP_BUYBOX1))first=i;if(touchRect[i][4]==TOUCH_FUNC_SHOP_BUYBOX2)second=i;}
    CastleReviewTrace(first>=0&&second>=0&&touchRect[first][2]==touchRect[second][2]&&touchRect[first][3]==touchRect[second][3]&&touchRect[first][1]==touchRect[second][1]?"PASS first chest button matches adjacent paid face and input":"FAIL first chest button width");
   }
   pending=true;const char* name=tick==40?"treasure-free.png":"treasure-gold.png";
   cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS treasure shop capture":"FAIL treasure shop capture");},std::string(path)+name);
  }
  if(tick==55){const bool claimed=ProgressionUi::dailyChest(false);CastleReviewTrace(claimed&&!ProgressionUi::dailyChest(false)?"PASS daily free grants exactly once":"FAIL duplicate daily free");}
  if(tick==100){
   robin.coin=ShopTreasure::Price(1);robin.gold=10000;const bool paid=ShopPurchaseExistingBox(BOX_PAID1);
   CastleReviewTrace(paid&&robin.coin==0?"PASS second chest spends exact gem price":"FAIL second chest currency");
   CastleReviewTrace("DONE treasure shop review");
  }
  return true;
 }
 if(getenv("CS_RESOURCE_MENUS_REVIEW")){
  static int tick=0;static bool pending=false;if(pending)return true;++tick;
  const auto close=[](){while(popUpCnt>0)ClosePopUp();};
  const auto open=[](int command){touchFunc(command);PlayKey(PLAYER);systemKey=0;};
  if(tick==1){NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();close();LoadoutSetOpen(false);}
  if(tick==20)open(TOUCH_FUNC_LOBBY_DUNGEON);
  if(tick==60){open(TOUCH_FUNC_RENEW_DUNGEON_CLOSE);close();open(TOUCH_FUNC_SETTING);}
  if(tick==100)open(TOUCH_FUNC_OPTION_LANGUAGE);
  const char* name=tick==45?"dungeon.png":tick==85?"settings.png":tick==125?"language.png":nullptr;
  if(name){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS resource menu capture":"FAIL resource menu capture");},std::string(path)+name);}
  if(tick==145)CastleReviewTrace("DONE resource menus review");
  return true;
 }
 if(getenv("CS_SCROLL_CRASH_REVIEW")){
  static int step=0;++step;
  if(step==1){NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt>0)ClosePopUp();LoadoutSetOpen(false);}
  const int menus[]={MENU_CASTLE,MENU_COLLECTIONS,MENU_CREW,MENU_SHOP,MENU_PLAY};
  if(step>=20&&step<120&&(step-20)%20==0){
   curMenu=menus[(step-20)/20];scY[curMenu]=0;scT[curMenu]=1000;
   // One tick of residual inertia reproduces the original zero-divisor crash.
   scAccelY=1;scRecoveryFrameY=0;
  }
  if(step>=25&&step<125&&(step-25)%20==0){
   CastleReviewTrace(scAccelY==0?"PASS scroll inertia settled without exception":"FAIL scroll inertia did not settle");
  }
  if(step==130)CastleReviewTrace("DONE scroll crash review");
  return true;
 }
 if(getenv("CS_HERO_BACKGROUND_REVIEW")){
  const bool debug=getenv("CS_HERO_BACKGROUND_DEBUG_REVIEW")!=nullptr;
  static int step=0;static bool waiting=false;if(waiting)return true;++step;
  cocos2d::Director::getInstance()->setDisplayStats(false);
  if(step==1){NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt>0)ClosePopUp();LoadoutSetOpen(false);
   robin.castle=0;gMobileCastleVisual=0;
   if(debug&&!LobbyCastleDebugActive())LobbyCastleDebugCommand(TOUCH_FUNC_LOBBY_CASTLE_DEBUG);
  }
  if(step==20){touchFunc(TOUCH_FUNC_COLLECTIONS);PlayKey(PLAYER);systemKey=0;curEquipTab=EQUIPTAB_GEAR;}
  if(step>=30&&step<180&&(step-30)%15==0){
   const int target=(step-30)/15;
   if(debug){for(int n=0;n<10&&LobbyCastleDebugCastle()!=target;++n)LobbyCastleDebugCommand(TOUCH_FUNC_LOBBY_CASTLE_NEXT);}
   else{robin.castle=target;gMobileCastleVisual=target;}
  }
  if(step>=40&&step<190&&(step-40)%15==0){
   extern int EquipmentMenuV2VisibleCastle();const int target=(step-40)/15;
   CastleReviewTrace(EquipmentMenuV2VisibleCastle()==target&&(!debug||robin.castle==0)?"PASS hero background follows displayed castle without changing saved selection":"FAIL displayed castle background mismatch");
   char file[64];snprintf(file,sizeof(file),"hero-castle-%02d.png",(step-40)/15+1);waiting=true;
   cocos2d::utils::captureScreen([](bool ok,const std::string&){waiting=false;CastleReviewTrace(ok?"PASS hero background capture":"FAIL hero background capture");},std::string(path)+file);
  }
  if(step==195)CastleReviewTrace("DONE hero background review");
  return true;
 }
 if(!getenv("CS_MENU_SCENES_REVIEW"))return false;
 cocos2d::Director::getInstance()->setDisplayStats(false);
 static int tick=0;static bool pending=false;if(pending)return true;++tick;
 const auto open=[](int command){touchFunc(command);PlayKey(PLAYER);systemKey=0;};
 const auto close=[](){while(popUpCnt>0)ClosePopUp();};
 if(tick==1){NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();close();LoadoutSetOpen(false);
  robin.castleProgress={};robin.castleProgress.version=2;robin.castleProgress.owned=1023;robin.gold=1000000;
  for(int i=0;i<18;++i){ITEM it={};it.type=ITEM_SWORD;it.detail=i%Max(1,itemStartCnt[ITEM_SWORD+1]-itemStartCnt[ITEM_SWORD]);it.lv=it.count=1;it.id=120000+i;robin.inven[i]=it;}
  for(int i=0;i<16;++i){ITEM it={};it.type=ITEM_CREW;it.detail=i;it.lv=it.count=1;it.id=130000+i;robin.inven[100+i]=it;}
 }
 if(tick==20){open(TOUCH_FUNC_COLLECTIONS);curEquipTab=EQUIPTAB_GEAR;}
 if(tick==45){robin.castle=9;gMobileCastleVisual=9;}
 if(tick==65){close();open(TOUCH_FUNC_POPUP_CREWLIST);}
 if(tick==90){scY[MENU_CREW]=100;}
 if(tick==110){close();open(TOUCH_FUNC_SHOP);}
 if(tick==140){scY[MENU_SHOP]=90;}
 if(tick==165){close();robin.castle=0;gMobileCastleVisual=0;open(TOUCH_FUNC_POPUP_CASTLEMENU);}
 if(tick==195){scY[MENU_CASTLE]=CastleUpgradeBlocks::PreviewHeight(DY)+72;}
 if(tick==225){scY[MENU_CASTLE]=scT[MENU_CASTLE];}
 if(tick==250){CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_NEXT);}
 if(tick==275){
  bool dock=false;for(int i=0;i<touchIndex;++i){const int cmd=touchRect[i][4];dock|=cmd==TOUCH_FUNC_LOBBY_ADVENTURE||cmd==TOUCH_FUNC_POPUP_CREWLIST||cmd==TOUCH_FUNC_SHOP;}
  CastleReviewTrace(!dock?"PASS full-screen castle has no dock touch targets":"FAIL castle dock");
  CastleReviewTrace("DONE menu scenes review");
 }
 const char* shot=tick==35?"equipment-castle-01.png":tick==55?"equipment-castle-10.png":tick==80?"crew.png":tick==100?"crew-scroll.png":
  tick==130?"shop.png":tick==155?"shop-scroll.png":tick==185?"castle.png":tick==210?"castle-rooms.png":tick==240?"castle-turret.png":tick==265?"castle-02.png":nullptr;
 if(shot){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS menu scene capture":"FAIL scene capture");},std::string(path)+shot);}
 return true;
}

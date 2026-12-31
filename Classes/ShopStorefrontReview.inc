// Isolated UI review: navigation never buys, claims, changes prices or grants items.
#include "TitleLobbyMotion.h"
#include "MonthlyActivationReview.inc"
#include "DailyGiftCardReview.inc"
#include "BattleDeckProductsReview.inc"
bool ShopPassBannerNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_SHOP_PASS_BANNER_REVIEW"))return false;
 static int phase=0,sample=0,wait=0,returnScroll=0;static bool pending=false,done=false;static std::string assets;
 const bool before=getenv("CS_SHOP_PASS_BANNER_BEFORE")!=nullptr;
 const auto trace=[&](const std::string& line){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<line<<'\n';};
 const auto check=[&](bool ok,const char* label){trace(std::string(ok?"PASS ":"FAIL ")+label);if(!ok)done=true;return ok;};
 const auto point=[](int event,float x,float y){Core* core=nullptr;for(auto* n:curScene->getChildren())if((core=dynamic_cast<Core*>(n)))break;if(!core)return;
  cocos2d::Touch t;t.setTouchInfo(967,x,DY-y);if(event==0)core->onTouchBegan(&t,nullptr);else if(event==1)core->onTouchMoved(&t,nullptr);else core->onTouchEnded(&t,nullptr);};
 const auto rect=[](int command,int* box){for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==command&&touchRect[i][2]>0&&touchRect[i][3]>0){for(int k=0;k<4;++k)box[k]=touchRect[i][k];return true;}return false;};
 const auto tap=[&](int command){int b[4];if(!rect(command,b))return false;point(0,b[0]+b[2]*.5f,b[1]-b[3]*.5f);point(2,b[0]+b[2]*.5f,b[1]-b[3]*.5f);return true;};
 const auto position=[](int y){scY[MENU_SHOP]=y;scDir=SCROLL_NOTHING;scAccelY=0;scRecoveryFrameY=0;};
 const auto capture=[&](const std::string& name){pending=true;cocos2d::utils::captureScreen([saved=std::string(path)](bool ok,const std::string&){pending=false;if(!ok){std::ofstream f(saved+"phases.log",std::ios::app);f<<"FAIL pass banner capture\n";}},std::string(path)+name+".png");};
 if(done||pending||wait-->0)return true;wait=24;
 if(phase==0){
  NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
  // Prepared read-only entitlement fixtures for retained monthly-owner screens.
  robin.growthPassTs=robin.heartPassTs=MC_knlCurrentTimeStamp()+30LL*86400;
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;phase=1;wait=60;return true;
 }
 if(phase==1){assets=QAAccountSnapshot();capture("01-shop-top");++phase;return true;}
 if(phase==2){if(!check(tap(ShopSpec::RecommendChest),"Core recommendation reaches actual chest catalog"))return true;++phase;return true;}
 if(phase==3){
  if(!check(scY[MENU_SHOP]>0&&assets==QAAccountSnapshot(),"treasure browsing preserves owned assets"))return true;
  capture("02-chest-two-columns");++phase;return true;
 }
 if(phase==4){if(!check(tap(TOUCH_FUNC_SHOP_MAIN_TAB+ShopCatalog::Packages),"Core opens package catalog"))return true;++phase;return true;}
 if(phase==5){
  if(!before){int a[4],b[4];if(!check(rect(TOUCH_FUNC_PROGRESSION+10,a)&&rect(TOUCH_FUNC_PROGRESSION+11,b)&&a[1]==b[1]&&a[0]+a[2]<=b[0],"two actual package detail actions share one nonoverlapping row"))return true;}
  capture("03-packages-two-columns");++phase;return true;
 }
 if(phase==6){
  if(sample<3){
   int b[4];if(!rect(TOUCH_FUNC_PROGRESSION+10+sample,b)){
    if(!check(scY[MENU_SHOP]<scT[MENU_SHOP],"existing pass detail action remains reachable"))return true;
    position(Min(scT[MENU_SHOP],scY[MENU_SHOP]+140));return true;
   }
   returnScroll=scY[MENU_SHOP];if(!check(tap(TOUCH_FUNC_PROGRESSION+10+sample),"Core opens existing season pass detail"))return true;
  }else{ // Render the retained owner-only monthly detail without a purchase.
   returnScroll=scY[MENU_SHOP];ProgressionOpen(sample==3?10:11);
  }
  ++phase;return true;
 }
 if(phase==7){
  const int expected=sample<3?sample:sample==3?10:11;
  if(!check(ProgressionUi::view==expected&&assets==QAAccountSnapshot(),"pass detail preserves wallet inventory ownership and receipts"))return true;
  if(!before){
   const char* paths[]={"res/pass-banner-adventure-v1.png","res/pass-banner-companions-v1.png","res/pass-banner-boss-v1.png","res/pass-banner-growth-v1.png","res/pass-banner-energy-v1.png"};
   auto* image=cocos2d::Director::getInstance()->getTextureCache()->getTextureForKey(paths[sample]);
   if(!check(image&&std::abs(image->getContentSizeInPixels().width/image->getContentSizeInPixels().height-3.f)<.001f,"selected new banner is rendered with native three-to-one aspect"))return true;
  }
  if(!check(sample<3?ProgressionUi::firstVisibleTier==0:ShopSpec::monthlyFirstVisibleDay==1,"pass detail begins at its first authored reward"))return true;
  capture("pass-"+std::to_string(sample)+"-top");++phase;return true;
 }
 if(phase==8){
  const float x=DX/2.f+90,y=DY*.32f;
  point(0,x,y);point(1,x,y+70);point(1,x,y+140);point(2,x,y+180);++phase;return true;
 }
 if(phase==9){
  if(!check(scY[MENU_SHOP]>0&&assets==QAAccountSnapshot(),"real Core drag scrolls rewards without claiming"))return true;
  position(scT[MENU_SHOP]);++phase;return true;
 }
 if(phase==10){
  if(!check(sample<3?ProgressionUi::lastVisibleTier==19:ShopSpec::monthlyLastVisibleDay==30,"full authored reward list remains reachable"))return true;
  capture("pass-"+std::to_string(sample)+"-bottom");++phase;return true;
 }
 if(phase==11){if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"one actual back returns to the product catalog"))return true;++phase;return true;}
 if(phase==12){
  if(!check(ProgressionUi::view<0&&scY[MENU_SHOP]==returnScroll&&assets==QAAccountSnapshot(),"back preserves selected catalog scroll and all owned assets"))return true;
  if(++sample<5){phase=6;position(0);return true;}
  if(!check(tap(TOUCH_FUNC_SHOP_MAIN_TAB+ShopCatalog::Currency),"Core opens currency catalog"))return true;++phase;return true;
 }
 if(phase==13){
  if(!check(ShopSpec::currencyCardsDrawn==12,"all six gem and six gold products are retained"))return true;
  capture("04-currency-two-columns");++phase;return true;
 }
 if(phase==14){position(scT[MENU_SHOP]);++phase;return true;}
 if(phase==15){capture("05-currency-bottom");++phase;return true;}
 if(phase==16){if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"one shop back returns to the lobby"))return true;++phase;return true;}
 if(phase==17){
  check(popUpCnt==0&&assets==QAAccountSnapshot(),"complete five-pass review preserves all owned assets");
  if(getenv("CS_SHOP_PACKAGE_BANNER_REVIEW")){touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;ShopSpec::tab=ShopCatalog::Packages;sample=0;phase=18;return true;}
  trace("DONE pass banners and two-column shop review");done=true;
 }
 if(phase==18){position(Min(scT[MENU_SHOP],ShopSpec::sectionOffset[3]+(sample/2)*ShopSpec::PackageCardPitch));++phase;return true;}
 if(phase==19){capture("package-"+std::to_string(sample)+"-catalog");++phase;return true;}
 if(phase==20){
  const int action=sample==0?19:12+sample;int b[4];
  if(!rect(TOUCH_FUNC_PROGRESSION+action,b)){position(Min(scT[MENU_SHOP],scY[MENU_SHOP]+100));return true;}
  returnScroll=scY[MENU_SHOP];if(!check(tap(TOUCH_FUNC_PROGRESSION+action),"Core opens existing package action without purchase"))return true;++phase;return true;
 }
 if(phase==21){
  if(!check(ProgressionUi::view==(sample==0?9:2+sample)&&assets==QAAccountSnapshot(),"package detail preserves wallet inventory ownership receipts"))return true;
  auto* image=cocos2d::Director::getInstance()->getTextureCache()->getTextureForKey(ProgressionUi::packageBannerFiles[sample]);
  if(!check(image&&std::abs(image->getContentSizeInPixels().width/image->getContentSizeInPixels().height-3.f)<.001f,"package loads its own three-to-one banner"))return true;
  capture("package-"+std::to_string(sample)+"-detail");++phase;return true;
 }
 if(phase==22){if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"package detail back action remains reachable"))return true;++phase;return true;}
 if(phase==23){
  if(!check(ProgressionUi::view<0&&scY[MENU_SHOP]==returnScroll&&assets==QAAccountSnapshot(),"package back preserves catalog offset and owned assets"))return true;
  if(++sample<4){phase=18;return true;}
  trace("DONE pass banners and two-column shop review");done=true;
 }
 return true;
#else
 (void)path;return false;
#endif
}
bool HeroPackageIconNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_HERO_PACKAGE_ICON_REVIEW"))return false;
 static int phase=0,hero=0,wait=0;static bool pending=false,done=false;static std::string assets;
 const bool before=getenv("CS_HERO_PACKAGE_ICON_BEFORE")!=nullptr;
 const auto trace=[&](const std::string& line){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<line<<'\n';};
 const auto check=[&](bool ok,const char* label){trace(std::string(ok?"PASS ":"FAIL ")+label);if(!ok)done=true;return ok;};
 const auto point=[](float x,float y){Core* core=nullptr;for(auto* n:curScene->getChildren())if((core=dynamic_cast<Core*>(n)))break;if(!core)return;
  cocos2d::Touch t;t.setTouchInfo(971,x,DY-y);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);};
 const auto drag=[](float x,float from,float to){Core* core=nullptr;for(auto* n:curScene->getChildren())if((core=dynamic_cast<Core*>(n)))break;if(!core)return;
  cocos2d::Touch t;t.setTouchInfo(972,x,DY-from);core->onTouchBegan(&t,nullptr);
  t.setTouchInfo(972,x,DY-(from+to)/2);core->onTouchMoved(&t,nullptr);t.setTouchInfo(972,x,DY-to);core->onTouchMoved(&t,nullptr);core->onTouchEnded(&t,nullptr);};
 const auto tap=[&](int cmd){for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==cmd){point(touchRect[i][0]+touchRect[i][2]/2,touchRect[i][1]-touchRect[i][3]/2);return true;}return false;};
 const auto capture=[&](const char* suffix){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;if(!ok)done=true;},std::string(path)+"hero-"+std::to_string(hero)+"-"+suffix+".png");};
 if(done||pending||wait-->0)return true;wait=24;
 if(phase==0){
  NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
  for(int h=0;h<3;++h){robin.heroFragments[h]=HeroFragmentRequired(h);robin.progressionOwned[3+h]=1;}
  robin.heroUnlockSeen=6; // Fixture heroes were already acknowledged before inspection.
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);gTutorialTouchFunc=TUTORIAL_TOUCH_FREE;titleLobbyClock=-1;
  phase=1;wait=60;return true;
 }
 if(phase==1){
  // Prepare an isolated claim-ready fixture before its immutable comparison.
  for(int h=0;h<3;++h)robin.progression[Progression::HeroClaims+h]=h==hero?0:15;
  ProgressionUi::refresh();assets=QAAccountSnapshot();phase=2;return true;
 }
 if(phase==2){float x=-1,y=-1;if(!MergeRouletteLiveOpsReviewRect(1,14,&x,&y)){
   if(!check(x>=0&&y>=0,"ordinary lobby rail is available for an actual body drag"))return true;
   // Scroll the rail body; its top edge is shared with the mailbox shortcut.
   drag(x,y-150,y-18);return true;}phase=3;return true;}
 if(phase==3){
  if(!check(ProgressionHasClaimable(3+hero)&&assets==QAAccountSnapshot(),"hero icon fixture has exactly the intended claim-ready destination"))return true;
  static const char* paths[]={"res/product-banner-robin.png","res/product-banner-diana.png","res/product-banner-maxx.png"};
  if(!before&&!check(cocos2d::Director::getInstance()->getTextureCache()->getTextureForKey(paths[hero])!=nullptr,"ordinary lobby loads matching hero weapon icon"))return true;
  capture("lobby");phase=5;return true;
 }
 if(phase==5){float x,y;if(!check(MergeRouletteLiveOpsReviewRect(1,14,&x,&y),"hero shortcut retains actual Core target"))return true;point(x,y);phase=6;return true;}
 if(phase==6){
  if(!check(ProgressionUi::view==3+hero&&assets==QAAccountSnapshot(),"same shortcut opens matching existing hero detail without claim or purchase"))return true;
  capture("detail");phase=7;return true;
 }
 if(phase==7){if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"existing hero detail back remains reachable"))return true;phase=8;return true;}
 if(phase==8){
  if(!check(popUpCnt==0&&assets==QAAccountSnapshot(),"hero browsing preserves wallet inventory ownership and receipts"))return true;
  if(++hero<3){phase=1;return true;}trace("DONE three hero package icon review");done=true;
 }
 return true;
#else
 (void)path;return false;
#endif
}
bool CurrencyCompactNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_CURRENCY_COMPACT_REVIEW"))return false;
 static int phase=0,wait=0;static bool pending=false,done=false;static std::string assets;
 const auto trace=[&](const std::string& line){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<line<<'\n';};
 const auto check=[&](bool ok,const char* label){trace(std::string(ok?"PASS ":"FAIL ")+label);if(!ok)done=true;return ok;};
 const auto tap=[](int command){for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==command){
  Core* core=nullptr;for(auto* node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;
  cocos2d::Touch t;t.setTouchInfo(979,touchRect[i][0]+touchRect[i][2]*.5f,DY-touchRect[i][1]+touchRect[i][3]*.5f);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);return true;
 }return false;};
 const auto offers=[](){std::vector<UiAction::Sizing::Bounds> out;for(const auto& b:UiAction::inputBounds())if(b.face.w==176&&b.face.h==48)out.push_back(b.face);if(out.size()>15)out.erase(out.begin(),out.end()-15);return out;};
 const auto position=[&](int index){const auto b=offers();if(!check(b.size()==15,"all six diamond, six gold and three energy price faces use 176x48"))return;
  scY[MENU_SHOP]=Max(0,Min(scT[MENU_SHOP],scY[MENU_SHOP]+ShopSpec::lastBodyTop-262-b[index].top));scDir=SCROLL_NOTHING;scAccelY=scRecoveryFrameY=0;};
 const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([saved=std::string(path)](bool ok,const std::string&){pending=false;std::ofstream f(saved+"phases.log",std::ios::app);f<<(ok?"PASS currency capture\n":"FAIL currency capture\n");},std::string(path)+name+".png");};
 if(done||pending||wait-->0)return true;wait=24;
 if(phase==0){
  NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
  robin.coin=10000;robin.gold=30;robin.heart=0; // Explicit isolated purchase fixture only.
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);phase=1;wait=60;return true;
 }
 if(phase==1){if(!check(tap(TOUCH_FUNC_SHOP),"actual Core input opens shop"))return true;phase=2;return true;}
 if(phase==2){if(!check(tap(TOUCH_FUNC_SHOP_MAIN_TAB+ShopCatalog::Currency),"actual Core input opens currency tab"))return true;phase=3;return true;}
 if(phase==3){if(!check(ShopSpec::currencyCardsDrawn==12,"all twelve existing diamond and gold products remain"))return true;assets=QAAccountSnapshot();position(0);phase=4;return true;}
 if(phase==4){if(!check(assets==QAAccountSnapshot(),"diamond browsing preserves account"))return true;capture("01-diamonds");phase=5;return true;}
 if(phase==5){position(6);phase=6;return true;}
 if(phase==6){if(!check(assets==QAAccountSnapshot(),"gold browsing preserves account"))return true;capture("02-gold");phase=7;return true;}
 if(phase==7){if(!check(tap(TOUCH_FUNC_SHOP_GOLD),"actual compact gold price Core input remains reachable"))return true;phase=8;return true;}
 if(phase==8){if(!check(robin.coin==9990&&robin.gold==1030&&robin.heart==0,"gold price spends exactly ten diamonds for one thousand gold"))return true;capture("04-gold-purchase");position(12);phase=9;wait=FPS*4;return true;}
 if(phase==9){if(!check(offers().size()==15,"energy and disabled store faces retain the same price width"))return true;capture("03-energy");phase=10;return true;}
 if(phase==10){if(!check(tap(TOUCH_FUNC_SHOP_ENERGY+2),"actual compact twenty-energy price Core input remains reachable"))return true;phase=11;wait=FPS*4;return true;}
 if(phase==11){
  if(!check(robin.coin==9954&&robin.gold==1030&&robin.heart==20,"energy price spends exactly thirty-six diamonds and grants twenty energy"))return true;
  ShopCatalogTouch(TOUCH_FUNC_SHOP_ENERGY+2);
  if(!check(robin.coin==9954&&robin.heart==20,"over-cap repeat cannot debit or grant energy"))return true;
  if(const char* account=getenv("CS_QA_ACCOUNT_PATH")){std::ifstream in(std::string(account)+"serverdb.dat",std::ios::binary);std::ofstream out(std::string(path)+"after-energy.dat",std::ios::binary);out<<in.rdbuf();}
  capture("05-energy-purchase");robin.heart=GetInitHeart()+10;phase=12;return true;
 }
 if(phase==12){
  bool disabled=true;for(int n=0;n<touchIndex;++n)if(touchRect[n][4]>=TOUCH_FUNC_SHOP_ENERGY&&touchRect[n][4]<TOUCH_FUNC_SHOP_ENERGY+3)disabled=false;
  if(!check(disabled,"prepared full-energy state disables all three unchanged price actions"))return true;
  capture("06-energy-full");phase=13;return true;
 }
 if(phase==13){robin.heart=20;SaveGame();if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"single back exits currency catalog"))return true;phase=14;wait=FPS*4;return true;}
 if(phase==14){check(popUpCnt==0&&MergeRouletteLobbyDockVisible(),"currency back restores lobby navigation");trace("DONE compact currency review");done=true;}
 return true;
#else
 (void)path;return false;
#endif
}
bool PassPackageButtonsNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_PASS_PACKAGE_BUTTONS_REVIEW"))return false;
 static int phase=0,wait=0;static bool pending=false,done=false;static std::string assets;static long long gold=0,gems=0;static int receipts=0;
 const auto trace=[&](const std::string& line){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<line<<'\n';};
 const auto check=[&](bool ok,const char* label){trace(std::string(ok?"PASS ":"FAIL ")+label);if(!ok)done=true;return ok;};
 const auto rect=[](int command,int* out){for(int n=touchIndex-1;n>=0;--n)if(touchRect[n][4]==command){for(int k=0;k<4;++k)out[k]=touchRect[n][k];return true;}return false;};
 const auto point=[](int event,float x,float y){Core* core=nullptr;for(auto* node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return;
  cocos2d::Touch t;t.setTouchInfo(980,x,DY-y);if(event==0)core->onTouchBegan(&t,nullptr);else if(event==1)core->onTouchMoved(&t,nullptr);else core->onTouchEnded(&t,nullptr);};
 const auto tap=[&](int command){int b[4];if(!rect(command,b))return false;point(0,b[0]+b[2]*.5f,b[1]-b[3]*.5f);point(2,b[0]+b[2]*.5f,b[1]-b[3]*.5f);return true;};
 const auto audit=[&](const char* name,const char* color,int command,int width){int b[4];if(!check(rect(command,b)&&b[2]==width&&b[3]==48,"common renderer supplies matching physical button and Core bounds"))return false;
  trace(std::string("BUTTON ")+name+" "+color+" "+std::to_string(b[0])+" "+std::to_string(b[1])+" "+std::to_string(b[2])+" "+std::to_string(b[3]));return true;};
 const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([saved=std::string(path)](bool ok,const std::string&){pending=false;std::ofstream f(saved+"phases.log",std::ios::app);f<<(ok?"PASS package capture\n":"FAIL package capture\n");},std::string(path)+name+".png");};
 if(done||pending||wait-->0)return true;wait=24;
 if(phase==0){
  NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
  robin.heroFragmentVersion=1;robin.heroFragments[1]=robin.heroFragments[2]=0;
  robin.gold=100;robin.coin=1000; // Explicit isolated navigation/free-claim fixture.
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);phase=1;wait=60;return true;
 }
 if(phase==1){if(!check(tap(TOUCH_FUNC_SHOP),"Core opens actual shop"))return true;phase=2;return true;}
 if(phase==2){if(!check(tap(TOUCH_FUNC_SHOP_MAIN_TAB+ShopCatalog::Packages),"Core opens actual package category"))return true;phase=3;return true;}
 if(phase==3){
  ProgressionUi::refresh();assets=QAAccountSnapshot();
  if(!check(ShopSpec::PackageCardHeight==240&&ShopSpec::PackageCardPitch==256,"catalog panels shrink from 420 to 240 with matching row pitch"))return true;
  if(!audit("01-packages","blue",TOUCH_FUNC_PROGRESSION+10,176))return true;
  capture("01-packages");phase=4;return true;
 }
 if(phase==4){if(!check(tap(TOUCH_FUNC_PROGRESSION+10),"blue pass entry opens before any purchase"))return true;phase=5;return true;}
 if(phase==5){
  if(!check(ProgressionUi::view==0&&assets==QAAccountSnapshot()&&!robin.progressionOwned[0],"unowned pass opens with wallet ownership and receipts unchanged"))return true;
  robin.progression[Progression::Adventure]=robin.progression[Progression::WaveWins]=Progression::threshold(0,0);phase=6;return true;
 }
 if(phase==6){
  int b[4];if(!check(rect(TOUCH_FUNC_PROGRESSION+40,b)&&!rect(TOUCH_FUNC_PROGRESSION+60,b),"free lane can claim before purchase while premium lane stays locked"))return true;
  if(!audit("02-pass-free","yellow",TOUCH_FUNC_PROGRESSION+4,176))return true;
  gold=robin.gold;gems=robin.coin;capture("02-pass-free");phase=7;return true;
 }
 if(phase==7){if(!check(tap(TOUCH_FUNC_PROGRESSION+40),"actual Core input claims the free pass reward"))return true;phase=8;return true;}
 if(phase==8){
  const auto reward=Progression::reward(0,0,false);
  if(!check(robin.gold==gold+reward.gold&&robin.coin==gems+reward.gems&&(robin.progression[Progression::FreeClaims]&1)&&!robin.progressionOwned[0]&&!robin.progression[Progression::PaidClaims],"only the exact free reward is granted with premium still unowned"))return true;
  SharedRewardClose();phase=9;return true;
 }
 if(phase==9){capture("03-pass-free-claimed");assets=QAAccountSnapshot();receipts=IapPendingCount();phase=10;return true;}
 if(phase==10){if(!check(!IapCanPurchase(IAP_ADV_PASS)&&tap(TOUCH_FUNC_PROGRESSION+4),"yellow purchase entry is inspectable in the real offline store fixture"))return true;phase=11;return true;}
 if(phase==11){
  if(!check(assets==QAAccountSnapshot()&&receipts==IapPendingCount()&&!IapIsBusy()&&!ProgressionUi::notice.empty(),"existing IAP validation rejects unavailable checkout without grants or fake receipts"))return true;
  capture("04-pass-purchase-notice");phase=12;return true;
 }
 if(phase==12){if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"single back returns from pass to compact catalog"))return true;phase=13;return true;}
 if(phase==13){
  if(!check(ProgressionUi::view<0,"pass back restores catalog"))return true;
  scY[MENU_SHOP]=Max(0,Min(scT[MENU_SHOP],ShopSpec::sectionOffset[3]+ShopSpec::PackageCardPitch-32));scDir=SCROLL_NOTHING;scAccelY=0;phase=14;return true;
 }
 if(phase==14){if(!check(tap(TOUCH_FUNC_PROGRESSION+13),"blue hero product entry opens real growth detail"))return true;phase=15;return true;}
 if(phase==15){
  if(!check(ProgressionUi::view==3&&!robin.progressionOwned[3],"hero growth detail opens without buying"))return true;
  if(!audit("05-hero-robin","yellow",TOUCH_FUNC_PROGRESSION+4,176))return true;
  capture("05-hero-robin");phase=16;return true;
 }
 if(phase==16){ProgressionOpen(4);phase=17;return true;}
 if(phase==17){
  int b[4];if(!check(!IsGetHero(1)&&!rect(TOUCH_FUNC_PROGRESSION+4,b),"real missing-hero gate keeps purchase unavailable"))return true;
  bool found=false;for(const auto& face:UiAction::inputBounds())if(face.face.w==176&&face.face.h==48&&!face.enabled&&face.face.top<200){
   const auto r=face.face;trace("BUTTON 06-hero-locked gray "+std::to_string(r.x)+" "+std::to_string(r.top)+" "+std::to_string(r.w)+" "+std::to_string(r.h));found=true;}
  if(!check(found,"disabled hero price retains the same shared size"))return true;
  capture("06-hero-locked");phase=18;return true;
 }
 if(phase==18){robin.progressionOwned[3]=1;robin.progression[Progression::HeroClaims]=0;ProgressionOpen(3);phase=19;return true;} // Prepared existing-owner presentation, not checkout success.
 if(phase==19){
  if(!audit("07-hero-claimable","green",TOUCH_FUNC_PROGRESSION+90,96))return true;
  capture("07-hero-claimable");phase=20;return true;
 }
 if(phase==20){scY[MENU_SHOP]=scT[MENU_SHOP];scDir=SCROLL_NOTHING;scAccelY=0;phase=21;return true;}
 if(phase==21){capture("08-hero-bottom");phase=22;return true;}
 if(phase==22){robin.progressionOwned[3]=0;ProgressionOpen(9);phase=23;return true;}
 if(phase==23){if(!audit("09-starter","yellow",TOUCH_FUNC_PROGRESSION+4,176))return true;capture("09-starter");phase=24;return true;}
 if(phase==24){if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"starter back returns to the same shop"))return true;phase=25;return true;}
 if(phase==25){if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"one catalog back exits the shop"))return true;phase=26;return true;}
 if(phase==26){check(popUpCnt==0&&MergeRouletteLobbyDockVisible(),"lobby navigation restores after product browsing");trace("DONE pass package buttons review");done=true;}
 return true;
#else
 (void)path;return false;
#endif
}
static bool HeroPodiumNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_HERO_PODIUM_REVIEW"))return false;
 static int phase=0,wait=0,sample=0;static bool pending=false,done=false;static std::string assets;static double idle=0;
 const auto trace=[&](const std::string& line){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<line<<'\n';};
 const auto check=[&](bool ok,const char* label){trace(std::string(ok?"PASS ":"FAIL ")+label);if(!ok)done=true;return ok;};
 const auto rect=[](int command,int* out){for(int n=touchIndex-1;n>=0;--n)if(touchRect[n][4]==command){for(int k=0;k<4;++k)out[k]=touchRect[n][k];return true;}return false;};
 const auto tap=[&](int command){int b[4];if(!rect(command,b))return false;Core* core=nullptr;for(auto* node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;
  cocos2d::Touch input;input.setTouchInfo(981,b[0]+b[2]*.5f,DY-b[1]+b[3]*.5f);core->onTouchBegan(&input,nullptr);core->onTouchEnded(&input,nullptr);return true;};
 const auto capture=[&](const std::string& name){pending=true;cocos2d::utils::captureScreen([saved=std::string(path)](bool ok,const std::string&){pending=false;std::ofstream f(saved+"phases.log",std::ios::app);f<<(ok?"PASS podium capture\n":"FAIL podium capture\n");},std::string(path)+name+".png");};
 if(done||pending||wait-->0)return true;wait=18;
 if(phase==0){NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);robin.heroFragmentVersion=1;robin.heroFragments[1]=12;robin.heroFragments[2]=0;
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);phase=1;wait=60;return true;}
 if(phase==1){if(!check(tap(TOUCH_FUNC_COLLECTIONS),"actual Core opens equipment"))return true;phase=2;return true;}
 if(phase==2){
  if(!check(curMenu==MENU_COLLECTIONS&&curEquipTab==EQUIPTAB_GEAR&&EquipmentV2::stageOrder[1]==curHero,"gear page uses three physical stage actors"))return true;
  const int roomBottom=EquipmentV2::Top()-EquipmentV2::HeroHeaderHeight()-8-(EquipmentV2::Compact()?224:304),summaryTop=EquipmentV2::Top()-EquipmentV2::PreviewHeight()+6;
  if(!check(roomBottom-summaryTop>=12,"summary lies entirely beneath the room illustration"))return true;
  for(int h=0;h<3;++h){int b[4];if(!check(rect(TOUCH_FUNC_SELECT_HERO+h,b)&&b[2]==100,"hero touch follows the physical actor instead of the removed card strip"))return true;}
  assets=QAAccountSnapshot();capture("01-robin-locked-sides");phase=3;return true;
 }
 if(phase==3){if(!check(tap(TOUCH_FUNC_SELECT_HERO+DIANA),"Core touches unowned side hero"))return true;phase=4;return true;}
 if(phase==4){if(!check(EquipmentV2::guideHero==DIANA&&curHero==ROBIN&&!IsGetHero(DIANA)&&assets==QAAccountSnapshot(),"locked hero notice preserves ownership selection inventory wallet and receipts"))return true;capture("02-fragment-tutorial-notice");phase=5;return true;}
 if(phase==5){if(!check(tap(EquipmentV2::HeroGuideClose),"tutorial-style confirmation closes fragment notice"))return true;phase=6;return true;}
 if(phase==6){robin.heroFragments[DIANA]=112;robin.heroFragments[MAXX]=100;UiAttentionInvalidate();assets=QAAccountSnapshot();phase=7;return true;} // Explicit isolated owned-hero fixture, never checkout or production grants.
 if(phase==7){capture("03-owned-side-heroes");phase=8;return true;}
 if(phase==8){if(!check(tap(TOUCH_FUNC_SELECT_HERO+DIANA),"Core selects owned side hero"))return true;phase=9;wait=0;sample=0;return true;}
 if(phase==9){
  const float t=EquipmentV2::StageProgress();
  if(!check(curHero==DIANA&&EquipmentV2::stageOrder[1]==DIANA&&EquipmentV2::stageOrder[0]==ROBIN,"selection swaps side and center through existing hero loadout handler"))return true;
  trace("MOTION diana "+std::to_string(t));capture("04-diana-jump-"+std::to_string(sample++));wait=0;if(t>=1.f){phase=10;wait=18;}return true;
 }
 if(phase==10){if(!check(assets==QAAccountSnapshot(),"presentation swap changes no owned equipment fragments currency or paid receipts"))return true;capture("05-diana-center");phase=11;return true;}
 if(phase==11){if(!check(tap(TOUCH_FUNC_SELECT_HERO+MAXX),"Core selects second owned side hero"))return true;phase=12;sample=0;wait=0;return true;}
 if(phase==12){trace("MOTION maxx "+std::to_string(EquipmentV2::StageProgress()));capture("06-maxx-jump-"+std::to_string(sample++));wait=0;if(EquipmentV2::StageProgress()>=1.f){phase=13;wait=18;}return true;}
 if(phase==13){if(!check(curHero==MAXX&&EquipmentV2::stageOrder[2]==DIANA&&assets==QAAccountSnapshot(),"third hero centers and former center lands in the vacated side without grants"))return true;capture("07-maxx-center");idle=EquipmentV2::StageClock();phase=14;wait=90;return true;}
 if(phase==14){if(!check(EquipmentV2::StageClock()-idle>1&&EquipmentV2::StageProgress()==1.f,"presentation finishes and nonselected heroes remain on static motion zero"))return true;capture("08-idle-still-sides");phase=15;return true;}
 if(phase==15){if(!check(tap(EquipmentV2::HeroGrowthOpen+curHero),"existing hero enhancement header remains usable"))return true;phase=16;return true;}
 if(phase==16){if(!check(EquipmentV2::guideHero==MAXX,"owned hero retains existing growth dialog"))return true;capture("09-growth-neighbor");phase=17;return true;}
 if(phase==17){tap(EquipmentV2::HeroGuideClose);phase=18;return true;}
 if(phase==18){if(!check(tap(TOUCH_FUNC_EQUIPTAB_MERGE),"existing inventory merge action opens"))return true;phase=19;return true;}
 if(phase==19){if(!check(EquipmentV2::mergeOpen&&assets==QAAccountSnapshot(),"merge inspection retains inventory and paid state"))return true;capture("10-merge-neighbor");trace("DONE hero podium review");done=true;return true;}
 return true;
#else
 (void)path;return false;
#endif
}
bool ShopStorefrontNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(HeroPodiumNativeReview(path))return true;
 if(PassPackageButtonsNativeReview(path))return true;
 if(CurrencyCompactNativeReview(path))return true;
 if(DailyGiftCardNativeReview(path))return true;
 if(BattleDeckProductsNativeReview(path))return true;
 if(MonthlyActivationNativeReview(path))return true;
 if(HeroPackageIconNativeReview(path))return true;
 if(ShopPassBannerNativeReview(path))return true;
 if(!getenv("CS_SHOP_STOREFRONT_REVIEW"))return false;
 using namespace ShopSpec;
 static int phase=0,wait=0,afterCapture=0;static bool pending=false,done=false;static std::string assets;
 static int beforeScroll=0,detailScroll=0;
 const auto trace=[&](const std::string& text){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<text<<'\n';};
 const auto check=[&](bool ok,const char* text){trace(std::string(ok?"PASS ":"FAIL ")+text);if(!ok)done=true;return ok;};
 const auto point=[](int event,float x,float y){Core* layer=nullptr;for(auto* node:curScene->getChildren())if((layer=dynamic_cast<Core*>(node)))break;if(!layer)return;
  cocos2d::Touch touch;touch.setTouchInfo(965,x,DY-y);if(event==0)layer->onTouchBegan(&touch,nullptr);else if(event==1)layer->onTouchMoved(&touch,nullptr);else layer->onTouchEnded(&touch,nullptr);};
 const auto tap=[&](int command){for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==command){const float x=touchRect[i][0]+touchRect[i][2]*.5f,y=touchRect[i][1]-touchRect[i][3]*.5f;point(0,x,y);point(2,x,y);return true;}return false;};
 const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([saved=std::string(path)](bool ok,const std::string&){pending=false;if(!ok){std::ofstream f(saved+"phases.log",std::ios::app);f<<"FAIL storefront capture\n";}},std::string(path)+name+".png");};
 const auto position=[&](int offset){scY[MENU_SHOP]=offset;scDir=SCROLL_NOTHING;scAccelY=0;};
 if(done||pending||wait-->0)return true;wait=20;
 // captureScreen runs at frame end. Perform navigation on the following frame,
 // otherwise the saved image silently depicts the next page instead of this one.
 if(afterCapture){const int action=afterCapture;afterCapture=0;
  if(action==1){if(!check(tap(TOUCH_FUNC_SHOP_MAIN_TAB+ShopCatalog::Packages),"Core selects third package tab"))return true;}
  if(action==2||action==6){if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"existing back action is reachable"))return true;}
  if(action==3){if(!check(tap(TOUCH_FUNC_SHOP_MAIN_TAB+ShopCatalog::Currency),"Core selects second currency tab"))return true;}
  if(action==4)position(scT[MENU_SHOP]);if(action==5){if(!check(tap(TOUCH_FUNC_SHOP_MAIN_TAB+ShopCatalog::Gear),"Core returns to first treasure and grid tab"))return true;}
  if(action==7){position(0);beforeScroll=0;}
  return true;
 }
 if(phase==0){
  NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;phase=1;wait=60;return true;
 }
 if(phase==1){
  assets=QAAccountSnapshot();int tabs=0;
  for(int i=0;i<touchIndex;++i)tabs+=touchRect[i][4]>=TOUCH_FUNC_SHOP_MAIN_TAB&&touchRect[i][4]<TOUCH_FUNC_SHOP_MAIN_TAB+3;
  int previous=-1;
  const int order[]={ShopCatalog::Gear,ShopCatalog::Currency,ShopCatalog::Packages};
  for(int id:order)for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==TOUCH_FUNC_SHOP_MAIN_TAB+id){
   if(!check(touchRect[i][0]>previous&&touchRect[i][2]>=176&&touchRect[i][3]>=48,"three roomy tab targets follow treasure currency package order"))return true;
   previous=touchRect[i][0];
  }
  if(!check(curMenu==MENU_SHOP&&tabs==3&&tab==ShopCatalog::Gear&&scY[MENU_SHOP]==0,"shop opens with three fixed tabs and treasure selected"))return true;
  if(!check(cocos2d::Director::getInstance()->getTextureCache()->getTextureForKey("res/shop-merchant-banner-v1.png")!=nullptr,"approved female merchant illustration is loaded"))return true;
  capture("01-merchant-recommendations");++phase;return true;
 }
 if(phase==2){if(!check(tap(RecommendChest),"recommended chest opens through Core without a purchase"))return true;++phase;return true;}
 if(phase==3){
  if(!check(scY[MENU_SHOP]>0&&QAAccountSnapshot()==assets,"recommendation scrolls to existing treasure products without granting or charging"))return true;
  capture("02-treasure-category");afterCapture=7;++phase;return true;
 }
 if(phase==4){
  const float x=218*DX/640.f,y=lastBodyTop-240;
  point(0,x,y);point(1,x,y+70);point(1,x,y+150);point(2,x,y+200);++phase;return true;
 }
 if(phase==5){
  if(!check(scY[MENU_SHOP]>beforeScroll&&QAAccountSnapshot()==assets,"real vertical drag scrolls the shared list without activating a purchase"))return true;
  capture("03-native-scroll");afterCapture=1;++phase;return true;
 }
 if(phase==6){if(!check(tab==ShopCatalog::Packages&&scY[MENU_SHOP]==0&&currencyCardsDrawn==0,"package tab starts at its own list without currency cards"))return true;detailScroll=scY[MENU_SHOP];capture("04-package-category");++phase;return true;}
 if(phase==7){if(!check(tap(TOUCH_FUNC_PROGRESSION+10),"existing pass detail opens through Core"))return true;++phase;return true;}
 if(phase==8){
  if(!check(ProgressionUi::view==0&&popUpCnt==1,"product detail reuses the existing single page"))return true;
  capture("05-pass-detail");afterCapture=2;++phase;return true;
 }
 if(phase==9){
  trace("detail return view="+std::to_string(ProgressionUi::view)+" scroll="+std::to_string(scY[MENU_SHOP])+" expected="+std::to_string(detailScroll)+" account="+std::to_string(QAAccountSnapshot()==assets));
  if(!check(ProgressionUi::view<0&&scY[MENU_SHOP]==detailScroll&&QAAccountSnapshot()==assets,"back restores the same unified list offset and owned assets"))return true;
  capture("06-list-restored");afterCapture=3;++phase;return true;
 }
 if(phase==10){if(!check(tab==ShopCatalog::Currency&&scY[MENU_SHOP]==0&&currencyCardsDrawn==12,"currency tab starts at its own list with six gem and six gold bundles"))return true;capture("07-currency-category");afterCapture=4;++phase;return true;}
 if(phase==11){
  if(!check(scY[MENU_SHOP]==scT[MENU_SHOP]&&QAAccountSnapshot()==assets,"unified scroll reaches the final energy offers without mutating the account"))return true;
  capture("08-final-energy");afterCapture=5;++phase;return true;
 }
 if(phase==12){if(!check(tap(RecommendSecond),"second recommended offer navigates through Core"))return true;++phase;return true;}
 if(phase==13){
  if(!check(scY[MENU_SHOP]>0&&QAAccountSnapshot()==assets,"recommended existing offer preserves wallet inventory and receipts"))return true;
  capture("09-recommended-product");position(scT[MENU_SHOP]);++phase;return true;
 }
 if(phase==14){
  if(!check(tap(TOUCH_FUNC_PROGRESSION+149+std::min(4,ProgressionGridLevel()+1)),"first tab contains reachable existing grid expansion detail"))return true;
  ++phase;return true;
 }
 if(phase==15){
  if(!check(ProgressionUi::view==6&&QAAccountSnapshot()==assets,"grid preview preserves wallet inventory ownership and receipts"))return true;
  capture("10-grid-detail");afterCapture=2;++phase;return true;
 }
 if(phase==16){
  if(!check(ProgressionUi::view<0&&tab==ShopCatalog::Gear&&scY[MENU_SHOP]==scT[MENU_SHOP],"grid back restores first tab and exact bottom scroll"))return true;
  capture("11-grid-return");afterCapture=6;++phase;return true;
 }
 if(phase==17){
  check(popUpCnt==0&&QAAccountSnapshot()==assets,"shop exit returns to lobby without changing owned assets");
  trace("DONE three tab shop review");done=true;
 }
 return true;
#else
 (void)path;return false;
#endif
}

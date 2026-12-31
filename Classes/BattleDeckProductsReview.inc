// Prepared isolated shop fixture. Never runs against the continuous F2P account.
static bool BattleDeckProductsNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_BATTLE_DECK_PRODUCTS_REVIEW")&&!getenv("CS_SHOP_RECOMPOSE_REVIEW")&&!getenv("CS_GRID_DYNAMIC_ART_REVIEW"))return false;
 static int phase=0,wait=0,drags=0,scrollBefore=0;static bool pending=false,done=false;
 static int effectSample=0;static std::string effectAssets;static auto effectStarted=std::chrono::steady_clock::now();
 static int chestLayoutPhase=0,arcaneSample=0;static std::string arcaneAssets;static auto arcaneStarted=std::chrono::steady_clock::now();
 static long long gold=0,energy=0;static int boxes[3][4]={};
 const auto trace=[&](const std::string& line){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<line<<'\n';};
 const auto check=[&](bool ok,const char* text){trace(std::string(ok?"PASS ":"FAIL ")+text);if(!ok)done=true;return ok;};
 const auto rect=[](int command,int* out){for(int n=touchIndex-1;n>=0;--n)if(touchRect[n][4]==command){for(int k=0;k<4;++k)out[k]=touchRect[n][k];return true;}return false;};
 const auto point=[](int event,float x,float y){Core* core=nullptr;for(auto* node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return;
  cocos2d::Touch t;t.setTouchInfo(976,x,DY-y);if(event==0)core->onTouchBegan(&t,nullptr);else if(event==1)core->onTouchMoved(&t,nullptr);else core->onTouchEnded(&t,nullptr);};
 const auto tap=[&](int command){int b[4];if(!rect(command,b))return false;point(0,b[0]+b[2]*.5f,b[1]-b[3]*.5f);point(2,b[0]+b[2]*.5f,b[1]-b[3]*.5f);return true;};
 const auto capture=[&](const char* name){pending=true;const bool effect=std::string(name).find("fx-")==0;cocos2d::utils::captureScreen([saved=std::string(path),effect](bool ok,const std::string&){pending=false;std::ofstream f(saved+"phases.log",std::ios::app);f<<(ok?(effect?"PASS premium effect capture\n":"PASS capture\n"):"FAIL capture\n");},std::string(path)+name+".png");};
 if(done||pending||wait-->0)return true;wait=20;
 if(phase==0){
  NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
  robin.progression[Progression::Grid]=0;robin.progressionOwned[6]=0;robin.coin=50000; // Explicit isolated purchasing fixture, not earned currency.
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);phase=1;wait=60;return true;
 }
 if(phase==1){if(!check(tap(TOUCH_FUNC_SHOP),"real lobby Core input opens the treasure catalog"))return true;phase=2;return true;}
 if(phase==2){
  int unused[4];if(!check(!rect(ShopSpec::RecommendChest,unused)&&!rect(ShopSpec::RecommendSecond,unused),"recommended product duplicates are absent"))return true;
  if(!check(ShopSpec::gridOfferOffset>ShopSpec::sectionOffset[ShopCatalog::Gear]&&ProgressionActiveView()<0,"four deck products follow all six chests on the same page"))return true;
  if(getenv("CS_SHOP_PRICE_AURA_REVIEW")){
   if(chestLayoutPhase==0){
    // Prepared already-claimed daily chest state exposes the retained paid/ad row.
    robin.progression[Progression::ChestDay]=Progression::day(MC_knlCurrentTimeStamp());
    scY[MENU_SHOP]=ShopSpec::sectionOffset[ShopCatalog::Gear]+46;scDir=SCROLL_NOTHING;scAccelY=scRecoveryFrameY=0;
    chestLayoutPhase=1;return true;
   }
   int bronze[4],silver[4],video[4],arcane[4];
   if(!check(rect(TOUCH_FUNC_SHOP_BUYBOX1,bronze)&&rect(TOUCH_FUNC_SHOP_BUYBOX1+1,silver)&&rect(TOUCH_FUNC_PROGRESSION+124,video)&&rect(TOUCH_FUNC_SHOP_BUYBOX1+3,arcane),"native paid bronze, silver, enlarged video and arcane actions are reachable"))return true;
   if(!check(bronze[2]==176&&silver[2]==176&&video[2]==64&&video[0]+video[2]+8==bronze[0]&&video[1]==bronze[1],"bronze price matches the 176px chest width and video grows to a separate 64px face"))return true;
   if(getenv("CS_SHOP_PREMIUM_EFFECT_REVIEW")&&arcaneSample<16){
    if(arcaneSample==0){arcaneAssets=QAAccountSnapshot();arcaneStarted=std::chrono::steady_clock::now();trace("FX_ARCANE_RECT "+std::to_string(arcane[0]+arcane[2]/2-77)+" "+std::to_string(arcane[1]+160)+" 154 154");}
    if(!check(arcaneAssets==QAAccountSnapshot(),"arcane background animation preserves account assets"))return true;
    const auto ms=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-arcaneStarted).count();
    trace("ARC_FRAME "+std::to_string(arcaneSample)+" "+std::to_string(ms));
    char name[40];snprintf(name,sizeof(name),"fx-arcane-%02d",arcaneSample++);capture(name);wait=4;return true;
   }
  }
  capture("01-chests-first");phase=3;return true;
 }
 if(phase==3){
  bool visible=true;for(int i=0;i<3;++i)visible=rect(TOUCH_FUNC_PROGRESSION+100+i,boxes[i])&&boxes[i][1]<=ShopSpec::lastBodyTop&&boxes[i][1]-boxes[i][3]>=ShopSpec::lastBodyBottom&&visible;
  if(!visible){
   if(!check(++drags<30,"actual drag can reach the deck product rows"))return true;
   const float y=ShopSpec::lastBodyTop-180;point(0,DX*.5f,y);point(1,DX*.5f,y+80);point(1,DX*.5f,y+220);point(2,DX*.5f,y+240);return true;
  }
  if(getenv("CS_SHOP_PREMIUM_EFFECT_REVIEW")&&effectSample<60){
   if(effectSample==0){
    scDir=SCROLL_NOTHING;scAccelY=scRecoveryFrameY=0;effectAssets=QAAccountSnapshot();effectStarted=std::chrono::steady_clock::now();
    for(int tier=4;tier<=5;++tier){int b[4];if(rect(TOUCH_FUNC_SHOP_BUYBOX1+tier,b))trace("FX_RECT chest"+std::to_string(tier)+" "+std::to_string(b[0]+b[2]/2-77)+" "+std::to_string(b[1]+160)+" 154 154");}
    const int center=boxes[2][0]+boxes[2][2]/2;
    trace("FX_RECT deck32 "+std::to_string(center-140)+" "+std::to_string(boxes[2][1]+162)+" 280 148");
    trace("FX_RECT deck36 "+std::to_string(center+boxes[1][0]-boxes[0][0]-140)+" "+std::to_string(boxes[2][1]+162)+" 280 148");
   }
   if(!check(effectAssets==QAAccountSnapshot(),"premium animation preserves wallet inventory ownership and receipts"))return true;
   const auto ms=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-effectStarted).count();
   trace("FX_FRAME "+std::to_string(effectSample)+" "+std::to_string(ms));
   char name[32];snprintf(name,sizeof(name),"fx-%02d",effectSample++);capture(name);wait=4;return true;
  }
  if(!check(boxes[0][1]==boxes[1][1]&&boxes[0][0]+boxes[0][2]<=boxes[1][0]&&boxes[2][1]<boxes[0][1],"deck purchase actions form two columns and two distinct rows"))return true;
  if(getenv("CS_SHOP_PRICE_AURA_REVIEW"))for(int n=0;n<3;++n)if(!check(boxes[n][2]==176&&boxes[n][3]==48,"actual deck price paint and Core input use the compact 176x48 face"))return true;
  for(int tier=1;tier<=4;++tier){const auto name=std::string("res/battle-deck-castle-tier-")+std::to_string(tier)+"-v5.png";if(!check(cocos2d::Director::getInstance()->getTextureCache()->getTextureForKey(name)!=nullptr,"native deck product uses its approved tier illustration"))return true;}
  gold=robin.gold;energy=robin.heart;scrollBefore=scY[MENU_SHOP];capture("02-four-deck-products");phase=4;return true;
 }
 if(phase==4){if(!check(tap(TOUCH_FUNC_PROGRESSION+102),"actual product-price Core input buys the upper gem deck directly"))return true;phase=5;return true;}
 if(phase==5){
  if(!check(ProgressionGridLevel()==3&&AccountBattleGridCapacity(ProgressionGridLevel())==32&&robin.coin==35000&&robin.gold==gold&&robin.heart==energy,"base-to-32 purchase charges exactly 15000 diamonds and includes lower decks"))return true;
  if(!check(ProgressionActiveView()<0&&curMenu==MENU_SHOP&&popUpCnt==1&&scY[MENU_SHOP]==scrollBefore,"purchase preserves one catalog page and its scroll without a detail depth"))return true;
  int unused[4];for(int target=0;target<3;++target)if(!check(!rect(TOUCH_FUNC_PROGRESSION+100+target,unused),"included lower deck has no enabled purchase target"))return true;
  for(int n=100;n<=102;++n)ProgressionTouch(TOUCH_FUNC_PROGRESSION+n);
  if(!check(robin.coin==35000&&ProgressionGridLevel()==3,"duplicate and lower-tier commands cannot charge again or downgrade"))return true;
  if(const char* account=getenv("CS_QA_ACCOUNT_PATH")){std::ifstream in(std::string(account)+"serverdb.dat",std::ios::binary);std::ofstream out(std::string(path)+"after-32-purchase.dat",std::ios::binary);out<<in.rdbuf();}
  capture("03-upper-purchase-includes-lower");phase=6;return true;
 }
 if(phase==6){robin.progression[Progression::Grid]=0;robin.coin=14999;phase=7;return true;}
 if(phase==7){
  ProgressionTouch(TOUCH_FUNC_PROGRESSION+102);
  if(!check(robin.coin==14999&&ProgressionGridLevel()==0,"insufficient upper-tier balance cannot debit or grant capacity"))return true;
  robin.coin=8000;phase=8;return true;
 }
 if(phase==8){if(!check(tap(TOUCH_FUNC_PROGRESSION+101),"actual Core input can buy tier two before tier one"))return true;phase=9;return true;}
 if(phase==9){
  if(!check(robin.coin==0&&ProgressionGridLevel()==2&&ProgressionActiveView()<0,"tier-two direct price is exactly 8000 with no prior purchase required"))return true;
  robin.progression[Progression::Grid]=0;robin.progressionOwned[6]=1;robin.coin=1234;phase=10;return true; // Existing verified-owner presentation fixture, never a fake checkout.
 }
 if(phase==10){
  if(!check(ProgressionGridLevel()==4&&AccountBattleGridCapacity(4)==36&&!IapCanPurchase(IAP_GRID_32),"existing maximum-deck entitlement includes all four tiers without gem purchase history"))return true;
  int unused[4];for(int n=100;n<104;++n){if(!check(!rect(TOUCH_FUNC_PROGRESSION+n,unused),"maximum ownership disables every included product action"))return true;ProgressionTouch(TOUCH_FUNC_PROGRESSION+n);}
  if(!check(robin.coin==1234&&robin.progression[Progression::Grid]==0,"included products preserve real gem history and cannot charge again"))return true;
  capture("04-maximum-owner-all-included");phase=11;return true;
 }
 if(phase==11){ProgressionOpen(6);phase=12;return true;}
 if(phase==12){
  if(!check(ProgressionActiveView()<0&&curMenu==MENU_SHOP&&popUpCnt==1,"old expansion shortcut resolves to the same catalog without a detail page"))return true;
  if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"single catalog back exits the shop"))return true;phase=13;return true;
 }
 if(phase==13){check(popUpCnt==0&&MergeRouletteLobbyDockVisible(),"one back restores the lobby dock");trace("DONE flat deck products review");done=true;}
 return true;
#else
 (void)path;return false;
#endif
}

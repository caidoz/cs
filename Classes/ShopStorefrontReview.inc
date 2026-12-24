// Isolated UI review: navigation never buys, claims, changes prices or grants items.
bool ShopStorefrontNativeReview(const char* path){
#ifdef GAMEDEBUG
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
  if(action==1)ShopCatalogTouch(TOUCH_FUNC_SHOP_MAIN_TAB+ShopCatalog::Packages);
  if(action==2||action==6){if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"existing back action is reachable"))return true;}
  if(action==3)ShopCatalogTouch(TOUCH_FUNC_SHOP_MAIN_TAB+ShopCatalog::Currency);
  if(action==4)position(scT[MENU_SHOP]);if(action==5)position(0);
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
  if(!check(curMenu==MENU_SHOP&&tabs==0&&scY[MENU_SHOP]==0,"one storefront opens at merchant header without tabs"))return true;
  if(!check(cocos2d::Director::getInstance()->getTextureCache()->getTextureForKey("res/shop-merchant-banner-v1.png")!=nullptr,"approved female merchant illustration is loaded"))return true;
  capture("01-merchant-recommendations");++phase;return true;
 }
 if(phase==2){if(!check(tap(RecommendChest),"recommended chest opens through Core without a purchase"))return true;++phase;return true;}
 if(phase==3){
  if(!check(scY[MENU_SHOP]>0&&QAAccountSnapshot()==assets,"recommendation scrolls to existing treasure products without granting or charging"))return true;
  capture("02-treasure-category");beforeScroll=scY[MENU_SHOP];++phase;return true;
 }
 if(phase==4){
  const float x=218*DX/640.f,y=lastBodyTop-240;
  point(0,x,y);point(1,x,y+70);point(1,x,y+150);point(2,x,y+200);++phase;return true;
 }
 if(phase==5){
  if(!check(scY[MENU_SHOP]>beforeScroll&&QAAccountSnapshot()==assets,"real vertical drag scrolls the shared list without activating a purchase"))return true;
  capture("03-native-scroll");afterCapture=1;++phase;return true;
 }
 if(phase==6){detailScroll=scY[MENU_SHOP];capture("04-package-category");++phase;return true;}
 if(phase==7){if(!check(tap(TOUCH_FUNC_PROGRESSION+10),"existing pass detail opens through Core"))return true;++phase;return true;}
 if(phase==8){
  if(!check(ProgressionUi::view==0&&popUpCnt==1,"product detail reuses the existing single page"))return true;
  capture("05-pass-detail");afterCapture=2;++phase;return true;
 }
 if(phase==9){
  if(!check(ProgressionUi::view<0&&scY[MENU_SHOP]==detailScroll&&QAAccountSnapshot()==assets,"back restores the same unified list offset and owned assets"))return true;
  capture("06-list-restored");afterCapture=3;++phase;return true;
 }
 if(phase==10){capture("07-currency-category");afterCapture=4;++phase;return true;}
 if(phase==11){
  if(!check(scY[MENU_SHOP]==scT[MENU_SHOP]&&QAAccountSnapshot()==assets,"unified scroll reaches the final energy offers without mutating the account"))return true;
  capture("08-final-energy");afterCapture=5;++phase;return true;
 }
 if(phase==12){if(!check(tap(RecommendSecond),"second recommended offer navigates through Core"))return true;++phase;return true;}
 if(phase==13){
  if(!check(scY[MENU_SHOP]>0&&QAAccountSnapshot()==assets,"recommended existing offer preserves wallet inventory and receipts"))return true;
  capture("09-recommended-product");afterCapture=6;++phase;return true;
 }
 if(phase==14){
  check(popUpCnt==0&&QAAccountSnapshot()==assets,"shop exit returns to lobby without changing owned assets");
  trace("DONE unified shop storefront review");done=true;
 }
 return true;
#else
 (void)path;return false;
#endif
}

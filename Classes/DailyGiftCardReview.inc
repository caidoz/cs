// Explicit isolated presentation/claim fixtures; never a purchase or natural QA account.
static bool DailyGiftCardNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_DAILY_GIFT_CARD_REVIEW"))return false;
 static int phase=0,wait=0;static bool pending=false,done=false;
 static long long gold=0,gems=0,energy=0;static int claim[4]={};static std::string claimedAssets;
 const auto trace=[&](const std::string& line){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<line<<'\n';};
 const auto check=[&](bool ok,const char* name){trace(std::string(ok?"PASS ":"FAIL ")+name);if(!ok)done=true;return ok;};
 const auto rect=[](int command,int* out){for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==command){for(int k=0;k<4;++k)out[k]=touchRect[i][k];return true;}return false;};
 const auto tap=[&](int command){int box[4];if(!rect(command,box))return false;Core* core=nullptr;for(auto* node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;
  cocos2d::Touch t;t.setTouchInfo(975,box[0]+box[2]*.5f,DY-box[1]+box[3]*.5f);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);return true;};
 const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([saved=std::string(path)](bool ok,const std::string&){pending=false;std::ofstream f(saved+"phases.log",std::ios::app);f<<(ok?"PASS capture\n":"FAIL capture\n");},std::string(path)+name+".png");};
 if(done||pending||wait-->0)return true;wait=16;
 if(phase==0){
  NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
  robin.growthPassTs=robin.heartPassTs=0;for(int& day:robin.dailySupplyClaimDay)day=0;
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);phase=1;wait=60;return true;
 }
 if(phase==1){if(!check(tap(TOUCH_FUNC_SHOP),"actual lobby input opens the shop"))return true;phase=2;return true;}
 if(phase==2){if(!check(tap(TOUCH_FUNC_SHOP_MAIN_TAB+ShopCatalog::Currency),"actual shop tab opens the currency gift"))return true;phase=3;return true;}
 if(phase==3){
  if(!check(rect(TOUCH_FUNC_SHOP_MONTHLY_CLAIM,claim)&&claim[2]>DX*3/4&&claim[3]>=48,"one wide gift action owns its native touch bounds"))return true;
  if(!check(!MergeRouletteLobbyDockVisible()&&ShopSpec::currencyCardsDrawn==12,"full-page currency catalog retains all twelve paid bundles"))return true;
  if(!check(GetTouchFunc(claim[0]+40,claim[1]+70)!=TOUCH_FUNC_SHOP_MONTHLY_CLAIM,"reward contents are previews above the sole claim action"))return true;
  gold=robin.gold;gems=robin.coin;energy=robin.heart;capture("01-daily-gift-ready");phase=4;return true;
 }
 if(phase==4){if(!check(tap(TOUCH_FUNC_SHOP_MONTHLY_CLAIM),"actual Core pointer claims the daily gift"))return true;phase=5;return true;}
 if(phase==5){
  if(!check(robin.gold==gold+300&&robin.coin==gems&&robin.heart==energy+5&&robin.dailySupplyClaimDay[0]==DailySupply::Day(MC_knlCurrentTimeStamp())&&!robin.growthPassTs&&!robin.heartPassTs,"one gift grants exactly gold 300 and energy 5 without a chest or paid period"))return true;
  int unused[4];if(!check(!rect(TOUCH_FUNC_SHOP_MONTHLY_CLAIM,unused)&&curMenu==MENU_SHOP&&popUpCnt==1,"claimed gift stays in place and removes its enabled action"))return true;
  claimedAssets=QAAccountSnapshot();if(!check(!ShopMonthlyClaim()&&claimedAssets==QAAccountSnapshot(),"duplicate claim cannot grant the gift again"))return true;
  capture("02-daily-gift-claimed");phase=6;return true;
 }
 if(phase==6){
  // Existing-owner presentation fixture only; no store receipt or billing adapter.
  robin.growthPassTs=robin.heartPassTs=MC_knlCurrentTimeStamp()+30LL*86400;
  robin.dailySupplyClaimDay[1]=robin.dailySupplyClaimDay[2]=0;phase=7;return true;
 }
 if(phase==7){
  if(!check(rect(TOUCH_FUNC_SHOP_MONTHLY_CLAIM,claim),"existing-owner pending bonuses retain the same claim route"))return true;
  gold=robin.gold;gems=robin.coin;energy=robin.heart;capture("03-existing-owner-bonuses");phase=8;return true;
 }
 if(phase==8){if(!check(tap(TOUCH_FUNC_SHOP_MONTHLY_CLAIM),"existing-owner bonus claim uses real Core input"))return true;phase=9;return true;}
 if(phase==9){
  if(!check(robin.gold==gold+700&&robin.coin==gems+300&&robin.heart==energy+10,"existing monthly additional rewards and claim marks remain unchanged"))return true;
  capture("04-owner-claimed");phase=10;return true;
 }
 if(phase==10){if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"existing shop back action remains available"))return true;phase=11;return true;}
 if(phase==11){check(popUpCnt==0&&MergeRouletteLobbyDockVisible(),"shop exit restores the lobby dock");trace("DONE daily gift card review");done=true;}
 return true;
#else
 (void)path;return false;
#endif
}

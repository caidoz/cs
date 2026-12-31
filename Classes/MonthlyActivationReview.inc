// Isolated fixture: no billing adapter, receipt success or paid entitlement is simulated.
static bool MonthlyActivationNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_MONTHLY_ACTIVATION_REVIEW"))return false;
 using namespace ShopSpec;
 static int phase=0,wait=0;static bool pending=false,done=false;static long long gold=0,gems=0,energy=0;
 const auto trace=[&](const std::string& line){std::ofstream f(std::string(path)+"phases.log",std::ios::app);f<<line<<'\n';};
 const auto check=[&](bool ok,const char* label){trace(std::string(ok?"PASS ":"FAIL ")+label);if(!ok)done=true;return ok;};
 const auto tap=[&](int command){for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==command){Core* core=nullptr;for(auto* n:curScene->getChildren())if((core=dynamic_cast<Core*>(n)))break;if(!core)return false;
  cocos2d::Touch t;t.setTouchInfo(988,touchRect[i][0]+touchRect[i][2]*.5f,DY-touchRect[i][1]+touchRect[i][3]*.5f);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);return true;}return false;};
 const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([saved=std::string(path)](bool ok,const std::string&){pending=false;if(!ok){std::ofstream f(saved+"phases.log",std::ios::app);f<<"FAIL monthly capture\n";}},std::string(path)+name+".png");};
 if(done||pending||wait-->0)return true;wait=16;
 if(phase==0){
  NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
  robin.adventureCleared=0;robin.lv=0;robin.growthPassTs=robin.heartPassTs=0;for(int& day:robin.dailySupplyClaimDay)day=0;
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;
  tab=ShopCatalog::Packages;scY[MENU_SHOP]=0;phase=1;wait=60;return true;
 }
 if(phase==1){
  const auto before=QAAccountSnapshot();ProgressionOpen(10);ProgressionOpen(11);
  if(!check(!ShopMonthlyUnlocked(0)&&!ShopMonthlyUnlocked(1)&&ProgressionActiveView()<0&&!IapBuy(IAP_PASS_GROWTH)&&!IapBuy(IAP_PASS_HEART)&&before==QAAccountSnapshot(),"before first stage both monthly entries and direct purchases remain locked"))return true;
  capture("01-locked");phase=2;return true;
 }
 if(phase==2){robin.adventureCleared=1;phase=3;return true;} // Authored QA checkpoint only.
 if(phase==3){
  if(!check(ShopMonthlyUnlocked(0)&&!ShopMonthlyUnlocked(1)&&!ShopMonthlyUpgradeEligible(0)&&!ShopMonthlyUpgradeEligible(1),"first stage unlocks growth only while energy still requires account level five"))return true;
  if(!tap(TOUCH_FUNC_PROGRESSION+130)){scY[MENU_SHOP]=std::min(scT[MENU_SHOP],scY[MENU_SHOP]+120);return true;}phase=4;return true;
 }
 if(phase==4){
  if(!check(ProgressionActiveView()==10&&!robin.growthPassTs&&!robin.heartPassTs&&!IapBuy(IAP_PASS_GROWTH),"actual supply entry opens free experience without starting a paid clock"))return true;
  gold=robin.gold;gems=robin.coin;energy=robin.heart;capture("02-growth-free-start");phase=5;return true;
 }
 if(phase==5){if(!check(tap(TOUCH_FUNC_SHOP_MONTHLY_CLAIM),"actual Core claim uses the existing daily supply action"))return true;phase=6;return true;}
 if(phase==6){
  if(!check(robin.gold==gold+300&&robin.coin==gems&&robin.heart==energy+5&&robin.dailySupplyClaimDay[0]>0&&!robin.growthPassTs&&!robin.heartPassTs&&ShopMonthlyUpgradeEligible(0)&&!ShopMonthlyUpgradeEligible(1),"free claim grants exactly two base rewards and enables only unlocked paid choice without premium grants"))return true;
  const auto before=QAAccountSnapshot();if(!check(!ShopMonthlyClaim()&&before==QAAccountSnapshot(),"duplicate free claim cannot grant again"))return true;
  if(!check(!IapCanPurchase(IAP_PASS_GROWTH)&&!IapCanPurchase(IAP_PASS_HEART)&&!IapBuy(IAP_PASS_GROWTH)&&!IapBuy(IAP_PASS_HEART),"disconnected QA cannot bypass verified real-store billing"))return true;
  capture("03-growth-after-free");phase=7;return true;
 }
 if(phase==7){robin.lv=4;if(!check(ShopMonthlyUnlocked(1)&&ShopMonthlyUpgradeEligible(1),"displayed account level five unlocks energy supply and respects existing free experience"))return true;ProgressionOpen(11);phase=8;return true;}
 if(phase==8){capture("04-energy-after-free");phase=9;return true;}
 if(phase==9){scY[MENU_SHOP]=scT[MENU_SHOP];phase=10;return true;}
 if(phase==10){if(!check(monthlyLastVisibleDay==30,"day thirty remains reachable with free and paid lanes"))return true;capture("05-energy-day-thirty");phase=11;return true;}
 if(phase==11){if(!check(tap(TOUCH_FUNC_POPUP_CLOSE),"existing back action returns to catalog"))return true;phase=12;return true;}
 if(phase==12){
  if(!check(ProgressionActiveView()<0&&robin.gold==gold+300&&robin.coin==gems&&robin.heart==energy+5&&!robin.growthPassTs&&!robin.heartPassTs,"navigation preserves the free receipt and never starts premium"))return true;
  SaveGame();NetCheckpoint();trace("DONE monthly activation review");done=true;
 }
 return true;
#else
 (void)path;return false;
#endif
}

#ifdef GAMEDEBUG
#include "CoreClass.h"
bool UnitUpgradeNativeReview(const char* path){
 if(!getenv("CS_UNIT_GROWTH_REVIEW"))return false;
 static int phase=0,wait=0;static bool pending=false,done=false;static UnitUpgrade::View before;
 static long long wallet=0;static int cards=0;static const int index=100;
 const auto trace=[&](const std::string& s){FILE* f=fopen((std::string(path)+"phases.log").c_str(),"a");if(f){fprintf(f,"%s\n",s.c_str());fclose(f);}};
 const auto check=[&](bool ok,const char* s){trace(std::string(ok?"PASS ":"FAIL ")+s);if(!ok)done=true;return ok;};
 const auto tap=[&](int cmd){for(int n=touchIndex-1;n>=0;--n)if(touchRect[n][4]==cmd){Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;Touch t;t.setTouchInfo(995,touchRect[n][0]+touchRect[n][2]/2,DY-touchRect[n][1]+touchRect[n][3]/2);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);return true;}return false;};
 const auto capture=[&](const char* name){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;},std::string(path)+name+".png");};
 if(done||pending||wait-->0)return true;wait=24;
 if(phase==0){
  NewGame();robin.railStory=18;robin.mergeStageCleared=1;robin.earlyProgression.legacy=1;robin.heroUnlockSeen=6;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);
  robin.charData[ROBIN].exps=0;robin.heroFragments[ROBIN]=102;robin.gold=250;robin.heart=GetInitHeart()/2;SetPlayerHero(ROBIN);AccountUpgradeReset();
  GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);touchFunc(TOUCH_FUNC_COLLECTIONS);PlayKey(PLAYER);systemKey=0;wait=60;
  trace("INFO isolated prepared hero and companion upgrade fixtures; no natural campaign changed");
 }else if(phase==1){if(!check(tap(EquipmentV2::HeroGrowthOpen),"Core opens hero upgrade"))return true;}
 else if(phase==2){
  before=EquipmentV2::HeroUpgradeView();wallet=robin.gold;cards=HeroFragmentCount(ROBIN);
  bool bounds=false;for(int n=0;n<touchIndex;++n)if(touchRect[n][4]==before.upgrade)bounds=touchRect[n][2]==176&&touchRect[n][3]==48;
  if(!check(bounds&&before.enabled,"hero upgrade uses shared 176x48 cost action"))return true;capture("01-hero-before");
 }else if(phase==3){if(!check(tap(before.upgrade),"Core confirms hero upgrade"))return true;}
 else if(phase==4){
  const auto after=EquipmentV2::HeroUpgradeView();
  if(!check(after.level==before.level+1&&robin.gold==wallet-before.gold&&HeroFragmentCount(ROBIN)==cards-before.need,"hero consumes exact fragments and gold once"))return true;
  if(!check(UnitUpgrade::completed&&!AccountUpgradeActive()&&UnitUpgrade::completedStats[0].current==after.stats[0].current,"hero result shows actual numeric gains without prose celebration"))return true;
  if(!check(UnitUpgrade::completedStats[0].next-UnitUpgrade::completedStats[0].current==after.stats[0].current-before.stats[0].current,"hero result delta matches real upgraded stats"))return true;
  capture("02-hero-after");
 }else if(phase==5){if(!check(tap(before.close),"Core closes hero numeric result"))return true;robin.heroFragments[ROBIN]=100;robin.gold=0;}
 else if(phase==6){
  if(EquipmentV2::guideHero<0){if(!check(tap(EquipmentV2::HeroGrowthOpen),"Core reopens hero upgrade"))return true;return true;}
  const auto oldGold=robin.gold;const auto old=HeroFragmentCount(ROBIN);
  if(!check(!CanUpgradeHero(ROBIN)&&!UpgradeHeroFragments(ROBIN)&&oldGold==robin.gold&&old==HeroFragmentCount(ROBIN),"hero insufficient upgrade preserves balances"))return true;
  capture("03-hero-insufficient");
 }else if(phase==7){robin.charData[ROBIN].exps=(int)NextExp(HeroFragmentGrowth::MaxLevel-1);SetPlayerHero(ROBIN);}
 else if(phase==8){if(!check(!CanUpgradeHero(ROBIN),"hero maximum has no purchase action"))return true;capture("04-hero-maximum");}
 else if(phase==9){
  tap(EquipmentV2::HeroGuideClose);robin.charData[ROBIN].exps=(int)NextExp(1);SetPlayerHero(ROBIN);AccountUpgradeReset();
  while(popUpCnt)ClosePopUp();GotoLobby();touchFunc(TOUCH_FUNC_POPUP_CREWLIST);PlayKey(PLAYER);systemKey=0;
  ITEM it={};it.type=ITEM_CREW;it.detail=3;it.lv=1;it.count=1;it.id=889003;robin.inven[index]=it;
  robin.inven[index].count=GetCrewUpgradeCost(&robin.inven[index],0)+1;robin.gold=GetCrewUpgradeCost(&robin.inven[index],1);
  menuItem=index;menuDepth=1;wait=48;
 }else if(phase==10){capture("05-companion-detail");if(!check(tap(CompanionDetail::UpgradeOpen),"Core opens companion shared upgrade"))return true;}
 else if(phase==11){
  before=CompanionDetail::upgradeView(&robin.inven[index]);wallet=robin.gold;cards=robin.inven[index].count;
  bool bounds=false;for(int n=0;n<touchIndex;++n)if(touchRect[n][4]==before.upgrade)bounds=touchRect[n][2]==176&&touchRect[n][3]==48;
  if(!check(bounds&&before.enabled,"companion upgrade uses same 176x48 cost action"))return true;capture("06-companion-before");
 }else if(phase==12){if(!check(tap(before.upgrade),"Core confirms companion upgrade"))return true;}
 else if(phase==13){
  const auto after=CompanionDetail::upgradeView(&robin.inven[index]);
  if(!check(after.level==before.level+1&&robin.gold==wallet-before.gold&&robin.inven[index].count==cards-before.need,"companion consumes exact cards and gold once"))return true;
  bool gains=UnitUpgrade::completed&&UnitUpgrade::completedStats.size()==3;
  for(int i=0;i<3&&gains;++i)gains=UnitUpgrade::completedStats[i].current==after.stats[i].current&&UnitUpgrade::completedStats[i].next-UnitUpgrade::completedStats[i].current==after.stats[i].current-before.stats[i].current;
  if(!check(gains,"all three companion damage gains match real upgraded values"))return true;capture("07-companion-after");
 }else if(phase==14){if(!check(tap(before.close),"Core returns to companion detail"))return true;robin.inven[index].count=1;robin.gold=0;}
 else if(phase==15){if(!CompanionDetail::upgradeOpen){if(!check(tap(CompanionDetail::UpgradeOpen),"Core reopens companion upgrade"))return true;return true;}if(!check(!CanCrewLevelUp(&robin.inven[index]),"companion insufficient action is disabled"))return true;capture("08-companion-insufficient");}
 else if(phase==16){robin.inven[index].lv=GetCrewMaxLevelFor(&robin.inven[index]);}
 else if(phase==17){if(!check(!CanCrewLevelUp(&robin.inven[index]),"companion maximum is disabled"))return true;capture("09-companion-maximum");}
 else{trace("DONE shared unit upgrade review");done=true;}
 ++phase;return true;
}
#endif

#include "AccountLevelModel.h"
#include "HeroLevelModel.h"
bool UnitUpgradeNativeReview(const char*);
static bool AccountLevelReview(const char* path){
 if(getenv("CS_UNIT_GROWTH_REVIEW"))return UnitUpgradeNativeReview(path);
 if(!getenv("CS_ACCOUNT_LEVEL_REVIEW"))return false;
 static int tick=0;static bool pending=false;if(pending)return true;++tick;
 auto check=[](bool ok,const char* name){CastleReviewTrace((std::string(ok?"PASS ":"FAIL ")+name).c_str());};
 if(getenv("CS_HERO_GROWTH_COLD_REVIEW")){
  if(tick==1){check(HeroGrowthLevel(ROBIN)==2&&HeroGrowthAvailableFragments(ROBIN)==0&&robin.gold==0&&IsGetHero(ROBIN),"cold restart preserves trained level, spent fragments, gold and ownership");CastleReviewTrace("DONE hero growth cold restart");}
  return true;
 }
 if(tick==1){NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt>0)ClosePopUp();LoadoutSetOpen(false);robin.castle=0;robin.lv=0;robin.exps=0;robin.heart=10;}
 if(tick==20){CastleReviewClick(TOUCH_FUNC_POPUP_LVUPREWARD);PlayKey(PLAYER);systemKey=0;}
 if(tick==35){
  bool close=false,legacy=false;for(int i=0;i<touchIndex;++i){close|=touchRect[i][4]==TOUCH_FUNC_POPUP_CLOSE;legacy|=touchRect[i][4]>=TOUCH_FUNC_COLLECTIONS_DETAIL&&touchRect[i][4]<TOUCH_FUNC_COLLECTIONS_DETAIL+TOTAL_LVUPREWARD;}
  check(popUpCnt==1&&popUp[0].type==POPUPTYPE_LEVELUP&&LobbySectionOwnsPopups()&&!MergeRouletteLobbyDockVisible()&&close&&!legacy,"account page owns viewport and removes legacy benefit-card hit areas");
 }
 if(tick==50){AccountLevelGain(AccountLevel::next(0),false);check(robin.lv==1&&robin.exps==AccountLevel::floor(1)&&robin.heart==15&&GetInitHeart()==36,"first clear threshold grants one capacity and five energy");}
 if(tick==70){AccountLevelGain(AccountLevel::next(1)-AccountLevel::floor(1)+100,false);check(robin.lv==2&&robin.exps==AccountLevel::floor(2)+100&&robin.heart==20,"EXP carries over without losing remainder");AccountLevelGain(0,false);check(robin.lv==2&&robin.heart==20,"zero EXP cannot repeat level-up rewards");}
 if(tick==75){
  robin.lv=0;RefreshStat(&ao[curHero]);const long long hp=ao[curHero].ps[PS_HP];
  robin.lv=98;robin.exps=AccountLevel::floor(98);AccountLevelGain(2147483647,false);const long long e=robin.exps,h=robin.heart;AccountLevelGain(100,false);
  check(robin.lv==99&&e==AccountLevel::floor(99)&&robin.exps==e&&robin.heart==h,"Lv100 terminates safely and cannot repeat rewards");
  RefreshStat(&ao[curHero]);check(ao[curHero].ps[PS_HP]==hp&&!IsGetHero(ROBIN+1)&&!IsGetHero(ROBIN+2),"account level does not grant combat HP or unreleased heroes");
 }
 if(tick==100){
  robin.lv=25;robin.exps=0;AccountLevelGain(1,false);check(robin.lv==25&&robin.exps==AccountLevel::floor(25)+1,"legacy level is retained when EXP curve changes");
  robin.exps=999999999;AccountLevelGain(1,false);check(robin.lv==25&&robin.exps==AccountLevel::floor(25)+1,"legacy high EXP cannot jump straight to the new level cap");
 }
 if(tick==105){
  if(getenv("CS_HERO_GROWTH_REVIEW")){
   check(HeroFragmentSourcesNativeReview(),"daily chest and attendance continue fragment rewards; acquisition pace and regional limits preserved");
   check(HeroFragmentGrowthNativeReview(),"fragment hero upgrades, owned reserve, exact costs, restart, cloud roundtrip, regional receipt, package tiers and maximum");
  }
  const int original=robin.charData[ROBIN].exps,total=(int)NextExp(10);
  robin.charData[ROBIN].exps=total;LoadHeroObjAt(PLAYER,ROBIN);LoadHeroObjAt(PLAYER,ROBIN);
  check(ao[PLAYER].exps==total&&ao[PLAYER].lv==HeroLevel::advance(1,total,NextExp),"repeated native hero loads preserve EXP without doubling");
  ao[PLAYER].lv=98;ao[PLAYER].exps=2147483647;LevelUpObj(&ao[PLAYER],2147483647);
  check(ao[PLAYER].lv==99&&ao[PLAYER].exps==2147483647,"native hero level cap terminates and EXP addition saturates");
  robin.charData[ROBIN].exps=original;LoadHeroObjAt(PLAYER,ROBIN);
  ITEM crew={};crew.type=ITEM_CREW;crew.detail=0;crew.grade=GRADE_NORMAL;crew.lv=GetCrewMaxLevel();crew.count=999999;
  const auto gold=robin.gold;bool crewCaps=true;const int caps[]={14,12,10,8,6,5};
  for(int c=0;c<64;++c){crew.detail=c;const int star=GetItemStar(ITEM_CREW,c,GRADE_NORMAL);crew.lv=GetCrewMaxLevelFor(&crew);
   crewCaps=crewCaps&&star>=1&&star<=6&&crew.lv==caps[star-1]&&!CanCrewLevelUp(&crew)&&GetCrewUpgradeCost(&crew,0)==0&&GetCrewUpgradeCost(&crew,1)==0;
  }
  check(crewCaps&&robin.gold==gold,"all 64 companions stop at star-specific caps without charging");
  ITEM gear={};gear.type=ITEM_SWORD;gear.detail=0;gear.grade=GRADE_NORMAL;gear.lv=1;gear.count=1;
  gear.cooldown=-1;const bool negative=EquipmentEnhanceCost(&gear)<0&&!EquipmentEnhanceReady(&gear);
  gear.cooldown=itemUpgradeHammer_COUNT;
  check(negative&&EquipmentEnhanceCost(&gear)<0&&!EquipmentEnhanceReady(&gear)&&GetUpgradeHammer(ITEM_SWORD,0,GRADE_NORMAL,-1)<0,"equipment enhancement rejects negative and terminal indices");
 }
 if(tick==110){while(popUpCnt>0)ClosePopUp();robin.lv=0;robin.exps=0;robin.heart=10;check(MergeRouletteFinalRewardReview(0)&&robin.lv==1&&robin.exps==AccountLevel::clearStars(0)&&robin.heart==15,"stage clear commits growth stars and exact level reward");}
 if(tick==125)check(MergeRouletteFinalRewardReview(1),"boss reward opens without replaying account EXP");
 if(tick==150)check(MergeRouletteFinalRewardReview(2)&&robin.exps==AccountLevel::clearStars(0)&&robin.heart==15,"closing rewards returns to lobby without duplicate account grants");
 if(tick==170){CastleReviewClick(TOUCH_FUNC_POPUP_LVUPREWARD);PlayKey(PLAYER);systemKey=0;}
 const char* shot=tick==40?"account-lv1.png":tick==60?"account-lv2.png":tick==90?"account-lv100.png":tick==130?"account-boss-reward.png":tick==185?"account-after-clear.png":nullptr;
 if(shot){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS account capture":"FAIL account capture");},std::string(path)+shot);}
 if(getenv("CS_HERO_GROWTH_REVIEW")){
  const auto pointer=[&](int cmd){for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==cmd){Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;cocos2d::Touch input;input.setTouchInfo(991,touchRect[i][0]+touchRect[i][2]/2,DY-touchRect[i][1]+touchRect[i][3]/2);core->onTouchBegan(&input,nullptr);core->onTouchEnded(&input,nullptr);return true;}return false;};
  if(getenv("CS_HERO_GROWTH_SIMPLE_REVIEW")&&(tick==195||tick==251))AccountUpgradeReset(); // Isolate hero screenshots from prior model-fixture celebrations.
  if(tick==195){while(popUpCnt)ClosePopUp();robin.heroFragments[ROBIN]=102;robin.charData[ROBIN].exps=0;robin.gold=250;SetPlayerHero(ROBIN);touchFunc(TOUCH_FUNC_COLLECTIONS);PlayKey(PLAYER);systemKey=0;}
  if(tick==202)check(pointer(TOUCH_FUNC_SELECT_HERO+DIANA),"Core pointer opens locked hero fragment guide");
  if(tick==210)check(pointer(1900001100),"Core pointer closes locked hero guide");
  if(tick==215)check(pointer(1900001110),"Core pointer opens hero growth panel");
  if(tick==235)check(pointer(1900001120),"Core pointer confirms one hero growth action");
  if(tick==250)check(HeroGrowthLevel(ROBIN)==2&&HeroGrowthAvailableFragments(ROBIN)==0&&robin.gold==0,"Core release upgrades exactly once with exact fragment and gold costs");
  if(tick==265){robin.charData[ROBIN].exps=(int)NextExp(98);SetPlayerHero(ROBIN);}
  if(tick==269){robin.charData[ROBIN].exps=(int)NextExp(1);SetPlayerHero(ROBIN);}
  if(tick==270){robin.heroFragments[ROBIN]=102;robin.gold=0;check(!CanUpgradeHero(ROBIN),"hero growth UI refuses missing gold");}
  if(tick==274)robin.heroFragments[ROBIN]=100;
  const char* growthShot=tick==206?"hero-growth-locked.png":tick==225?"hero-growth-before.png":tick==260?"hero-growth-after.png":tick==267?"hero-growth-max.png":tick==272?"hero-growth-gold-missing.png":nullptr;
  if(growthShot){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS hero growth capture":"FAIL hero growth capture");},std::string(path)+growthShot);}
  if(tick==275)NetSuspend();
  if(tick==280)CastleReviewTrace("DONE hero growth review");
 }else if(tick==190)CastleReviewTrace("DONE account level review");
 return true;
}

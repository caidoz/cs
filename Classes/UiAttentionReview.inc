#include "ProgressionEconomy.h"
static bool UiAttentionReview(const char* path){
 if(!getenv("CS_UI_ATTENTION_REVIEW"))return false;
 static int tick=0;static bool pending=false;if(pending)return true;++tick;
 const auto refresh=[](){UiAttentionInvalidate();};
 if(tick==1){NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);}
 if(tick==10){
  for(int i=0;i<GetMaxInven();++i){robin.inven[i]={};robin.inven[i].type=EMPTY;}
  MakeItem(&robin.inven[0],ITEM_SWORD,1,0,0,0);robin.inven[0].id=900001;robin.inven[0].seen=false;robin.count=1;
  robin.gold=robin.hammer=0;robin.charData[0].equip[EQUIP_WEAPON]=robin.inven[0];SetPlayerHero(0);refresh();
  std::vector<unsigned char> before(sizeof(robin));std::memcpy(before.data(),&robin,sizeof(robin));
  bool ok=UiItemHasAttention(0)&&UiHasAttention(TOUCH_FUNC_COLLECTIONS)&&UiHeroHasAttention(0)&&!UiHasAttention(TOUCH_FUNC_EQUIPTAB_MERGE)&&!UiItemHasAttention(-1)&&!UiItemHasAttention(GetMaxInven());
  ok=ok&&std::memcmp(before.data(),&robin,sizeof(robin))==0;
  CastleReviewTrace(ok?"PASS unseen propagation and read-only queries":"FAIL unseen propagation or query mutation");
  touchFunc(TOUCH_FUNC_COLLECTIONS);PlayKey(PLAYER);systemKey=0;curEquipTab=EQUIPTAB_GEAR;menuDepth=0;
 }
 if(tick==20){
  touchFunc(TOUCH_FUNC_ITEMDETAIL);PlayKey(PLAYER);systemKey=0;
  const bool ok=menuDepth==1&&robin.inven[0].seen&&!UiItemHasAttention(0)&&!UiHasAttention(TOUCH_FUNC_COLLECTIONS);menuDepth=0;
  CastleReviewTrace(ok?"PASS detail acknowledgement clears only unseen reason":"FAIL acknowledgement");
  robin.hammer=EquipmentEnhanceCost(&robin.inven[0]);robin.gold=EquipmentEnhanceGold(&robin.inven[0]);for(int m=0;m<2;++m){const auto need=EquipmentEnhanceMaterial(&robin.inven[0],m);if(need.count)GetItem(need.type,1,need.detail,0,need.count,false);}refresh();
  CastleReviewTrace(UiItemHasAttention(0)&&UiHasAttention(TOUCH_FUNC_COLLECTIONS)?"PASS affordable enhancement survives acknowledgement":"FAIL affordable enhancement");
 }
 if(tick==30){
  robin.hammer=0;MakeItem(&robin.inven[1],ITEM_SWORD,1,0,0,0);robin.inven[1].seen=true;robin.inven[1].id=900002;robin.count=2;
  robin.gold=EquipmentMergeGold(&robin.inven[0])-1;refresh();const bool poor=!UiHasAttention(TOUCH_FUNC_EQUIPTAB_MERGE);
  ++robin.gold;refresh();CastleReviewTrace(poor&&UiHasAttention(TOUCH_FUNC_EQUIPTAB_MERGE)&&UiItemHasAttention(1)?"PASS merge threshold uses gold and matching copies":"FAIL merge affordability");
  robin.inven[1].type=EMPTY;robin.gold=0;robin.progression[Progression::ChestDay]=0;robin.progression[Progression::AdDay]=Progression::day(MC_knlCurrentTimeStamp());refresh();
  CastleReviewTrace(UiHasAttention(TOUCH_FUNC_SHOP)&&UiHasAttention(TOUCH_FUNC_PROGRESSION+18)?"PASS daily chest propagates to shop and child":"FAIL reward propagation");
  robin.progression[Progression::ChestDay]=Progression::day(MC_knlCurrentTimeStamp());refresh();
  CastleReviewTrace(!UiHasAttention(TOUCH_FUNC_PROGRESSION+18)?"PASS claimed daily chest clears child":"FAIL reward dismissal");
 }
 if(tick==35){
  MakeItem(&robin.inven[1],ITEM_CREW,1,0,0,0);robin.inven[1].seen=false;robin.count=2;refresh();
  bool ok=UiItemHasAttention(1)&&UiHasAttention(TOUCH_FUNC_POPUP_CREWLIST);
  robin.inven[1].count=0;robin.gold=0;UiAcknowledgeItem(1);ok=ok&&!UiItemHasAttention(1);
  robin.inven[1].count=GetCrewUpgradeCost(&robin.inven[1],0);robin.gold=GetCrewUpgradeCost(&robin.inven[1],1);refresh();
  ok=ok&&UiItemHasAttention(1)&&UiHasAttention(TOUCH_FUNC_POPUP_CREWLIST);robin.inven[1].type=EMPTY;
  robin.progressionOwned[3]=0;refresh();ok=ok&&!UiHasAttention(TOUCH_FUNC_PROGRESSION+13)&&!UiHasAttention(TOUCH_FUNC_PROGRESSION+19);
  CastleReviewTrace(ok?"PASS crew acknowledgement upgrade and unowned paid-product exclusion":"FAIL crew or paid-product attention");
 }
 if(tick==40){
  robin.castle=0;robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=1;robin.castleRepair={};CastleRepair::normalize(robin.castleRepair,0);
  robin.castleIncomeTs=MC_knlCurrentTimeStamp();robin.gold=119;refresh();bool ok=!UiCastlePartHasAttention(0);
  robin.gold=120;for(int m=0;m<2;++m){const auto need=CastleUpgradeMaterial(0,0,0,m);if(need.count)GetItem(need.type,1,need.detail,0,need.count,false);}refresh();ok=ok&&UiCastlePartHasAttention(0)&&UiHasAttention(TOUCH_FUNC_POPUP_CASTLEMENU);
  robin.castleRepair.damage[0]=25;robin.gold=CastleRepair::price(robin.castleRepair,0,0);refresh();ok=ok&&UiCastlePartHasAttention(0);
  robin.castleRepair.until[0]=MC_knlCurrentTimeStamp()+600;refresh();ok=ok&&!UiCastlePartHasAttention(0);
  CastleReviewTrace(ok?"PASS castle upgrade repair affordability and busy worker":"FAIL castle attention");
  robin.gold=1000;robin.castleRepair={};CastleRepair::normalize(robin.castleRepair,0);robin.castleIncomeTs=MC_knlCurrentTimeStamp()-3600;refresh();while(popUpCnt)ClosePopUp();GotoLobby();
 }
 if(tick==50)CastleReviewTrace("DONE ui attention review");
 const char* shot=tick==18?"new-equipment.png":tick==25?"upgrade-equipment.png":tick==45?"lobby-attention.png":nullptr;
 if(shot){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS attention capture":"FAIL attention capture");},std::string(path)+shot);}
 return true;
}

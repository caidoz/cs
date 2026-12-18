bool MaterialExpeditionRewardReview();
bool MaterialVaultRewardReview();
static bool MaterialEconomyReview(const char* path){
 if(!getenv("CS_MATERIAL_ECONOMY_REVIEW"))return false;
 static int tick=0;static bool pending=false;if(pending)return true;++tick;
 const auto clear=[](){InventoryClearOverflow();for(int n=0;n<TOTALINVENTORY;++n){robin.inven[n]={};robin.inven[n].type=EMPTY;}robin.count=0;UiAttentionInvalidate();};
 const auto fund=[](const UpgradeMaterial& need){if(need.count>0)GetItem(need.type,1,need.detail,0,need.count,false);};
 if(tick==1){NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);}
 if(tick==10){
  clear();MakeItem(&robin.inven[0],ITEM_SWORD,1,0,0,0);robin.inven[0].cooldown=0;robin.inven[0].id=910001;robin.count=1;
  robin.charData[0].equip[EQUIP_WEAPON]=robin.inven[0];SetPlayerHero(0);auto& it=robin.inven[0];
  robin.hammer=EquipmentEnhanceCost(&it);robin.gold=EquipmentEnhanceGold(&it);const auto gold=robin.gold,hammer=robin.hammer;
  bool ok=!EquipmentEnhanceReady(&it)&&!EnhanceEquipmentInventory(0)&&robin.gold==gold&&robin.hammer==hammer&&it.cooldown==0;
  const bool denied=ok;
  for(int m=0;m<2;++m)fund(EquipmentEnhanceMaterial(&it,m));
  ok=ok&&EnhanceEquipmentInventory(0)&&robin.gold==0&&robin.hammer==0&&it.cooldown==1&&ao[PLAYER].equip[EQUIP_WEAPON].cooldown==1&&GetItemCount(ITEM_IRON,0,0)==0;
  ok=ok&&!EnhanceEquipmentInventory(0)&&it.cooldown==1;
  if(!ok){char debug[300];snprintf(debug,sizeof(debug),"gear diagnostic denied=%d lv=%d step=%d gold=%lld hammer=%lld iron=%d worn=%d need=%d ready=%d",denied,it.lv,it.cooldown,robin.gold,robin.hammer,GetItemCount(ITEM_IRON,0,0),ao[PLAYER].equip[EQUIP_WEAPON].cooldown,EquipmentEnhanceMaterial(&it,0).count,EquipmentEnhanceReady(&it));CastleReviewTrace(debug);}
  CastleReviewTrace(ok?"PASS gear all-cost validation atomic debit and no duplicate spend":"FAIL gear materials");
  touchFunc(TOUCH_FUNC_COLLECTIONS);PlayKey(PLAYER);systemKey=0;curEquipTab=EQUIPTAB_GEAR;menuItem=0;menuDepth=1;
 }
 if(tick==30){
  while(popUpCnt)ClosePopUp();clear();robin.castle=0;robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=1;robin.castleRepair={};CastleRepair::normalize(robin.castleRepair,0);
  robin.gold=10000;const auto gold=robin.gold;CastleMenuOpen();CastleMenuCommand(TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE);CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);
  bool ok=robin.gold==gold&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,0,0)==0;
  const auto a=CastleUpgradeMaterial(0,0,0,0),b=CastleUpgradeMaterial(0,0,0,1);fund(a);fund(b);
  CastleMenuCommand(TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE);CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);
  ok=ok&&CastleConstructionBusy()&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,0,0)==0;{auto& job=robin.castleConstruction;job.until=MC_knlCurrentTimeStamp();job.started=job.until-CastleConstruction::seconds(job.kind,job.castle,job.level);CastleConstructionUpdate();CastleConstructionAcknowledge();}
  ok=ok&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,0,0)==1&&robin.gold==gold-CastleMenuModel::ActualRoomCost(0,0)&&GetItemCount(a.type,a.detail,0)==0&&GetItemCount(b.type,b.detail,0)==0;
  CastleReviewTrace(ok?"PASS room upgrade requires gold and materials without double spend":"FAIL room materials");
  for(int f=0;f<4;++f)GetItem(MaterialFamilyType(f),1,0,0,1000,false);
  touchFunc(TOUCH_FUNC_POPUP_CASTLEMENU);PlayKey(PLAYER);systemKey=0;CastleMenuInteriorPartsReviewPosition(0,0);
 }
 if(tick==50)CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_UPGRADE);
 if(tick==60){
  const auto a=CastleUpgradeMaterial(0,CastleRepair::Turret,0,0),b=CastleUpgradeMaterial(0,CastleRepair::Turret,0,1);const int before=GetItemCount(a.type,a.detail,0),second=GetItemCount(b.type,b.detail,0);const auto gold=robin.gold;
  CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);
  const bool pendingTurret=CastleConstructionBusy()&&CastleMenuModel::TurretLevel(robin.castleProgress,0)==0;
  {auto& job=robin.castleConstruction;job.until=MC_knlCurrentTimeStamp();job.started=job.until-CastleConstruction::seconds(job.kind,job.castle,job.level);CastleConstructionUpdate();CastleConstructionAcknowledge();}
  const bool ok=CastleMenuModel::TurretLevel(robin.castleProgress,0)==1&&GetItemCount(a.type,a.detail,0)==before-a.count&&GetItemCount(b.type,b.detail,0)==second-b.count&&robin.gold==gold-CastleMenuModel::UpgradeCost(0,0,false);
  CastleReviewTrace(ok&&pendingTurret?"PASS turret material and gold debit once":"FAIL turret materials");
 }
 if(tick==70){
  clear();const auto now=MC_knlCurrentTimeStamp();robin.gold=0;robin.castleIncomeTs=now-30;robin.castleRepair.materialIncomeTs=now-MaterialEconomy::ProductionSeconds-1;
  ITEM preview[4];bool ok=CastleMaterialIncomeNow(preview,4)==4;const auto gold=CastleIncomeNow(),got=CastleIncomeTake();
  ok=ok&&got>=gold&&robin.gold==got&&GetItemCount(ITEM_IRON,0,0)==2&&GetItemCount(ITEM_WOOD,0,0)==2&&GetItemCount(ITEM_CLOTH,0,0)==1;
  CastleIncomeTake();ok=ok&&GetItemCount(ITEM_IRON,0,0)==2;
  robin.castleRepair.materialIncomeTs=MC_knlCurrentTimeStamp()-300;const auto stamp=robin.castleRepair.materialIncomeTs;robin.castleIncomeTs=MC_knlCurrentTimeStamp()-30;CastleIncomeTake();
  ok=ok&&robin.castleRepair.materialIncomeTs==stamp&&GetItemCount(ITEM_IRON,0,0)==2;
  robin.castleRepair.materialIncomeTs=MC_knlCurrentTimeStamp()-86400;ok=ok&&CastleMaterialIncomeNow(preview,4)==4&&preview[0].count==16;
  CastleReviewTrace(ok?"PASS production exact rewards partial carry eight-hour cap and no duplication":"FAIL material production");
  while(popUpCnt)ClosePopUp();GotoLobby();
 }
 if(tick==85)CastleReviewTrace(MaterialExpeditionRewardReview()?"PASS expedition four guaranteed material rewards and one energy debit":"FAIL expedition materials");
 if(tick==75)CastleReviewTrace(MaterialVaultRewardReview()?"PASS production collection shows granted gold and materials once":"FAIL production collection UI");
 if(tick==100)CastleReviewTrace("DONE material economy review");
 const char* shot=tick==20?"gear-materials.png":tick==40?"room-materials.png":tick==55?"turret-materials.png":tick==80?"production-materials.png":tick==90?"expedition-materials.png":nullptr;
 if(shot){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS material capture":"FAIL material capture");},std::string(path)+shot);}
 return true;
}

static bool CastleEconomyRepairReview(const char* path){
 if(!getenv("CS_CASTLE_ECONOMY_REPAIR_REVIEW"))return false;
 static int tick=0;static bool pending=false;static long long before=0;if(pending)return true;++tick;
 const auto clear=[](){for(int n=0;n<TOTALINVENTORY;++n){robin.inven[n]={};robin.inven[n].type=EMPTY;}robin.count=0;};
 const auto gear=[](int count,int detail){for(int n=0;n<count;++n){MakeItem(&robin.inven[n],ITEM_SWORD,1,0,detail,0);robin.inven[n].count=1;robin.inven[n].id=800000+n;robin.inven[n].cooldown=2;}robin.count=count;};
 if(tick==1){NewGame();robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);}
 if(tick==10){
  bool odds=true;for(int tier=0;tier<6;++tier){double five=0;for(const auto& c:ShopBoxCandidates(tier))if(c.type!=ITEM_CREW){const int star=GetItemStar(c.type,c.detail,c.grade);odds=odds&&star<=5;if(star==5)five+=c.chance;}odds=odds&&five<.11;}
  for(int tier=0;tier<REWARD_BOX_COUNT;++tier)for(int trial=0;trial<100;++trial)if(GenerateCastleBoxReward(BOX_REWARD0+tier))for(int n=0;n<boxCardItemCnt[0];++n){const auto& it=boxCardItem[0][n];if(it.type<ITEM_NECK)odds=odds&&GetItemStar(it.type,it.detail,it.grade)<=4;}
  CastleReviewTrace(odds?"PASS equipment loot gates and unchanged companion pool":"FAIL equipment loot bypass");
  bool ok=true;for(int type=0;type<ITEM_NECK;++type)for(int d=0;d<itemStartCnt[type+1]-itemStartCnt[type];++d){
   ITEM it={};it.type=type;it.detail=d;const int next=EquipmentMergeTarget(&it);if(next<0)continue;
   const int star=GetItemStar(type,d,0),ns=GetItemStar(type,next,0);
   ok=ok&&next>d&&ns>=star&&ns<=star+1&&EquipmentMergeRequired(&it)==(ns==star?2:star+1)&&EquipmentMergeGold(&it)>0;
  }CastleReviewTrace(ok?"PASS all gear chains and escalating star boundaries":"FAIL gear rules");
  clear();gear(2,0);robin.gold=EquipmentMergeGold(&robin.inven[0]);before=robin.gold;
  robin.charData[0].equip[EQUIP_WEAPON]=robin.inven[0];SetPlayerHero(0);
  long long quoted=0;ok=EquipmentMergePreview(quoted)==1&&quoted==before&&MergeItems(false)>0&&robin.gold==before&&robin.inven[1].type==ITEM_SWORD;
  ok=ok&&MergeItems(true)==1&&robin.gold==0&&robin.inven[0].detail==1&&robin.inven[1].type==EMPTY&&robin.inven[0].cooldown==2&&ao[PLAYER].equip[EQUIP_WEAPON].id==robin.inven[0].id;
  CastleReviewTrace(ok?"PASS two copies gold debit enhancement and worn identity":"FAIL same-star merge");
 }
 if(tick==15){
  clear();gear(5,21);robin.gold=100000;before=robin.gold;
  bool ok=EquipmentMergeRequired(&robin.inven[0])==5&&MergeItems(true)==0&&robin.gold==before;
  GetItem(ITEM_IRON,1,5,0,10,false);const auto price=EquipmentMergeGold(&robin.inven[0]);
  ok=ok&&MergeItems(true)==1&&robin.gold==before-price&&GetItemCount(ITEM_IRON,5,0)==0&&robin.inven[0].detail==22;
  CastleReviewTrace(ok?"PASS five-copy promotion existing materials and atomic shortage":"FAIL promotion materials");
  clear();gear(6,28);robin.gold=100000;GetItem(ITEM_IRON,1,6,0,20,false);before=robin.gold;
  ok=MergeItems(true)==0&&robin.gold==before;GetItem(ITEM_ESSENCE,1,18,0,3,false);
  ok=ok&&MergeItems(true)==1&&robin.inven[0].detail==29&&GetItemStar(ITEM_SWORD,29,0)==6&&GetItemCount(ITEM_ESSENCE,18,0)==0;
  CastleReviewTrace(ok?"PASS six-copy final promotion requires existing raid proof":"FAIL final promotion");
 }
 if(tick==20){
  robin.castle=0;robin.castleProgress={};robin.castleProgress.version=4;robin.castleProgress.owned=1;
  CastleMenuModel::Turret(robin.castleProgress,0)=5;CastleMenuModel::ActualRoomSlot(robin.castleProgress,0)=5;
  robin.castleRepair={};robin.gold=100000;CastleRepairUpdate();
  bool ok=CastleReceiveInvasion(100,true)&&CastleRepair::healthy(robin.castleRepair);
  ok=ok&&CastleReceiveInvasion(101,false)&&!CastleRepair::healthy(robin.castleRepair);
  const auto damage=robin.castleRepair.damage[0];ok=ok&&!CastleReceiveInvasion(101,false)&&robin.castleRepair.damage[0]==damage&&CastleMenuModel::TurretLevel(robin.castleProgress,0)==5;
  CastleReviewTrace(ok?"PASS incoming victory loss duplicate and permanent levels":"FAIL incoming defense");
 }
 if(tick==22){clear();gear(2,0);touchFunc(TOUCH_FUNC_COLLECTIONS);PlayKey(PLAYER);systemKey=0;curEquipTab=EQUIPTAB_GEAR;menuDepth=0;}
 if(tick==24){before=robin.gold;EquipmentMenuV2MergeCommand(TOUCH_FUNC_EQUIPTAB_MERGE);}
 if(tick==28){EquipmentMenuV2MergeCommand(1900000300);CastleReviewTrace(robin.gold==before&&robin.inven[1].type==ITEM_SWORD?"PASS merge quote cancellation never spends":"FAIL merge quote cancellation");}
 if(tick==29)while(popUpCnt)ClosePopUp();
 if(tick==30){touchFunc(TOUCH_FUNC_POPUP_CASTLEMENU);PlayKey(PLAYER);systemKey=0;CastleMenuTurretReviewPosition(0,true);}
 if(tick==45){CastleMenuCommand(1900000224);before=robin.gold;}
 if(tick==60){
  const int cost=CastleRepair::price(robin.castleRepair,CastleRepair::Turret,5);CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);
  const auto gold=robin.gold;
  const auto deadline=robin.castleRepair.until[CastleRepair::Turret];CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);
  bool ok=gold==before-cost&&robin.gold==gold&&deadline>MC_knlCurrentTimeStamp()&&!CastleStartRepair(0);
  CastleReceiveInvasion(102,false);ok=ok&&robin.castleRepair.until[CastleRepair::Turret]==deadline;
  CastleReviewTrace(ok?"PASS paid repair timer no double charge no attack reset":"FAIL repair start");
 }
 if(tick==80){
  const auto end=robin.castleRepair.until[CastleRepair::Turret];bool ok=NetCastleRepairRoundtripSelfTest();
  ok=ok&&robin.castleRepair.damage[CastleRepair::Turret]>0&&robin.castleRepair.until[CastleRepair::Turret]==end&&robin.castleRepair.lastResult==102;
  robin.castleRepair.until[CastleRepair::Turret]=MC_knlCurrentTimeStamp()-1;CastleRepairUpdate();
  ok=ok&&!CastleRepair::damaged(robin.castleRepair,CastleRepair::Turret)&&CastleMenuModel::TurretLevel(robin.castleProgress,0)==5;
  CastleReviewTrace(ok?"PASS repair network roundtrip and elapsed completion":"FAIL repair persistence");
  CastleMenuInteriorPartsReviewPosition(0,0);
 }
 if(tick==100){robin.gold=0;const auto old=robin.castleRepair.until[0];const bool ok=!CastleStartRepair(0)&&robin.gold==0&&robin.castleRepair.until[0]==old;CastleReviewTrace(ok?"PASS insufficient repair gold has no mutation":"FAIL repair shortage");}
 if(tick==103){
  const auto now=MC_knlCurrentTimeStamp();auto& s=robin.castleRepair;s.damage[0]=25;s.until[0]=now-1800;robin.castleIncomeTs=now-3600;robin.gold=0;
  const auto old=CastleIncomePerHour(),oldCap=CastleIncomeCap();CastleRepairUpdate();const auto restored=CastleIncomePerHour();
  const auto expected=Min(CastleIncomeCap(),Min(oldCap,old*1800/3600)+restored*1800/3600);
  const bool ok=s.damage[0]==0&&robin.gold>=expected&&robin.gold<=expected+Max(3LL,restored/3600+1)&&CastleMenuModel::ActualRoomLevel(robin.castleProgress,0,0)==5;
  CastleReviewTrace(ok?"PASS offline repair production uses both time intervals":"FAIL retroactive production change");
 }
 if(tick==110)CastleReviewTrace("DONE castle economy repair review");
 const char* shot=tick==26?"merge-quote.png":tick==40?"damaged-turret.png":tick==55?"repair-confirm.png":tick==70?"repair-running.png":tick==90?"damaged-room.png":nullptr;
 if(shot){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;CastleReviewTrace(ok?"PASS economy repair capture":"FAIL economy capture");},std::string(path)+shot);}
 return true;
}

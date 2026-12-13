// Shared read-only attention state. Rendering never claims, spends or saves.
#include <unordered_map>
namespace UiAttention {
enum Reason { Unseen=1, Enhance=2, Merge=4, Better=8 };
struct Snapshot {
 int tick=-1,revision=-1;long long gold=-1,hammer=-1;int hero=-1;
 std::vector<unsigned char> items;
 bool heroes[TOTALCHAR]={},parts[CastleRepair::Parts]={},views[10]={},adReady[3]={};
 bool gear=false,crew=false,castle=false,income=false,supply=false,merge=false,expand=false,ads=false,grid=false;
};
static Snapshot state;static int revision=0;
static void refresh(){
 if(state.tick==frame&&state.revision==revision&&state.gold==robin.gold&&state.hammer==robin.hammer&&state.hero==curHero)return;
 state=Snapshot();state.tick=frame;state.revision=revision;state.gold=robin.gold;state.hammer=robin.hammer;state.hero=curHero;
 const int count=GetMaxInven();state.items.resize(count);
 std::unordered_map<int,int> groups;
 for(int i=0;i<count;++i){const ITEM& it=robin.inven[i];if(it.lv>0&&ItemMergeUsable(&it))++groups[(it.type*256+it.detail)*256+it.grade];}
 const int mats[]={GetItemCount(ITEM_IRON,5,0),GetItemCount(ITEM_IRON,6,0),GetItemCount(ITEM_ESSENCE,18,0)};
 for(int i=0;i<count;++i){ITEM& it=robin.inven[i];if(it.type==EMPTY||it.lv<=0)continue;
  if(it.type==ITEM_CREW){state.items[i]=(!it.seen?Unseen:0)|(CanCrewLevelUp(&it)?Enhance:0);state.crew|=state.items[i]!=0;continue;}
  if(!IsEquipItemType(it.type)||it.type>=ITEM_NECK)continue;
  int flags=!it.seen?Unseen:0;const auto cost=EquipmentEnhanceCost(&it);
  if(EquipmentEnhanceReady(&it))flags|=Enhance;
  if(ItemMergeUsable(&it)&&groups[(it.type*256+it.detail)*256+it.grade]>=EquipmentMergeRequired(&it)&&robin.gold>=EquipmentMergeGold(&it)){
   bool enough=true;for(int m=0;m<3;++m)enough&=mats[m]>=EquipmentMergeMaterial(&it,m);if(enough)flags|=Merge;
  }
  const int h=it.type%3,slot=itemEquipSlot[it.type];
  if(h<TOTALCHAR&&IsGetHero(h)&&slot>=0&&slot<TOTALEQUIP){ITEM worn=h==curHero?ao[PLAYER].equip[slot]:robin.charData[h].equip[slot];
   if(worn.type==EMPTY||GetEquipValue(&it)>GetEquipValue(&worn))flags|=Better;
   state.heroes[h]|=flags!=0;
  }
  state.items[i]=(unsigned char)flags;state.gear|=flags!=0;state.merge|=(flags&Merge)!=0;
 }
 const int c=robin.castle;const auto& p=robin.castleProgress;const auto& repair=robin.castleRepair;
 const bool busy=CastleRepairBusy(),conflict=NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT;
 if(!conflict)for(int part=0;part<CastleRepair::Parts;++part){
  if(part!=CastleRepair::Turret&&part>=CastleMenuModel::ActualRoomCount(c))continue;
  const int lv=part==CastleRepair::Turret?CastleMenuModel::TurretLevel(p,c):CastleMenuModel::ActualRoomLevel(p,c,part);
  if(CastleRepair::damaged(repair,part))state.parts[part]=!busy&&robin.gold>=CastleRepair::price(repair,part,lv);
  else state.parts[part]=!CastleConstructionBusy()&&lv<5&&CastleUpgradeMaterialsReady(c,part,lv)&&robin.gold>=(part==CastleRepair::Turret?CastleMenuModel::UpgradeCost(c,lv,false):CastleMenuModel::ActualRoomCost(c,lv));
  state.castle|=state.parts[part];
 }
 state.expand=!CastleConstructionBusy()&&!conflict&&c+1<CastleMenuModel::VisualCount&&CastleRepair::healthy(repair)&&CastleMenuModel::ActualRoomsReady(p,c)&&robin.gold>=CastleMenuModel::GoldPrice(c+1);
 const long long now=MC_knlCurrentTimeStamp(),stamp=robin.castleIncomeTs;
 state.income=now>stamp&&stamp>0&&robin.gold<GOLD_MAX&&std::min(CastleIncomeCap(),CastleIncomePerHour()*std::min<long long>(INCOME_MAX_SEC,now-stamp)/3600)>0;
 state.castle|=state.expand||state.income;
 for(int v=0;v<10;++v)state.views[v]=ProgressionHasClaimable(v);
 state.supply=ShopHasClaimableSupply();
 if(ProgressionUi::ad.kind<0&&ProgressionUi::adsAvailable())for(int k=0;k<3;++k){
  const int used=robin.progression[Progression::AdDay]==Progression::day(now)?robin.progression[Progression::AdGold+k]:0;
  state.adReady[k]=used<Progression::adCap(k)&&Progression::fits(Progression::adReward(k),robin.gold,robin.coin,robin.heart,GOLD_MAX);state.ads|=state.adReady[k];
 }
 const int level=ProgressionGridLevel();state.grid=level<3&&robin.coin>=Progression::gridCost(level);
 for(int h=0;h<3;++h)if(CanUpgradeHero(h)){state.heroes[h]=true;state.gear=true;}
 if(conflict){state.merge=false;for(auto& f:state.items)f&=Unseen|Better;state.gear=false;state.crew=false;std::fill(state.heroes,state.heroes+TOTALCHAR,false);
  for(int i=0;i<count;++i){const ITEM& it=robin.inven[i];if(it.type==ITEM_CREW)state.crew|=state.items[i]!=0;else {state.gear|=state.items[i]!=0;if(it.type>=0&&it.type<ITEM_NECK&&IsGetHero(it.type%3))state.heroes[it.type%3]|=state.items[i]!=0;}}}
}
}
bool UiItemHasAttention(int i){UiAttention::refresh();return i>=0&&i<(int)UiAttention::state.items.size()&&UiAttention::state.items[i]!=0;}
void UiAttentionInvalidate(){++UiAttention::revision;}
bool UiHeroHasAttention(int h){UiAttention::refresh();return h>=0&&h<TOTALCHAR&&UiAttention::state.heroes[h];}
bool UiCastlePartHasAttention(int p){UiAttention::refresh();return p>=0&&p<CastleRepair::Parts&&UiAttention::state.parts[p];}
void UiAcknowledgeItem(int i){if(i<0||i>=GetMaxInven()||!IsEquipOwned(&robin.inven[i])||robin.inven[i].seen)return;robin.inven[i].seen=true;++UiAttention::revision;SaveGame();}
bool UiHasAttention(int command){
 const bool known=command==TOUCH_FUNC_SHOP||command==TOUCH_FUNC_COLLECTIONS||command==TOUCH_FUNC_POPUP_CREWLIST||command==TOUCH_FUNC_POPUP_CASTLEMENU||command==TOUCH_FUNC_LOBBY_ADVENTURE||command==TOUCH_FUNC_CASTLE_INCOME||command==TOUCH_FUNC_EQUIPTAB_MERGE||command==TOUCH_FUNC_ITEM_UPGRADE||command==TOUCH_FUNC_CREW_LEVELUP||command==TOUCH_FUNC_SHOP_MONTHLY_CLAIM||command==TOUCH_FUNC_CASTLE_NEW_UPGRADE||command==TOUCH_FUNC_CASTLE_NEW_SELECT||command==TOUCH_FUNC_CASTLE_NEW_BUY||command==TOUCH_FUNC_CASTLE_NEW_BUY_GOLD||
  (command>=TOUCH_FUNC_EQUIP_INVENTORY&&command<TOUCH_FUNC_EQUIP_INVENTORY+INVENTORY_COMMAND_RANGE)||(command>=TOUCH_FUNC_SHOP_MAIN_TAB&&command<TOUCH_FUNC_SHOP_MAIN_TAB+3)||(command>=TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE&&command<TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE_END)||(command>=1900000200&&command<1900000225)||(command>=TOUCH_FUNC_PROGRESSION+10&&command<TOUCH_FUNC_PROGRESSION+20)||(command>=TOUCH_FUNC_PROGRESSION+40&&command<TOUCH_FUNC_PROGRESSION+191);
 if(!known)return false;UiAttention::refresh();const auto& s=UiAttention::state;
 const bool shop=s.supply||s.ads||s.grid||s.views[0]||s.views[1]||s.views[2]||s.views[3]||s.views[4]||s.views[5]||s.views[8];
 if(command==TOUCH_FUNC_SHOP)return shop;
 if(command==TOUCH_FUNC_COLLECTIONS)return s.gear;
 if(command==TOUCH_FUNC_POPUP_CREWLIST)return s.crew;
 if(command==TOUCH_FUNC_POPUP_CASTLEMENU)return s.castle;
 if(command==TOUCH_FUNC_LOBBY_ADVENTURE)return s.views[7]||s.income;
 if(command==TOUCH_FUNC_CASTLE_INCOME)return s.income;
 if(command==TOUCH_FUNC_EQUIPTAB_MERGE)return s.merge;
 if(command==TOUCH_FUNC_ITEM_UPGRADE||command==TOUCH_FUNC_CREW_LEVELUP)return menuItem>=0&&menuItem<(int)s.items.size()&&(s.items[menuItem]&UiAttention::Enhance);
 if(command>=TOUCH_FUNC_EQUIP_INVENTORY&&command<TOUCH_FUNC_EQUIP_INVENTORY+INVENTORY_COMMAND_RANGE){const int i=command-TOUCH_FUNC_EQUIP_INVENTORY;return i<(int)s.items.size()&&(s.items[i]&UiAttention::Better);}
 if(command==TOUCH_FUNC_SHOP_MONTHLY_CLAIM)return s.supply;
 if(command>=TOUCH_FUNC_SHOP_MAIN_TAB&&command<TOUCH_FUNC_SHOP_MAIN_TAB+3)return command==TOUCH_FUNC_SHOP_MAIN_TAB?s.views[8]||s.ads:command==TOUCH_FUNC_SHOP_MAIN_TAB+1?shop:false;
 if(command>=TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE&&command<TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE_END)return castleBrowse==robin.castle&&UiCastlePartHasAttention(command-TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE);
 if(command==TOUCH_FUNC_CASTLE_NEW_UPGRADE)return castleBrowse==robin.castle&&UiCastlePartHasAttention(CastleRepair::Turret);
 if(command>=1900000200&&command<1900000225)return castleBrowse==robin.castle&&UiCastlePartHasAttention(command-1900000200);
 if(command==TOUCH_FUNC_CASTLE_NEW_SELECT||command==TOUCH_FUNC_CASTLE_NEW_BUY||command==TOUCH_FUNC_CASTLE_NEW_BUY_GOLD)return s.expand;
 if(command>=TOUCH_FUNC_PROGRESSION+10&&command<TOUCH_FUNC_PROGRESSION+20){const int v=command-TOUCH_FUNC_PROGRESSION-10;return v==6?s.grid:s.views[v];}
 if(command==TOUCH_FUNC_PROGRESSION+120)return s.views[8];
 if(command>=TOUCH_FUNC_PROGRESSION+121&&command<=TOUCH_FUNC_PROGRESSION+123)return s.adReady[command-TOUCH_FUNC_PROGRESSION-121];
 const int n=command-TOUCH_FUNC_PROGRESSION,v=ProgressionUi::view;
 if(n>=90&&n<=93&&v>=3&&v<6){const int levels[]={1,10,20,30};return robin.progressionOwned[v]&&IsGetHero(v-3)&&ProgressionUi::heroLevel(v-3)>=levels[n-90]&&!(robin.progression[Progression::HeroClaims+v-3]&(1<<(n-90)));}
 if(n>=100&&n<=102)return s.grid&&n-100==ProgressionGridLevel();
 if(n>=160&&n<=190)return AttendanceCalendar::canClaim(robin.progression,MC_knlCurrentTimeStamp(),n-159);
 return false;
}

void DrawUpgradeMaterialCost(const UpgradeMaterial& need,int x,int top,int w,int h){
 if(need.count<=0)return;const long long owned=need.type==ITEM_GOLD?robin.gold:GetItemCount(need.type,need.detail,0);
 DrawRenewalPanel(x,top,w,h,0x182D38,owned>=need.count?0x50767A:0x9E5555);
 UiAction::Icon art;art.image=GetItemIcon(need.type,need.detail,0);const int size=Max(16,h-4);if(need.type==ITEM_GOLD)DrawUiCurrencyIcon(UiAction::GoldResource,x+3,top-2,size);else DrawUiOutlinedIcon(art,x+3,top-2,size);
 const std::string amount=std::to_string(owned)+" / "+std::to_string(need.count);
 DrawUiOutlinedText(amount.c_str(),x+size+8,top,w-size-12,h,Max(14,Min(18,h-4)),owned>=need.count?0xFFFFFF:0xFF9287);
}
#include "CombatElementRules.h"
namespace EquipDetailStats {
struct Row {int icon;std::string text,value;};
static int selected=-1,finger=-1,left=0,top=0,width=0,height=0;
static float scroll=0,limit=0,lastY=0;
static bool visible=false;
int index(const ITEM* it){for(int i=0;i<GetMaxInven();++i)if(it==&robin.inven[i])return i;return -1;}
bool equipped(const ITEM* it){
 const ITEM& worn=ao[PLAYER].equip[itemEquipSlot[it->type]];
 return worn.type==it->type&&worn.id!=0&&worn.id==it->id;
}
int icon(int option){
 if(option==PREFIX_CRITICAL||option==SUFFIX_CRITICAL)return SKILLICON_QUEST_CRITICAL;
 if(option==PREFIX_ARMOR||option==SUFFIX_ARMOR)return ICON_SHIELD;
 if(option==SUFFIX_HP||option==PREFIX_VIT||option==PREFIX_HPRESTORE||option==SUFFIX_HPDRAIN)return ICON_EVENT_HEART;
 if(option==SUFFIX_MP||option==PREFIX_MPRESTORE||option==SUFFIX_MPDRAIN)return ICON_EVENT_BLUEJEWEL;
 if(option==PREFIX_GOLD||option==SUFFIX_GOLD)return ICON_GOLD;
 if(option==PREFIX_PIERCE)return ICON_EVENT_AXE;
 if(option==SUFFIX_EVASION)return GetItemIcon(ITEM_GREAVES,0,GRADE_NORMAL);
 if(option==PREFIX_EXP||option==SUFFIX_EXP)return EXP_ICON;
 if(option>=SUFFIX_FIRE_ATTACK&&option<=SUFFIX_DARK_ATTACK)return SKILLICON_QUEST_FIRE+option-SUFFIX_FIRE_ATTACK;
 if(option>=PREFIX_FIRE_REGIST&&option<=PREFIX_DARK_REGIST)return SKILLICON_QUEST_FIRE+option-PREFIX_FIRE_REGIST;
 return ICON_EVENT_SWORD;
}
std::vector<Row> rows(ITEM* it){
 std::vector<Row> out;const int slot=itemEquipSlot[it->type];
 if(it->type<ITEM_NECK){
  long long value=GetEquipValue(it);int image=ICON_EVENT_SWORD;const char* title=u8"공격력";
  if(slot==EQUIP_HELM||slot==EQUIP_ARMOR){image=ICON_SHIELD;title=u8"방어력";}
  if(slot==EQUIP_PANTS||slot==EQUIP_BOOTS){image=ICON_EVENT_HEART;title=u8"체력";value=RoundDiv(value*HERO_HP_PER_ARMOR,100);}
  char amount[64];snprintf(amount,sizeof(amount),"+%lld",value);
  out.push_back({image,title,amount});
 }
 const int element=CombatElement::equipment(it->type,it->detail);
 out.push_back({CombatElement::icon(element),u8"기본 속성",CombatElement::name(element)});
 if(element!=CombatElement::Physical){
  const std::string opposite=CombatElement::name(CombatElement::opposed(element));
  out.push_back({CombatElement::icon(CombatElement::opposed(element)),slot==EQUIP_WEAPON?u8"상극 대상 피해":slot==EQUIP_ARMOR?u8"착용 시 약점":u8"상극 속성",opposite+(slot==EQUIP_WEAPON?u8" ×2":slot==EQUIP_ARMOR?u8" 공격에 받는 피해 ×2":"")});
 }
 SetItemString_Gem(it);
 for(int n=0;n<12;++n)if(it->option[n][0]!=EMPTYINT&&optionStr[n][0])out.push_back({icon(it->option[n][0]),optionStr[n],""});
 for(int n=0;n<6;++n)if(gemStr[n][0])out.push_back({n<5?SKILLICON_QUEST_FIRE+n:ICON_SHIELD,gemStr[n],""});
 if(it->grade==GRADE_SET)for(int n=0;n<7;++n)if(setStr[n][0])out.push_back({ITEM_COLLECTIONS_ICON,setStr[n],""});
 return out;
}
}

bool EquipDetailStatsTouch(int phase,int id,float x,float y){
 using namespace EquipDetailStats;
 if(drawHandle!=MD_LOBBY||menuDepth!=1||popUpCnt<=0||popUp[popUpCnt-1].type!=POPUPTYPE_COLLECTIONS||IsTutorialPlaying()||menuItem<0||menuItem>=GetMaxInven()||!IsEquipItemType(robin.inven[menuItem].type)||!visible){finger=-1;return false;}
 if(phase==0){
  if(x<left||x>left+width||y>top||y<top-height)return false;
  // Native buttons retain their actual Core input; blank detail space owns a
  // stationary gesture, so the inventory behind the popup cannot scroll.
  for(int n=0;n<touchIndex;++n){const int command=touchRect[n][4];
   if(command!=TOUCH_FUNC_CLOSEALERT&&command!=TOUCH_FUNC_ITEM_UPGRADE&&command!=TOUCH_FUNC_EQUIP_INVENTORY+menuItem)continue;
   if(x>=touchRect[n][0]&&x<=touchRect[n][0]+touchRect[n][2]&&y<=touchRect[n][1]&&y>=touchRect[n][1]-touchRect[n][3])return false;
  }
  finger=id;return true;
 }
 if(finger!=id)return false;
 if(phase==2||phase==3)finger=-1;
 return true;
}

#include "EquipmentDetailCompact.inc"

bool EquipmentDetailStatsReview(int step){
 using namespace EquipDetailStats;
 if(!getenv("CS_EQUIP_STATS_REVIEW"))return false;
 ITEM* it=&robin.inven[menuItem];
 if(step==0){
  bool exact=false;for(int n=0;n<touchIndex;++n)if(touchRect[n][4]==TOUCH_FUNC_EQUIP_INVENTORY+20)exact=true;
  const auto data=rows(it);
  return exact&&limit==0&&scroll==0&&!equipped(it)&&data.size()>=14&&data[0].value=="+100"&&data[1].icon==CombatElement::icon(CombatElement::equipment(it->type,it->detail));
 }
 if(step==1){
  if(limit<=0)return true;
  EquipDetailStatsTouch(0,997,left+width/2,top-height/2);
  EquipDetailStatsTouch(1,997,left+width/2,top-height/2+80);
  EquipDetailStatsTouch(2,997,left+width/2,top-height/2+80);
  return scroll>0&&scroll<=limit;
 }
 if(step==2){
  ExecTouchFunc(sEquipBtnX+sEquipBtnW/2,sEquipBtnY-sEquipBtnH/2);PlayKey(PLAYER);systemKey=0;
  it=&robin.inven[menuItem];return it->id==880002&&equipped(it)&&menuItem!=20;
 }
 if(step==3){
  for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type!=EMPTY&&robin.inven[n].id==880001)menuItem=n;
  return !equipped(&robin.inven[menuItem])&&ao[PLAYER].equip[EQUIP_WEAPON].id==880002;
 }
 if(step==4){
  int target=-1,duplicate=-1;for(int n=0;n<GetMaxInven();++n){if(robin.inven[n].id==880002)target=n;if(robin.inven[n].id==880001)duplicate=n;}
  if(target<0||duplicate<0)return false;
  ITEM& item=robin.inven[target];const auto before=item.cooldown,other=robin.inven[duplicate].cooldown;
  const auto cost=EquipmentEnhanceCost(&item);robin.hammer=cost;robin.gold=EquipmentEnhanceGold(&item);
  for(int m=0;m<2;++m){const auto need=EquipmentEnhanceMaterial(&item,m);if(need.count)GetItem(need.type,1,need.detail,0,need.count,false);}
  menuItem=target;
  touchFunc(TOUCH_FUNC_ITEM_UPGRADE);PlayKey(PLAYER);systemKey=0;
  bool ok=item.cooldown==before+1&&robin.hammer==0&&ao[PLAYER].equip[EQUIP_WEAPON].cooldown==item.cooldown&&robin.inven[duplicate].cooldown==other;
  ok=ok&&!EnhanceEquipmentInventory(target)&&item.cooldown==before+1;
  const auto level=item.cooldown;item.cooldown=itemUpgradeHammer_COUNT;robin.hammer=1000000;
  ok=ok&&EquipmentEnhanceCost(&item)<0&&!EnhanceEquipmentInventory(target)&&robin.hammer==1000000;
  item.cooldown=level;return ok&&!EnhanceEquipmentInventory(-1);
 }
 if(step==5){
  AccountUpgradeReset();menuDepth=1;menuItem=21;
  ITEM armor;MakeItem(&armor,ITEM_ARMOR,1,GRADE_NORMAL,0,0);armor.id=880003;armor.count=1;armor.cooldown=0;armor.value=24;
  robin.inven[21]=armor;return true;
 }
 if(step==6){
  bool clean=limit==0&&scroll==0&&sEquipBtnY-sEquipBtnH>=top-height;
  for(int n=0;n<touchIndex;++n)clean=clean&&touchRect[n][4]!=TOUCH_FUNC_ITEM_LOCK&&touchRect[n][4]!=EquipmentSalvageOpenCommand;
  robin.hammer=EquipmentEnhanceCost(it);robin.gold=EquipmentEnhanceGold(it);
  for(int m=0;m<2;++m){const auto need=EquipmentEnhanceMaterial(it,m);if(need.count)GetItem(need.type,1,need.detail,0,need.count,false);}
  return clean&&EquipmentEnhanceReady(it);
 }
 if(step==7){
  const auto gold=robin.gold,goldCost=EquipmentEnhanceGold(it),hammer=robin.hammer,hammerCost=EquipmentEnhanceCost(it);
  ITEM next=*it;++next.cooldown;const auto expected=GetEquipValue(&next);const int step=it->cooldown;
  bool clicked=false;for(int n=0;n<touchIndex;++n)if(touchRect[n][4]==TOUCH_FUNC_ITEM_UPGRADE){
   ExecTouchFunc(touchRect[n][0]+touchRect[n][2]/2,touchRect[n][1]-touchRect[n][3]/2);PlayKey(PLAYER);systemKey=0;clicked=true;break;
  }
  AccountUpgradeReset();return clicked&&it->cooldown==step+1&&GetEquipValue(it)==expected&&robin.gold==gold-goldCost&&robin.hammer==hammer-hammerCost;
 }
 if(step==8){
  ExecTouchFunc(sEquipBtnX+sEquipBtnW/2,sEquipBtnY-sEquipBtnH/2);PlayKey(PLAYER);systemKey=0;
  return robin.inven[menuItem].id==880003&&equipped(&robin.inven[menuItem]);
 }
 if(step==9){
  bool disabled=equipped(it);for(int n=0;n<touchIndex;++n)if(touchRect[n][4]==TOUCH_FUNC_EQUIP_INVENTORY+menuItem)disabled=false;
  it->cooldown=itemUpgradeHammer_COUNT;return disabled;
 }
 if(step==10){
  bool disabled=EquipmentEnhanceCost(it)<0&&limit==0;
  for(int n=0;n<touchIndex;++n)if(touchRect[n][4]==TOUCH_FUNC_ITEM_UPGRADE)disabled=false;
  return disabled;
 }
 if(step>=11&&step<=13){
  const int type[]={ITEM_VEST,ITEM_ARMOR,ITEM_ARMOR},detail[]={6,7,5};
  const int element[]={CombatElement::Fire,CombatElement::Frost,CombatElement::Earth};
  ITEM gear;MakeItem(&gear,type[step-11],1,GRADE_NORMAL,detail[step-11],0);gear.id=881000+step;gear.count=1;
  robin.inven[22]=gear;menuItem=22;menuDepth=1;
  return CombatElement::equipment(gear.type,gear.detail)==element[step-11];
 }
 return false;
}

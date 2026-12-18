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
  if(finger<0){finger=id;lastY=y;}return true;
 }
 if(finger!=id)return false;
 if(phase==1){scroll=Max(0.f,Min(limit,scroll+y-lastY));lastY=y;}
 if(phase==2||phase==3)finger=-1;
 return true;
}

static void DrawLobbyEquipmentDetail(ITEM* it){
 using namespace EquipDetailStats;
 const int idx=index(it);if(idx!=selected){selected=idx;scroll=0;finger=-1;}
 auto stats=rows(it);const bool worn=equipped(it);const long long enhanceCost=EquipmentEnhanceCost(it);
 stats.push_back({ICON_HAMMER,u8"강화 단계",std::string("+")+std::to_string(it->cooldown)+" / +"+std::to_string(itemUpgradeHammer_COUNT)});
 if(enhanceCost>=0){ITEM next=*it;++next.cooldown;const auto nextRows=rows(&next);
  if(!nextRows.empty())stats.push_back({nextRows[0].icon,std::string("+")+std::to_string(next.cooldown)+u8" 강화 후 "+nextRows[0].text,nextRows[0].value});
  stats.push_back({ICON_HAMMER,u8"필요 해머 / 보유",std::to_string(enhanceCost)+" / "+std::to_string(robin.hammer)});
 }
 if(enhanceCost>=0){
  stats.push_back({ICON_HAMMER,u8"해머 획득처",u8"장비 분해"});
  stats.push_back({ICON_GOLD,u8"\uac15\ud654 \uace8\ub4dc / \ubcf4\uc720",std::to_string(EquipmentEnhanceGold(it))+" / "+std::to_string(robin.gold)});
  for(int m=0;m<2;++m){const auto need=EquipmentEnhanceMaterial(it,m);if(need.count>0)stats.push_back({GetItemIcon(need.type,need.detail,0),textId[TEXT_ITEMNAME_START+GetItemName(need.type,need.detail,0)],std::to_string(GetItemCount(need.type,need.detail,0))+" / "+std::to_string(need.count)});}
  stats.push_back({ICON_HAMMER,u8"\uc7ac\ub8cc \ud68d\ub4dd\ucc98",u8"\uc131 \uc0dd\uc0b0 / \uc6d0\uc815"});
 }
 const int mergeTarget=EquipmentMergeTarget(it);
 if(mergeTarget>=0){
  stats.push_back({GetItemIcon(it->type,mergeTarget,0),u8"합성 결과",textId[TEXT_ITEMNAME_START+GetItemName(it->type,mergeTarget,0)]});
  stats.push_back({ICON_GOLD,u8"합성 필요 카드 / 골드",std::to_string(EquipmentMergeRequired(it))+u8"장 / "+std::to_string(EquipmentMergeGold(it))});
  if(EquipmentMergeMaterial(it,0))stats.push_back({GetItemIcon(ITEM_IRON,5,0),u8"미스릴 결정",std::to_string(EquipmentMergeMaterial(it,0))});
  if(EquipmentMergeMaterial(it,1))stats.push_back({GetItemIcon(ITEM_IRON,6,0),u8"오리하르콘",std::to_string(EquipmentMergeMaterial(it,1))});
  if(EquipmentMergeMaterial(it,2))stats.push_back({GetItemIcon(ITEM_ESSENCE,18,0),u8"용맹의 증표",std::to_string(EquipmentMergeMaterial(it,2))});
 }
 const auto popup=RetroUi::Dialog(DX,DY);const int dialogH=popup.h,upper=popup.top,art=120;
 DrawUiPopupFrame(popup.x,upper,popup.w,dialogH);
 DrawMenuPlaque(u8"\uC7A5\uBE44 \uC0C1\uC138",popup.x,upper,popup.w,56,1.f);
 const auto close=RetroUi::Close(popup,DX);DrawUiPopupClose(close.x,close.top,close.w);SetRectPoint(close.x,close.top,close.w,close.h,TOUCH_FUNC_CLOSEALERT);
 const int foot=upper-56-art+18;
 //받침은 옅은 그림자로만 둔다. 테두리 있는 판은 빈 게이지 칸처럼 보였다.
 const int shadowAlpha=m_lgrpAlpha;SetAlpha(10);MemRect(DX/2-54,foot+22,108,8,0x000000);MemRect(DX/2-40,foot+25,80,14,0x000000);SetAlpha(shadowAlpha);
 const float iz=Min(2.8f,(art-42)/(float)ITEMICONSIZE);
 DrawIcon(GetItemIcon(it->type,it->detail,it->grade),DX/2-ITEMICONSIZE*iz/2,foot+ITEMICONSIZE*iz+18,iz,false,false,false,true);
 DrawEquipmentEnhancementBadge(it->cooldown,DX/2+48,foot+44,.9f);
 const char* name=textId[GetItemName(it->type,it->detail,it->grade)+TEXT_ITEMNAME_START];
 SetFontColor(0xFFF0C9);FittedTextStrSolid(name,DX/2,foot-14,popup.w-48,32,1.f,CENTER,false);
 const int footer=upper-dialogH+76;
 UiAction::Button protect;protect.text=it->locked?u8"보호 해제":u8"장비 보호";protect.command=TOUCH_FUNC_ITEM_LOCK;protect.surface=UiAction::Secondary;protect.enabled=!IsTutorialPlaying()&&!RailStoryActive();DrawUiActionButton(popup.x+20,foot-45,(popup.w-52)/2,32,protect);
 UiAction::Button salvage;salvage.text=u8"분해";salvage.command=EquipmentSalvageOpenCommand;salvage.surface=UiAction::Secondary;salvage.enabled=idx>=0&&CanSalvageEquipment(idx)&&!IsTutorialPlaying()&&!RailStoryActive();DrawUiActionButton(DX/2+6,foot-45,(popup.w-52)/2,32,salvage);
 left=popup.x+20;top=foot-95;width=popup.w-40;height=Max(40,top-footer-(enhanceCost>=0?124:64));visible=true;
 limit=Max(0.f,(float)stats.size()*40-height);scroll=Max(0.f,Min(limit,scroll));
 DrawPixelPanel(left,top,width,height,0x102F36,0x43859B);
 SetSectionClip(left+4,top-4,width-8,height-8,false);
 for(int n=0;n<(int)stats.size();++n){
  const Row& row=stats[n];const int y=top-6-n*40+(int)scroll;
  //글자는 칸에서 잘리지 않으므로 다 들어오는 줄만 그린다.
  if(y>top-2||y-32<top-height+2)continue;
  DrawIcon(row.icon,left+12,y,30.f/ITEMICONSIZE,false,false,false,true);
  SetFontColor(0xEAF3F0);
  FittedTextStrSolid(row.text.c_str(),left+54,y-4,width-(row.value.empty()?78:184),32,1.f,LEFT,false);
  if(!row.value.empty()){SetFontColor(0x8FE0BA);DrawTextStrSystem(row.value.c_str(),left+width-20,y-7,.86f,RIGHT,true);}
 }
 UnSectionClip(false);
 if(limit>0){const int thumb=Max(24,height*height/((int)stats.size()*40));MemRect(left+width-6,top-(int)(scroll*(height-thumb)/limit),3,thumb,0xEBC587);}
 if(enhanceCost>=0){
  DrawUiOutlinedText(u8"\uac15\ud654 \ube44\uc6a9 / \ubcf4\uc720\ub7c9 / \ud544\uc694\ub7c9",left,footer+108,width,20,16);
  const auto rare=EquipmentEnhanceMaterial(it,1);const int count=rare.count>0?3:2,cw=(width-8*(count-1))/count;
  DrawUpgradeMaterialCost({ITEM_GOLD,0,(int)EquipmentEnhanceGold(it)},left,footer+80,cw,28);
  for(int m=0;m<count-1;++m)DrawUpgradeMaterialCost(EquipmentEnhanceMaterial(it,m),left+(m+1)*(cw+8),footer+80,cw,28);
 }
 sEquipBtnX=popup.x+20;sEquipBtnY=footer;sEquipBtnW=(popup.w-52)/2;sEquipBtnH=48;
 UiAction::Button equip;equip.text=worn?u8"장착 해제":u8"장착하기";equip.command=worn?EquipmentUnequipCommand:TOUCH_FUNC_EQUIP_INVENTORY+Max(0,idx);
 equip.surface=worn?UiAction::Secondary:UiAction::Raised;equip.fill=0x72BB27;equip.enabled=idx>=0&&(!worn||(!IsTutorialPlaying()&&!RailStoryActive()));
 DrawUiActionButton(popup.x+20,footer,(popup.w-52)/2,48,equip);
 UiAction::Button upgrade;upgrade.content=UiAction::IconText;upgrade.title=u8"강화";upgrade.primary.image=ICON_HAMMER;upgrade.fill=0x72BB27;
 upgrade.amount=Max(0LL,enhanceCost);upgrade.command=TOUCH_FUNC_ITEM_UPGRADE;
 upgrade.enabled=EquipmentEnhanceReady(it)&&!(NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT);
 if(enhanceCost<0){upgrade.content=UiAction::Text;upgrade.amount=-1;upgrade.text=u8"강화 완료";}
 DrawUiActionButton(DX/2+6,footer,(popup.w-52)/2,48,upgrade);
 SetFontColor(COLOR_WHITE);
 EquipmentSalvageDraw();
}

bool EquipmentDetailStatsReview(int step){
 using namespace EquipDetailStats;
 if(!getenv("CS_EQUIP_STATS_REVIEW"))return false;
 ITEM* it=&robin.inven[menuItem];
 if(step==0){
  bool exact=false;for(int n=0;n<touchIndex;++n)if(touchRect[n][4]==TOUCH_FUNC_EQUIP_INVENTORY+20)exact=true;
  const auto data=rows(it);
  return exact&&!equipped(it)&&data.size()>=14&&data[0].value=="+100"&&data[1].icon==CombatElement::icon(CombatElement::equipment(it->type,it->detail));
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
 return false;
}

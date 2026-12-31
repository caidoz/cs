// Presentation only: quotes and commands use the existing physical item.
static void DrawEquipmentElementSymbol(int element,int x,int top,int size){
 // Audited native sources: i3 cells 0..4 are the five original affinities.
 // No dedicated neutral/earth art exists in the inspected icon/effect atlases;
 // reuse the original pearl (i0/50) and ore (i1/4), without altering affinity.
 const int symbol=element==CombatElement::Physical?GetItemIcon(ITEM_GEM,ITEM_GEM_PERL,GRADE_NORMAL):
                  element==CombatElement::Earth?GetItemIcon(ITEM_IRON,0,GRADE_NORMAL):CombatElement::icon(element);
 if(symbol>=0&&symbol<512&&!sprite[ITEM_IMG+(symbol>>6)])LoadImg(ITEM_IMG+(symbol>>6));
 DrawIcon(symbol,x,top,size/(float)ITEMICONSIZE,false,false,false,true);
}

static void DrawEquipmentWorkshop(int x,int top,int w,int h){
 // Reuse the original third-castle smithy, not the hero's dressing room.
 const int part=CastleInteriorParts::Begin(2)+2;
 const int image=CASTLE_INTERIOR_PART_FIRST_IMG+CastleInteriorParts::ImageIndex(part);
 if(!sprite[image])LoadImg(image);if(!sprite[image])return;
 const auto size=sprite[image]->getTexture()->getContentSizeInPixels();
 const float zoom=Max(w/size.width,h/size.height);
 const int sw=Min((int)size.width,Max(1,(int)(w/zoom))),sh=Min((int)size.height,Max(1,(int)(h/zoom)));
 const int sy=Max(0,(int)size.height-sh-12);
 DrawMenuBackdropCrop(sprite[image]->getTexture(),((int)size.width-sw)/2,sy,sw,sh,x,top,w,h);
}
static void DrawLobbyEquipmentDetail(ITEM* it){
 using namespace EquipDetailStats;
 const float s=DX/640.f;const auto px=[&](int n){return (int)std::round(n*s);};
 const int idx=index(it);if(selected!=idx)finger=-1;selected=idx;scroll=limit=0;
 const auto stats=rows(it);const bool worn=equipped(it);
 const long long hammer=EquipmentEnhanceCost(it);const bool canGrow=hammer>=0;
 ITEM next=*it;if(canGrow)++next.cooldown;
 const auto after=rows(&next);
 auto popup=MenuUi::detailRect();const int previousH=popup.h;
 popup.h=Min(popup.h,px(748));popup.top-=(previousH-popup.h)/2;
 const int x=popup.x+px(24),w=popup.w-px(48),upper=popup.top;
 const int stage=upper-px(60),art=Max(px(72),popup.h-px(508)),foot=stage-art;
 MenuUi::panel(popup.x,upper,popup.w,popup.h,MenuUi::Canvas,MenuUi::Edge);
 const char* name=textId[TEXT_ITEMNAME_START+GetItemName(it->type,it->detail,it->grade)];
 DrawUiOutlinedText(name,popup.x+px(76),upper-px(12),popup.w-px(152),px(36),28*s);
 const auto close=RetroUi::Close(popup,DX);DrawUiPopupClose(close.x,close.top,close.w);
 SetRectPoint(close.x,close.top,close.w,close.h,TOUCH_FUNC_CLOSEALERT);
 DrawEquipmentWorkshop(x,stage,w,art);
 const int exhibitCenter=x+w*7/10;
 const int stars=GetItemStar(it->type,it->detail,it->grade),starSize=px(24);
 const int space=Max(px(32),art-px(74)),iconSize=Min(px(144),space);
 DrawIcon(GetItemIcon(it->type,it->detail,it->grade),exhibitCenter-iconSize/2,stage-px(40)-(space-iconSize)/2,iconSize/(float)ITEMICONSIZE,false,false,false,true);
 SetColor(0);SetAlpha(32);grayScale=0;
 if(!sprite[ITEM_IMG+(ICON_STAR>>6)])LoadImg(ITEM_IMG+(ICON_STAR>>6));
 DrawStar(ICON_STAR,exhibitCenter,stage-px(10),stars,stars,stars,CENTER,false,starSize/(float)ITEMICONSIZE);
 const std::string currentLevel="Lv."+std::to_string(it->cooldown+1);
 DrawUiOutlinedText(currentLevel.c_str(),exhibitCenter-px(80),foot+px(30),px(160),px(24),22*s);
 const int statTop=foot-px(12),gap=px(28),col=(w-gap)/2,right=x+col+gap;
 MenuUi::panel(x,statTop,col,px(52),0x243C50,0x6B879D);
 MenuUi::panel(right,statTop,col,px(52),0x243C50,0x6B879D);
 if(!stats.empty()){
  DrawIcon(stats[0].icon,x+px(12),statTop-px(12),28*s/ITEMICONSIZE,false,false,false,true);
  DrawUiOutlinedText(stats[0].text.c_str(),x+px(48),statTop-px(12),col-px(132),px(28),22*s);
  DrawUiOutlinedText(stats[0].value.c_str(),x+col-px(82),statTop-px(10),px(74),px(32),26*s);
 }
 const int element=CombatElement::equipment(it->type,it->detail);
 DrawUiOutlinedText(u8"속성",right+px(12),statTop-px(12),px(52),px(28),22*s);
 DrawEquipmentElementSymbol(element,right+px(78),statTop-px(10),px(32));
 DrawUiOutlinedText(CombatElement::name(element),right+px(118),statTop-px(12),col-px(130),px(28),22*s);
 const char* effect=nullptr;
 switch(itemEquipSlot[it->type]){
 case EQUIP_WEAPON:effect=u8"공격할 때 적에게 피해를 줍니다.\n닿아 있는 동료의 공격 스킬을 사용합니다.";break;
 case EQUIP_ARMOR:effect=u8"공격할 때 방어력 수치만큼 방어막을 회복합니다.\n방어막 최대치를 초과하지 않습니다.";break;
 case EQUIP_GLOVE:effect=u8"공격력을 높이고, 인접한 무기의 피해를 강화합니다.\n장갑에 연결한 공병은 대포를 지원합니다.";break;
 case EQUIP_HELM:effect=u8"방어막 회복에 기여합니다.\n인접한 갑옷의 방어막 회복량을 높입니다.";break;
 case EQUIP_PANTS:effect=u8"최대 체력과 방어막 회복에 기여합니다.\n인접한 갑옷이 있으면 받는 피해를 줄입니다.";break;
 case EQUIP_BOOTS:effect=u8"최대 체력을 높입니다.\n인접한 갑옷에 연결된 동료의 체력 회복량을 높입니다.";break;
 default:effect=u8"장착하면 히어로의 능력치에 반영됩니다.\n장비 효과는 전투 중 적용됩니다.";break;
 }
 MenuUi::panel(x,statTop-px(60),w,px(56),0x152D32,0x41666A);
 DrawUiTextBox(effect,x+px(8),statTop-px(64),w-px(16),px(48),0xFFFFFF,20.f/(FONT_HEIGHT+_2X)*s);
 const int levelTop=statTop-px(132),compareTop=levelTop-px(36);
 MenuUi::panel(x,levelTop+px(8),col,px(88),0x172E3F,0x526F85);
 MenuUi::panel(right,levelTop+px(8),col,px(88),0x243C31,0x63846D);
 const std::string nextLevel=canGrow?"Lv."+std::to_string(next.cooldown+1):"MAX";
 DrawUiOutlinedText(currentLevel.c_str(),x,levelTop,col,px(28),26*s);
 DrawUiOutlinedText(canGrow?u8"→":"",x+col,levelTop-px(20),gap,px(36),24*s);
 DrawUiOutlinedText(nextLevel.c_str(),right,levelTop,col,px(28),26*s);
 if(!stats.empty()&&!after.empty()){
  for(int n=0;n<2;++n){
   const int start=(n?right:x)+px(28);DrawIcon(stats[0].icon,start,compareTop-px(6),32*s/ITEMICONSIZE,false,false,false,true);
   DrawUiOutlinedText((n?after[0].value:stats[0].value).c_str(),start+px(40),compareTop,col-px(96),px(44),30*s);
  }
 }
 const int materialTop=compareTop-px(56);
 MenuUi::panel(x,materialTop+px(4),w,px(48),0x182938,0x3F586C);
 if(canGrow){
  const auto first=EquipmentEnhanceMaterial(it,0),second=EquipmentEnhanceMaterial(it,1);
  struct Cost{int type,detail;long long count;};
  const Cost needs[3]={{ITEM_HAMMER,0,hammer},{first.type,first.detail,first.count},{second.type,second.detail,second.count}};
  int count=0;for(const auto& need:needs)if(need.count>0)++count;
  const int cell=w/Max(1,count);int n=0;
  for(const auto& need:needs)if(need.count>0){
   const long long have=need.type==ITEM_HAMMER?robin.hammer:GetItemCount(need.type,need.detail,0);
   UiAction::Icon icon;icon.image=GetItemIcon(need.type,need.detail,0);
   const int start=x+n++*cell;DrawUiOutlinedIcon(icon,start+px(16),materialTop-px(2),px(36));
   const auto amount=std::string(u8"× ")+UiAction::Sizing::amount(need.count);
   DrawUiOutlinedText(amount.c_str(),start+px(60),materialTop,cell-px(68),px(40),24*s,have>=need.count?0xFFFFFF:0xFF9287);
  }
 }
 const int costTop=materialTop-px(56),costW=Min(px(272),w*55/100);
 MenuUi::panel(x,costTop+px(4),w,px(72),0x2C251C,0x736044);
 DrawUiOutlinedText(u8"업그레이드 비용",x,costTop,w-costW-px(12),px(64),24*s);
 if(canGrow){
  DrawUiCurrencyIcon(UiAction::GoldResource,x+w-costW+px(12),costTop-px(10),px(44));
  const auto price=UiAction::Sizing::amount(EquipmentEnhanceGold(it));
  DrawUiOutlinedText(price.c_str(),x+w-costW+px(68),costTop,costW-px(80),px(64),30*s);
 }else DrawUiOutlinedText("MAX",x+w-costW,costTop,costW,px(64),30*s);
 const int equipTop=costTop-px(80);
 MenuUi::panel(x,equipTop+px(4),w,px(68),0x12202C,0x3F586C);
 UiAction::Button upgrade;upgrade.content=UiAction::IconText;upgrade.text=u8"업그레이드";
 upgrade.primary.image=ICON_HAMMER;upgrade.command=TOUCH_FUNC_ITEM_UPGRADE;
 upgrade.fill=RaisedButton::Yellow;upgrade.sizeRole=UiAction::MenuActionSize;upgrade.fontPixels=26;
 upgrade.enabled=canGrow&&EquipmentEnhanceReady(it)&&!(NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT);
 DrawUiActionButton(right,equipTop,col,px(60),upgrade);
 sEquipBtnX=x;sEquipBtnY=equipTop;sEquipBtnW=col;sEquipBtnH=px(60);
 UiAction::Button equip;equip.text=u8"장착하기";equip.command=TOUCH_FUNC_EQUIP_INVENTORY+Max(0,idx);
 equip.fill=RaisedButton::Green;equip.sizeRole=UiAction::MenuActionSize;equip.enabled=idx>=0&&!worn;
 DrawUiActionButton(sEquipBtnX,sEquipBtnY,sEquipBtnW,sEquipBtnH,equip);
 left=popup.x;top=upper;width=popup.w;height=popup.h;visible=true;
 SetFontColor(COLOR_WHITE);
}

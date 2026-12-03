// Real cutaway rooms are independent upgrade targets.
namespace CastleFinal {
static void InteriorPartImage(int index,int x,int top,int width,int height){
 const int img=CASTLE_INTERIOR_PART_FIRST_IMG+index;
 if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto size=sprite[img]->getTexture()->getContentSizeInPixels();
 const float z=Min(width/(float)size.width,height/(float)size.height);
 const int w=Max(1,(int)(size.width*z)),h=Max(1,(int)(size.height*z));
 DrawMenuBackdropCrop(sprite[img]->getTexture(),0,0,(int)size.width,(int)size.height,x+(width-w)/2,top-(height-h)/2,w,h);
}
static void InteriorGallery(int c,int x,int top,int width){
 char label[160];
 snprintf(label,sizeof(label),u8"\ubc29\ubcc4 \uac15\ud654 / %d\uac1c \ubc29",CastleRoomGrowth::Count(c));
 CastleLabel(label,x+width/2,top-10,width-24,.82f);
 CastleLabel("증축해도 방 강화 효과 유지",x+width/2,top-46,width-24,.7f);
 if(c==robin.castle){
  const auto& p=robin.castleProgress;
  snprintf(label,sizeof(label),"공격 +%d%% · 방어 +%d%% · 체력 +%d%%",CastleTeamBonus(0),CastleTeamBonus(2),CastleTeamBonus(1));
  CastleLabel(label,x+width/2,top-84,width-24,.7f);
  snprintf(label,sizeof(label),"포탑 +%d%% · 생산 +%d%% · 저장 +%d%%",CastleEffectiveRoomBonus(p,c,CastleRoomGrowth::TurretDamage),CastleEffectiveRoomBonus(p,c,CastleRoomGrowth::Income),CastleEffectiveRoomBonus(p,c,CastleRoomGrowth::Storage));
  CastleLabel(label,x+width/2,top-122,width-24,.7f);
  snprintf(label,sizeof(label),"동료 지휘 +%d%% · 포격 +%d%%",CastleEffectiveCrewBonus(p,c,0),CastleEffectiveCrewBonus(p,c,1));
  CastleLabel(label,x+width/2,top-160,width-24,.7f);
  snprintf(label,sizeof(label),"동료 지원 +%d%% · 공격 +%d%%",CastleEffectiveCrewBonus(p,c,2),CastleEffectiveCrewBonus(p,c,3));
  CastleLabel(label,x+width/2,top-198,width-24,.7f);
 }
 const bool preview=DebugControlsOpen()&&LobbyCastleDebugActive();
 const int begin=CastleInteriorParts::Begin(c),end=CastleInteriorParts::End(c),cw=(width-12)/2;
 for(int i=begin;i<end;++i){
  const int r=i-begin,px=x+(r%2)*(cw+12),pt=top-CastleUpgradeBlocks::InteriorHeaderHeight-(r/2)*CastleUpgradeBlocks::InteriorRowHeight;
  if(pt<BodyBottom()||pt-CastleUpgradeBlocks::InteriorCardHeight>BodyTop())continue;
  const auto& part=CastleInteriorParts::Parts[i];
  DrawRenewalPanel(px,pt,cw,CastleUpgradeBlocks::InteriorCardHeight,0x182D38,0x90ADB8);
  CastleLabel(part.structure?"성 구조":part.name,px+cw/2,pt-10,cw-16,.67f);
  InteriorPartImage(i,px+10,pt-36,cw-20,82);
  if(part.structure){
   CastleLabel(u8"\uc131\uc758 \uad6c\uc870",px+cw/2,pt-142,cw-16,.62f);
   CastleLabel(u8"\uac15\ud654 \ub300\uc0c1 \uc678",px+cw/2,pt-174,cw-16,.55f);continue;
  }
  const int level=CastleMenuActualRoomLevel(c,r,preview),next=preview?(level+1)%6:Min(5,level+1);
  const int cost=CastleMenuModel::ActualRoomCost(c,level);
  const bool damaged=c==robin.castle&&CastleRepair::damaged(robin.castleRepair,r);
  snprintf(label,sizeof(label),"Lv.%d > Lv.%d",level,next);CastleLabel(label,px+cw/2,pt-128,cw-16,.63f);
  CastleLabel(CastleRoomGrowth::Names[part.effect],px+cw/2,pt-160,cw-16,.63f);
  snprintf(label,sizeof(label),"+%d%% > +%d%%",CastleRoomGrowth::Value(c,r,level),CastleRoomGrowth::Value(c,r,next));
  if(damaged)snprintf(label,sizeof(label),"손상 %d%% · 기능 %d%%",robin.castleRepair.damage[r],100-robin.castleRepair.damage[r]/2);
  CastleLabel(label,px+cw/2,pt-192,cw-16,.64f);
  const bool ready=preview||(!CastleConstructionBusy()&&c==robin.castle&&CastleMenuModel::Owned(robin.castleProgress,c)&&level<5&&CastleUpgradeMaterialsReady(c,r,level)&&robin.gold>=cost&&!SaveConflict());
  if(preview)snprintf(label,sizeof(label),u8"\ubb34\ub8cc \ub2e8\uacc4 \ube44\uad50");
  else if(c!=robin.castle)snprintf(label,sizeof(label),u8"\uc131 \ubbf8\ub9ac\ubcf4\uae30");
  else if(level>=5)snprintf(label,sizeof(label),"MAX");
  else snprintf(label,sizeof(label),u8"\uac15\ud654 / %d \uace8\ub4dc",cost);
  if(!preview&&level<5&&!damaged&&c==robin.castle)for(int m=0;m<2;++m)DrawUpgradeMaterialCost(CastleUpgradeMaterial(c,r,level,m),px+10+m*(cw-16)/2,pt-220,(cw-24)/2,24);
  UiButtonStyle style;style.fill=0x164EAD;
  if(damaged){
   const auto until=robin.castleRepair.until[r];snprintf(label,sizeof(label),until>0?"수리 중 · %lld초":"수리 · %lld초",until>0?Max(0LL,(long long)until-MC_knlCurrentTimeStamp()):(long long)CastleRepair::seconds(robin.castleRepair,r,level));
   UiAction::Button action;action.content=UiAction::IconText;action.title=label;action.resource=UiAction::GoldResource;action.primary.image=ICON_GOLD;
   action.amount=CastleRepair::price(robin.castleRepair,r,level);action.fill=0xDDA623;action.command=1900000200+r;action.enabled=!CastleRepairBusy()&&robin.gold>=action.amount&&!SaveConflict();
   DrawUiActionButton(px+10,pt-274,cw-20,48,action);
  }else if(!preview&&level<5&&c==robin.castle){
   UiAction::Button action;action.content=UiAction::IconText;action.title=CastleConstructionBusy()?"공사 중":"강화";action.resource=UiAction::GoldResource;
   action.primary.image=ICON_GOLD;action.amount=cost;action.fill=0x72BB27;action.enabled=ready;
   action.command=TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE+r;action.sizeRole=UiAction::StandardSize;
   DrawUiActionButton(px+10,pt-274,cw-20,48,action);
  }else DrawUiButton(px+10,pt-274,cw-20,48,level>=5&&!preview?"강화 완료":label,TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE+r,false,ready,style);
 }
}
}
void CastleMenuInteriorPartsReviewPosition(int c,int row){
 castleBrowse=Min(18,Max(0,c));castleModal=0;
 scY[MENU_CASTLE]=Min(CastleFinal::ScrollMax(),CastleFinal::InteriorGalleryOffset()+CastleUpgradeBlocks::InteriorHeaderHeight+Max(0,row)*CastleUpgradeBlocks::InteriorRowHeight);
}

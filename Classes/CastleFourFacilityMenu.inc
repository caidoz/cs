// Block upgrade screen, using existing six-stage room and cannon resources.
namespace CastleFinal {
static void UpgradeAction(const char* text,int x,int top,int width,int command,bool enabled){
 UiButtonStyle style;style.fill=0x164EAD;
 DrawUiButton(x,top,width,CastleUpgradeBlocks::TouchHeight,text,command,false,enabled,style);
}
static int BlockLevel(int c,int room,bool preview){
 const int debug=preview?(room<0?CastleVisualPartLevel(c,3):LobbyCastleDebugFacilityLevel(c,room)):-1;
 return debug>=0?debug:(room<0?CastleMenuModel::TurretLevel(robin.castleProgress,c):CastleMenuModel::RoomLevel(robin.castleProgress,c,room));
}
static void BlockEffect(char* out,size_t size,int c,int room,int level){
 if(room<0)snprintf(out,size,"포격 계수 %d%%",CastleMenuModel::CannonTurnPercent(c,level));
 else snprintf(out,size,"+%d%%",CastleFacilities::Output(c,room,level));
}
static void Condition(const char* text,int x,int top,int width,bool met){
 SetFontColor(met?0x82DAC4:0xFFC27A);
 FittedTextStrSolid(text,x+width/2,top,width,22,.6f,CENTER);
}
static void UpgradeBlock(int c,int index,int x,int top,int width,bool preview){
 const auto& item=CastleUpgradeBlocks::Items[index];const int room=item.room;
 const bool turret=room<0;const int h=CastleUpgradeBlocks::CardHeight(DY);
 const int level=BlockLevel(c,room,preview),next=preview?(level+1)%6:Min(5,level+1);
 const int command=turret?TOUCH_FUNC_CASTLE_NEW_UPGRADE:TOUCH_FUNC_CASTLE_FACILITY_UPGRADE+room;
 const bool owned=CastleMenuModel::Owned(robin.castleProgress,c);
 const int price=CastleMenuModel::UpgradeCost(c,level,!turret);
 const bool damaged=c==robin.castle&&CastleRepair::damaged(robin.castleRepair,CastleRepair::Turret);
 const bool ready=!CastleConstructionBusy()&&c==robin.castle&&owned&&!damaged&&level<5&&CastleUpgradeMaterialsReady(c,turret?CastleRepair::Turret:room,level)&&robin.gold>=price&&!SaveConflict();
 DrawRenewalPanel(x,top,width,h,0x182D38,0x90ADB8);
 const char* name=turret?CastleFacilities::TurretName(c):CastleFacilities::Rooms[Min(9,c)][room].name;
 Text(name,x+16,top-12,width-32,Min(.8f,(width-32)/Max(1.f,StringWidth(name,1.f))),0xFFE5A0);
 char s[180],a[64],b[64];const int half=width/2,vw=half-38;
 snprintf(s,sizeof(s),"현재 Lv.%d",level);CastleLabel(s,x+half/2,top-36,vw,.65f);
 snprintf(s,sizeof(s),level>=5&&!preview?"최대 단계 Lv.%d":"강화 후 Lv.%d",next);CastleLabel(s,x+half+half/2,top-36,vw,.65f);
 if(turret){
  MergeRouletteCastleTurretPreview(c,x+16,top-62,vw,118);
  MergeRouletteCastleTurretPreview(c,x+half+22,top-62,vw,118);
 }else{
  FacilityPreview(c,room,level,x+16,top-62,vw,86);
  FacilityPreview(c,room,next,x+half+22,top-62,vw,86);
 }
 CastleLabel(">",x+half,top-114,28,.95f);
 BlockEffect(a,sizeof(a),c,room,level);BlockEffect(b,sizeof(b),c,room,next);
 if(turret)snprintf(s,sizeof(s),u8"기본 화력 계수 · %d%% > %d%%",CastleMenuModel::CannonTurnPercent(c,level),CastleMenuModel::CannonTurnPercent(c,next));
 else snprintf(s,sizeof(s),"기능: %s · %s > %s",item.title,a,b);
 Text(s,x+16,top-158,width-32,.68f,0x82DAC4);
 if(preview)snprintf(s,sizeof(s),"무료 단계 비교 · %d > %d",level,next);
 else if(level>=5)snprintf(s,sizeof(s),"MAX · 강화 완료");
 else if(c!=robin.castle)snprintf(s,sizeof(s),"성장 단계 미리보기");
 else snprintf(s,sizeof(s),"강화 · %d 골드",price);
 if(!preview&&level<5&&!damaged&&c==robin.castle)for(int m=0;m<2;++m)DrawUpgradeMaterialCost(CastleUpgradeMaterial(c,turret?CastleRepair::Turret:room,level,m),x+16+m*(half-16),top-h+126,half-24,24);
 if(preview||ready)SetRectPoint(x,top,width,h,command);
 if(damaged){
  const auto until=robin.castleRepair.until[CastleRepair::Turret];
  snprintf(s,sizeof(s),until>0?"수리 중 · %lld초":"포대 손상 · %lld%%",until>0?Max(0LL,(long long)until-MC_knlCurrentTimeStamp()):(long long)robin.castleRepair.damage[CastleRepair::Turret]);
  UiAction::Button action;action.content=UiAction::IconText;action.title=s;action.primary.image=ICON_GOLD;action.resource=UiAction::GoldResource;action.amount=CastleRepair::price(robin.castleRepair,CastleRepair::Turret,level);action.command=1900000224;action.fill=0xDDA623;
  action.enabled=!CastleRepairBusy()&&robin.gold>=action.amount&&!SaveConflict();DrawUiActionButton(x+half,top-h+56,half-16,48,action);
 }else if(!preview&&level<5&&c==robin.castle){
  UiAction::Button action;action.content=UiAction::IconText;action.title="강화";action.resource=UiAction::GoldResource;
  action.primary.image=ICON_GOLD;action.amount=price;action.fill=0x72BB27;action.enabled=ready;action.command=command;action.sizeRole=UiAction::StandardSize;
  DrawUiActionButton(x+half,top-h+56,half-16,48,action);
 }else UpgradeAction(level>=5&&!preview?"강화 완료":s,x+half,top-h+56,half-16,command,preview||ready);
 Text(turret?(c>0?u8"이전 성 최대 화력 계승":"이 성의 포대 강화"):"모든 성에서 방 단계 유지",x+16,top-h+40,half-32,.57f);
 if(turret)castleRow=3;
}

}
void CastleMenuNewDraw(){
 using namespace CastleFinal;panelDrawSlot=0;
 CastleProgressEnsure();const auto& p=robin.castleProgress;const int c=castleBrowse;
 const bool owned=CastleMenuModel::Owned(p,c),preview=DebugControlsOpen()&&LobbyCastleDebugActive();
 const int top=HeaderTop(),body=BodyTop(),left=16,width=DX-48,bottom=BodyBottom();
 scT[MENU_CASTLE]=ScrollMax();scY[MENU_CASTLE]=Min(scT[MENU_CASTLE],Max(0,scY[MENU_CASTLE]));
 int y=body+scY[MENU_CASTLE];char s[256];
 ResetRectPoint();SetAlpha(ALPHA_MAX);Panel(0,top,DX,top,0x0C1C2C,0x43859B);
 SetSectionClip(12,body,DX-24,body-bottom,false);
 const int ph=PreviewHeight();
 MergeRouletteCastleUpgradePreview(c,left+4,y-44,width-8,ph-140);
 CastleLabel(owned?"현재 성":"다음 성 · 미리보기",left+width/2,y-14,width-32,.7f);
 if(!castleModal)GameDetailEntry(DetailCastle,c,left+width-140,y-40,136,36);
 const bool grow=c==robin.castle&&c+1<CastleMenuModel::VisualCount;
 if(grow||!owned){
  const bool ready=!CastleConstructionBusy()&&CastleMenuModel::Unlocked(p,robin.castle+1)&&CastleRepair::healthy(robin.castleRepair);
  int done=CastleMenuModel::TurretLevel(p,c)>=5?1:0;
  const int parts=CastleMenuModel::ActualRoomCount(c);
  for(int r=0;r<parts;++r)if(CastleMenuModel::ActualRoomLevel(p,c,r)>=5)++done;
  snprintf(s,sizeof(s),"모든 방·포탑 Lv.5 · %d / %d",done,parts+1);
  Condition(!CastleRepair::healthy(robin.castleRepair)?"손상된 파츠 수리 후 증축 가능":owned?s:"모든 방과 포탑 강화 완료 후 증축 가능",left,y-ph+86,width,ready);
  if((grow&&ready)||!owned)Button("성 증축",DX/2-150,y-ph+58,300,48,TOUCH_FUNC_CASTLE_NEW_SELECT);
 }else CastleLabel("최종 성 · 증축 완료",DX/2,y-ph+38,width-32,.65f);
 y-=ph+12;
 if(owned){
 MemRectFrame(left,y,width,48,0x293D47);
 snprintf(s,sizeof(s),"생산 %lld/시간",CastleIncomePerHour());Text(s,left+12,y-13,width/2,.64f,0x82DAC4);
 snprintf(s,sizeof(s),"%lld 골드 수금",CastleIncomeNow());
 Button(s,left+width/2,y,width/2,48,TOUCH_FUNC_CASTLE_INCOME,CastleIncomeNow()>0&&!SaveConflict());y-=60;
 UpgradeBlock(c,4,left,y,width,preview);
 InteriorGallery(c,left,y-(CastleUpgradeBlocks::CardHeight(DY)+CastleUpgradeBlocks::Gap),width);
 }
 if(scT[MENU_CASTLE]>0){
  const int track=body-bottom,thumb=Max(36,track*track/ContentHeight());
  MemRect(DX-20,body,4,track,0x142E43);
  MemRect(DX-20,body-scY[MENU_CASTLE]*(track-thumb)/scT[MENU_CASTLE],4,thumb,0x82DAC4);
 }
 UnSectionClip(false);Panel(0,top,DX,54,0x102638,0x43859B);
 snprintf(s,sizeof(s),"%s",PortraitCastleArt::Names[c]);
 CastleLabel(s,(DX-20)/2,top-15,DX-236,.85f);DrawMenuBackButton(12,top-4,TOUCH_FUNC_POPUP_CLOSE);
 Button("<",DX-120,top-3,52,48,TOUCH_FUNC_CASTLE_NEW_PREV,c>robin.castle);
 Button(">",DX-62,top-3,52,48,TOUCH_FUNC_CASTLE_NEW_NEXT,c==robin.castle&&c+1<CastleMenuModel::VisualCount);
 if(castleModal){
  ResetRectPoint();SetAlpha(24);MemRect(0,top,DX,top,COLOR_BLACK);SetAlpha(ALPHA_MAX);
  const bool repair=castleModal==5,actual=castleModal==4||(repair&&castleUpgradePart<CastleRepair::Turret),upgrade=castleModal==2||actual||repair;const auto dialog=RetroUi::Dialog(DX,DY);const int mt=dialog.top;
  DrawUiPopupFrame(dialog.x,mt,dialog.w,dialog.h);
  CastleLabel(repair?"파츠 수리":upgrade?"시설 강화":"성 업그레이드 확인",DX/2,mt-16,DX-80,.95f);
  const int room=repair?(castleUpgradePart==CastleRepair::Turret?-1:castleUpgradePart):castleUpgradeIsRoom?castleUpgradePart:-1;
  const int nextCastle=Min(CastleMenuModel::VisualCount-1,robin.castle+1);
  const char* title=PortraitCastleArt::Names[nextCastle];
  if(upgrade)title=actual?CastleRoomGrowth::Room(c,room).name:room<0?CastleFacilities::TurretName(c):CastleFacilities::Rooms[Min(9,c)][room].name;
  snprintf(s,sizeof(s),repair?"%s · Lv.%d 유지":upgrade?"%s · Lv.%d > Lv.%d":"%s",title,castleUpgradeLevel,castleUpgradeLevel+1);
  CastleLabel(s,DX/2,mt-58,DX-80,.8f);
  if(repair){
   if(actual)InteriorPartImage(CastleInteriorParts::Begin(c)+room,dialog.x+24,mt-104,dialog.w-48,120);
   else MergeRouletteCastleTurretPreview(c,dialog.x+24,mt-104,dialog.w-48,120);
   snprintf(s,sizeof(s),"손상 %d%% · 수리 %d초",robin.castleRepair.damage[castleUpgradePart],CastleRepair::seconds(robin.castleRepair,castleUpgradePart,castleUpgradeLevel));
   CastleLabel(s,DX/2,mt-250,dialog.w-48,.72f);
   CastleLabel("강화 레벨 유지 · 수리 완료 시 기능 복구",DX/2,mt-290,dialog.w-48,.65f);
  }else if(upgrade){
   if(actual)InteriorPartImage(CastleInteriorParts::Begin(c)+room,dialog.x+24,mt-94,112,90);
   else if(room<0)DrawInventoryCannonIcon(c,castleUpgradeLevel,dialog.x+24,mt-98,112,80);
   else FacilityIcon(c,room,castleUpgradeLevel,dialog.x+24,mt-94,100);
   char a[64],b[64];
   if(actual){snprintf(a,sizeof(a),"+%d%%",CastleRoomGrowth::Value(c,room,castleUpgradeLevel));snprintf(b,sizeof(b),"+%d%%",CastleRoomGrowth::Value(c,room,castleUpgradeLevel+1));}
   else {BlockEffect(a,sizeof(a),c,room,castleUpgradeLevel);BlockEffect(b,sizeof(b),c,room,castleUpgradeLevel+1);}
   snprintf(s,sizeof(s),"현재 %s  >  다음 %s",a,b);Text(s,dialog.x+160,mt-110,dialog.w-184,.74f,0x82DAC4);
   if(actual)snprintf(s,sizeof(s),"%s",CastleRoomGrowth::Names[CastleRoomGrowth::Room(c,room).effect]);
   else if(room==0)snprintf(s,sizeof(s),"생산 저장 한도 +%d%% > +%d%%",castleUpgradeLevel*50,(castleUpgradeLevel+1)*50);
   else snprintf(s,sizeof(s),room<0?"선택한 성의 지원 포격에 적용":"히어로에게 적용 · 모든 성에서 단계 유지");
   Text(s,dialog.x+160,mt-150,dialog.w-184,.62f);
   snprintf(s,sizeof(s),"강화 시간 · %d초",CastleConstruction::seconds(actual?CastleConstruction::Room:CastleConstruction::Turret,c,castleUpgradeLevel));CastleLabel(s,DX/2,mt-204,dialog.w-48,.65f);
  }else{
   MergeRouletteOriginalPreview(nextCastle,dialog.x+24,mt-94,dialog.w-48,Max(80,dialog.h-310),true);
   snprintf(s,sizeof(s),"증축 시간 · %d분",CastleConstruction::seconds(CastleConstruction::Expansion,robin.castle,0)/60);CastleLabel(s,DX/2,mt-dialog.h+210,dialog.w-48,.68f);
   if(!CastleMenuModel::Unlocked(p,nextCastle))
    Condition("모든 방과 포탑을 최대로 강화해야 증축할 수 있습니다.",dialog.x+24,mt-dialog.h+180,dialog.w-48,false);
   else if(!CastleRepair::healthy(robin.castleRepair))Condition("손상된 파츠 수리를 완료해야 증축할 수 있습니다.",dialog.x+24,mt-dialog.h+180,dialog.w-48,false);
  }
  snprintf(s,sizeof(s),"필요 골드 %d · 보유 %lld",castleUpgradePrice,robin.gold);
  CastleLabel(s,DX/2,mt-dialog.h+148,DX-80,.68f);
  const int bx=dialog.x+24,bw=(dialog.w-60)/3;
  Button("X",dialog.x+dialog.w-52,mt-6,46,46,TOUCH_FUNC_CASTLE_NEW_CANCEL);
  if(upgrade)for(int m=0;m<2;++m)DrawUpgradeMaterialCost(CastleUpgradeMaterial(c,actual?room:room<0?CastleRepair::Turret:room,castleUpgradeLevel,m),dialog.x+24+m*(dialog.w-48)/2,mt-dialog.h+192,(dialog.w-60)/2,30);
  const bool enough=(repair||!CastleConstructionBusy())&&(!upgrade||CastleUpgradeMaterialsReady(c,actual?room:room<0?CastleRepair::Turret:room,castleUpgradeLevel))&&robin.gold>=castleUpgradePrice&&!SaveConflict()&&(repair?!CastleRepairBusy()&&CastleRepair::damaged(robin.castleRepair,castleUpgradePart):upgrade||CastleMenuModel::Unlocked(p,nextCastle)&&CastleRepair::healthy(robin.castleRepair));
  UpgradeAction(repair?"수리 시작":upgrade?"강화 확정":"업그레이드 확정",bx,mt-dialog.h+88,dialog.w-48,TOUCH_FUNC_CASTLE_NEW_CONFIRM,enough);
 }
 if(!castleModal)CastleConstructionDrawStatus(20,BodyBottom()+46,DX-56);
 CastleMenuToast(1.f);
}

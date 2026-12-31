// Read-only previews use the same cost, timer and completion data as gameplay.
namespace CastleFinal {
static std::string Duration(long long seconds){
 char out[64];seconds=Max(0LL,seconds);
 if(seconds>=3600)snprintf(out,sizeof(out),u8"%lld시간 %lld분",seconds/3600,seconds/60%60);
 else if(seconds>=60)snprintf(out,sizeof(out),u8"%lld분 %lld초",seconds/60,seconds%60);
 else snprintf(out,sizeof(out),u8"%lld초",seconds);return out;
}
static void SmallIcon(int icon,int x,int top,int size){UiAction::Icon art;art.image=icon;
 if(icon==ITEM_BATTLE_ICON||icon==ICON_SHIELD||icon==ICON_HEART){art.tag=icon==ITEM_BATTLE_ICON?1:icon==ICON_SHIELD?4:5;art.paint=[](int px,int py,int n,int tag){MergeRouletteManagementGlyph(tag,px,py,n);};}
 DrawUiOutlinedIcon(art,x,top,size);}
static int Level(int c,int room){return room<0?CastleMenuModel::TurretLevel(robin.castleProgress,c):CastleMenuActualRoomLevel(c,room,DebugControlsOpen()&&LobbyCastleDebugActive());}
static int Part(int room){return room<0?CastleRepair::Turret:room;}
static int Price(int c,int room,int lv){return room<0?CastleMenuModel::UpgradeCost(c,lv,false):CastleMenuModel::ActualRoomCost(c,lv);}
static const char* Name(int c,int room){return room<0?CastleFacilities::TurretName(c):CastleRoomGrowth::Room(c,room).name;}
static int EffectIcon(int c,int room){
 if(room<0)return ITEM_BATTLE_ICON;const int effect=CastleRoomGrowth::Room(c,room).effect;
 return effect==CastleRoomGrowth::Income||effect==CastleRoomGrowth::Storage?ICON_GOLD:effect==CastleRoomGrowth::HeroHealth?ICON_HEART:effect==CastleRoomGrowth::HeroDefense?ICON_SHIELD:ITEM_BATTLE_ICON;
}
static std::string Effect(int c,int room,int lv){
 char out[120];if(room<0)snprintf(out,sizeof(out),u8"포격 %d%%",CastleMenuModel::CannonTurnPercent(c,lv));
 else snprintf(out,sizeof(out),u8"%s +%d%s",CastleRoomGrowth::Names[CastleRoomGrowth::Room(c,room).effect],CastleRoomGrowth::Value(c,room,lv),CastleRoomGrowth::Unit(CastleRoomGrowth::Room(c,room).effect));return out;
}
static void PartArt(int c,int room,int lv,int x,int top,int w,int h){
 if(room<0)MergeRouletteManagementTurret(c,x,top,w,h);
 else InteriorPartImage(CastleInteriorParts::Begin(c)+room,lv,x,top,w,h);
}
static bool Working(int c,int room){const auto& j=robin.castleConstruction;return CastleConstructionBusy()&&j.castle==c&&j.kind==(room<0?CastleConstruction::Turret:CastleConstruction::Room)&&j.part==Part(room);}
static void TimeRow(int x,int top,int w,int kind,int c,int lv,bool working){
 SmallIcon(ICON_EVENT_CLOCK,x,top,22);
 const std::string value=working?std::string(u8"남은 시간 ")+Duration(CastleConstruction::remaining(robin.castleConstruction,MC_knlCurrentTimeStamp())):std::string(u8"소요 시간 ")+Duration(CastleConstruction::quotedSeconds(kind,c,lv,robin.castleProgress));
 Text(value.c_str(),x+28,top-2,w-28,.58f);
 if(working){const auto& j=robin.castleConstruction;const float ratio=1.f-CastleConstruction::remaining(j,MC_knlCurrentTimeStamp())/(float)Max(1LL,(long long)(j.until-j.started));MemRect(x,top-27,w,4,0x34434A);MemRect(x,top-27,(int)(w*Max(0.f,Min(1.f,ratio))),4,0xF0CA55);}
}
static void FacilityRow(int c,int room,int x,int top,int w){
 if(top<BodyBottom()||top-142>BodyTop())return;
 const int lv=Level(c,room),part=Part(room),price=Price(c,room,lv);
 const bool working=Working(c,room),completed=working&&robin.castleConstruction.committed,damaged=CastleRepair::damaged(robin.castleRepair,part);
 const int command=damaged?1900000200+part:room<0?TOUCH_FUNC_CASTLE_NEW_UPGRADE:TOUCH_FUNC_CASTLE_ACTUAL_ROOM_UPGRADE+room;
 DrawRenewalPanel(x,top,w,142,0x14222C,0x536570);
 if(!castleModal&&c==robin.castle&&!working)SetRectPoint(x,top,w,142,command);
 PartArt(c,room,lv,x+10,top-25,112,86);
 if(working&&!completed)DrawCastleConstructionWork(x+10,top-25,112,86);
 char label[160];snprintf(label,sizeof(label),u8"%s · Lv.%d",Name(c,room),CastleRoomGrowth::DisplayLevel(lv));Text(label,x+136,top-12,w-264,.72f);
 SmallIcon(EffectIcon(c,room),x+136,top-42,24);
 char values[180];const int current=room<0?CastleMenuModel::CannonTurnPercent(c,lv):CastleRoomGrowth::Value(c,room,lv),next=room<0?CastleMenuModel::CannonTurnPercent(c,Min(5,lv+1)):CastleRoomGrowth::Value(c,room,Min(5,lv+1));
 const char* unit=room<0?"%":CastleRoomGrowth::Unit(CastleRoomGrowth::Room(c,room).effect);
 const char* effectName=room<0?u8"포격":CastleRoomGrowth::Names[CastleRoomGrowth::Room(c,room).effect];
 if(completed)snprintf(values,sizeof(values),u8"%s +%d%s",effectName,current,unit);
 else snprintf(values,sizeof(values),u8"%s %d%s → %d%s",effectName,current,unit,next,unit);std::string effect=values;
 Text(effect.c_str(),x+166,top-44,w-298,.60f);
 if(!completed&&lv<5&&!working)for(int m=0;m<2;++m)DrawUpgradeMaterialCost(CastleUpgradeMaterial(c,part,lv,m),x+136+m*123,top-76,116,24);
 if(completed)Text(u8"업그레이드 완료",x+136,top-84,w-152,.62f,0xB0E787);
 else if(lv<5||working)TimeRow(x+136,top-108,w-154,room<0?CastleConstruction::Turret:CastleConstruction::Room,c,lv,working);
 else Text(u8"최대 단계 · 강화 완료",x+136,top-84,w-152,.62f);
 UiAction::Button action;action.content=UiAction::IconText;action.primary.image=ICON_GOLD;action.resource=UiAction::GoldResource;action.amount=damaged?CastleRepair::price(robin.castleRepair,part,lv):price;
 action.title=damaged?u8"수리":working?u8"공사 중":lv>=5?u8"완료":u8"업그레이드";action.command=command;action.fill=0x76BC2B;
 action.enabled=c==robin.castle&&!SaveConflict()&&(damaged||(!CastleConstructionBusy()&&lv<5&&robin.gold>=action.amount&&CastleUpgradeMaterialsReady(c,part,lv)));
 if(completed&&!damaged){action.content=UiAction::Text;action.primary={};action.resource=UiAction::NoResource;action.amount=-1;action.title=u8"업그레이드";action.text=u8"완료";}
 if(!castleModal)DrawUiActionButton(x+w-166,top-44,136,44,action);
}
static void OverviewStats(int x,int top,int w){
 DrawRenewalPanel(x,top,w,44,0x14222C,0x536570);
 const int icons[]={ITEM_BATTLE_ICON,ICON_SHIELD,ICON_HEART};const char* names[]={u8"공격",u8"방어",u8"체력"};const int order[]={0,2,1};
 for(int n=0;n<3;++n){const int at=x+n*w/3;SmallIcon(icons[n],at+10,top-8,28);char label[64];snprintf(label,sizeof(label),u8"%s +%d%%",names[n],CastleTeamBonus(order[n]));Text(label,at+44,top-13,w/3-50,.63f);}
}
static void ComparisonPopup(){
 const int c=castleUpgradeCastle;const bool repair=castleModal==5,actual=castleModal==4||(repair&&castleUpgradePart<CastleRepair::Turret),upgrade=castleModal==2||actual||repair;
 const int room=repair?(castleUpgradePart==CastleRepair::Turret?-1:castleUpgradePart):actual?castleUpgradePart:castleUpgradeIsRoom?castleUpgradePart:-1,lv=castleUpgradeLevel;
 const auto dialog=RetroUi::Dialog(DX,DY);const bool centered=AdaptiveUi::centeredMenu();
 const int w=centered?dialog.w:Min(DX-24,608),h=centered?dialog.h:Min(DY-32,720),x=(DX-w)/2,top=(DY+h)/2,bottom=top-h;
 ResetRectPoint();ScreenDarken(SCREENDARKEN);DrawUiPopupFrame(x,top,w,h);
 CastleLabel(repair?u8"파츠 수리":upgrade?u8"시설 업그레이드":u8"성 증축",DX/2,top-18,w-96,.95f);
 const auto close=RetroUi::Close({x,top,w,h},DX);DrawUiPopupClose(close.x,close.top,close.w);SetRectPoint(close.x,close.top,close.w,close.h,TOUCH_FUNC_CASTLE_NEW_CANCEL);
 if(upgrade){
  CastleLabel(Name(c,room),DX/2,top-58,w-48,.8f);
  const int cw=(w-76)/2,next=repair?lv:Min(5,lv+1);
  char label[80];snprintf(label,sizeof(label),u8"현재 · Lv.%d",CastleRoomGrowth::DisplayLevel(lv));CastleLabel(label,x+24+cw/2,top-96,cw,.68f);
  snprintf(label,sizeof(label),repair?u8"수리 후 · Lv.%d":u8"업그레이드 후 · Lv.%d",CastleRoomGrowth::DisplayLevel(next));CastleLabel(label,x+w-24-cw/2,top-96,cw,.68f);
  PartArt(c,room,lv,x+24,top-132,cw,160);PartArt(c,room,next,x+w-24-cw,top-132,cw,160);CastleLabel("→",DX/2,top-198,28,.9f);
  CastleLabel(room<0?u8"성 포탑이 주는 피해를 높여줍니다.":CastleRoomGrowth::Description(CastleRoomGrowth::Room(c,room).effect),DX/2,top-300,w-48,.62f);
  SmallIcon(EffectIcon(c,room),x+28,top-340,30);const std::string effect=Effect(c,room,lv)+" → "+Effect(c,room,next);Text(effect.c_str(),x+68,top-346,w-96,.73f);
  if(!repair)for(int m=0;m<2;++m)DrawUpgradeMaterialCost(CastleUpgradeMaterial(c,Part(room),lv,m),x+24+m*(w-48)/2,bottom+232,(w-60)/2,36);
  if(!repair)TimeRow(x+28,bottom+174,w-56,room<0?CastleConstruction::Turret:CastleConstruction::Room,c,lv,false);
  else{SmallIcon(ICON_EVENT_CLOCK,x+28,bottom+174,22);const std::string time=std::string(u8"수리 시간 ")+Duration(CastleRepair::seconds(robin.castleRepair,castleUpgradePart,lv));Text(time.c_str(),x+56,bottom+172,w-84,.65f);}
 }else{
  const int next=Min(CastleMenuModel::VisualCount-1,robin.castle+1);CastleLabel(PortraitCastleArt::Names[next],DX/2,top-60,w-48,.85f);
  MergeRouletteOriginalPreview(next,x+36,top-102,w-72,Max(100,h-370));TimeRow(x+28,bottom+220,w-56,CastleConstruction::Expansion,robin.castle,0,false);
  if(!CastleMenuModel::Unlocked(robin.castleProgress,next))Text(u8"모든 방·포탑 Lv.6 달성 후 증축 가능합니다.",x+28,bottom+177,w-56,.65f,0xE4B16B);
  else if(!CastleRepair::healthy(robin.castleRepair))Text(u8"손상된 파츠를 먼저 수리해 주세요.",x+28,bottom+177,w-56,.65f,0xE4B16B);
  CrewChestUnlock::migrate(robin.crewChestUnlock);
  int added=0;for(int crew=0;crew<64;++crew)if(CrewChestUnlock::RequiredCastle[crew]==next)++added;
  char unlocks[128];if(robin.crewChestUnlock.legacyCatalog)snprintf(unlocks,sizeof(unlocks),u8"기존 동료의 상자 등장 범위 유지");
  else snprintf(unlocks,sizeof(unlocks),u8"동료 %d종 해금 · 해당 히어로 획득 필요",added);
  Text(unlocks,x+28,bottom+142,w-56,.65f,0xB0E787);
 }
 const bool enough=!SaveConflict()&&robin.gold>=castleUpgradePrice&&(repair?!CastleRepairBusy():!CastleConstructionBusy()&&(upgrade?CastleUpgradeMaterialsReady(c,Part(room),lv):CastleMenuModel::Unlocked(robin.castleProgress,robin.castle+1)&&CastleRepair::healthy(robin.castleRepair)));
 UiAction::Button confirm;confirm.content=UiAction::IconText;confirm.primary.image=ICON_GOLD;confirm.resource=UiAction::GoldResource;confirm.amount=castleUpgradePrice;
 confirm.title=repair?u8"수리 시작":upgrade?u8"업그레이드 시작":u8"성 증축";confirm.fill=0x76BC2B;confirm.command=TOUCH_FUNC_CASTLE_NEW_CONFIRM;confirm.enabled=enough;DrawUiActionButton(x+24,bottom+88,w-48,52,confirm);
}
}
bool CastleMenuCompletionSurface(){return curMenu==MENU_CASTLE&&popUpCnt==1&&castleModal==0&&!AdaptiveUi::popupAnimating();}
void CastleMenuNewDraw(){
 if(CastleMenuCompletionSurface()&&CastleConstructionMenuPresentationDraw())return;
 using namespace CastleFinal;panelDrawSlot=0;CastleProgressEnsure();const int c=castleBrowse;
 const bool owned=CastleMenuModel::Owned(robin.castleProgress,c);const int body=BodyTop(),bottom=BodyBottom(),x=AdaptiveUi::menuLeft()+16,w=AdaptiveUi::menuWidth()-48;
 scT[MENU_CASTLE]=ScrollMax();scY[MENU_CASTLE]=Min(scT[MENU_CASTLE],Max(0,scY[MENU_CASTLE]));int y=body+scY[MENU_CASTLE];
 ResetRectPoint();SetAlpha(ALPHA_MAX);Panel(0,HeaderTop(),DX,HeaderTop(),0x14212B,0x536570);SetSectionClip(x-4,body,w+24,body-bottom,false);
 if(AdaptiveUi::splitControls()){
  const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2;UnSectionClip(false);
  {AdaptiveUi::WorldScope preview(DY*.28f,(float)DY);
   MergeRouletteCastleUpgradePreview(c,20,DY-80,DX-40,(int)(DY*.72f)-80);}
  clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;
 }else MergeRouletteCastleUpgradePreview(c,x+4,y-44,w-8,216);
 if(robin.castle+1<CastleMenuModel::VisualCount&&!castleModal){UiAction::Button expansion;expansion.text=u8"성 증축";expansion.primary.image=ICON_HAMMER;expansion.content=UiAction::IconText;expansion.command=TOUCH_FUNC_CASTLE_NEW_SELECT;expansion.fill=0xF0BF24;expansion.enabled=!CastleConstructionBusy();DrawUiActionButton(x+w-144,y-8,140,40,expansion);}
 OverviewStats(x,y-(AdaptiveUi::splitControls()?68:270),w);y-=PreviewHeight()+12;
 if(owned){
  Text(u8"시설 업그레이드",x+4,y,w-8,.8f);y-=34;FacilityRow(c,-1,x,y,w);y-=154;
  for(int room=0;room<CastleRoomGrowth::Count(c);++room){FacilityRow(c,room,x,y,w);y-=154;}
 }
 if(scT[MENU_CASTLE]>0){const int track=body-bottom,thumb=Max(36,track*track/ContentHeight());MemRect(AdaptiveUi::menuRight()-20,body,4,track,0x253640);MemRect(AdaptiveUi::menuRight()-20,body-scY[MENU_CASTLE]*(track-thumb)/scT[MENU_CASTLE],4,thumb,0x819CA8);}
 UnSectionClip(false);MenuUi::header("",0,HeaderTop(),DX,0);CastleLabel(PortraitCastleArt::Names[c],(DX-20)/2,HeaderTop()-15,AdaptiveUi::menuWidth()-236,.85f);
 DrawMenuBackButton(12,HeaderTop()-4,TOUCH_FUNC_POPUP_CLOSE);Button("<",AdaptiveUi::menuRight()-120,HeaderTop()-3,52,48,TOUCH_FUNC_CASTLE_NEW_PREV,c>robin.castle);Button(">",AdaptiveUi::menuRight()-62,HeaderTop()-3,52,48,TOUCH_FUNC_CASTLE_NEW_NEXT,c==robin.castle&&c+1<CastleMenuModel::VisualCount);
 if(castleModal)ComparisonPopup();CastleMenuToast(1.f);
}

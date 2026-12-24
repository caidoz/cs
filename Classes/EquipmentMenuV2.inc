// Equipment view uses the existing inventory IDs and detail/equip handlers.
#include "HeroFragmentPacing.h"
#include "HeroFragmentGrowth.h"
#include "ProgressionEconomy.h"
namespace EquipmentV2 {
// Compact summaries share the native stat symbols; detailed explanations keep names.
static void StatValue(int icon,const std::string& value,int x,int top,int w,int h,int color=0xFFFFFF,float zoom=1.f){
 const int side=Min(h-4,32),gap=8;
 DrawIcon(icon,x+4,top-(h-side)/2,side/(float)ITEMICONSIZE,false,false,false,true);
 GameLocalization::RawScope raw;
 DrawUiTextBox(value.c_str(),x+side+gap,top,w-side-gap-4,h,color,zoom);
}
static int heroOffset=0;static long long storyFocusId=0;
static int guideHero=-1;
static HeroGrowthStatsQuote growthQuote;
static int quoteHero=-1,quoteLevel=-1,quoteRevision=-1;
constexpr int HeroGuideClose=1900001100;
constexpr int HeroGrowthOpen=1900001110,HeroGrowthUpgrade=1900001120,HeroGrowthTarget=1900001121;
static bool mergeOpen=false;
static EquipmentMergePlan mergePlan;
static int mergeScroll=0,mergeLimit=0;
static bool mergeChanged=false;
static int Bottom(){return drawHandle==MD_LOBBY?MergeRouletteBottomNavHeight()+10:16;}
static int Top(){return DY-std::max(AdaptiveUi::portraitTopInset(DX,DY),GNBHEIGHT-GNB_INIT_HEIGHT)-LOBBY_BAR_H-6;}
static int HeroHeaderHeight(){return AdaptiveUi::enabled()?std::max(58,(int)std::ceil(AdaptiveUi::minimumTouch())+12):58;}
static bool Compact(){return !AdaptiveUi::enabled()&&DY<DX*1.7f;}
static int HeroStripHeight(){return AdaptiveUi::enabled()?std::max(132,100+(int)std::ceil(AdaptiveUi::minimumTouch())):Compact()?100:132;}
static int PreviewHeight(){return HeroStripHeight()+(Compact()?208:304);}
static int ListTop(){return Top()-PreviewHeight()-124;}
static int HeroY(){return Top()-58;}
static int DisplayCastle(){const int preview=LobbyCastleDebugCastle();return Max(0,Min(9,preview>=0?preview:(int)robin.castle));}
static int HeroWidth(){return HeroStripHeight()*104/144;}
static int HeroMax(int count){return Max(0,count*(HeroWidth()+10)-10-(AdaptiveUi::menuWidth()-48));}
static int OwnedIndex(const ITEM& it){
 if(it.id)for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type==it.type&&robin.inven[n].id==it.id)return n;
 return GetInvenIdx(it.type,it.detail,it.grade);
}
//---- 깨운 히어로만 센다 ----
//
//띠는 원래 TOTALCHAR 를 도는 스크롤 리스트였다. 늘어나는 것은 막지
//않았는데, 못 깨운 히어로까지 빈 자리로 세어 띠가 허공까지 밀렸다.
static int HeroShownCnt(){return TOTALCHAR;}

//이름은 표에서 받는다. 여기 배열로 적어 두면 히어로가 늘 때마다
//같이 늘려야 하고, 안 늘리면 네 번째가 "부메랑헌터" 로 나온다(Min(2,h)).
static const char* HeroName(int h){
 if(h>=0&&h<3)return HeroDisplayName(h);
 return textId[TEXT_MONSTERNAME_START+Max(0,Min(TOTALCHAR-1,h))];
}

static void HeroStrip(){
 SetSectionClip(AdaptiveUi::menuLeft()+24,HeroY(),AdaptiveUi::menuWidth()-48,HeroStripHeight(),false);
 heroOffset=Min(HeroMax(HeroShownCnt()),Max(0,heroOffset));
 int shown=0;
 const int stripWidth=Min(AdaptiveUi::menuWidth()-48,HeroShownCnt()*(HeroWidth()+10)-10);
 for(int h=0;h<TOTALCHAR;++h){
  //안 깨운 히어로는 자리를 안 차지한다. 상점의 줄 고르기와 같은 규칙이다.
  const bool unlocked=IsGetHero(h);
  const int x=AdaptiveUi::menuLeft()+(AdaptiveUi::menuWidth()-stripWidth)/2+shown*(HeroWidth()+10)-heroOffset;
  ++shown;
  const int oldGray=grayScale;grayScale=unlocked?0:32;
  DrawHeroFragmentRewardCard(h,HeroFragmentCount(h),x,HeroY(),HeroWidth(),HeroStripHeight(),true,false);
  grayScale=oldGray;
  if(h==curHero)MemRectFrame(x-2,HeroY()+2,HeroWidth()+4,HeroStripHeight()+4,0xFFE096);
  SetFontColor(0xFFFFFF);FittedTextStrSolid(HeroName(h),x+HeroWidth()/2,HeroY()-HeroStripHeight()+54,HeroWidth()-8,20,UiTextSizeZoom(PixelTextStyle::Small),CENTER,false);
  if(!unlocked){
   DrawUnitCardProgress(x+6,HeroY()-HeroStripHeight()+29,HeroWidth()-12,23,HeroFragmentCount(h),HeroFragmentRequired(h));
  }
  if(menuDepth==0)SetRectPoint(x,HeroY(),HeroWidth(),HeroStripHeight()-4,TOUCH_FUNC_SELECT_HERO+h);
  if(unlocked&&menuDepth==0){
   const auto level=std::string("Lv.")+std::to_string(HeroGrowthLevel(h));
   UiAction::Button upgrade;upgrade.surface=UiAction::Secondary;upgrade.text="";upgrade.command=HeroGrowthOpen+h;
   upgrade.sizeRole=UiAction::MenuActionSize;
   DrawUiActionButton(x+4,HeroY()-HeroStripHeight()+31,HeroWidth()-8,AdaptiveUi::enabled()?(int)std::ceil(AdaptiveUi::minimumTouch()):28,upgrade);
   DrawUiOutlinedText(level.c_str(),x+4,HeroY()-4,HeroWidth()-8,18,12);
   DrawUnitCardProgress(x+8,HeroY()-HeroStripHeight()+27,HeroWidth()-16,20,HeroGrowthAvailableFragments(h),HeroFragmentGrowth::fragments(HeroGrowthLevel(h)));
  }
  DrawUiRedDot(x+HeroWidth()-9,HeroY()-9,unlocked&&UiHeroHasAttention(h));
 }
 UnSectionClip(false);
}

static void HeroGuide(){
 if(guideHero<0||guideHero>2)return;
 const float s=DX/640.f;const auto r=RetroUi::Dialog(DX,DY);const auto close=RetroUi::Close(r,DX);
 ResetRectPoint();ScreenDarken(SCREENDARKEN);DrawUiPopupFrame(r.x,r.top,r.w,r.h);
 SetFontColor(COLOR_WHITE);FittedTextStrSolid(HeroDisplayName(guideHero),DX/2,r.top-28*s,r.w-96*s,40*s,UiTextSizeZoom(PixelTextStyle::Large)*s,CENTER);
 if(IsGetHero(guideHero)){
  const int level=HeroGrowthLevel(guideHero),available=HeroGrowthAvailableFragments(guideHero);
  const bool maximum=level>=HeroFragmentGrowth::MaxLevel;char line[192];const int needed=HeroFragmentGrowth::fragments(level);
  if(quoteHero!=guideHero||quoteLevel!=level||quoteRevision!=gNetRevision){QuoteHeroGrowthStats(guideHero,&growthQuote);quoteHero=guideHero;quoteLevel=level;quoteRevision=gNetRevision;}
  const auto text=[&](const std::string& value,int x,int y,int width,PixelTextStyle::Size role=PixelTextStyle::Small,int color=COLOR_WHITE){SetFontColor(color);FittedTextStrSolid(value.c_str(),x,y,width,32*s,UiTextSizeZoom(role)*s,LEFT,false);};
  DrawRenewalPanel(r.x+24*s,r.top-80*s,144*s,144*s,0x122633,0x536B7A);
  OBJECT portrait=ao[PLAYER];portrait.type=portrait.cmf=guideHero;for(int e=0;e<TOTALEQUIP;++e){portrait.equip[e]=robin.charData[guideHero].equip[e];portrait.equipImg[e]=portrait.equip[e].type==EMPTY?0:portrait.equip[e].detail+1;}
  if(cmfLoaded[guideHero]!=guideHero)CmfRead(guideHero,guideHero);DrawPlayer(&portrait,0,r.x+96*s,r.top-210*s,RIGHT,1.75f*s,false,false,true);
  snprintf(line,sizeof(line),maximum?u8"히어로 Lv.%d · 최고":u8"히어로 Lv.%d → Lv.%d",level,level+1);text(line,r.x+192*s,r.top-94*s,r.w-216*s,PixelTextStyle::Large);
  text(maximum?u8"모든 강화를 완료했습니다":u8"조각과 골드로 레벨을 올립니다",r.x+192*s,r.top-144*s,r.w-216*s);
  const auto row=[&](int top,int image,const char* title,long long current,long long next){
   DrawRenewalPanel(r.x+24*s,top,r.w-48*s,48*s,0x14232D,0x435968);DrawIcon(image,r.x+36*s,top-10*s,28*s/ITEMICONSIZE,false,false,false,true);
   text(title,r.x+76*s,top-10*s,132*s);text(UiAction::Sizing::amount(current),r.x+216*s,top-10*s,132*s);
   text(maximum?"":"→",r.x+352*s,top-10*s,28*s);text(maximum?u8"최고":UiAction::Sizing::amount(next),r.x+392*s,top-10*s,r.w-424*s,PixelTextStyle::Medium);
  };
  row(r.top-244*s,ICON_EVENT_SWORD,u8"공격력",growthQuote.attack,growthQuote.nextAttack);
  row(r.top-300*s,ICON_EVENT_HEART,u8"최대 체력",growthQuote.health,growthQuote.nextHealth);
  const int costTop=r.top-364*s,cw=(r.w-56*s)/2;
  if(!maximum){
   DrawRenewalPanel(r.x+24*s,costTop,cw,96*s,0x14232D,available>=needed?0x536B7A:0x9E5555);
   DrawHeroFragmentRewardCard(guideHero,needed,r.x+32*s,costTop-16*s,64*s,64*s,false,false);
   text(u8"보유 조각",r.x+108*s,costTop-6*s,cw-96*s);text(UiAction::Sizing::amount(available),r.x+108*s,costTop-34*s,cw-96*s,PixelTextStyle::Medium);
   text(u8"필요 "+std::to_string(needed)+u8"개",r.x+108*s,costTop-64*s,cw-96*s);
   const int right=r.x+32*s+cw;DrawRenewalPanel(right,costTop,cw,96*s,0x14232D,robin.gold>=HeroFragmentGrowth::gold(level)?0x536B7A:0x9E5555);
   DrawUiCurrencyIcon(UiAction::GoldResource,right+12*s,costTop-28*s,42*s);
   text(u8"보유 골드",right+68*s,costTop-6*s,cw-80*s);text(UiAction::Sizing::amount(robin.gold),right+68*s,costTop-34*s,cw-80*s,PixelTextStyle::Medium);
   text(u8"필요 "+UiAction::Sizing::amount(HeroFragmentGrowth::gold(level)),right+68*s,costTop-64*s,cw-80*s);
  }else{DrawRenewalPanel(r.x+24*s,costTop,r.w-48*s,96*s,0x17352B,0x5E9E7B);text(u8"최고 레벨에 도달했습니다",r.x+40*s,costTop-16*s,r.w-80*s);text(u8"조각과 골드를 더 소비하지 않습니다",r.x+40*s,costTop-52*s,r.w-80*s);}
  text(u8"해금용 100개는 강화에 쓰지 않습니다",r.x+32*s,r.top-468*s,r.w-64*s);
  text(u8"조각 획득: 무료 상자 · 출석 · 지역 완주",r.x+32*s,r.top-504*s,r.w-64*s);
  UiAction::Button target;target.surface=UiAction::Secondary;target.command=HeroGrowthTarget;
  const bool acquiring=HeroFragmentPacing::target(HeroFragmentCount(DIANA),HeroFragmentCount(MAXX))>=0;
  target.text=maximum?u8"최고 레벨 달성":acquiring?u8"미합류 히어로 조각 우선":robin.progression[Progression::HeroTrainingTarget]==guideHero?u8"조각 우선 획득 중":u8"이 히어로 조각 모으기";
  target.enabled=!maximum&&!acquiring;
  if(!maximum)DrawUiActionButton(r.x+24*s,r.top-r.h+142*s,r.w-48*s,44*s,target);
  UiAction::Button upgrade;upgrade.text=maximum?u8"최고 레벨":available<needed?u8"조각 부족":robin.gold<HeroFragmentGrowth::gold(level)?u8"골드 부족":u8"레벨 올리기";
  upgrade.command=HeroGrowthUpgrade;upgrade.enabled=CanUpgradeHero(guideHero);upgrade.fill=0x76BC2B;
  DrawUiActionButton(r.x+24*s,r.top-r.h+82*s,r.w-48*s,52*s,upgrade);
  UiAction::Button closeButton;closeButton.surface=UiAction::PopupClose;closeButton.command=HeroGuideClose;DrawUiActionButton(close.x,close.top,close.w,close.h,closeButton);gTouchRectLocked=true;return;
 }
 const auto amount=std::to_string(HeroFragmentCount(guideHero))+" / "+std::to_string(HeroFragmentRequired(guideHero));
 FittedTextStrSolid((u8"해금 조각  "+amount).c_str(),DX/2,r.top-86*s,r.w-64*s,36*s,UiTextSizeZoom(PixelTextStyle::Medium)*s,CENTER);
 FittedTextStrSolid(u8"100개를 모으면 합류 · 이후 조각으로 강화",DX/2,r.top-135*s,r.w-64*s,32*s,UiTextSizeZoom(PixelTextStyle::Small)*s,CENTER);
 const char* names[]={u8"매일 무료 상자",u8"30일 출석",u8"일반 지역 완주"};
 char daily[160],regional[240];std::snprintf(daily,sizeof(daily),u8"매일 1회 · 조각 %d개",HeroFragmentPacing::dailyChest(guideHero));std::snprintf(regional,sizeof(regional),u8"15전투와 마지막 보스 클리어 · %d개 · 하루 3회",HeroFragmentPacing::regionClear(guideHero));
 const char* details[]={daily,u8"7·14·21·28일 5개 / 마지막 날은 10개",regional};
 for(int i=0;i<3;++i){const int top=r.top-(200+i*104)*s;
  DrawRenewalPanel(r.x+24*s,top,r.w-48*s,88*s,0x14232D,0x53636D);
  FittedTextStrSolid(names[i],DX/2,top-12*s,r.w-80*s,32*s,UiTextSizeZoom(PixelTextStyle::Medium)*s,CENTER);
  FittedTextStrSolid(details[i],DX/2,top-48*s,r.w-80*s,32*s,UiTextSizeZoom(PixelTextStyle::Small)*s,CENTER);
 }
 FittedTextStrSolid(u8"거너 합류 후 부메랑헌터 조각 지급",DX/2,r.top-r.h+88*s,r.w-64*s,32*s,UiTextSizeZoom(PixelTextStyle::Small)*s,CENTER);
 UiAction::Button x;x.surface=UiAction::PopupClose;x.command=HeroGuideClose;DrawUiActionButton(close.x,close.top,close.w,close.h,x);gTouchRectLocked=true;
}
}

#include "EquipmentMergeModal.inc"
void EquipmentMenuFocusItem(long long id){EquipmentV2::storyFocusId=id;}
void EquipmentMenuHeroGuideOpen(int hero){if(hero>=1&&hero<=2&&!IsGetHero(hero)){EquipmentV2::guideHero=hero;Funnel::Mark(Funnel::HeroSource);Funnel::Mark(hero==DIANA?Funnel::GunnerSource:Funnel::HunterSource);}}
int EquipmentMenuV2VisibleCastle(){return EquipmentV2::DisplayCastle();}
bool EquipmentMenuV2MergeCommand(int cmd){
 using namespace EquipmentV2;
 if(curMenu!=MENU_COLLECTIONS||menuDepth!=0||IsTutorialPlaying())return false;
 if(cmd>=HeroGrowthOpen&&cmd<HeroGrowthOpen+3){guideHero=cmd-HeroGrowthOpen;quoteHero=-1;return true;}
 if(cmd==TOUCH_FUNC_EQUIPTAB_MERGE){mergePlan=BuildEquipmentMergePlan();mergeScroll=0;mergeChanged=false;mergeOpen=true;return true;}
 if(!mergeOpen)return false;
 if(cmd==1900000300){mergeOpen=false;return true;}
 if(cmd==1900000301){
  const auto fresh=BuildEquipmentMergePlan();
  if(fresh.fingerprint!=mergePlan.fingerprint){mergePlan=fresh;mergeScroll=0;mergeChanged=true;return true;}
  if(fresh.ready&&!(NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT)){mergeOpen=false;const int count=MergeItems(true);UiAttentionInvalidate();if(count>0)LightHaptic();PlayMusic(count>0?M_CARDSPLIT:M_ERROR);}return true;
 }return true;
}

bool EquipmentMenuV2Drag(int startX,int startY,int x,int y,int previousX,int previousY)
{
 if(drawHandle==MD_ALERT)return false;
 if(curMenu!=MENU_COLLECTIONS || menuDepth!=0 || IsTutorialPlaying()) return false;
 if(EquipmentV2::mergeOpen){const auto list=EquipmentV2::MergeList();if(startX>=list.x&&startX<=list.x+list.w&&startY<=list.top&&startY>=list.top-list.h){EquipmentV2::mergeScroll=Max(0,Min(EquipmentV2::mergeLimit,EquipmentV2::mergeScroll+previousY-y));scDir=SCROLL_VERTICAL;scAccelY=0;}return true;}
 if(gTouchRectLocked)return false;
 if(curEquipTab==EQUIPTAB_CODEX)return false; // Keep the codex's own filters and scrolling.
 if(Abs(startX-x)<8 && Abs(startY-y)<8 && scDir==SCROLL_NOTHING) return true;
 if(startY<=EquipmentV2::HeroY() && startY>=EquipmentV2::HeroY()-EquipmentV2::HeroStripHeight()){
  EquipmentV2::heroOffset=Min(EquipmentV2::HeroMax(EquipmentV2::HeroShownCnt()),Max(0,EquipmentV2::heroOffset+previousX-x));
  scDir=SCROLL_HORIZONTAL; scAccelY=0;
 } else if(startY<=(curEquipTab==EQUIPTAB_STAT?EquipmentV2::Top()-344:EquipmentV2::ListTop()) && startY>=EquipmentV2::Bottom()){
  const int target=curEquipTab==EQUIPTAB_CREW?MENU_CREW:MENU_COLLECTIONS;
  scY[target]=Min(Max(0,scT[target]),Max(0,scY[target]+previousY-y));
  scDir=SCROLL_VERTICAL; scAccelY=0;
 } else { scDir=SCROLL_HORIZONTAL; }
 isTouchKey=TOUCH_DRAG;
 return true;
}

bool EquipmentMenuV2Touch(int phase,int id,float x,float y){
 static int finger=-1,command=0;static float downX=0,downY=0,lastX=0,lastY=0;static bool dragged=false;
 if(EquipmentV2::guideHero>=0){
  if(curMenu!=MENU_COLLECTIONS){EquipmentV2::guideHero=-1;finger=-1;return false;}
  if(phase==0){finger=id;command=GetTouchFunc(x,y);downX=x;downY=y;dragged=false;}
  if(finger==id){if(std::abs(x-downX)>=8||std::abs(y-downY)>=8)dragged=true;
   if(phase==2||phase==3){if(phase==2&&!dragged&&GetTouchFunc(x,y)==command){if(command==EquipmentV2::HeroGuideClose)EquipmentV2::guideHero=-1;else if(command==EquipmentV2::HeroGrowthUpgrade)UpgradeHeroFragments(EquipmentV2::guideHero);else if(command==EquipmentV2::HeroGrowthTarget)SetHeroFragmentTrainingTarget(EquipmentV2::guideHero);}finger=-1;}}
  return true;
 }
 const bool visible=drawHandle!=MD_ALERT&&curMenu==MENU_COLLECTIONS&&menuDepth==0&&popUpCnt&&popUp[popUpCnt-1].type==POPUPTYPE_COLLECTIONS&&curEquipTab!=EQUIPTAB_CODEX&&!IsTutorialPlaying();
 if(!visible){finger=-1;return false;}
 if(phase==0){if(finger>=0)return true;finger=id;downX=lastX=x;downY=lastY=y;dragged=false;command=GetTouchFunc(x,y);scDir=SCROLL_NOTHING;scAccelY=0;return true;}
 if(id!=finger)return false;
 if(Abs((int)(x-downX))>=8||Abs((int)(y-downY))>=8)dragged=true;
 if(phase==1){if(dragged)EquipmentMenuV2Drag(downX,downY,x,y,lastX,lastY);lastX=x;lastY=y;return true;}
 finger=-1;
 if(phase==2&&!dragged&&command&&GetTouchFunc(x,y)==command){
  // This handler consumes the release, so Core cannot dispatch its queued key.
  // Execute it here once before clearing the input flags; drags never dispatch.
  systemKey=0;startTouchCheck=true;ExecTouchFunc(x,y);startTouchCheck=false;
  if(systemKey)PlayKey(PLAYER);
  systemKey=0;
 }
 is_key_pressed=is_touchkey_pressed=is_key_released=false;is_press_finished=is_release_finished=true;scDir=SCROLL_NOTHING;return true;
}

static void EquipmentMenuV2Draw()
{
 using namespace EquipmentV2;
 const int top=Top(), preview=PreviewHeight(), listTop=ListTop();
 OBJECT* hero=&ao[PLAYER];
 //칸(equip)과 몸(equipImg)·능력치(ps)는 한 물건에서 나와야 한다. 어딘가에서 equip 만 바꾸고
 //RefreshStat 을 안 불렀으면 여기서 맞춘다 - 칸은 비었는데 투구를 쓰고 있거나, 검을 들고도
 //공격 0 으로 보이는 것이 그 흔적이다.
 {
  bool stale=false;
  for(int i=0;i<TOTALEQUIP&&!stale;++i){
   const ITEM& it=hero->equip[i];
   const bool worn=it.type!=EMPTY && it.type>=0 && it.type<=ITEM_RING && itemEquipSlot[it.type]==i && EquipCheck(hero,const_cast<ITEM*>(&it));
   const unsigned char expected=worn?(unsigned char)(it.detail+1):0;
   stale=hero->equipImg[i]!=expected;
  }
  if(!stale && hero->equip[EQUIP_WEAPON].type!=EMPTY && EquipCheck(hero,&hero->equip[EQUIP_WEAPON]) && hero->ps[PS_DMG]<=0) stale=true;
  if(stale) RefreshStat(hero);
 }
 MemRect(0,top,DX,top,MenuUi::Canvas);
 SetFontColor(COLOR_WHITE);
 MenuUi::header(u8"장비",0,top,DX);
 MenuUi::action(u8"히어로 강화",DX-170,top-7,154,44,HeroGrowthOpen+curHero,RaisedButton::Blue,IsGetHero(curHero));
 HeroStrip();
 const int stripExtra=HeroStripHeight()-76;
 const int bodyTop=top-140-stripExtra, slot=Compact()?48:72, center=DX/2;
 MenuUi::artwork("res/menu-collection-stage-v2.png",12,bodyTop,DX-24,preview-114-stripExtra);
 // The circular fitting platform is part of the room painting. Keep the feet
 // at its top surface when a short viewport crops the 2:1 illustration.
 const int roomH=preview-114-stripExtra;
 const float roomScale=Max((DX-24)/2.f,(float)roomH);
 const int heroFeet=bodyTop-(int)(.76f*roomH);
 // DrawPlayer resolves the selected hero's actual equipped costume parts.
 DrawPlayer(hero,std::max(0,GetHeroNeutralMotion(hero->cmf,frame)),center,heroFeet,RIGHT,Min(1.9f,roomH*1.9f/266.f),false,false,true);
 for(int i=0;i<EQUIP_NECK;++i){
  int sx=i<3?60:DX-60-slot, sy=bodyTop-4-(i%3)*Max(slot+4,(roomH-slot-64)/2);
  const ITEM& it=hero->equip[i];
  const bool valid=it.type>=0 && it.type<=ITEM_RING && itemEquipSlot[it.type]==i && EquipCheck(hero,const_cast<ITEM*>(&it));
  const int border=valid?InvenCardBorderColor(it):menuX==i?0xEDBB58:0x43859B;
  if(valid)DrawQuietCardFrame(sx,sy,slot,slot,it.grade+1,menuX==i,it.type);
  else {MemRect(sx,sy,slot,slot,0x101923);MemRectFrame(sx,sy,slot,slot,0x556473);}
  if(valid){
   float z=EquipmentCardPresentation::artworkSide((float)slot)/ITEMICONSIZE;
   DrawIcon(GetItemIcon(it.type,it.detail,it.grade),sx+slot/2-ITEMICONSIZE*z/2,sy-slot/2+ITEMICONSIZE*z/2,z,false,false,false,true);
   DrawEquipmentEnhancementBadge(it.cooldown,sx+3,sy-slot+25,.85f);
  }
  const int idx=valid?OwnedIndex(it):-1;
  DrawUiRedDot(sx+slot-9,sy-9,idx>=0&&UiItemHasAttention(idx));
  if(menuDepth==0){
   SetRectPoint(sx,sy,slot,slot,idx>=0?TOUCH_FUNC_ITEMDETAIL+idx:(i<EQUIP_NECK?TOUCH_FUNC_MENUX_1+i:TOUCH_FUNC_EQUIPMENT_V2_CATEGORY+i));
  }
  if(GetTutorialEquipSlotTouchFunc()==TOUCH_FUNC_MENUX_1+i){
   DrawHand(sx,sy,robin.playtime/MOTIONDIV,1.5f);
   SetSpotlight(sx+slot/2,sy-slot/2,slot*0.6f,slot,0.25f);
  }
 }
 DrawMenuReferencePanel(AdaptiveUi::menuLeft()+24,top-preview+6,AdaptiveUi::menuWidth()-48,116,1,0x123D43,0xF1C47E);
 char line[180];
 SetFontColor(0xF2CA64);
 StatValue(ICON_EVENT_2SWORD,std::string(GameLocalization::text(u8"전투력"))+" "+std::to_string(GetCombatPower(hero)),center-144,top-preview,288,32,0xF2CA64,.85f);
 SetFontColor(0xBCD6DF);
 //방어 = 합성 전투의 방어막 통(체력과 같은 크기). 옛 PS_ARMOR 는 힘×3+민첩이라 체력 60 에 880 이 찍혔다.
 const int statLeft=AdaptiveUi::menuLeft()+36,statWidth=(AdaptiveUi::menuWidth()-72)/3;
 StatValue(ICON_EVENT_SWORD,std::string(GameLocalization::text(u8"공격력"))+" "+std::to_string(hero->ps[PS_DMG]),statLeft,top-preview-34,statWidth,30,0xBCD6DF,.72f);
 StatValue(ICON_SHIELD,std::string(GameLocalization::text(u8"방어막"))+" "+std::to_string(MergeRouletteHeroShield(hero)),statLeft+statWidth,top-preview-34,statWidth,30,0xBCD6DF,.72f);
 StatValue(ICON_EVENT_HEART,std::string(GameLocalization::text(u8"체력"))+" "+std::to_string(hero->ps[PS_HP]),statLeft+statWidth*2,top-preview-34,statWidth,30,0xBCD6DF,.72f);
 // Critical chance and bonus damage need distinct captions: their native art is shared with power.
 sprintf(line,"치명타 %lld%%   치명타 피해 +%lld%%",DEFAULTCRITICAL+hero->ps[PS_CRITICAL],hero->ps[PS_CRITDMG]);
 CenterTextStrSolid(line,center,top-preview-72,.90f);
 MenuButton(AdaptiveUi::menuLeft()+24,Bottom()+56,(AdaptiveUi::menuWidth()-60)/2,56,"일괄 합성 · 골드",BUTTON_COLOR_BLUE,true,TOUCH_FUNC_EQUIPTAB_MERGE,0.95f);
 MenuButton(DX/2+6,Bottom()+56,(AdaptiveUi::menuWidth()-60)/2,56,"판매",BUTTON_COLOR_BROWN,true,TOUCH_FUNC_EQUIPTAB_SELL,0.95f);
 std::vector<int> items(GetMaxInven());int count=0;
 for(int i=0;i<GetMaxInven();++i)
  if(robin.inven[i].type>=ITEM_SWORD && robin.inven[i].type<ITEM_NECK) items[count++]=i;
 for(int i=1;i<count;++i){
  int key=items[i],j=i-1;
  while(j>=0 && (robin.inven[items[j]].grade<robin.inven[key].grade ||
   (robin.inven[items[j]].grade==robin.inven[key].grade && robin.inven[items[j]].value<robin.inven[key].value))){items[j+1]=items[j];--j;}
  items[j+1]=key;
 }
 const int cols=6, gap=8, cell=(AdaptiveUi::menuWidth()-32-(cols-1)*gap)/cols, pitch=cell+gap,
  cardHeight=cell+22,rowPitch=cardHeight+10,listBottom=Bottom()+74,height=Max(1,listTop-listBottom);
 scT[MENU_COLLECTIONS]=Max(0,((count+cols-1)/cols)*rowPitch-height);
 if(storyFocusId){for(int i=0;i<count;++i)if(robin.inven[items[i]].id==storyFocusId){scY[MENU_COLLECTIONS]=(i/cols)*rowPitch;break;}storyFocusId=0;}
 scY[MENU_COLLECTIONS]=Min(scT[MENU_COLLECTIONS],Max(0,scY[MENU_COLLECTIONS]));
 SetSectionClip(AdaptiveUi::menuLeft()+16,listTop,AdaptiveUi::menuWidth()-32,height,false);
 for(int i=0;i<count;++i){
  int sx=AdaptiveUi::menuLeft()+16+(i%cols)*pitch,sy=listTop-(i/cols)*rowPitch+scY[MENU_COLLECTIONS];
  if(sy<listBottom || sy-cardHeight>listTop) continue;
  DrawInvenSlot(items[i],sx,sy,cell,cardHeight,1.3f);
  if(menuDepth==0) SetRectPoint(sx,Min(listTop,sy),cell,Min(sy, listTop)-Max(listBottom,sy-cardHeight),TOUCH_FUNC_ITEMDETAIL+items[i]);
  if(GetTutorialEquipCardTouchFunc()==TOUCH_FUNC_ITEMDETAIL+items[i]){
   DrawHand(sx,sy,robin.playtime/MOTIONDIV,1.5f);
   SetSpotlight(sx+cell/2,sy-cell/2,cell*0.6f,cell,0.25f);
  }
 }
 UnSectionClip(false);
 DrawScroll(AdaptiveUi::menuRight()-10,listTop,height,MENU_COLLECTIONS);
 if(count==0){SetFontColor(0x88AABB);CenterTextStrSolid("보유 장비가 없습니다",center,listTop-32,0.65f);}
 if(menuDepth==1){
  ResetRectPoint();ScreenDarken(SCREENDARKEN);EquipDetailDraw(&robin.inven[menuItem]);gTouchRectLocked=true;
  if(GetTutorialEquipButtonTouchFunc()){
   DrawHand(sEquipBtnX+sEquipBtnW/2,sEquipBtnY,robin.playtime/MOTIONDIV,1.5f);
   SetSpotlight(sEquipBtnX+sEquipBtnW/2,sEquipBtnY-sEquipBtnH/2,sEquipBtnH,sEquipBtnH*1.6f,0.25f);
  }
 }
 if(mergeOpen&&menuDepth==0){DrawMergeModal();gTouchRectLocked=true;}
 EquipmentSalvageRewardsDraw();
 HeroGuide();
}

bool EquipmentMenuV2ReviewChecks()
{
 using namespace EquipmentV2;
 const int oldY=scY[MENU_COLLECTIONS],oldT=scT[MENU_COLLECTIONS],oldDir=scDir,oldTouch=isTouchKey;
 scT[MENU_COLLECTIONS]=300;scY[MENU_COLLECTIONS]=0;
 bool ok=HeroMax(20)>DX && HeroMax(1)==0 && ListTop()>120;
 ok=EquipmentMenuV2Drag(100,ListTop()-20,100,ListTop()-120,100,ListTop()-20) && scY[MENU_COLLECTIONS]==100 && ok;
 EquipmentMenuV2Drag(100,ListTop()-20,100,-2000,100,ListTop()-120);
 ok=ok && scY[MENU_COLLECTIONS]==300;
 scY[MENU_COLLECTIONS]=oldY;scT[MENU_COLLECTIONS]=oldT;scDir=oldDir;isTouchKey=oldTouch;
 return ok;
}

bool EquipmentMenuV2ReviewCards()
{
 const int cols=6;
 int row=0;
 for(int i=0;i<touchIndex;++i)if(touchRect[i][4]>=TOUCH_FUNC_ITEMDETAIL&&
  touchRect[i][4]<TOUCH_FUNC_ITEMDETAIL+INVENTORY_COMMAND_RANGE&&
  touchRect[i][1]==EquipmentV2::ListTop()&&touchRect[i][2]<=AdaptiveUi::menuWidth()/cols)++row;
 return row==cols&&sprite[CARDBG_IMG]!=nullptr;
}

bool EquipmentMenuV2ReviewEquipping()
{
 // Exercise the real detail-button command, then restore the isolated review profile.
 ROBINDATA* saved=new ROBINDATA(robin);
 const auto savedOverflow=InventoryOverflowSnapshot();
 std::vector<OBJECT> objects(ao,ao+PLAYERALL);
 const int oldHero=curHero,oldDepth=menuDepth,oldKey=systemKey;
 bool ok=true;
 for(int h=0;h<TOTALCHAR;++h){
  SetPlayerHero(h);
  ITEM item={};item.type=ITEM_GUNTLET+h;item.detail=0;item.grade=0;item.lv=1;
  item.count=1;item.id=190000+h;item.value=100;
  const int index=GetMaxInven()+5;robin.inven[index]=item;
  const long long before=GetCombatPower(&ao[PLAYER]);
  systemKey=AVK_EQUIP_INVENTORY+index;PlayKey(PLAYER);
  ok=ok && ao[PLAYER].equip[EQUIP_GLOVE].id==item.id && GetCombatPower(&ao[PLAYER])>before;
  for(int other=0;other<TOTALCHAR;++other)
   if(other!=h) ok=ok && robin.charData[other].equip[EQUIP_GLOVE].id==saved->charData[other].equip[EQUIP_GLOVE].id;
  robin=*saved;InventoryRestoreOverflow(savedOverflow);for(int i=0;i<PLAYERALL;++i) ao[i]=objects[i];
 }
 delete saved;curHero=oldHero;menuDepth=oldDepth;systemKey=oldKey;
 return ok;
}

#include "EquipmentMergeReview.inc"

void EquipmentTutorialGuideBounds(int panel[4],int button[4],int stats[4]){
 const float s=DX/640.f;
 button[0]=DX/2-(int)(152*s);button[1]=(int)(88*s)+AdaptiveUi::portraitBottomInset(DX,DY);button[2]=(int)(304*s);button[3]=(int)(72*s);
 const int top=Min(EquipmentV2::ListTop()+(int)(8*s),button[1]+(int)(204*s));
 panel[0]=(int)(20*s);panel[1]=top;panel[2]=DX-(int)(40*s);panel[3]=top-button[1]-(int)(12*s);
 stats[0]=AdaptiveUi::menuLeft()+24;stats[1]=EquipmentV2::Top()-EquipmentV2::PreviewHeight()+6;stats[2]=AdaptiveUi::menuWidth()-48;stats[3]=116;
}
// Keep the real hero totals visible; explain the change over the inventory.
void EquipmentTutorialReaction(float age,long long damage,long long power,bool confirmed){
 (void)age;
 const float s=DX/640.f;int panel[4],button[4],stats[4];EquipmentTutorialGuideBounds(panel,button,stats);
 MemRect(0,panel[1]+4,DX,panel[1]+4,0x0D1923);
 MemRectFrame(stats[0],stats[1],stats[2],stats[3],0xFFE096);
 DrawTutorialGuideLine("",panel[0],panel[1],panel[2],panel[3]);
 DrawUiTextBox(u8"장갑 장착 완료",panel[0]+12*s,panel[1]-6*s,panel[2]-24*s,30*s,0xFFFFFF,.85f*s);
 const ITEM& glove=ao[PLAYER].equip[EQUIP_GLOVE];const int h=Min((int)(88*s),panel[3]-(int)(48*s)),w=h*64/88,x=panel[0]+14*s,y=panel[1]-40*s;
 DrawIllustratedCardFrame(x,y,w,h,GetItemStar(glove.type,glove.detail,glove.grade),false,glove.type,0);
 DrawRewardGearThumbnail(glove.type,glove.detail,x+6*s,y-6*s,w-12*s,h-28*s);
 char line[160];snprintf(line,sizeof(line),"Lv %d",std::max(0,(int)glove.cooldown)+1);
 DrawUiTextBox(line,x,y-h+24*s,w,22*s,0xFFFFFF,.6f*s);
 const int left=panel[0]+96*s,width=panel[2]-110*s;
 const auto change=[&](const char* name,long long before,long long now,int top){
  const long long delta=now-before;snprintf(line,sizeof(line),u8"%s %lld → %lld (%s%lld)",GameLocalization::text(name),before,now,delta>=0?"+":"",delta);
  DrawUiTextBox(line,left,top,width,28*s,0xFFE6AA,.7f*s);
 };
 change(u8"공격력",damage,ao[PLAYER].ps[PS_DMG],panel[1]-40*s);
 change(u8"전투력",power,GetCombatPower(&ao[PLAYER]),panel[1]-68*s);
 DrawUiTextBox(confirmed?u8"이제 왼쪽 위 뒤로가기를 누르세요.":u8"위쪽 실제 수치를 확인한 뒤 확인을 누르세요.",left,panel[1]-panel[3]+28*s,width,22*s,0xFFFFFF,.58f*s);
}

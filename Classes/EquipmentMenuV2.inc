// Equipment view uses the existing inventory IDs and detail/equip handlers.
#include "HeroFragmentPacing.h"
#include "HeroFragmentGrowth.h"
#include "ProgressionEconomy.h"
#include <chrono>
namespace EquipmentV2 {
// Compact summaries share the native stat symbols; detailed explanations keep names.
static void StatValue(int icon,const std::string& value,int x,int top,int w,int h,int color=0xFFFFFF,float zoom=1.f){
 const int side=Min(h-4,32),gap=8;
 DrawIcon(icon,x+4,top-(h-side)/2,side/(float)ITEMICONSIZE,false,false,false,true);
 GameLocalization::RawScope raw;
 DrawUiTextBox(value.c_str(),x+side+gap,top,w-side-gap-4,h,color,zoom);
}
static int heroOffset=0;static long long storyFocusId=0;
// Presentation only: equipment and derived combat stats are already committed.
static bool tutorialStatAnimating=false;
static float tutorialStatAge=0;
static long long tutorialDamageBefore=0,tutorialPowerBefore=0;
static long long TutorialStat(long long before,long long after){
 const float t=std::max(0.f,std::min(1.f,(tutorialStatAge-.55f)/1.3f));
 const float eased=t*t*(3.f-2.f*t);
 return before+(long long)std::llround((after-before)*(double)eased);
}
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
static int PreviewHeight(){return curEquipTab==EQUIPTAB_GEAR?HeroHeaderHeight()+8+(Compact()?224:304)+18:HeroStripHeight()+(Compact()?208:304);}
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
static void HeroFragmentStatus(int h,int x,int top,int w,int height){
 const bool owned=IsGetHero(h);
 const int lock=owned?0:20;
 if(!owned)DrawIcon(ICON_EVENT_LOCK,x,top-(height-18)/2,18.f/ITEMICONSIZE,false,false,false,true);
 DrawUnitCardProgress(x+lock,top,w-lock,height,
  owned?HeroGrowthAvailableFragments(h):HeroFragmentCount(h),
  owned?HeroFragmentGrowth::fragments(HeroGrowthLevel(h)):HeroFragmentRequired(h));
}

// Slot order and travel are presentation only; selection still uses SetPlayerHero.
static int stageOrder[3]={1,0,2},stageFrom[3]={1,0,2};
static double stageStarted=-1;
static double StageClock(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
static float StageProgress(){return stageStarted<0?1.f:std::min(1.f,(float)((StageClock()-stageStarted)/.72));}
static void StageSync(){
 if(StageProgress()<1.f)return;
 if(stageOrder[1]==curHero)return;
 stageOrder[1]=curHero;int side=0;
 for(int h=0;h<3;++h)if(h!=curHero){stageOrder[side?2:0]=h;++side;}
 for(int i=0;i<3;++i)stageFrom[i]=stageOrder[i];stageStarted=-1;
}
static void HeroStage(int roomTop,int roomH){
 StageSync();const float t=StageProgress(),ease=t*t*(3.f-2.f*t);
 const int bottom=roomTop-roomH;
 const float zoom=Min(1.9f,roomH*1.9f/266.f);
 struct Actor {int h;float x,y,zoom;int motion;};Actor actors[3];
 for(int slot=0;slot<3;++slot){
  const int h=stageOrder[slot];int from=slot;for(int n=0;n<3;++n)if(stageFrom[n]==h)from=n;
  const float x0=DX/2.f+(from-1)*132.f,x1=DX/2.f+(slot-1)*132.f;
  const float y0=bottom+(from==1?72.f:36.f),y1=bottom+(slot==1?72.f:36.f);
  const float hop=from==slot?0.f:std::sin(t*3.14159265f)*(slot==1?48.f:20.f);
  // 가운데가 아닌 동료는 작게 선다. 가운데로 올라갈 때 이동과 함께 지금 크기로 커진다.
  const float side=.78f,z0=from==1?1.f:side,z1=slot==1?1.f:side;
  actors[slot]={h,x0+(x1-x0)*ease,y0+(y1-y0)*ease+hop,zoom*(z0+(z1-z0)*ease),slot==1&&t>=1.f?std::max(0,GetHeroNeutralMotion(h,frame)):0};
 }
 // Higher feet are farther back in the room.
 std::sort(actors,actors+3,[](const Actor& a,const Actor& b){return a.y>b.y;});
 for(const auto& actor:actors){
  const int h=actor.h;const bool owned=IsGetHero(h);const int oldGray=grayScale;grayScale=owned?0:32;
  OBJECT portrait=ao[PLAYER];portrait.type=portrait.cmf=h;
  for(int e=0;e<TOTALEQUIP;++e){portrait.equip[e]=robin.charData[h].equip[e];portrait.equipImg[e]=portrait.equip[e].type==EMPTY?0:portrait.equip[e].detail+1;}
  if(cmfLoaded[h]!=h)CmfRead(h,h);
  DrawPlayer(h==curHero?&ao[PLAYER]:&portrait,actor.motion,(int)actor.x,(int)actor.y,RIGHT,actor.zoom,false,false,true);
  grayScale=oldGray;
  const int head=(int)(actor.y+70.f*actor.zoom+8);
  const std::string level=owned?"Lv."+std::to_string(HeroGrowthLevel(h)):std::string(u8"해금 전");
  const int oldAlpha=m_lgrpAlpha;SetAlpha(22);MemRect((int)actor.x-36,head,72,24,0x101820);SetAlpha(oldAlpha);
  DrawUiOutlinedText(level.c_str(),(int)actor.x-34,head-1,68,22,14);
  HeroFragmentStatus(h,(int)actor.x-(owned?46:56),(int)actor.y-10,owned?92:112,22);
  if(menuDepth==0&&t>=1.f)SetRectPoint((int)actor.x-50,head,100,head-(int)actor.y+34,TOUCH_FUNC_SELECT_HERO+h);
 }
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
  DrawHeroFragmentRewardCard(h,HeroFragmentCount(h),x,HeroY(),HeroWidth(),HeroStripHeight(),true,true);
  grayScale=oldGray;
  if(h==curHero)MemRectFrame(x-2,HeroY()+2,HeroWidth()+4,HeroStripHeight()+4,0xFFE096);
  SetFontColor(0xFFFFFF);FittedTextStrSolid(HeroName(h),x+HeroWidth()/2,HeroY()-HeroStripHeight()+54,HeroWidth()-8,20,UiTextSizeZoom(PixelTextStyle::Small),CENTER,false);
  if(!unlocked){
   HeroFragmentStatus(h,x+6,HeroY()-HeroStripHeight()+29,HeroWidth()-12,23);
   DrawUiOutlinedText(u8"해금 전",x+4,HeroY()-4,HeroWidth()-8,18,12);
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

static UnitUpgrade::View HeroUpgradeView(){
 UnitUpgrade::View v;v.hero=true;v.identity=guideHero;v.name=HeroDisplayName(guideHero);
 v.level=HeroGrowthLevel(guideHero);v.maximumLevel=HeroFragmentGrowth::MaxLevel;
 v.have=HeroGrowthAvailableFragments(guideHero);v.need=HeroFragmentGrowth::fragments(v.level);v.gold=HeroFragmentGrowth::gold(v.level);
 v.upgrade=HeroGrowthUpgrade;v.close=HeroGuideClose;v.enabled=CanUpgradeHero(guideHero);
 HeroGrowthStatsQuote q;QuoteHeroGrowthStats(guideHero,&q);
 v.stats={{ICON_EVENT_SWORD,u8"공격력",q.attack,q.nextAttack},{ICON_EVENT_HEART,u8"최대 체력",q.health,q.nextHealth}};return v;
}
static void HeroGuide(){
 if(guideHero<0||guideHero>2)return;
 if(!IsGetHero(guideHero)){
  const int width=Min(DX-48,560),height=224,x=(DX-width)/2,top=(DY+height)/2;
  ResetRectPoint();ScreenDarken(SCREENDARKEN);
  char fragments[128];snprintf(fragments,sizeof(fragments),GameLocalization::text(u8"조각 %d / 100"),HeroFragmentCount(guideHero));
  const std::string message=std::string(HeroName(guideHero))+"\n"+GameLocalization::text(u8"100개를 모으면 자동으로 합류합니다")+"\n"+fragments;
  DrawTutorialGuideLine(message.c_str(),x,top,width,height,72);
  UiAction::Button confirm;confirm.text=u8"확인";confirm.command=HeroGuideClose;confirm.fill=0x72BD32;confirm.sizeRole=UiAction::PriceSize;confirm.widthRole=UiAction::MediumWidth;
  DrawUiActionButton(DX/2-88,top-height+60,176,48,confirm);gTouchRectLocked=true;return;
 }
 UnitUpgrade::draw(HeroUpgradeView());

}
}

#include "EquipmentMergeModal.inc"
void EquipmentMenuFocusItem(long long id){EquipmentV2::storyFocusId=id;}
void EquipmentMenuHeroGuideOpen(int hero){if(hero>=1&&hero<=2&&!IsGetHero(hero)){EquipmentV2::guideHero=hero;Funnel::Mark(Funnel::HeroSource);Funnel::Mark(hero==DIANA?Funnel::GunnerSource:Funnel::HunterSource);}}
void EquipmentMenuHeroSelect(int hero){
 using namespace EquipmentV2;if(hero<0||hero>=3)return;
 if(!IsGetHero(hero)){EquipmentMenuHeroGuideOpen(hero);return;}
 StageSync();if(StageProgress()<1.f||hero==curHero)return;
 for(int n=0;n<3;++n)stageFrom[n]=stageOrder[n];
 for(int n=0;n<3;++n)if(stageOrder[n]==hero){std::swap(stageOrder[n],stageOrder[1]);break;}
 stageStarted=StageClock();SetPlayerHero(hero);scY[MENU_COLLECTIONS]=0;
}
int EquipmentMenuV2VisibleCastle(){return EquipmentV2::DisplayCastle();}
bool EquipmentMenuV2MergeCommand(int cmd){
 using namespace EquipmentV2;
 if(curMenu!=MENU_COLLECTIONS||menuDepth!=0||IsTutorialPlaying())return false;
 if(cmd>=HeroGrowthOpen&&cmd<HeroGrowthOpen+3){guideHero=cmd-HeroGrowthOpen;quoteHero=-1;UnitUpgrade::reset();return true;}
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
 if(curEquipTab!=EQUIPTAB_GEAR&&startY<=EquipmentV2::HeroY() && startY>=EquipmentV2::HeroY()-EquipmentV2::HeroStripHeight()){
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
   if(phase==2||phase==3){if(phase==2&&!dragged&&GetTouchFunc(x,y)==command){if(command==EquipmentV2::HeroGuideClose){EquipmentV2::guideHero=-1;UnitUpgrade::reset();}else if(command==EquipmentV2::HeroGrowthUpgrade){const auto before=EquipmentV2::HeroUpgradeView();if(UpgradeHeroFragments(EquipmentV2::guideHero))UnitUpgrade::finish(before,EquipmentV2::HeroUpgradeView());}else if(command==EquipmentV2::HeroGrowthTarget)SetHeroFragmentTrainingTarget(EquipmentV2::guideHero);}finger=-1;}}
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
 const int bodyTop=top-HeroHeaderHeight()-8,slot=Compact()?48:72,center=DX/2;
 const int roomH=Compact()?224:304;
 DrawHeroCastleBackdrop(12,bodyTop,DX-24,roomH,DisplayCastle(),true);
 const int roomAlpha=m_lgrpAlpha;SetAlpha(7);MemRect(12,bodyTop,DX-24,roomH,0x092B30);SetAlpha(roomAlpha);
 HeroStage(bodyTop,roomH);
 for(int i=0;i<EQUIP_NECK;++i){
  int sx=i<3?60:DX-60-slot, sy=bodyTop-4-(i%3)*Max(slot+4,(roomH-slot-64)/2);
  const ITEM& it=hero->equip[i];
  const bool valid=it.type>=0 && it.type<=ITEM_RING && itemEquipSlot[it.type]==i && EquipCheck(hero,const_cast<ITEM*>(&it));
  const int border=valid?InvenCardBorderColor(it):menuX==i?0xEDBB58:0x43859B;
  if(valid)DrawQuietCardFrame(sx,sy,slot,slot,it.grade+1,menuX==i,it.type);
  else {MemRect(sx,sy,slot,slot,0x101923);MemRectFrame(sx,sy,slot,slot,0x556473);}
  if(tutorialStatAnimating&&i==EQUIP_GLOVE&&tutorialStatAge<1.85f)
   MemRectFrame(sx-2,sy+2,slot+4,slot+4,0xFFE096);
  if(valid){
   float z=EquipmentCardPresentation::artworkSide((float)slot)/ITEMICONSIZE;
   DrawIcon(GetItemIcon(it.type,it.detail,it.grade),sx+slot/2-ITEMICONSIZE*z/2,sy-slot/2+ITEMICONSIZE*z/2,z,false,false,false,true);
   DrawEquipmentEnhancementBadge(it.cooldown,sx+3,sy-slot+25,.85f);
   const int stars=GetItemStar(it.type,it.detail,it.grade);
   const float starZoom=slot/180.f;
   DrawStar(ICON_STAR,sx+slot/2,sy-4-(int)(10*starZoom),stars,stars,stars,CENTER,true,starZoom);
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
 const long long shownPower=tutorialStatAnimating?TutorialStat(tutorialPowerBefore,GetCombatPower(hero)):GetCombatPower(hero);
 const long long shownDamage=tutorialStatAnimating?TutorialStat(tutorialDamageBefore,hero->ps[PS_DMG]):hero->ps[PS_DMG];
 StatValue(ICON_EVENT_2SWORD,std::string(GameLocalization::text(u8"전투력"))+" "+std::to_string(shownPower),center-144,top-preview,288,32,0xF2CA64,.85f);
 SetFontColor(0xBCD6DF);
 //방어 = 합성 전투의 방어막 통(체력과 같은 크기). 옛 PS_ARMOR 는 힘×3+민첩이라 체력 60 에 880 이 찍혔다.
 const int statLeft=AdaptiveUi::menuLeft()+36,statWidth=(AdaptiveUi::menuWidth()-72)/3;
 StatValue(ICON_EVENT_SWORD,std::string(GameLocalization::text(u8"공격력"))+" "+std::to_string(shownDamage),statLeft,top-preview-34,statWidth,30,tutorialStatAnimating?0xFFE096:0xBCD6DF,.72f);
 StatValue(ICON_SHIELD,std::string(GameLocalization::text(u8"방어막"))+" "+std::to_string(MergeRouletteHeroShield(hero)),statLeft+statWidth,top-preview-34,statWidth,30,0xBCD6DF,.72f);
 StatValue(ICON_EVENT_HEART,std::string(GameLocalization::text(u8"체력"))+" "+std::to_string(hero->ps[PS_HP]),statLeft+statWidth*2,top-preview-34,statWidth,30,0xBCD6DF,.72f);
 // Critical chance and bonus damage need distinct captions: their native art is shared with power.
 sprintf(line,"치명타 %lld%%   치명타 피해 +%lld%%",DEFAULTCRITICAL+hero->ps[PS_CRITICAL],hero->ps[PS_CRITDMG]);
 CenterTextStrSolid(line,center,top-preview-72,.90f);
 MenuButton(AdaptiveUi::menuLeft()+24,Bottom()+56,AdaptiveUi::menuWidth()-48,56,"일괄 합성 · 골드",BUTTON_COLOR_BLUE,true,TOUCH_FUNC_EQUIPTAB_MERGE,0.95f);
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
  cardHeight=cell*332/240,rowPitch=cardHeight+10,listBottom=Bottom()+74,height=Max(1,listTop-listBottom);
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
// The story updates this before menu painting; never mutate the real totals.
void EquipmentTutorialReaction(float age,long long damage,long long power,bool confirmed){
 EquipmentV2::tutorialStatAnimating=!confirmed;
 EquipmentV2::tutorialStatAge=age;
 EquipmentV2::tutorialDamageBefore=damage;
 EquipmentV2::tutorialPowerBefore=power;
}

#include "UnitUpgradeReview.inc"

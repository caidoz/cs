// Included by Func_Menu.cpp. Every interactive surface uses the shared renderer.
#include "ProgressionEconomy.h"
#include "AttendanceCalendar.h"
#include "SeasonPass.h"
#include "DailySupplyModel.h"
#include "HeroFragmentPacing.h"
#include "QAAccountSnapshot.h"
#include <memory>
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
#include "platform/android/jni/JniHelper.h"
#endif
namespace ProgressionUi {
int view=-1;std::string notice;Progression::AdSession ad;
bool chestAdBusy(){return ad.kind>=0;}
static std::chrono::steady_clock::time_point chestNoticeUntil;
bool openedFromLobby=false;
int monthlyCatalogOffset=0;
int catalogReturnY=0,catalogReturnLimit=0;
constexpr int SupplyHeight=388;
const char* passNames[]={u8"모험 돌파 패스",u8"동료 수집 패스",u8"보스 토벌 패스"};
int command(int n){return TOUCH_FUNC_PROGRESSION+n;}
const char* price(int product){const char* live=IapPriceText(product);return live&&live[0]?live:IapPlannedKrwPrice(product);}
void text(const char* t,int x,int top,int w,float z=.55f,int color=0xF2EBD8){SetFontColor(color);FittedTextStrSolid(t,x,top,w,40,z,CENTER,false);}
void drawChestNotice(int x,int top,int w){
 if(notice.empty()||std::chrono::steady_clock::now()>=chestNoticeUntil)return;
 DrawPixelPanel(x+16,top-68,w-32,56,0x172732,0x8DBECF);
 text(notice.c_str(),x+w/2,top-78,w-56,.62f,0xFFFFFF);
}
void button(const char* caption,int x,int top,int w,int cmd,bool enabled=true,int color=0x229ACF,int height=40,UiAction::WidthRole widthRole=UiAction::ContentWidth){
 UiAction::Button b;b.text=caption;b.command=command(cmd);b.enabled=enabled;b.fill=color;b.widthRole=widthRole;
 if(widthRole!=UiAction::ContentWidth)b.sizeRole=UiAction::PriceSize;
 DrawUiActionButton(x,top,w,height,b);
}
#include "ProductPresentation.inc"
#include "GridExpansionView.inc"
// Shared merchandise artwork and numeric reward presentation, never a button.
void promotion(int who,int x,int top,int w,int h,bool starter=false){
 if(top-h>clipY+8||top<clipY2-8)return;
 productBanner(who,x+(w-ProductBannerWidth)/2,top,starter);
 char caption[160];snprintf(caption,sizeof(caption),"Lv.%d",HeroGrowthLevel(who));
 if(!starter)text(caption,x+w/2,top-136,w-24,UiTextSizeZoom(PixelTextStyle::Small),COLOR_WHITE);
 currencyRewards(starter?Progression::Reward{0,2000,300}:Progression::heroTotal(),x+12,top-162,w-24,80);

}
void refresh(){
 for(int n=0;n<GetMaxInven();++n){const auto& it=robin.inven[n];if(it.type==ITEM_CREW&&it.count>0)Progression::discover(robin.progression,it.detail);}
 robin.progression[Progression::Adventure]=std::max(robin.progression[Progression::Adventure],std::max(robin.progression[Progression::WaveWins],(int)robin.mergeStageCleared*15));
 robin.progression[Progression::Boss]=std::max(robin.progression[Progression::Boss],robin.progression[Progression::BossWins]);
 SeasonPass::sync(robin.progression,MC_knlCurrentTimeStamp());
 const int today=Progression::day(MC_knlCurrentTimeStamp());if(robin.progression[Progression::AdDay]!=today){robin.progression[Progression::AdDay]=today;for(int i=0;i<3;++i)robin.progression[Progression::AdGold+i]=0;}
 AttendanceCalendar::sync(robin.progression,MC_knlCurrentTimeStamp());
 if(!robin.progression[Progression::AttendanceStart])robin.progression[Progression::AttendanceStart]=today;
}
std::vector<ITEM> extraGrantLoot;
int extraGrantTier=-1,extraFragmentHero=-1,extraFragments=0;long long extraFragmentGems=0;
bool grant(const Progression::Reward& r){
 if(r.heroFragments>0){const int h=HeroFragmentRewardTarget();if(h>=0&&HeroFragmentCount(h)>1000000000-r.heroFragments){notice=u8"히어로 조각 보유 한도를 확인하세요";return false;}}
 extraGrantLoot.clear();extraGrantTier=r.boxes?r.boxTier:-1;extraFragmentHero=-1;extraFragments=0;
 if(!Progression::fits(r,robin.gold,robin.coin,robin.heart,GOLD_MAX)){notice=u8"재화 보유 한도를 확인하세요";return false;}
 std::unique_ptr<ROBINDATA> backup;std::vector<ITEM> items;
 if(r.boxes||r.material){
  backup.reset(new ROBINDATA(robin));
  if(r.material){ITEM material={};material.type=ITEM_IRON;material.lv=1;material.detail=0;material.grade=GRADE_NORMAL;material.count=r.material;items.push_back(material);}
  long long extraGold=0;
  for(int box=0;box<r.boxes;++box){
   if(!GenerateShopBoxReward(r.boxTier))return false;
   for(int n=0;n<boxCardItemCnt[0];++n){ITEM it=boxCardItem[0][n];if(it.type==ITEM_GOLD){it.count=ShopTreasure::GoldReward(r.boxTier,(int)it.count);extraGold+=it.count;}items.push_back(it);}
  }
  if(robin.gold>GOLD_MAX-r.gold-extraGold){notice=u8"골드 보유 한도를 확인하세요";return false;}
 }
 const auto overflow=InventoryOverflowSnapshot();
 robin.gold+=r.gold;robin.coin+=r.gems;robin.heart+=r.energy;
 for(const auto& it:items)if(!GetItem(it.type,it.lv,it.detail,it.grade,it.count,false)){
  robin=*backup;InventoryRestoreOverflow(overflow);SaveGame();notice=u8"보관함 여유를 확인하세요";return false;
 }
 if(r.heroFragments>0){const int hero=HeroFragmentRewardTarget();if(hero>=0&&GrantHeroFragments(hero,r.heroFragments,false)){extraFragmentHero=hero;extraFragments=r.heroFragments;}}
 if(extraFragmentHero>=0){
  for(int kind=0;kind<2;++kind){const long long amount=kind?r.energy:r.gold;if(amount>0){ITEM currency={};currency.type=kind?ITEM_HEART:ITEM_GOLD;currency.count=amount;items.push_back(currency);}}
  extraFragmentGems=r.gems;
 }
 extraGrantLoot=items;return true;
}
void revealExtraGrant(){if(extraFragmentHero>=0){SharedRewardShow(extraGrantLoot.data(),(int)extraGrantLoot.size(),extraFragmentHero,extraFragments,extraFragmentGems);extraGrantLoot.clear();extraFragmentHero=-1;extraFragments=0;return;}if(extraGrantLoot.empty())return;const auto items=extraGrantLoot;extraGrantLoot.clear();if(extraGrantTier<0||!GotoGachaGranted(items.data(),(int)items.size(),BOX_PAID0+extraGrantTier))SharedRewardShow(items.data(),(int)items.size());}
void buy(int product){if(IapIsBusy()){notice=u8"결제 처리 중입니다";return;}if(IapCanPurchase(product))IapBuy(product);else notice=u8"스토어에 연결할 수 없습니다";}
void adEvent(unsigned token,int event){
 if(token!=ad.token||ad.kind<0)return;
 if(ad.kind==4){
  if(event==1){if(ad.earn(token))MergeRouletteContinueAdRewarded();}
  else if(event==2||event==3){const bool earned=ad.awarded;ad.close(token);MergeRouletteContinueAdClosed(earned,event==3);}
  return;
 }
 if(ad.kind==3)chestNoticeUntil=std::chrono::steady_clock::now()+std::chrono::seconds(4);
 if(event==1){refresh();const int kind=ad.kind;
  if(kind==3){
   if(!ad.awarded&&ad.earn(token)){
    Progression::Reward reward;reward.boxes=1;reward.boxTier=0;
    if(grant(reward)){SaveGame();NetCheckpoint();notice=u8"광고 시청 완료! 브론즈 보물상자를 엽니다";revealExtraGrant();}
   }
   return;
  }
  if(!ad.awarded&&robin.progression[Progression::AdGold+kind]<Progression::adCap(kind)&&Progression::fits(Progression::adReward(kind),robin.gold,robin.coin,robin.heart,GOLD_MAX)&&ad.earn(token)){
   grant(Progression::adReward(kind));++robin.progression[Progression::AdGold+kind];SaveGame();notice=u8"시청 완료! 보상을 받았습니다";PlayMusic(M_COIN);
  }
 }else if(event==2||event==3){const bool earned=ad.awarded;ad.close(token);if(event==3)notice=u8"광고를 불러오지 못했습니다. 잠시 후 다시 시도하세요";else if(!earned)notice=u8"시청을 완료하지 않아 보상이 지급되지 않았습니다";}
}
bool adsAvailable();
void requestAd(int kind){
 if(kind<0||kind>4||ad.kind>=0)return;
 refresh();
 if(kind==3){if(robin.progression[Progression::ChestDay]<Progression::day(MC_knlCurrentTimeStamp()))return;}
 else if(kind!=4&&(robin.progression[Progression::AdGold+kind]>=Progression::adCap(kind)||!Progression::fits(Progression::adReward(kind),robin.gold,robin.coin,robin.heart,GOLD_MAX)))return;
 if(kind==3)chestNoticeUntil=std::chrono::steady_clock::now()+std::chrono::seconds(4);
 if(!adsAvailable()){notice=u8"시청 가능한 광고를 준비하고 있습니다";return;}
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
 const unsigned token=ad.begin(kind);if(!token)return;
 cocos2d::JniMethodInfo m;
 if(cocos2d::JniHelper::getStaticMethodInfo(m,"org/cocos2dx/cpp/AppActivity","requestRewardedAd","(J)V")){
  notice=u8"광고를 불러오는 중";m.env->CallStaticVoidMethod(m.classID,m.methodID,(jlong)token);m.env->DeleteLocalRef(m.classID);
 }else adEvent(token,3);
#else
 notice=u8"보상형 광고는 Android에서 이용할 수 있습니다";
#endif
}
int adStatus(){
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
 cocos2d::JniMethodInfo m;if(!cocos2d::JniHelper::getStaticMethodInfo(m,"org/cocos2dx/cpp/AppActivity","rewardedAdStatus","()I"))return -2;
 const int state=m.env->CallStaticIntMethod(m.classID,m.methodID);m.env->DeleteLocalRef(m.classID);return state;
#else
 return -1;
#endif
}
bool adsAvailable(){return adStatus()==2;}
// The same reward surfaces live in the shop and the lobby supply shortcut.
// Claiming the free chest never starts an advertisement.
int supply(int x,int top,int w,bool showChest=true,int columns=3){
 refresh();const int today=Progression::day(MC_knlCurrentTimeStamp());
 const bool chest=robin.progression[Progression::ChestDay]<today;
 if(showChest){
 DrawPixelPanel(x,top,w,96,0x172732,0x526B7B);
 const int chestImg=ChestImageId(BOX_PAID0);if(!sprite[chestImg])LoadImg(chestImg);
 DrawImage(510,512,0,0,x+12,top-14,false,false,false,false,false,64.f/512,sprite[chestImg],chestImg);
 text(u8"매일 무료 브론즈 상자",x+(w-72)/2,top-14,w-240,.47f);
 char fragmentCaption[160];const int target=HeroFragmentRewardTarget();std::snprintf(fragmentCaption,sizeof(fragmentCaption),u8"%s 조각 %d개",target>=0?HeroDisplayName(target):"",HeroFragmentDailyAmount(target));
 text(HeroFragmentRewardTarget()>=0?fragmentCaption:u8"광고 없이 1회 · 매일 00시 초기화",x+(w-72)/2,top-50,w-240,.32f,0xB4CCD2);
 button(chest?u8"무료 열기":u8"수령 완료",x+w-144,top-28,132,120,chest,0x208C46);
 }else top+=110;
 const int status=adStatus();
 // Unsupported platform / missing adapter or unit: no offer, hitbox or space.
 if(status<0)return showChest?110:0;
 columns=std::max(1,std::min(3,columns));const int rows=(3+columns-1)/columns;
 const bool ads=status==2;const int cw=(w-(columns-1)*8)/columns;
 for(int k=0;k<3;++k){const int left=x+(k%columns)*(cw+8),ty=top-110-(k/columns)*236;
  DrawPixelPanel(left,ty,cw,224,0x172732,0x526B7B);
  rewardChip(k==0?0:k==1?2:1,k==0?1000:k==1?10:20,left+8,ty-6,cw-16,88);
  const int used=robin.progression[Progression::AdGold+k],cap=Progression::adCap(k);
  char remaining[64];std::snprintf(remaining,sizeof(remaining),u8"오늘 남은 횟수 %d / %d",std::max(0,cap-used),cap);
  text(remaining,left+cw/2,ty-102,cw-12,.33f,0xB4CCD2);
  const char* action=used>=cap?u8"오늘 완료":ad.kind>=0?u8"광고 진행 중":ads?u8"광고 시청":status==4?u8"재시도 대기":status==5?u8"광고 이용 불가":u8"불러오는 중";
  UiAction::Button video;video.content=UiAction::IconText;video.title=action;video.text="";video.primary.paint=DrawUiVideoArtwork;
  video.command=command(121+k);video.enabled=ads&&ad.kind<0&&used<cap;video.fill=0x229ACF;video.sizeRole=UiAction::StandardSize;
  DrawUiActionButton(left+8,ty-168,cw-16,48,video);
 }
 if(!notice.empty())text(notice.c_str(),x+w/2,top-344-(rows-1)*236,w-12,.35f,0xFFD183);
 return SupplyHeight-(showChest?0:110)+(rows-1)*236;
}
bool dailyChest(bool reveal=true){
 refresh();const int today=Progression::day(MC_knlCurrentTimeStamp());if(robin.progression[Progression::ChestDay]>=today)return false;
 std::unique_ptr<ROBINDATA> backup(new ROBINDATA(robin));const auto overflow=InventoryOverflowSnapshot();
 const int fragmentHero=HeroFragmentRewardTarget();
 // Daily free supply totals 2..3 cards, including the valuable hero fragment.
 // Paid chest rules keep their original card counts and probability tables.
 if(!GenerateShopBoxReward(0,fragmentHero>=0?1:2))return false;std::vector<ITEM> items;
 for(int n=0;n<boxCardItemCnt[0];++n)if(boxCardItem[0][n].type==ITEM_GOLD)boxCardItem[0][n].count=ShopTreasure::GoldReward(0,(int)boxCardItem[0][n].count);
 long long gold=0;for(int n=0;n<boxCardItemCnt[0];++n)if(boxCardItem[0][n].type==ITEM_GOLD)gold+=boxCardItem[0][n].count;
 if(robin.gold>GOLD_MAX-gold){notice=u8"골드 보유 한도를 확인하세요";return false;}
 for(int n=0;n<boxCardItemCnt[0];++n){const ITEM it=boxCardItem[0][n];
  if(!GetItem(it.type,it.lv,it.detail,it.grade,it.count,false)){robin=*backup;InventoryRestoreOverflow(overflow);SaveGame();notice=u8"보관함 여유를 확인하세요";return false;}
  ITEM actual=it;if((IsEquipItemType(it.type)||it.type==ITEM_CREW)&&itemObj>=0&&itemObj<GetMaxInven()){actual=robin.inven[itemObj];actual.count=it.count;}items.push_back(actual);
 }
 if(items.empty()){robin=*backup;InventoryRestoreOverflow(overflow);return false;}
 const int quantity=HeroFragmentDailyAmount(fragmentHero);
 if(fragmentHero>=0&&!GrantHeroFragments(fragmentHero,quantity,false)){robin=*backup;InventoryRestoreOverflow(overflow);notice=u8"히어로 조각 보유 한도를 확인하세요";return false;}
 const int fragments=fragmentHero>=0?quantity:0;
 robin.progression[Progression::ChestDay]=today;SaveGame();NetCheckpoint();Funnel::Mark(Funnel::FreeChest);
 if(reveal){if(fragments)SharedRewardShow(items.data(),(int)items.size(),fragmentHero,fragments);else if(!GotoGachaGranted(items.data(),(int)items.size(),BOX_PAID0))SharedRewardShow(items.data(),(int)items.size());}PlayMusic(M_COIN);return true;
}
int heroLevel(int who){return HeroGrowthLevel(who);}
#include "ProgressionPassView.inc"
#include "AttendanceCalendarView.inc"
}
int ProgressionGridLevel(){return Progression::gridLevel(robin.progression[Progression::Grid],robin.progressionOwned[6]);}
static bool BattleContinueIsolatedReview(){
#ifdef GAMEDEBUG
 return getenv("CS_GAME_OVER_CONTINUE_REVIEW")&&getenv("CS_QA_ACCOUNT_PATH")&&getenv("CS_DEBUG_LOCAL_SAVE");
#else
 return false;
#endif
}
bool ProgressionRequestBattleContinueAd(){
 if(BattleContinueIsolatedReview())return ProgressionUi::ad.begin(4)!=0;
 ProgressionUi::requestAd(4);return ProgressionUi::ad.kind==4;
}
bool ProgressionContinueAdReviewEvent(int event,bool stale){
 if(!BattleContinueIsolatedReview()||ProgressionUi::ad.kind!=4)return false;
 ProgressionUi::adEvent(ProgressionUi::ad.token+(stale?1:0),event);return true;
}
bool ProgressionHasClaimable(int view){
 const long long now=MC_knlCurrentTimeStamp();if(now<=0)return false;
 int state[Progression::StateCount];std::copy(robin.progression,robin.progression+Progression::StateCount,state);
 SeasonPass::sync(state,now);AttendanceCalendar::sync(state,now);
 if(view>=0&&view<3){const int progress=SeasonPass::progress(state,view,now);
  for(int tier=0;tier<Progression::Tiers;++tier)if(Progression::canClaim(progress,state[Progression::FreeClaims+view],view,tier,true)||Progression::canClaim(progress,state[Progression::PaidClaims+view],view,tier,SeasonPass::owned(robin.progressionOwned[view],now)))return true;
 }else if(view>=3&&view<6&&robin.progressionOwned[view]&&IsGetHero(view-3)){
  const int levels[]={1,10,20,30},lv=ProgressionUi::heroLevel(view-3);
  for(int tier=0;tier<4;++tier)if(lv>=levels[tier]&&!(state[Progression::HeroClaims+view-3]&(1<<tier)))return true;
 }else if(view==7)return AttendanceCalendar::canClaim(state,now,AttendanceCalendar::current(state,now));
 else if(view==8)return state[Progression::ChestDay]<Progression::day(now);
 return false;
}
bool ShopHasClaimableSupply(){return DailySupply::Any(DailySupply::Pending(MC_knlCurrentTimeStamp(),robin.growthPassTs,robin.heartPassTs,robin.dailySupplyClaimDay));}
void ProgressionBossWin(){
 if(std::getenv("CS_RAID_REVIEW"))return;
 SeasonPass::sync(robin.progression,MC_knlCurrentTimeStamp());
 robin.progression[Progression::Boss]=std::min(1000000,SeasonPass::lifetime(robin.progression,2)+1);
 robin.progression[Progression::BossWins]=std::min(1000000,robin.progression[Progression::BossWins]+1);
 const int day=Progression::day(MC_knlCurrentTimeStamp()),old=robin.castleRepair.raidProofDay;
 const int count=old/4==day?old%4:0;
 if(count<3&&GetItem(ITEM_ESSENCE,1,18,0,1,false)){
  robin.castleRepair.raidProofDay=day*4+count+1;
 }
 SaveGame();NetCheckpoint();
}
void ProgressionWaveWin(){GrowthJourneyRecordActivity();SeasonPass::sync(robin.progression,MC_knlCurrentTimeStamp());robin.progression[Progression::Adventure]=std::min(1000000,SeasonPass::lifetime(robin.progression,0)+1);robin.progression[Progression::WaveWins]=std::min(1000000,robin.progression[Progression::WaveWins]+1);}
bool ProgressionMusicEvent(){const int view=ProgressionUi::view;return (view>=0&&view<3)||view==7;}
int ProgressionActiveView(){return ProgressionUi::view;}
const char* ProgressionNoticeForReview(){return ProgressionUi::notice.c_str();}
void ProgressionOpen(int view){
 if(view==6){Funnel::Mark(Funnel::GridDetail);ShopOpenBattleDeckCatalog();return;}
 if((view==10||view==11)&&!ShopMonthlyUnlocked(view-10))return;
 const int product=view>=0&&view<3?IAP_ADV_PASS+view:view>=3&&view<6?IAP_ROBIN_GROWTH+view-3:view==9?IAP_STARTER:-1;
 const bool ownedPass=view>=0&&view<3&&SeasonPass::owned(robin.progressionOwned[view],MC_knlCurrentTimeStamp());
 if(product>=0&&!IapProductVisible(product)&&!ownedPass)return;
 if((view>=0&&view<6)||view==9)Funnel::Mark(Funnel::ProductDetail);
 if(ProgressionUi::view<0&&view>=0){ProgressionUi::openedFromLobby=false;ProgressionUi::catalogReturnY=scY[MENU_SHOP];ProgressionUi::catalogReturnLimit=scT[MENU_SHOP];}
 if(view<0)ProgressionUi::openedFromLobby=false;
 ProgressionUi::view=std::max(-1,std::min(12,view));ProgressionUi::passAutoScroll=view>=0&&view<3;
 ProgressionUi::attendanceAutoScroll=view==7;
 scY[MENU_SHOP]=scT[MENU_SHOP]=0;scDir=SCROLL_NOTHING;scAccelY=0;scRecoveryFrameY=0;
 ProgressionUi::notice.clear();ProgressionUi::refresh();
 mustRefresh=true; // A product/back transition must repaint the actual page, not the cached catalog.
}
void ProgressionOpenFromLobby(int view){
 ProgressionOpen(view);ProgressionUi::openedFromLobby=ProgressionUi::view==view&&view>=0;
}
bool ProgressionBack(){
 if(ProgressionUi::view<0)return false;
 if(ProgressionUi::view==12||ProgressionUi::openedFromLobby){ProgressionOpen(-1);return false;}
 ProgressionOpen(-1);
 scY[MENU_SHOP]=ProgressionUi::catalogReturnY;scT[MENU_SHOP]=ProgressionUi::catalogReturnLimit;
 return true;
}
#include "MonsterJournalMenu.inc"
void ProgressionDraw(){
 using namespace ProgressionUi;refresh(); // ShopDraw already registered the page's back button.
 const int product=view>=0&&view<3?IAP_ADV_PASS+view:view>=3&&view<6?IAP_ROBIN_GROWTH+view-3:view==9?IAP_STARTER:-1;
 const bool ownedPass=view>=0&&view<3&&SeasonPass::owned(robin.progressionOwned[view],MC_knlCurrentTimeStamp());
 if(product>=0&&!IapProductVisible(product)&&!ownedPass){ProgressionBack();return;}
 const int x=24,w=DX-48,top=DY-136,bottom=MergeRouletteBottomNavHeight()+24;
 if(view==12){MonsterJournalMenu::draw(x,top,w,bottom);return;}
 // ShopDraw owns the single page surface and back action.
 char line[180];
 if(view<3){
  passView(x,top,w,bottom);
 }else if(view<6){const int who=view-3;std::snprintf(line,sizeof(line),u8"%s 성장 패키지",HeroDisplayName(who));// The shared page header owns the product title.
  promotion(who,x+16,top-72,w-32,248);
  const int levels[]={1,10,20,30};const int lv=heroLevel(who);const bool owned=robin.progressionOwned[3+who]>0;
  int received=0,available=0;
  const int listTop=top-332,listBottom=bottom+104,listHeight=std::max(1,listTop-listBottom);
  scT[MENU_SHOP]=std::max(0,4*104-8-listHeight);scY[MENU_SHOP]=std::max(0,std::min(scY[MENU_SHOP],scT[MENU_SHOP]));
  SetSectionClip(x+10,listTop,w-20,listHeight,false);
  for(int n=0;n<4;++n){const int ty=listTop-n*104+scY[MENU_SHOP];const auto r=Progression::heroReward(n);
   const bool done=(robin.progression[Progression::HeroClaims+who]&(1<<n))!=0;
   const bool ready=owned&&IsGetHero(who)&&lv>=levels[n]&&!done;if(done)++received;if(ready)++available;
   DrawPixelPanel(x+12,ty,w-24,96,done?0x17352C:0x172B39,done?0x539B78:0x4B687A);
   const auto level=std::string("Lv.")+std::to_string(levels[n]);
   if(ty-10<=listTop&&ty-44>=listBottom)DrawUiOutlinedText(level.c_str(),x+24,ty-10,64,34,18);
   if(ty-10<=listTop&&ty-86>=listBottom)currencyRewards(r,x+90,ty-10,w-232,76);
   if(ty-24<=listTop&&ty-72>=listBottom)button(done?u8"완료":ready?u8"받기":owned?u8"미달성":u8"잠김",x+w-116,ty-24,96,90+n,ready,RaisedButton::Green,48,UiAction::SmallWidth);
  }
  UnSectionClip(false);
  if(owned){
   std::snprintf(line,sizeof(line),received==4?u8"전체 성장 보상 수령 완료":u8"성장 패키지 활성 · 수령 %d / 4",received);
   roundedReward(x+16,bottom+72,w-32,44,0x1B3B30,0x5A9E78);text(line,DX/2,bottom+62,w-48,.46f,0x8DDEAE);
  }else{
   button(IsGetHero(who)?price(IAP_ROBIN_GROWTH+who):u8"히어로 미보유",x+16,bottom+72,w-32,4,IsGetHero(who)&&!IapIsBusy(),RaisedButton::Yellow,48,UiAction::MediumWidth);
  }
 }else if(view==7){attendanceView(x,top,w,bottom);
 }else if(view==9){
  promotion(0,x+16,top-80,w-32,248,true);
  text(u8"구매 즉시 지급 · 뽑기와 출정 준비 지원",DX/2,top-356,w-32,.47f,0xFFE284);
  text(u8"계정당 1회 구매",DX/2,top-402,w-32,.44f,0xB4CCD2);
  if(robin.progression[29]){roundedReward(x+16,bottom+72,w-32,44,0x1B3B30,0x5A9E78);text(u8"구매 완료 · 구성품 지급 완료",DX/2,bottom+62,w-48,.48f,0x8DDEAE);}
  else button(price(IAP_STARTER),x+16,bottom+72,w-32,4,!IapIsBusy(),RaisedButton::Yellow,48,UiAction::MediumWidth);
 }else if(view==10||view==11){
  ShopMonthlyDraw(x+12,top-20,w-24,std::max(360,top-bottom-20),view-10);
 }else{
  text(u8"매일 무료 보급",DX/2,top-24,w-220,.7f);
  const int height=supply(x+16,top-92,w-32);
  if(height>110)text(u8"무료상자와 선택형 광고 보상은 서로 별개입니다",DX/2,top-92-height-16,w-32,.4f,0xB4CCD2);

 }
 if(!notice.empty()&&view!=7)text(notice.c_str(),DX/2,bottom+12,w-24,.38f,0xFFD183);
}
bool ProgressionTouch(int cmd){
 using namespace ProgressionUi;if(cmd<TOUCH_FUNC_PROGRESSION||cmd>TOUCH_FUNC_PROGRESSION_END)return false;
 const int n=cmd-TOUCH_FUNC_PROGRESSION;refresh();
 if(n==0){if(!ProgressionBack()&&popUpCnt>0)ClosePopUp();return true;}
 if(n==154){
  if(drawHandle!=MD_LOBBY||menuDepth>0)return true;
  while(popUpCnt>0)ClosePopUp();
  touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;ProgressionOpenFromLobby(6);return true;
 }
 if(n==130||n==131){monthlyCatalogOffset=scY[MENU_SHOP];ProgressionOpen(10+n-130);return true;}
 if(n>=150&&n<154){ProgressionOpen(6);return true;}
 if(n>=10&&n<=19){ProgressionOpen(n-10);return true;}
 if((view==-1||view==8)&&n==120){dailyChest();return true;}
 if((view==-1||view==8)&&n>=121&&n<124){requestAd(n-121);return true;}
 if(view==-1&&n==124){requestAd(3);return true;}
 if(n>=100&&n<104){
  if((view!=6&&(view!=-1||curMenu!=MENU_SHOP))||IsStageRealtime()||StageRunPersistentEquipment(0)||IapIsBusy())return true;
  const int target=n-99;if(target<=ProgressionGridLevel())return true;
  if(target==4){buy(IAP_GRID_32);return true;}
  long long diamonds=robin.coin;
  if(Progression::buyGrid(robin.progression,robin.progressionOwned[6],target,diamonds)){
   robin.coin=diamonds;Funnel::Mark(Funnel::GridUpgrade);SaveGame();NetCheckpoint();PlayMusic(M_COIN);mustRefresh=true;
  }
  return true;
 }
 if(view<0)return true;

 if(n==4){if(view==9&&!robin.progression[29])buy(IAP_STARTER);else if(view<3&&!SeasonPass::owned(robin.progressionOwned[view],MC_knlCurrentTimeStamp()))buy(IAP_ADV_PASS+view);else if(view>=3&&view<6&&!robin.progressionOwned[view]&&IsGetHero(view-3))buy(IAP_ROBIN_GROWTH+view-3);return true;}
 if(view<3&&n>=40&&n<80){const bool paid=n>=60;const int tier=n-(paid?60:40);int& claims=robin.progression[(paid?Progression::PaidClaims:Progression::FreeClaims)+view];
  const long long now=MC_knlCurrentTimeStamp();
  if(Progression::canClaim(SeasonPass::progress(robin.progression,view,now),claims,view,tier,!paid||SeasonPass::owned(robin.progressionOwned[view],now))&&grant(Progression::reward(view,tier,paid))){claims|=1<<tier;SaveGame();NetCheckpoint();PlayMusic(M_COIN);revealExtraGrant();}return true;
 }
 if(view>=3&&view<6&&n>=90&&n<94){const int who=view-3,tier=n-90,levels[]={1,10,20,30};int& claims=robin.progression[Progression::HeroClaims+who];
  if(robin.progressionOwned[3+who]&&IsGetHero(who)&&heroLevel(who)>=levels[tier]&&!(claims&(1<<tier))&&grant(Progression::heroReward(tier))){claims|=1<<tier;SaveGame();NetCheckpoint();PlayMusic(M_COIN);revealExtraGrant();}return true;
 }
 if(view==7&&n>=160&&n<191){
  const long long now=MC_knlCurrentTimeStamp();const int date=n-159;
  if(AttendanceCalendar::canClaim(robin.progression,now,date)&&grant(AttendanceCalendar::reward(date,30,HeroFragmentRewardTarget()>=0))){
   AttendanceCalendar::mark(robin.progression,now,date);attendanceStampDay=date;attendanceStampFrame=frame;
   SaveGame();NetCheckpoint();revealExtraGrant();PlayMusic(M_COIN);notice=u8"오늘의 출석 보상을 받았습니다";
  }return true;
 }

 return true;
}
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
extern "C" JNIEXPORT void JNICALL Java_org_cocos2dx_cpp_AppActivity_nativeRewardedEvent(JNIEnv*,jclass,jlong token,jint event){ProgressionUi::adEvent((unsigned)token,(int)event);}
#endif
bool ProgressionRecommendationReview(int choice){
 return ProgressionUi::view==(choice==0?9:choice==1?3+std::max(0,std::min(2,curHero)):0);
}
bool ProgressionAttendanceReview(bool prepare){
 if(!std::getenv("CS_PROGRESSION_REVIEW"))return false;
 static long long gold,gems,energy;
 const auto now=MC_knlCurrentTimeStamp();
 if(prepare){
  robin.progression[AttendanceCalendar::MonthState]=0;robin.progression[Progression::AttendanceClaims]=0;robin.progression[Progression::AttendanceDay]=0;
  gold=robin.gold;gems=robin.coin;energy=robin.heart;ProgressionOpen(7);return true;
 }
 const int date=ProgressionUi::attendanceStampDay;const auto r=AttendanceCalendar::reward(date,30);
 const bool once=robin.gold==gold+r.gold&&robin.coin==gems+r.gems&&robin.heart==energy+r.energy;
 ProgressionTouch(TOUCH_FUNC_PROGRESSION+159+date);
 return once&&robin.gold==gold+r.gold&&robin.coin==gems+r.gems&&robin.heart==energy+r.energy
  &&date==1&&!AttendanceCalendar::canClaim(robin.progression,now,date);
}
bool ProgressionBronzeAdReviewChecks(){
 using namespace ProgressionUi;
 if(!getenv("CS_QA_SHOP_TOUR")||ad.kind>=0||SharedRewardOpen())return false;
 refresh();const auto before=QAAccountSnapshot();const int day=robin.progression[Progression::ChestDay];
 unsigned token=ad.begin(3);adEvent(token+1,1);bool ok=token&&QAAccountSnapshot()==before;
 adEvent(token,2);adEvent(token,1);ok=ok&&QAAccountSnapshot()==before;
 token=ad.begin(3);adEvent(token,3);adEvent(token,1);ok=ok&&QAAccountSnapshot()==before;
 token=ad.begin(3);ok=ok&&ad.begin(3)==0;adEvent(token,1);
 const auto earned=QAAccountSnapshot();ok=ok&&ad.awarded&&SharedRewardOpen()&&earned!=before&&robin.progression[Progression::ChestDay]==day;
 adEvent(token,1);ok=ok&&QAAccountSnapshot()==earned;
 adEvent(token,2);adEvent(token,1);ok=ok&&ad.kind<0&&QAAccountSnapshot()==earned;
 return ok;
}
bool ProgressionReviewChecks(){
 if(!std::getenv("CS_PROGRESSION_REVIEW"))return false;
 const auto saved=std::unique_ptr<ROBINDATA>(new ROBINDATA(robin));
 const auto overflow=InventoryOverflowSnapshot();
 const int oldView=ProgressionUi::view;bool ok=true;
 std::fill(robin.progression,robin.progression+32,0);std::fill(robin.progressionOwned,robin.progressionOwned+7,0);
 robin.gold=100;robin.coin=30000;robin.heart=20;robin.progression[Progression::WaveWins]=60;
 for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type==ITEM_CREW)robin.inven[n].type=EMPTY;
 for(int n=0;n<2;++n){robin.inven[n].type=ITEM_CREW;robin.inven[n].detail=0;robin.inven[n].count=1;robin.inven[n].lv=n+1;}
 ProgressionOpen(0);ProgressionTouch(TOUCH_FUNC_PROGRESSION+40);
 ok=ok&&robin.coin==30025&&robin.gold==350&&robin.progression[Progression::Collection]==1;
 ProgressionTouch(TOUCH_FUNC_PROGRESSION+40);ProgressionTouch(TOUCH_FUNC_PROGRESSION+60);
 ok=ok&&robin.coin==30025;robin.progressionOwned[0]=SeasonPass::id(MC_knlCurrentTimeStamp());
 ProgressionTouch(TOUCH_FUNC_PROGRESSION+60);ProgressionTouch(TOUCH_FUNC_PROGRESSION+60);
 ok=ok&&robin.coin==30175&&robin.gold==1350;
 ProgressionOpen(6);ProgressionTouch(TOUCH_FUNC_PROGRESSION+100);
 ok=ok&&ProgressionGridLevel()==1&&robin.coin==27175;
 ProgressionTouch(TOUCH_FUNC_PROGRESSION+100);ok=ok&&robin.coin==27175;
 ProgressionTouch(TOUCH_FUNC_PROGRESSION+101);ProgressionTouch(TOUCH_FUNC_PROGRESSION+102);
 ok=ok&&ProgressionGridLevel()==3&&robin.coin==4175;
 ProgressionTouch(TOUCH_FUNC_PROGRESSION+103);ok=ok&&ProgressionGridLevel()==3;
 robin.progressionOwned[6]=1;ok=ok&&ProgressionGridLevel()==4;
 ProgressionOpen(7);const long long before=robin.coin;const int date=AttendanceCalendar::current(robin.progression,MC_knlCurrentTimeStamp());
 const auto attendanceReward=AttendanceCalendar::reward(date,30);const auto beforeGold=robin.gold,beforeEnergy=robin.heart;
 const int claim=TOUCH_FUNC_PROGRESSION+159+date;
 ProgressionTouch(claim);ProgressionTouch(claim);ProgressionTouch(TOUCH_FUNC_PROGRESSION+159+(date==30?1:date+1));
 ok=ok&&robin.coin==before+attendanceReward.gems&&robin.gold==beforeGold+attendanceReward.gold&&robin.heart==beforeEnergy+attendanceReward.energy;
 const int adCount=robin.progression[Progression::AdGems];const unsigned token=ProgressionUi::ad.begin(2);
 ProgressionUi::adEvent(token,1);ProgressionUi::adEvent(token,1);ProgressionUi::adEvent(token,2);
 ok=ok&&robin.coin==before+attendanceReward.gems+20&&robin.progression[Progression::AdGems]==adCount+1;
 const auto beforeChestGold=robin.gold;ok=ok&&ProgressionUi::dailyChest(false);const auto claimedGold=robin.gold;
 long long chestGold=0;for(int n=0;n<boxCardItemCnt[0];++n)if(boxCardItem[0][n].type==ITEM_GOLD){const auto gold=boxCardItem[0][n].count;ok=ok&&gold>=100&&gold<=200;chestGold+=gold;}
 ok=ok&&claimedGold==beforeChestGold+chestGold;
 ok=ok&&robin.progression[Progression::ChestDay]==Progression::day(MC_knlCurrentTimeStamp())&&!ProgressionUi::dailyChest(false)&&robin.gold==claimedGold;
 const long long ironBefore=GetItemCount(ITEM_IRON,0,GRADE_NORMAL),mixedGold=robin.gold,mixedGems=robin.coin;
 auto mixed=Progression::reward(0,14,true);mixed.material=30;mixed.boxes=2;mixed.boxTier=1; // Explicit mixed-grant fixture, independent of pass catalog.
 ok=ok&&ProgressionUi::grant(mixed)&&GetItemCount(ITEM_IRON,0,GRADE_NORMAL)==ironBefore+mixed.material
  &&robin.gold>=mixedGold+mixed.gold&&robin.coin==mixedGems+mixed.gems&&!ProgressionUi::extraGrantLoot.empty();
 ProgressionUi::extraGrantLoot.clear();
 robin=*saved;InventoryRestoreOverflow(overflow);ProgressionUi::view=oldView;return ok;
}

void ProgressionReviewPassFixtures(){
 if(!std::getenv("CS_PROGRESSION_REVIEW"))return;
 robin.progression[Progression::Adventure]=robin.progression[Progression::WaveWins]=Progression::threshold(0,1);
 robin.progression[Progression::Collection]=8;robin.progression[SeasonPass::CollectionCards]=Progression::threshold(1,3);
 robin.progression[Progression::Boss]=robin.progression[Progression::BossWins]=Progression::threshold(2,17);
 robin.progression[Progression::FreeClaims]=3;robin.progression[Progression::PaidClaims]=0;robin.progressionOwned[0]=0;
 robin.progression[Progression::FreeClaims+1]=7;robin.progression[Progression::PaidClaims+1]=3;robin.progressionOwned[1]=SeasonPass::id(MC_knlCurrentTimeStamp());
 robin.progression[Progression::FreeClaims+2]=(1<<17)-1;robin.progression[Progression::PaidClaims+2]=(1<<16)-1;robin.progressionOwned[2]=SeasonPass::id(MC_knlCurrentTimeStamp());
}
bool ProgressionPassReviewChecks(bool bottom){
 if(!std::getenv("CS_PROGRESSION_REVIEW"))return false;
 if(bottom)return ProgressionUi::lastVisibleTier==19&&ProgressionUi::firstVisibleTier>0&&scY[MENU_SHOP]==scT[MENU_SHOP];
 bool paid=false,free=false,arrows=false;
 for(int i=0;i<touchIndex;++i){const int cmd=touchRect[i][4]-TOUCH_FUNC_PROGRESSION;
  paid=paid||(cmd==62&&touchRect[i][0]>DX/2);free=free||(cmd==43&&touchRect[i][0]<DX/2);arrows=arrows||cmd==2||cmd==3;
 }
 return paid&&free&&!arrows&&scT[MENU_SHOP]>0;
}

bool HeroFragmentSourcesNativeReview(){
 std::unique_ptr<ROBINDATA> saved(new ROBINDATA(robin));const auto overflow=InventoryOverflowSnapshot();
 robin.heroFragmentVersion=1;robin.heroFragments[1]=robin.heroFragments[2]=0;
 const int day=Progression::day(MC_knlCurrentTimeStamp());robin.progression[Progression::ChestDay]=day-1;robin.gold=1000;
 bool ok=ProgressionUi::dailyChest(false)&&HeroFragmentCount(1)==6&&HeroFragmentCount(2)==0;
 ok=ok&&boxCardItemCnt[0]>=1&&boxCardItemCnt[0]<=2; // Plus one hero-fragment card.
 ok=ok&&!ProgressionUi::dailyChest(false)&&HeroFragmentCount(1)==6&&HeroFragmentCount(2)==0;
 const auto r=AttendanceCalendar::reward(7,30);ok=ok&&r.heroFragments==5&&AttendanceCalendar::reward(30,30).heroFragments==10&&AttendanceCalendar::reward(6,30).heroFragments==0;
 ok=ok&&ProgressionUi::grant(r)&&HeroFragmentCount(1)==11&&HeroFragmentCount(2)==0;
 robin.castleRepair.raidProofDay=day*4;
 for(int n=0;n<3;++n)ProgressionBossWin();
 ok=ok&&HeroFragmentCount(1)+HeroFragmentCount(2)==11;
 ProgressionBossWin();ok=ok&&HeroFragmentCount(1)+HeroFragmentCount(2)==11;
 ok=ok&&NetCastleRepairRoundtripSelfTest();
 GrantHeroFragments(1,100,false);ok=ok&&HeroFragmentRewardTarget()==MAXX;
 robin.progression[Progression::ChestDay]=day-1;
 ok=ok&&ProgressionUi::dailyChest(false)&&HeroFragmentCount(MAXX)==2&&!ProgressionUi::dailyChest(false);
 robin.earlyProgression.regionClears=0;
 for(int n=0;n<3;++n)ok=ok&&GrantRegionClearHeroFragments()==MAXX;
 ok=ok&&HeroFragmentCount(MAXX)==8&&GrantRegionClearHeroFragments()==-1;
 GrantHeroFragments(2,100,false);ok=ok&&HeroFragmentRewardTarget()>=0&&IsGetHero(HeroFragmentRewardTarget());
 for(int h=0;h<3;++h)robin.charData[h].exps=(int)NextExp(98);
 ok=ok&&HeroFragmentRewardTarget()==-1;
 robin.progression[Progression::ChestDay]=day-1;
 ok=ok&&ProgressionUi::dailyChest(false)&&boxCardItemCnt[0]>=2&&boxCardItemCnt[0]<=3;
 robin=*saved;InventoryRestoreOverflow(overflow);ProgressionUi::extraFragmentHero=-1;ProgressionUi::extraFragments=0;ProgressionUi::extraGrantLoot.clear();SaveGame();return ok;
}

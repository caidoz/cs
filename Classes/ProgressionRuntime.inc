// Included by Func_Menu.cpp. Every interactive surface uses the shared renderer.
#include "ProgressionEconomy.h"
#include <memory>
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
#include "platform/android/jni/JniHelper.h"
#endif
namespace ProgressionUi {
int view=-1,page=0;std::string notice;Progression::AdSession ad;
const char* passNames[]={u8"모험 돌파 패스",u8"동료 수집 패스",u8"보스 토벌 패스"};
const char* heroNames[]={u8"로빈",u8"다이애나",u8"맥스"};
const char* art[]={"res/hero-growth-robin.png","res/hero-growth-diana.png","res/hero-growth-maxx.png"};
int command(int n){return TOUCH_FUNC_PROGRESSION+n;}
const char* price(int product){const char* live=IapPriceText(product);return live&&live[0]?live:IapPlannedKrwPrice(product);}
void text(const char* t,int x,int top,int w,float z=.55f,int color=0xF2EBD8){SetFontColor(color);FittedTextStrSolid(t,x,top,w,40,z,CENTER,false);}
void button(const char* caption,int x,int top,int w,int cmd,bool enabled=true,int color=0x229ACF){
 UiAction::Button b;b.text=caption;b.command=command(cmd);b.enabled=enabled;b.fill=color;
 DrawUiActionButton(x,top,w,40,b);
}
void artwork(int who,int x,int top,int size){
 auto* t=cocos2d::Director::getInstance()->getTextureCache()->addImage(art[who]);if(!t)return;
 t->setAliasTexParameters();const auto d=t->getContentSizeInPixels();const float scale=std::min(size/d.width,size/d.height);
 DrawMenuBackdropCrop(t,0,0,(int)d.width,(int)d.height,x+(int)((size-d.width*scale)/2),top,(int)(d.width*scale),(int)(d.height*scale));
}
void refresh(){
 for(int n=0;n<GetMaxInven();++n){const auto& it=robin.inven[n];if(it.type==ITEM_CREW&&it.count>0)Progression::discover(robin.progression,it.detail);}
 robin.progression[Progression::Adventure]=std::max(robin.progression[Progression::Adventure],std::max(robin.progression[Progression::WaveWins],(int)robin.mergeStageCleared*15));
 robin.progression[Progression::Boss]=std::max(robin.progression[Progression::Boss],robin.progression[Progression::BossWins]);
 const int today=Progression::day(MC_knlCurrentTimeStamp());if(robin.progression[Progression::AdDay]!=today){robin.progression[Progression::AdDay]=today;for(int i=0;i<3;++i)robin.progression[Progression::AdGold+i]=0;}
 if(!robin.progression[Progression::AttendanceStart])robin.progression[Progression::AttendanceStart]=today;
}
bool grant(const Progression::Reward& r){
 if(!Progression::fits(r,robin.gold,robin.coin,robin.heart,GOLD_MAX)){notice=u8"재화 보유 한도를 확인하세요";return false;}
 robin.gold+=r.gold;robin.coin+=r.gems;robin.heart+=r.energy;return true;
}
void rewardText(const Progression::Reward& r,char* out,size_t size){std::snprintf(out,size,u8"골드 %lld · 다이아 %lld%s",r.gold,r.gems,r.energy?u8" · 번개 포함":"");}
void buy(int product){if(IapCanPurchase(product)&&!IapIsBusy())IapBuy(product);else notice=u8"스토어 상품·영수증 검증 연결 후 구매할 수 있습니다";}
void adEvent(unsigned token,int event){
 if(token!=ad.token||ad.kind<0)return;
 if(event==1){refresh();const int kind=ad.kind;
  if(!ad.awarded&&robin.progression[Progression::AdGold+kind]<Progression::adCap(kind)&&Progression::fits(Progression::adReward(kind),robin.gold,robin.coin,robin.heart,GOLD_MAX)&&ad.earn(token)){
   grant(Progression::adReward(kind));++robin.progression[Progression::AdGold+kind];SaveGame();notice=u8"시청 완료! 보상을 받았습니다";PlayMusic(M_COIN);
  }
 }else if(event==2||event==3){ad.close(token);if(event==3)notice=u8"광고를 불러오지 못했습니다. 잠시 후 다시 시도하세요";}
}
void requestAd(int kind){
 refresh();if(robin.progression[Progression::AdGold+kind]>=Progression::adCap(kind)||!Progression::fits(Progression::adReward(kind),robin.gold,robin.coin,robin.heart,GOLD_MAX))return;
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
bool adsAvailable(){
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
 cocos2d::JniMethodInfo m;if(!cocos2d::JniHelper::getStaticMethodInfo(m,"org/cocos2dx/cpp/AppActivity","rewardedAdsAvailable","()Z"))return false;
 const bool okay=m.env->CallStaticBooleanMethod(m.classID,m.methodID);m.env->DeleteLocalRef(m.classID);return okay;
#else
 return false;
#endif
}
bool dailyChest(bool reveal=true){
 refresh();const int today=Progression::day(MC_knlCurrentTimeStamp());if(robin.progression[Progression::ChestDay]>=today)return false;
 std::unique_ptr<ROBINDATA> backup(new ROBINDATA(robin));const auto overflow=InventoryOverflowSnapshot();
 if(!GenerateShopBoxReward(0))return false;std::vector<ITEM> items;
 for(int n=0;n<boxCardItemCnt[0];++n)if(boxCardItem[0][n].type==ITEM_GOLD)boxCardItem[0][n].count=ShopTreasure::GoldReward(0,(int)boxCardItem[0][n].count);
 long long gold=0;for(int n=0;n<boxCardItemCnt[0];++n)if(boxCardItem[0][n].type==ITEM_GOLD)gold+=boxCardItem[0][n].count;
 if(robin.gold>GOLD_MAX-gold){notice=u8"골드 보유 한도를 확인하세요";return false;}
 for(int n=0;n<boxCardItemCnt[0];++n){const ITEM it=boxCardItem[0][n];
  if(!GetItem(it.type,it.lv,it.detail,it.grade,it.count,false)){robin=*backup;InventoryRestoreOverflow(overflow);SaveGame();notice=u8"보관함 여유를 확인하세요";return false;}
  ITEM actual=it;if((IsEquipItemType(it.type)||it.type==ITEM_CREW)&&itemObj>=0&&itemObj<GetMaxInven()){actual=robin.inven[itemObj];actual.count=it.count;}items.push_back(actual);
 }
 if(items.empty()){robin=*backup;InventoryRestoreOverflow(overflow);return false;}
 robin.progression[Progression::ChestDay]=today;SaveGame();if(reveal&&!GotoGachaGranted(items.data(),(int)items.size(),BOX_PAID0))SharedRewardShow(items.data(),(int)items.size());PlayMusic(M_COIN);return true;
}
int heroLevel(int who){int lv=1;while(lv<99&&robin.charData[who].exps>=NextExp(lv))++lv;return lv;}
}
int ProgressionGridLevel(){return Progression::gridLevel(robin.progression[Progression::Grid],robin.progressionOwned[6]);}
void ProgressionBossWin(){if(std::getenv("CS_RAID_REVIEW"))return;robin.progression[Progression::BossWins]=std::min(1000000,robin.progression[Progression::BossWins]+1);SaveGame();}
void ProgressionWaveWin(){robin.progression[Progression::WaveWins]=std::min(1000000,robin.progression[Progression::WaveWins]+1);}
void ProgressionOpen(int view){ProgressionUi::view=std::max(-1,std::min(8,view));ProgressionUi::page=0;ProgressionUi::notice.clear();ProgressionUi::refresh();}
void ProgressionDraw(){
 using namespace ProgressionUi;refresh(); // ShopDraw already registered the page's back button.
 const int x=24,w=DX-48,top=DY-136,bottom=MergeRouletteBottomNavHeight()+24;
 DrawUiPopupFrame(x,top,w,std::max(400,top-bottom));button(u8"목록",x+12,top-12,88,0);
 char line[180];
 if(view<3){
  text(passNames[view],DX/2,top-20,w-224,.7f);const int p=robin.progression[Progression::Adventure+view];
  std::snprintf(line,sizeof(line),view==0?u8"웨이브 승리 %d · 3회마다 1단계":view==1?u8"동료 수집 %d종 · 2종마다 1단계":u8"보스 습격 격퇴 %d회 · 1회마다 1단계",p);
  text(line,DX/2,top-64,w-24,.48f,0xAFC3CF);
  text(u8"FREE",x+w/4,top-102,w/2,.65f,0x9FE4B4);text(u8"PREMIUM",x+w*3/4,top-102,w/2,.65f,0xFFE284);
  const int rows=std::max(1,std::min(8,(top-bottom-230)/108));page=std::min(page,(Progression::Tiers-1)/rows);const int first=page*rows;
  for(int n=0;n<rows&&first+n<Progression::Tiers;++n){const int tier=first+n,ty=top-140-n*108;
   std::snprintf(line,sizeof(line),u8"단계 %d / 목표 %d",tier+1,Progression::threshold(view,tier));text(line,DX/2,ty,w-24,.43f);
   for(int paid=0;paid<2;++paid){const int left=x+12+paid*w/2,cw=w/2-24;const auto r=Progression::reward(view,tier,paid!=0);
    DrawPixelPanel(left,ty-23,cw,72,paid?0x302A1A:0x17312C,paid?0x9F8749:0x54786B);
    ShopSupplyIcon(1,left+8,ty-27,22);ShopSupplyIcon(0,left+cw/3+8,ty-27,22);ShopSupplyIcon(2,left+cw*2/3+8,ty-27,22);
    const auto gold=UiAction::Sizing::amount(r.gold),gems=UiAction::Sizing::amount(r.gems);
    text(gold.c_str(),left+cw/6+16,ty-29,cw/3-28,.37f);
    text(gems.c_str(),left+cw/2+16,ty-29,cw/3-28,.4f,0xFFE284);
    std::snprintf(line,sizeof(line),r.energy?"%lld":"-",r.energy);text(line,left+cw*5/6+16,ty-29,cw/3-28,.4f);
    const int claims=robin.progression[(paid?Progression::PaidClaims:Progression::FreeClaims)+view];const bool owned=!paid||robin.progressionOwned[view]>0;
    const bool ready=Progression::canClaim(p,claims,view,tier,owned);
    button(claims&(1<<tier)?u8"완료":!owned?u8"잠김":p<Progression::threshold(view,tier)?u8"진행 중":u8"수령",left+8,ty-51,cw-16,40+paid*20+tier,ready,paid?0xD9971B:0x208C46);
   }
  }
  button("<",x+12,bottom+94,88,2,page>0);button(">",x+w-100,bottom+94,88,3,(page+1)*rows<Progression::Tiers);
  std::snprintf(line,sizeof(line),u8"%d–%d / 20 · 기간 제한 없음 · 이전 단계 소급 수령",first+1,std::min(20,first+rows));text(line,DX/2,bottom+88,w-220,.34f);
  const int product=IAP_ADV_PASS+view;std::snprintf(line,sizeof(line),robin.progressionOwned[view]?u8"프리미엄 이용 중":u8"프리미엄 해금 · %s",price(product));
  button(line,x+w/2-152,bottom+44,304,4,!robin.progressionOwned[view]&&IapCanPurchase(product),0xD9971B);
 }else if(view<6){const int who=view-3;std::snprintf(line,sizeof(line),u8"%s 성장 패키지",heroNames[who]);text(line,DX/2,top-24,w-220,.7f);
  artwork(who,x+16,top-80,192);DrawShopGemBundle(who,x+w-184,top-92,96);
  ShopSupplyIcon(1,x+w-272,top-110,56);ShopSupplyIcon(2,x+w-80,top-110,56);
  text(u8"다이아 1,500 · 골드 30,000 · 에너지 60",x+w*2/3,top-230,w/2,.4f,0xFFE284);
  const int levels[]={1,10,20,30};const int lv=heroLevel(who);const bool owned=robin.progressionOwned[3+who]>0;
  for(int n=0;n<4;++n){const int ty=top-292-n*68;const auto r=Progression::heroReward(n);
   std::snprintf(line,sizeof(line),u8"Lv.%d · 다이아 %lld / 골드 %lld / 번개 %lld",levels[n],r.gems,r.gold,r.energy);text(line,x+w/2-54,ty,w-180,.39f);
   button(robin.progression[Progression::HeroClaims+who]&(1<<n)?u8"완료":u8"수령",x+w-112,ty+4,96,90+n,owned&&lv>=levels[n]&&!(robin.progression[Progression::HeroClaims+who]&(1<<n)),0x208C46);
  }
  std::snprintf(line,sizeof(line),owned?u8"구매 완료":u8"성장 패키지 · %s",price(IAP_ROBIN_GROWTH+who));
  button(line,x+w/2-176,bottom+54,352,4,!owned&&IsGetHero(who)&&IapCanPurchase(IAP_ROBIN_GROWTH+who),0xD9971B);
 }else if(view==6){
  text(u8"전투 그리드 확장",DX/2,top-24,w-220,.7f);const int level=ProgressionGridLevel();
  std::snprintf(line,sizeof(line),u8"현재 %d칸 · 성 성장과 독립 · 계정 영구 적용",16+4*level);text(line,DX/2,top-76,w-24,.5f);
  for(int n=0;n<4;++n){const int ty=top-130-n*100;DrawPixelPanel(x+16,ty,w-32,88,0x172732,0x526B7B);
   std::snprintf(line,sizeof(line),u8"%d단계 · %d → %d칸",n+1,16+4*n,20+4*n);text(line,x+w/3,ty-16,w/2,.55f);
   if(n<3)std::snprintf(line,sizeof(line),u8"%s 다이아",UiAction::Sizing::amount(Progression::gridCost(n)).c_str());else std::snprintf(line,sizeof(line),u8"%s · 현금 전용",price(IAP_GRID_32));
   text(line,x+w/3,ty-50,w/2,.45f,0xFFE284);
   const bool can=n==level&&(n<3?robin.coin>=Progression::gridCost(n):IapCanPurchase(IAP_GRID_32));
   button(n<level?u8"개방 완료":u8"개방",x+w-152,ty-24,120,100+n,can,0x208C46);
  }text(u8"다이아 기준가: 1개 = 10원 · 묶음 구매 시 추가 지급",DX/2,bottom+60,w-24,.42f,0xAFC3CF);
 }else if(view==7){
  text(u8"신입 성주 7일 출석",DX/2,top-24,w-220,.7f);const int today=Progression::day(MC_knlCurrentTimeStamp());
  text(u8"하루 한 번 · 놓친 날도 다음 접속일에 이어서",DX/2,top-76,w-24,.46f,0xAFC3CF);
  int next=0;while(next<7&&(robin.progression[Progression::AttendanceClaims]&(1<<next)))++next;
  for(int n=0;n<7;++n){const int ty=top-126-n*62;const bool done=robin.progression[Progression::AttendanceClaims]&(1<<n);
   std::snprintf(line,sizeof(line),u8"%d일차 · 골드 %d / 다이아 %d / 번개 10",n+1,500*(n+1),n==6?100:25);text(line,x+w/2-42,ty,w-152,.41f);
   button(done?u8"완료":u8"수령",x+w-112,ty+6,96,110+n,!done&&n==next&&robin.progression[Progression::AttendanceDay]<today,0x208C46);
  }
 }else{
  const bool ads=adsAvailable();
  text(u8"매일 무료 보급",DX/2,top-24,w-220,.7f);DrawShopPackageArt(1,x+w/2-48,top-80,96);
  const bool chest=robin.progression[Progression::ChestDay]<Progression::day(MC_knlCurrentTimeStamp());
  text(u8"브론즈 보물상자 · 매일 KST 00시 초기화",DX/2,top-186,w-24,.48f);
  button(chest?u8"무료상자 열기":u8"오늘 수령 완료",x+w/2-144,top-230,288,120,chest,0x208C46);
  for(int k=0;k<3;++k){const int ty=top-310-k*88;
   std::snprintf(line,sizeof(line),k==0?u8"광고 시청 · 골드 1,000":k==1?u8"광고 시청 · 에너지 10":u8"광고 시청 · 다이아 20");text(line,x+w/2-60,ty,w-180,.5f);
   const int used=robin.progression[Progression::AdGold+k];std::snprintf(line,sizeof(line),"%d / %d",used,Progression::adCap(k));text(line,x+w/2-60,ty-30,w-180,.42f,0xAFC3CF);
   button(ads?u8"시청":u8"준비 중",x+w-128,ty+2,112,121+k,ads&&ad.kind<0&&used<Progression::adCap(k),0x229ACF);
  }
  if(!ads)text(u8"광고 보상은 모바일 광고 연결 후 이용할 수 있습니다",DX/2,bottom+32,w-24,.38f,0xAFC3CF);
 }
 if(!notice.empty())text(notice.c_str(),DX/2,bottom+12,w-24,.38f,0xFFD183);
}
bool ProgressionTouch(int cmd){
 using namespace ProgressionUi;if(cmd<TOUCH_FUNC_PROGRESSION||cmd>TOUCH_FUNC_PROGRESSION_END)return false;
 const int n=cmd-TOUCH_FUNC_PROGRESSION;refresh();
 if(n==0){view=-1;return true;}
 if(n>=10&&n<=18){ProgressionOpen(n-10);return true;}
 if(view<0)return true;
 if(n==2){page=std::max(0,page-1);return true;}if(n==3){page=std::min(19,page+1);return true;}
 if(n==4){if(view<3&&!robin.progressionOwned[view])buy(IAP_ADV_PASS+view);else if(view>=3&&view<6&&!robin.progressionOwned[view]&&IsGetHero(view-3))buy(IAP_ROBIN_GROWTH+view-3);return true;}
 if(view<3&&n>=40&&n<80){const bool paid=n>=60;const int tier=n-(paid?60:40);int& claims=robin.progression[(paid?Progression::PaidClaims:Progression::FreeClaims)+view];
  if(Progression::canClaim(robin.progression[Progression::Adventure+view],claims,view,tier,!paid||robin.progressionOwned[view]>0)&&grant(Progression::reward(view,tier,paid))){claims|=1<<tier;SaveGame();PlayMusic(M_COIN);}return true;
 }
 if(view>=3&&view<6&&n>=90&&n<94){const int who=view-3,tier=n-90,levels[]={1,10,20,30};int& claims=robin.progression[Progression::HeroClaims+who];
  if(robin.progressionOwned[3+who]&&heroLevel(who)>=levels[tier]&&!(claims&(1<<tier))&&grant(Progression::heroReward(tier))){claims|=1<<tier;SaveGame();PlayMusic(M_COIN);}return true;
 }
 if(view==6&&n>=100&&n<104){const int level=ProgressionGridLevel();if(n-100!=level||IsStageRealtime()||StageRunPersistentEquipment(0))return true;
  if(level<3&&robin.coin>=Progression::gridCost(level)){robin.coin-=Progression::gridCost(level);robin.progression[Progression::Grid]=level+1;SaveGame();PlayMusic(M_COIN);}else if(level==3)buy(IAP_GRID_32);return true;
 }
 if(view==7&&n>=110&&n<117){int next=0;while(next<7&&(robin.progression[Progression::AttendanceClaims]&(1<<next)))++next;
  const int today=Progression::day(MC_knlCurrentTimeStamp());if(n-110==next&&robin.progression[Progression::AttendanceDay]<today&&grant({500LL*(next+1),next==6?100LL:25LL,10})){
   robin.progression[Progression::AttendanceClaims]|=1<<next;robin.progression[Progression::AttendanceDay]=today;SaveGame();PlayMusic(M_COIN);}return true;
 }
 if(view==8&&n==120){dailyChest();return true;}if(view==8&&n>=121&&n<124){requestAd(n-121);return true;}return true;
}
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
extern "C" JNIEXPORT void JNICALL Java_org_cocos2dx_cpp_AppActivity_nativeRewardedEvent(JNIEnv*,jclass,jlong token,jint event){ProgressionUi::adEvent((unsigned)token,(int)event);}
#endif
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
 ok=ok&&robin.coin==30025;robin.progressionOwned[0]=1;
 ProgressionTouch(TOUCH_FUNC_PROGRESSION+60);ProgressionTouch(TOUCH_FUNC_PROGRESSION+60);
 ok=ok&&robin.coin==30175&&robin.gold==1350;
 ProgressionOpen(6);ProgressionTouch(TOUCH_FUNC_PROGRESSION+100);
 ok=ok&&ProgressionGridLevel()==1&&robin.coin==27175;
 ProgressionTouch(TOUCH_FUNC_PROGRESSION+100);ok=ok&&robin.coin==27175;
 ProgressionTouch(TOUCH_FUNC_PROGRESSION+101);ProgressionTouch(TOUCH_FUNC_PROGRESSION+102);
 ok=ok&&ProgressionGridLevel()==3&&robin.coin==4175;
 ProgressionTouch(TOUCH_FUNC_PROGRESSION+103);ok=ok&&ProgressionGridLevel()==3;
 robin.progressionOwned[6]=1;ok=ok&&ProgressionGridLevel()==4;
 ProgressionOpen(7);const long long before=robin.coin;ProgressionTouch(TOUCH_FUNC_PROGRESSION+110);ProgressionTouch(TOUCH_FUNC_PROGRESSION+110);ProgressionTouch(TOUCH_FUNC_PROGRESSION+111);
 ok=ok&&robin.coin==before+25;
 const int adCount=robin.progression[Progression::AdGems];const unsigned token=ProgressionUi::ad.begin(2);
 ProgressionUi::adEvent(token,1);ProgressionUi::adEvent(token,1);ProgressionUi::adEvent(token,2);
 ok=ok&&robin.coin==before+45&&robin.progression[Progression::AdGems]==adCount+1;
 const auto beforeChestGold=robin.gold;ok=ok&&ProgressionUi::dailyChest(false);const auto claimedGold=robin.gold;
 long long chestGold=0;for(int n=0;n<boxCardItemCnt[0];++n)if(boxCardItem[0][n].type==ITEM_GOLD){const auto gold=boxCardItem[0][n].count;ok=ok&&gold>=100&&gold<=200;chestGold+=gold;}
 ok=ok&&claimedGold==beforeChestGold+chestGold;
 ok=ok&&robin.progression[Progression::ChestDay]==Progression::day(MC_knlCurrentTimeStamp())&&!ProgressionUi::dailyChest(false)&&robin.gold==claimedGold;
 robin=*saved;InventoryRestoreOverflow(overflow);ProgressionUi::view=oldView;return ok;
}

// Included after the existing catalog/card helpers in Func_Menu.cpp.
#include "ShopCatalogModel.h"
#include "DailySupplyModel.h"
#include <memory>
#include <chrono>
#include "CoreClass.h"
#include "QAAccountSnapshot.h"
#include <fstream>
namespace ShopSpec {
int tab=ShopCatalog::Gear,hero=0,detail=-1,page=0;
constexpr int RecommendChest=1900013700,RecommendSecond=1900013701;
int pendingJump=-1,sectionOffset[4]={},lastBodyTop=0,lastBodyBottom=0;
bool resultOpen=false,purchasing=false,transactionReview=false;
int resultUntil=0;
int currencyCardsDrawn=0;
std::chrono::steady_clock::time_point lastPurchaseTime;
std::string message;
struct Candidate {int type,detail;};
std::vector<ITEM> granted;
const char* KindName(int k) {static const char* names[]={"무기 보급","방어구 보급","동료 모집","특수 아이템 보급"};return names[Max(0,Min(3,k))];}
void Label(const char* text,int x,int y,int width,float size=.75f,int color=COLOR_WHITE) {
 SetFontColor(color);FittedTextStrSolid(text,x,y,width,64,size,CENTER,false);   //실제 글꼴 폭으로 칸 안에 맞춘다
}
void Button(const char* text,int x,int y,int w,int h,int command,bool enabled=true,bool selected=false) {
 UiButtonStyle style;style.fill=selected?RaisedButton::Yellow:RaisedButton::Blue;
 DrawUiButton(x,y,w,h,text,command,selected,enabled,style);
}
// Each offer keeps its title, authored artwork, exact rewards and action together.
// Shared raised buttons retain the existing progression commands and purchase flow.
void PackageCard(int product,const char* title,const Progression::Reward& rewards,const char* detail,int x,int top,int w,int command,bool owned=false){
 const int h=272;MenuUi::panel(x,top,w,h,MenuUi::Paper,MenuUi::Edge);
 const bool pass=product>=IAP_ADV_PASS&&product<=IAP_BOSS_PASS;
 const char* seals[]={"res/menu-pass-adventure-v3.png","res/menu-pass-companions-v3.png","res/menu-pass-boss-v3.png"};
 if(pass)MenuUi::artwork(seals[product-IAP_ADV_PASS],x+20,top-14,96,96,false);
 else if(product==IAP_STARTER){DrawUiCurrencyIcon(UiAction::GemResource,x+36,top-30,64);}
 if(product>=IAP_ROBIN_GROWTH&&product<=IAP_MAXX_GROWTH)
  ProgressionUi::illustration(product-IAP_ROBIN_GROWTH,x+20,top-14,96,96);
 MenuUi::label(title,x+136,top-20,w-156,36,26,MenuUi::Ink);
 MenuUi::label(detail,x+136,top-64,w-156,40,18,MenuUi::Ink);
 MemRect(x+20,top-114,w-40,1,MenuUi::PaperShade);
 const long long amounts[]={rewards.gold,rewards.gems,rewards.energy,rewards.boxes,rewards.material};
 static const char* labels[]={u8"골드",u8"다이아",u8"에너지",u8"상자",u8"제작 재료"};
 int count=0;for(auto n:amounts)if(n>0)++count;
 const int gap=8,tile=(w-40-gap*Max(0,count-1))/Max(1,count);int slot=0;
 for(int kind=0;kind<5;++kind)if(amounts[kind]>0){
  const int at=x+20+slot++*(tile+gap),cy=top-126;
  if(kind<3)DrawUiCurrencyIcon(kind==0?UiAction::GoldResource:kind==1?UiAction::GemResource:UiAction::EnergyResource,at+(tile-24)/2,cy,24);
  else if(kind==3){const int image=ChestImageId(BOX_PAID0+rewards.boxTier);if(!sprite[image])LoadImg(image);
   if(sprite[image])DrawImageScale(510,512,0,0,at+(tile-24)/2,cy,false,false,false,false,false,24.f/512,24.f/512,sprite[image],image);}
  else DrawIcon(GetItemIcon(ITEM_IRON,0,GRADE_NORMAL),at+(tile-24)/2,cy,24.f/ITEMICONSIZE,false,false,false,true);
  MenuUi::label(UiAction::Sizing::amount(amounts[kind]),at,cy-30,tile,26,20,MenuUi::Ink,true);
  MenuUi::label(labels[kind],at,cy-57,tile,20,15,MenuUi::Ink,true);
 }
 MemRect(x+4,top-206,w-8,62,MenuUi::PaperShade);
 MenuUi::label(owned?u8"이용 중":pass?u8"무료 + 프리미엄 총 구성":u8"구성·수령 조건 확인",x+20,top-222,w-252,30,18,MenuUi::Ink);
 MenuUi::action(owned?u8"보상 보기":ProgressionUi::price(product),x+w-228,top-216,208,44,ProgressionUi::command(command),owned?RaisedButton::Green:RaisedButton::Yellow);
}
void OfferFooter(const char* title,const char* price,int x,int top,int width,int command,int fill){
 const int buttonWidth=160,gap=16,labelWidth=width-buttonWidth-gap;
 Label(title,x+labelWidth/2,top-10,labelWidth,.64f);
 UiButtonStyle style;style.fill=fill;
 DrawUiButton(x+width-buttonWidth,top,buttonWidth,UiAction::Sizing::PriceHeight,price,ProgressionUi::command(command),false,true,style);
}
std::vector<Candidate> Pool(int kind,int who) {
 std::vector<Candidate> out;
 const auto add=[&](int type,int count) {for(int d=0;d<count;++d)
  if(!IsBoxLockedItem(type,d,GRADE_NORMAL))out.push_back({type,d});};
 if(kind==0) add(ITEM_SWORD+who,who==0?TOTAL_SWORD:who==1?TOTAL_GUN:TOTAL_BOOMERANG);
 else if(kind==1) {
  const int base[]={ITEM_HELM,ITEM_ARMOR,ITEM_GUNTLET,ITEM_KILT,ITEM_GREAVES};
  const int counts[]={TOTAL_HELM,TOTAL_ARMOR,TOTAL_GUNTLET,TOTAL_KILT,TOTAL_GREAVES};
  for(int i=0;i<5;++i)add(base[i]+who,counts[i]);
 } else if(kind==2) add(ITEM_CREW,gTotalCrew);
 else {add(ITEM_NECK,TOTAL_NECK);add(ITEM_RING,TOTAL_RING);add(ITEM_ESSENCE,TOTAL_ESSENCE);}
 return out;
}
const char* CandidateName(const Candidate& c) {
 if(c.type==ITEM_CREW) return textId[TEXT_MONSTERNAME_START+crewData[c.detail*CREWDATASIZE+CREWDATA_TYPE]];
 return textId[TEXT_ITEMNAME_START+GetItemName(c.type,c.detail,GRADE_NORMAL)];
}
//재화 묶음인가. 재화 탭이 따로 받으므로 패키지 탭에서는 뺀다 - 안 빼면
//같은 상품이 두 탭에 나온다(옛 추천/보급품이 그랬다).
bool IsCurrencyProduct(int product) {
 return product>=IAP_COIN_01&&product<=IAP_COIN_06;
}
void GoldCard(int tier,int x,int y,int w,int h){
 MenuUi::panel(x,y,w,h,MenuUi::Surface,MenuUi::Edge);
 char text[80];sprintf(text,"골드 %lld",ShopGold::Amount(tier));Label(text,x+w/2,y-14,w-16,.75f);
 const int size=Min(w-32,h-116);
 const int image=COIN_0_IMG+tier;if(!sprite[image])LoadImg(image);
 // Restore the authored six gold bundles; never assemble shop art from HUD coins.
 if(sprite[image])DrawImage(448,448,32,0,x+(w-size)/2,y-44,false,0,0,0,0,size/448.f,sprite[image],image);
 const bool can=robin.coin>=ShopGold::Price(tier)&&robin.gold<=GOLD_MAX-ShopGold::Amount(tier)&&!IapIsBusy();
 const int by=y-h+60;
 snprintf(text,sizeof(text),"%lld",(long long)ShopGold::Price(tier));
 UiAction::Button buy;buy.content=UiAction::IconText;buy.primary.image=ITEM_PREMIUM_DIAMOND_ICON;buy.text=text;buy.command=TOUCH_FUNC_SHOP_GOLD+tier;buy.fill=RaisedButton::Green;buy.enabled=can;buy.sizeRole=UiAction::MenuActionSize;
 DrawUiActionButton(x+12,by,w-24,48,buy);
}
bool EnergyCanBuy(int tier){return robin.coin>=ShopEnergy::Price(tier)&&robin.heart+ShopEnergy::Amount(tier)<=GetInitHeart()&&!IapIsBusy();}
void EnergyCard(int tier,int x,int y,int w,int h){
 MenuUi::panel(x,y,w,h,MenuUi::Surface,MenuUi::Edge);
 char text[80];sprintf(text,"에너지 %d",ShopEnergy::Amount(tier));Label(text,x+w/2,y-14,w-12,.85f);
 const int size=Min(w-32,h-116);
 DrawUiCurrencyIcon(UiAction::EnergyResource,x+(w-size)/2,y-44,size);
 const int by=y-h+60;
 snprintf(text,sizeof(text),"%lld",(long long)ShopEnergy::Price(tier));
 UiAction::Button buy;buy.content=UiAction::IconText;buy.primary.image=ITEM_PREMIUM_DIAMOND_ICON;buy.text=text;buy.command=TOUCH_FUNC_SHOP_ENERGY+tier;buy.fill=RaisedButton::Green;buy.enabled=EnergyCanBuy(tier);buy.sizeRole=UiAction::MenuActionSize;
 DrawUiActionButton(x+12,by,w-24,48,buy);
}
void Overlay(int top) {
 if(detail<0&&!resultOpen)return;
 if(resultOpen){
  if(SharedRewardOpen()){SharedRewardDraw();return;}
  resultOpen=false;granted.clear();message.clear();return;
 }
 ResetRectPoint();SetAlpha(24);MemRect(0,top,DX,top,0);SetAlpha(ALPHA_MAX);
 const auto popup=RetroUi::Dialog(DX,DY);const int x=popup.x,w=popup.w,y=popup.top,h=popup.h;
 DrawUiPopupFrame(x,y,w,h);
 const auto close=RetroUi::Close(popup,DX);UiAction::Button back;back.surface=UiAction::PopupClose;back.command=resultOpen?TOUCH_FUNC_SHOP_RESULT_CLOSE:TOUCH_FUNC_SHOP_CATALOG_CLOSE;DrawUiActionButton(close.x,close.top,close.w,close.h,back);
 const auto pool=Pool(detail,hero);const int rows=Max(1,Min(3,(h-190)/92)),per=rows*4;
 const int pages=Max(1,((int)pool.size()+per-1)/per);page=Min(page,pages-1);
 Label(KindName(detail),DX/2,y-44,w-130,.95f);
 Label("영구 지급 · 실제 데이터 후보 목록",DX/2,y-76,w-24,.7f,0x8FE0BA);
 Label("가격·등급 확률 미정 / 구매 준비 중",DX/2,y-102,w-24,.7f,0xE6C56B);
 Label("장비는 개별 보관 · 동료 중복은 기존 수량 합산",DX/2,y-126,w-24,.6f);
 for(int i=0;i<per&&page*per+i<(int)pool.size();++i) {
  const auto& c=pool[page*per+i];const int cell=(w-32)/4,cx=x+16+(i%4)*cell,cy=y-158-(i/4)*92;
  DrawPixelPanel(cx,cy,cell-4,86);
  DrawIcon(GetItemIcon(c.type,c.detail,GRADE_NORMAL),cx+cell/2-16,cy-8,1,false,false,false,true);
  Label(CandidateName(c),cx+cell/2,cy-52,cell-12,.5f);
 }
 Button("<",x+16,y-h+42,44,32,TOUCH_FUNC_SHOP_POOL_PREV,page>0);
 char label[48];sprintf(label,"%d / %d · %d종",page+1,pages,(int)pool.size());Label(label,DX/2,y-h+34,w-140,.7f);
 Button(">",x+w-60,y-h+42,44,32,TOUCH_FUNC_SHOP_POOL_NEXT,page+1<pages);
}
int monthlyFirstVisibleDay=0,monthlyLastVisibleDay=0;
void Monthly(int x,int y,int w,int h,int kind){
 const float s=DX/640.f;const long long now=MC_knlCurrentTimeStamp();
 const long long until=kind?robin.heartPassTs:robin.growthPassTs;const bool on=until>now;
 Label(u8"30일 추가 보상 전체 목록",x+w/2,y-(int)(10*s),w-20,.60f*s);
 DrawShopPackageArt(kind?4:3,x+(int)(14*s),y-(int)(38*s),(int)(72*s));
 char text[160];
 if(on)snprintf(text,sizeof(text),u8"이용 중 · %lld일 남음",(until-now+86399)/86400);
 else snprintf(text,sizeof(text),u8"30일 보급 구성 미리보기");
 Label(text,x+w/2+(int)(38*s),y-(int)(44*s),w-(int)(116*s),.44f*s,on?0x8EE6B8:0xCFD6D8);
 Label(u8"KST 00시 초기화 · 미접속분 미지급",x+w/2+(int)(38*s),y-(int)(72*s),w-(int)(116*s),.33f*s,0xA5B5C2);
 const auto base=DailySupply::Daily(false,false),paid=DailySupply::Daily(!kind,kind!=0);
 const Progression::Reward extra{paid.gold-base.gold,paid.gems-base.gems,paid.energy-base.energy};
 Label(kind?u8"매일 추가 에너지 10 · 상한 +50 · 회복 2배":u8"매일 추가 골드 700 · 다이아 300 · 전투 골드 +20%",x+w/2,y-(int)(116*s),w-20,.36f*s,0x93C9C4);
 const int listTop=y-(int)(152*s),listBottom=y-h+(int)(184*s),visible=std::max(1,listTop-listBottom),row=(int)(96*s),content=30*row;
 scT[MENU_SHOP]=std::max(0,content-visible);scY[MENU_SHOP]=std::max(0,std::min(scY[MENU_SHOP],scT[MENU_SHOP]));
 monthlyFirstVisibleDay=31;monthlyLastVisibleDay=0;
 SetSectionClip(x,listTop,w,visible,false);
 for(int day=1;day<=30;++day){const int top=listTop-(day-1)*row+scY[MENU_SHOP];
  if(top<listBottom||top-row>=listTop)continue;
  monthlyFirstVisibleDay=std::min(monthlyFirstVisibleDay,day);monthlyLastVisibleDay=day;
  DrawPixelPanel(x+4,top-2,w-12,row-6,day%2?0x192B37:0x1B303D,0x3C5665);
  snprintf(text,sizeof(text),u8"%d일차",day);Label(text,x+(int)(48*s),top-(int)(30*s),(int)(82*s),.46f*s);
  ProgressionUi::currencyRewards(extra,x+(int)(92*s),top-(int)(8*s),w-(int)(112*s),(int)(76*s));
 }
 UnSectionClip(false);
 const int thumb=std::min(visible,std::max((int)(28*s),visible*visible/std::max(1,content)));
 MemRect(x+w-4,listTop,3,visible,0x2E485B);
 if(scT[MENU_SHOP])MemRect(x+w-4,listTop-scY[MENU_SHOP]*(visible-thumb)/scT[MENU_SHOP],3,thumb,0xC6AE72);
 const auto pending=DailySupply::Pending(now,robin.growthPassTs,robin.heartPassTs,robin.dailySupplyClaimDay);
 ProgressionUi::currencyRewards({pending.gold,pending.gems,pending.energy},x+16,y-h+(int)(160*s),w-32,(int)(64*s));
 Button(DailySupply::Any(pending)?u8"오늘 보급 수령":u8"오늘 수령 완료",x+16,y-h+(int)(84*s),w-32,(int)(48*s),TOUCH_FUNC_SHOP_MONTHLY_CLAIM,DailySupply::Any(pending));
 Label(u8"판매 종료 · 기본 보급 별도 · 오늘 보급만 수령 가능",x+w/2,y-h+(int)(22*s),w-20,.31f*s,0x9DADB6);
}
void DailySupplyOffer(int x,int top,int w){
 const long long now=MC_knlCurrentTimeStamp();
 const auto pending=DailySupply::Pending(now,robin.growthPassTs,robin.heartPassTs,robin.dailySupplyClaimDay);
 const bool ready=DailySupply::Any(pending);
 const auto shown=ready?pending:DailySupply::Daily(robin.growthPassTs>now,robin.heartPassTs>now);
 DrawRenewalPanel(x,top,w,184,0x0F1C25,0x526B7B);
 Label(u8"매일 무료 보급",x+(w-184)/2,top-14,w-208,.62f);
 Label(u8"매일 00시 초기화",x+(w-184)/2,top-46,w-208,.37f,0xA5B5C2);
 DrawShopPackageArt(0,x+18,top-84,72);
 const long long amounts[]={shown.gold,shown.gems,shown.energy};int slot=0,count=0;
 for(auto amount:amounts)if(amount>0)++count;
 const int left=x+112,space=w-128,gap=16,tile=76,total=count*tile+(count-1)*gap;
 for(int kind=0;kind<3;++kind)if(amounts[kind]>0)ProgressionUi::rewardChip(kind,amounts[kind],left+(space-total)/2+slot++*(tile+gap),top-88,tile,tile);
 UiAction::Button b;b.text=ready?u8"무료 수령":u8"수령 완료";b.fill=RaisedButton::Green;
 b.command=TOUCH_FUNC_SHOP_MONTHLY_CLAIM;b.enabled=ready;b.claimable=ready;
 DrawUiActionButton(x+w-172,top-18,156,40,b);
}
void CategoryBand(const char* name,int x,int top,int w){
 MenuUi::section(name,x,top,w);
}
bool RecommendStarter(){return IapProductVisible(IAP_STARTER)&&!robin.progression[29];}
void MerchantHeader(int x,int top,int w,int h){
 auto* image=cocos2d::Director::getInstance()->getTextureCache()->addImage("res/shop-merchant-banner-v1.png");
 if(image){image->setAliasTexParameters();const auto size=image->getContentSizeInPixels();DrawMenuBackdropCrop(image,0,0,size.width,size.height,x,top,w,h);}
 MemRect(x,top-h+3,w,3,0xD5B17B);
 DrawUiOutlinedText(u8"떠돌이 상점",x+18,top-22,w*3/5-24,42,32,0xFFFFFF);
 DrawUiOutlinedText(u8"모험에 필요한 물자를\n둘러보세요.",x+18,top-75,w*3/5-24,62,22,0xFFFFFF);
}
void RecommendedCard(bool second,int x,int top,int w){
 const bool starter=second&&RecommendStarter();const int chest=second?2:0;
 const bool free=!second&&robin.progression[Progression::ChestDay]<Progression::day(MC_knlCurrentTimeStamp());
 MenuUi::panel(x,top,w,156,MenuUi::Surface,MenuUi::Edge);
 if(starter)DrawUiCurrencyIcon(UiAction::GemResource,x+18,top-42,64);
 else {const int image=ChestImageId(BOX_PAID0+chest);if(!sprite[image])LoadImg(image);if(sprite[image])DrawImage(510,512,0,0,x+12,top-38,0,0,0,0,0,86.f/512,sprite[image],image);}
 const char* name=starter?u8"초심자 패키지":second?u8"크리스탈 보물상자":free?u8"오늘의 무료 상자":u8"브론즈 보물상자";
 DrawUiOutlinedText(name,x+104,top-12,w-116,44,22,0xFFFFFF);
 char price[80];if(starter)std::snprintf(price,sizeof(price),"%s",ProgressionUi::price(IAP_STARTER));
 else if(free)std::snprintf(price,sizeof(price),u8"무료");
 else std::snprintf(price,sizeof(price),u8"%lld %s",GetBoxPrice(BOX_PAID0+chest,GRADE_NORMAL),ShopTreasure::UsesGems(chest)?u8"다이아":u8"골드");
 DrawUiOutlinedText(price,x+104,top-58,w-116,28,20,0xFFFFFF);
 UiButtonStyle style;style.fill=RaisedButton::Yellow;
 DrawUiButton(x+w-188,top-100,176,48,u8"상품 보기",second?RecommendSecond:RecommendChest,false,true,style);
}
void Draw(float x,float y,float w,float h,float zoom) {
 if(AdaptiveUi::centeredMenu()){x=(float)AdaptiveUi::menuLeft();w=(float)AdaptiveUi::menuWidth();}
 currencyCardsDrawn=0;
 const int top=(int)y,head=AdaptiveUi::enabled()?std::max(58,(int)std::ceil(AdaptiveUi::minimumTouch())+12):58,pad=18;
 const int bodyTop=top-head-12,bottom=drawHandle==MD_LOBBY?MergeRouletteBottomNavHeight()+10:12;
 lastBodyTop=bodyTop;lastBodyBottom=bottom;

 // Live treasure products are shared; no hero picker or unavailable cards precede them.
 SetSectionClip((int)x,bodyTop,(int)w,Max(1,bodyTop-bottom),false);
 int cy=bodyTop+scY[MENU_SHOP];const int inner=(int)w-2*pad,cw=(inner-8)/2;
 const int bannerH=inner/3;MerchantHeader((int)x+pad,cy,inner,bannerH);cy-=bannerH+18;
 CategoryBand(u8"추천 상품",(int)x+pad,cy,inner);cy-=54;
 RecommendedCard(false,(int)x+pad,cy,(inner-12)/2);RecommendedCard(true,(int)x+pad+(inner+12)/2,cy,(inner-12)/2);cy-=180;
 sectionOffset[ShopCatalog::Gear]=bodyTop+scY[MENU_SHOP]-cy;
 {
  //---- 무료 수령 ----
  if(ShopCatalog::DailyConfigured()) {
   const long long now=MC_knlCurrentTimeStamp(),next=robin.freeRewardTimeStamp+SHOP_DAILY_RESET_SECONDS;
   char text[100];sprintf(text,"골드 %lld · 다음 보급까지 %lld초",SHOP_DAILY_GOLD,Max(0LL,next-now));
   CategoryBand(u8"오늘의 보급",(int)x+pad,cy,inner);cy-=60;
   Label(text,(int)(x+w/2),cy-16,inner-20,.7f);
   Button(next>now?"수령 완료":"무료 수령",(int)x+pad+12,cy-38,inner-24,30,TOUCH_FUNC_SHOP_DAILY_CLAIM,next<=now);
   cy-=88;
  }

  cy-=12;

  //---- 종합 상자 ----
  CategoryBand(u8"보물상자",(int)x+pad,cy,inner);cy-=58;
  const int columns=3,boxW=(inner-16)/columns,cardH=280,pitch=cardH+12;
  for(int k=0;k<6;++k)ShopBoxCard(k,x+pad+(k%columns)*(boxW+8),cy-(k/columns)*pitch,boxW,cardH,1);
  cy-=pitch*2+24;
  cy-=ProgressionUi::supply((int)x+pad,cy,inner,false);
  CategoryBand(u8"매일 무료 보급",(int)x+pad,cy,inner);cy-=54;
  DailySupplyOffer((int)x+pad,cy,inner);cy-=208;
 }
 sectionOffset[ShopCatalog::Packages]=bodyTop+scY[MENU_SHOP]-cy;
 {
  CategoryBand(u8"30일 시즌 패스",(int)x+pad,cy,inner);cy-=54;
  for(int pass=0;pass<3;++pass){
   const bool owned=SeasonPass::owned(robin.progressionOwned[pass],MC_knlCurrentTimeStamp());
   if(!IapProductVisible(IAP_ADV_PASS+pass)&&!owned)continue;
   Progression::Reward total={};
   for(int tier=0;tier<Progression::Tiers;++tier){const auto free=Progression::reward(pass,tier,false),paid=Progression::reward(pass,tier,true);total.gold+=free.gold+paid.gold;total.gems+=free.gems+paid.gems;total.energy+=free.energy+paid.energy;total.boxes+=free.boxes+paid.boxes;total.material+=free.material+paid.material;}
   PackageCard(IAP_ADV_PASS+pass,ProgressionUi::passNames[pass],total,u8"30일 · 진행 단계별 수령",(int)x+pad,cy,inner,10+pass,owned);cy-=288;
  }
  sectionOffset[3]=bodyTop+scY[MENU_SHOP]-cy;
  CategoryBand(u8"성장 패키지",(int)x+pad,cy,inner);cy-=54;
  if(IapProductVisible(IAP_STARTER)){
   PackageCard(IAP_STARTER,u8"초심자 패키지",{0,2000,300},u8"첫 모험을 위한 보급 · 계정 1회",(int)x+pad,cy,inner,19);cy-=288;
  }
  for(int who=0;who<3;++who){
   if(!IapProductVisible(IAP_ROBIN_GROWTH+who))continue;
   char caption[128];std::snprintf(caption,sizeof(caption),u8"%s 성장 패키지",HeroDisplayName(who));
   PackageCard(IAP_ROBIN_GROWTH+who,caption,Progression::heroTotal(),u8"Lv.1 · 10 · 20 · 30 달성 보상",(int)x+pad,cy,inner,13+who);cy-=288;
  }
 }
 sectionOffset[ShopCatalog::Currency]=bodyTop+scY[MENU_SHOP]-cy;
 {
  //---- 재화 ----
  //
  // Premium gems use the existing coin-product grants; gold is exchanged for gems.
  int shown=0;
  CategoryBand(u8"다이아",(int)x+pad,cy,inner);cy-=54;
  const int columns=3,cardW=(inner-16)/columns,cardH=240,pitch=cardH+16;
  for(int i=IAP_COIN_01;i<=IAP_COIN_06;++i) {
   if(!IapProductVisible(i))continue;
   ShopCard(i,x+pad+(shown%columns)*(cardW+8),cy-(shown/columns)*pitch,cardW,cardH,1);++shown;++currencyCardsDrawn;
  }
  cy-=((shown+columns-1)/columns)*pitch+14;shown=0;
  CategoryBand(u8"골드 · 다이아로 구매",(int)x+pad,cy,inner);cy-=54;
  for(int i=0;i<6;++i) {
   GoldCard(i,x+pad+(shown%columns)*(cardW+8),cy-(shown/columns)*pitch,cardW,cardH);++shown;++currencyCardsDrawn;
  }
  cy-=((shown+columns-1)/columns)*pitch+14;shown=0;
  CategoryBand(u8"에너지 · 다이아로 충전",(int)x+pad,cy,inner);cy-=54;
  {char now[64];snprintf(now,sizeof(now),"현재 에너지 %lld / %d",(long long)robin.heart,GetInitHeart());Label(now,(int)(x+w/2),cy-4,inner,.6f,0xCFD6D8);cy-=30;}
  for(int i=0;i<ShopEnergy::Tiers;++i) {
   EnergyCard(i,x+pad+(shown%columns)*(cardW+8),cy-(shown/columns)*pitch,cardW,cardH);++shown;
  }
  cy-=((shown+columns-1)/columns)*pitch;
 }
 if(IapPendingCount()>0) {Label("미지급 결제를 복구하고 있습니다",(int)(x+w/2),cy,inner,.7f,0xE6C56B);cy-=36;}
 UnSectionClip(false);
 scT[MENU_SHOP]=Max(0,bodyTop+scY[MENU_SHOP]-cy-(bodyTop-bottom));
 scY[MENU_SHOP]=Max(0,Min(scY[MENU_SHOP],scT[MENU_SHOP]));
 if(pendingJump>=0){scY[MENU_SHOP]=Max(0,Min(sectionOffset[pendingJump],scT[MENU_SHOP]));pendingJump=-1;scAccelY=0;}
 if(scT[MENU_SHOP]>0){
  const int view=bodyTop-bottom,content=view+scT[MENU_SHOP],thumb=Max(32,view*view/content);
  MemRect((int)(x+w-8),bodyTop,3,view,0x183D40);
  MemRect((int)(x+w-8),bodyTop-scY[MENU_SHOP]*(view-thumb)/scT[MENU_SHOP],3,thumb,0xEBC587);
 }
 if(!message.empty()&&!resultOpen&&frame<resultUntil) {
  DrawPixelPanel(16,bodyTop-8,DX-32,50,0x422C35,0xC49D4D);Label(message.c_str(),DX/2,bodyTop-24,DX-56,.7f);
 }
 Overlay(top);
}
}
void DrawShopPackageArt(int entry,int x,int top,int size){
 if(entry==0&&DrawIapProductArtwork(IAP_STARTER,x,top,size))return;
 DrawLobbyShortcutArtwork(x,top,size,18+std::max(0,std::min(17,entry)));
}
void ShopMonthlyDraw(int x,int top,int w,int h,int kind){ShopSpec::Monthly(x,top,w,h,kind);}
void ShopSupplyIcon(int kind,int x,int top,int size){
 DrawUiCurrencyIcon(kind==0?UiAction::GemResource:kind==1?UiAction::GoldResource:UiAction::EnergyResource,x,top,size);
}
void ShopOpenPackageTab(int entry){ProgressionUi::view=-1;ShopSpec::tab=entry==12?ShopCatalog::Currency:entry==13?ShopCatalog::Gear:ShopCatalog::Packages;ShopSpec::pendingJump=ShopSpec::tab==ShopCatalog::Gear?-1:ShopSpec::tab;scY[MENU_SHOP]=scT[MENU_SHOP]=0;}
bool ShopMonthlyClaim(){
 using namespace ShopSpec;
 if(purchasing||IapIsBusy()||IsStageRealtime()||StageRunPersistentEquipment(0))return false;
 const long long now=MC_knlCurrentTimeStamp();const auto p=DailySupply::Pending(now,robin.growthPassTs,robin.heartPassTs,robin.dailySupplyClaimDay);
 if(!DailySupply::Any(p)||robin.gold>GOLD_MAX-p.gold||robin.coin>9000000000000000000LL-p.gems||robin.heart>9000000000000000000LL-p.energy)return false;
 GetItem(ITEM_GOLD,0,0,0,p.gold,false);robin.coin+=p.gems;GetItem(ITEM_HEART,0,0,0,p.energy,false);
 DailySupply::Mark(now,robin.growthPassTs,robin.heartPassTs,robin.dailySupplyClaimDay);SaveGame();NetCheckpoint();PlayMusic(M_COIN);
 message=u8"오늘의 보급을 수령했습니다";resultUntil=frame+FPS*3;return true;
}

bool ShopCurrencyReviewChecks(){
 if(ShopSpec::tab!=ShopCatalog::Currency||ShopSpec::currencyCardsDrawn!=12)return false;
 if(!sprite[PORTRAIT_ICONS_IMG])return false;
 for(int i=0;i<6;++i)if(!sprite[SHOP_GEM_BUNDLE_FIRST_IMG+i])return false;
 for(int i=0;i<6;++i)if(!sprite[COIN_0_IMG+i])return false;
 for(int i=0;i<touchIndex;++i){const int p=touchRect[i][4]-TOUCH_FUNC_SHOP_IAP;
  if(p>=0&&p<TOTALIAPPRODUCT&&!IapCanPurchase(p))return false;}
 return true;
}
bool ShopCatalogTouch(int command) {
 using namespace ShopSpec;
 if(command==RecommendChest||command==RecommendSecond){
  if(curMenu==MENU_SHOP&&ProgressionUi::view<0)pendingJump=command==RecommendSecond&&RecommendStarter()?3:ShopCatalog::Gear;
  return true;
 }
 if(command==TOUCH_FUNC_SHOP_MONTHLY_CLAIM){ShopMonthlyClaim();return true;}
 if(command>=TOUCH_FUNC_SHOP_GOLD&&command<=TOUCH_FUNC_SHOP_GOLD_END){
  const int tier=command-TOUCH_FUNC_SHOP_GOLD;
  const auto now=std::chrono::steady_clock::now();
  if(purchasing||IapIsBusy()||IsStageRealtime()||StageRunPersistentEquipment(0)||std::chrono::duration_cast<std::chrono::milliseconds>(now-lastPurchaseTime).count()<500)return true;
  long long gems=robin.coin,gold=robin.gold;
  if(ShopGold::Buy(tier,gems,gold,GOLD_MAX)){
   robin.coin=gems;robin.gold=gold;lastPurchaseTime=now;SaveGame();PlayMusic(M_COIN);
   message="골드 구매 완료";
  }else message=robin.coin<ShopGold::Price(tier)?"보석이 부족합니다":"골드 보유 한도에 도달했습니다";
  resultUntil=frame+FPS*3;return true;
 }
 if(command>=TOUCH_FUNC_SHOP_ENERGY&&command<=TOUCH_FUNC_SHOP_ENERGY_END){
  const int tier=command-TOUCH_FUNC_SHOP_ENERGY;
  const auto now=std::chrono::steady_clock::now();
  if(purchasing||IapIsBusy()||IsStageRealtime()||StageRunPersistentEquipment(0)||std::chrono::duration_cast<std::chrono::milliseconds>(now-lastPurchaseTime).count()<500)return true;
  long long gems=robin.coin,energy=robin.heart;const int amount=ShopEnergy::Amount(tier);
  if(ShopEnergy::Buy(tier,gems,energy,GetInitHeart())){
   robin.coin=gems;GetItem(ITEM_HEART,0,0,0,amount,false);lastPurchaseTime=now;SaveGame();PlayMusic(M_COIN);
   message="에너지 충전 완료";
  }else message=robin.coin<ShopEnergy::Price(tier)?"다이아가 부족합니다":"에너지 상한을 넘어 충전할 수 없습니다";
  resultUntil=frame+FPS*3;return true;
 }
 if(command>=TOUCH_FUNC_SHOP_MAIN_TAB&&command<TOUCH_FUNC_SHOP_MAIN_TAB+3) {
  ProgressionUi::view=-1;tab=command-TOUCH_FUNC_SHOP_MAIN_TAB;detail=-1;resultOpen=false;granted.clear();message.clear();
  pendingJump=tab==ShopCatalog::Gear?-1:tab;
  if(tab==ShopCatalog::Gear)hero=Max(0,Min(TOTALCHAR-1,(int)curHero));
  scY[MENU_SHOP]=scT[MENU_SHOP]=0;return true;
 }
 if(command>=TOUCH_FUNC_SHOP_HERO&&command<TOUCH_FUNC_SHOP_HERO+TOTALCHAR) {
  hero=command-TOUCH_FUNC_SHOP_HERO;detail=-1;scY[MENU_SHOP]=scT[MENU_SHOP]=0;return true;
 }
 if(command>=TOUCH_FUNC_SHOP_SUPPLY_DETAIL&&command<TOUCH_FUNC_SHOP_SUPPLY_DETAIL+4) {
  detail=command-TOUCH_FUNC_SHOP_SUPPLY_DETAIL;Funnel::Mark(Funnel::ProductDetail);page=0;return true;
 }
 if(command==TOUCH_FUNC_SHOP_CATALOG_CLOSE){detail=-1;return true;}
 if(command==TOUCH_FUNC_SHOP_POOL_PREV){page=Max(0,page-1);return true;}
 if(command==TOUCH_FUNC_SHOP_POOL_NEXT){++page;return true;}
 if(command==TOUCH_FUNC_SHOP_RESULT_CLOSE){SharedRewardClose();resultOpen=false;granted.clear();message.clear();return true;}
 if(command==TOUCH_FUNC_SHOP_DAILY_CLAIM) {
  long long stamp=robin.freeRewardTimeStamp,gold=robin.gold;
  if(!IsStageRealtime()&&!StageRunPersistentEquipment(0)&&!purchasing&&ShopCatalog::ClaimDaily(MC_knlCurrentTimeStamp(),SHOP_DAILY_RESET_SECONDS,
     SHOP_DAILY_GOLD,ShopCatalog::DailyConfigured(),stamp,gold,GOLD_MAX)) {
   robin.gold=gold;robin.freeRewardTimeStamp=(long)stamp;SaveGame();
   ITEM reward={};reward.type=ITEM_GOLD;reward.count=SHOP_DAILY_GOLD;granted={reward};resultOpen=true;message="무료 보급 수령 완료";SharedRewardShow(granted.data(),1);
  } else {message="아직 수령할 수 없거나 골드 보유 한도에 도달했습니다";resultUntil=frame+FPS*4;}
  return true;
 }
 return false;
}

bool ShopPurchaseExistingBox(int boxDetail) {
 using namespace ShopSpec;
 const long long cost=GetBoxPrice(boxDetail,GRADE_NORMAL);
 const bool gems=ShopTreasure::UsesGems(boxDetail-BOX_PAID0);
 const auto fail=[&](const char* why){message=why;resultUntil=frame+FPS*5;CCLOG("shop purchase rejected: %s",why);return false;};
 const auto now=std::chrono::steady_clock::now();
 if(purchasing||std::chrono::duration_cast<std::chrono::milliseconds>(now-lastPurchaseTime).count()<500||IapIsBusy()||IsStageRealtime()||StageRunPersistentEquipment(0))return fail("다른 구매 또는 탐험이 진행 중입니다");
 if(boxDetail<BOX_PAID0||boxDetail>BOX_PAID5||cost<0)return fail("판매하지 않는 상품입니다");
 if((gems?robin.coin:robin.gold)<cost)return fail(gems?"보석이 부족합니다":"골드가 부족합니다");
 if(!ShopTreasure::CanPurchase(boxDetail-BOX_PAID0,robin.gold,robin.coin,GOLD_MAX))return fail("골드 보유 한도에 여유가 필요합니다");
 purchasing=true;
 // SaveGame only queues a whole-profile update; no network callback/frame occurs
 // within this synchronous transaction. On any failure restore the complete profile.
 std::unique_ptr<ROBINDATA> before(new ROBINDATA(robin));
 const auto overflowBefore=InventoryOverflowSnapshot();
 if(!GenerateShopBoxReward(boxDetail-BOX_PAID0)) {robin=*before;purchasing=false;return fail("보물상자 구성을 불러오지 못했습니다");}
 if(gems)robin.coin-=cost;else robin.gold-=cost;
 const int count=boxCardItemCnt[0];granted.clear();
 bool ok=count>0&&count<=GACHA_MAX_REWARD_CARD;
 for(int i=0;i<count&&ok;++i) {
  ITEM item=boxCardItem[0][i];
  if(item.type==ITEM_GOLD)item.count=ShopTreasure::GoldReward(boxDetail-BOX_PAID0,(int)item.count);
  ok=GetItem(item.type,item.lv,item.detail,item.grade,item.count,false)!=0;
  if(ok) {
   ITEM actual=item;
   // MakeItem currently normalizes grade to zero. Report the actual stored
   // instance rather than promising the intermediate gacha roll's grade.
   if((IsEquipItemType(item.type)||item.type==ITEM_CREW)&&itemObj>=0&&itemObj<GetMaxInven()) {
    actual=robin.inven[itemObj];actual.count=item.count;
   }
   granted.push_back(actual);
  }
 }
 if(!ok) {
  robin=*before;InventoryRestoreOverflow(overflowBefore);granted.clear();SaveGame();purchasing=false;
  for(int i=ROBIN;i<TOTALPLAYER;++i)RefreshStat(&ao[i]);
  return fail("지급하지 못해 구매를 취소했습니다. 재화는 보존됩니다");
 }
 SaveGame();NetCheckpoint();lastPurchaseTime=now;purchasing=false;resultOpen=true;
 if(!transactionReview&&!GotoGachaGranted(granted.data(),(int)granted.size(),boxDetail))SharedRewardShow(granted.data(),(int)granted.size());
 CCLOG("shop grant box=%d profile_count=%d rewards=%d",boxDetail,(int)robin.count,count);
 message="보물상자 구매 완료";PlayMusic(M_ITEM);return true;
}

bool ShopSpecReviewChecks() {
 using namespace ShopSpec;
 const bool previousReview=transactionReview;transactionReview=true;
 std::unique_ptr<ROBINDATA> saved(new ROBINDATA(robin));
 const auto savedOverflow=InventoryOverflowSnapshot();
 InventoryClearOverflow();
 std::unique_ptr<OBJECT[]> savedActors(new OBJECT[PLAYERALL]);for(int i=0;i<PLAYERALL;++i)savedActors[i]=ao[i];
 const int savedCrewCount=crewCnt,savedVisual=gMobileCastleVisual;
 const auto savedTime=lastPurchaseTime;const auto savedMessage=message;
 bool ok=true;
 const auto trace=[&](const char* step) {
  if(const char* path=getenv("CS_CASTLE_REVIEW_PATH")) {
   FILE* f=fopen((std::string(path)+"checks.log").c_str(),"a");
   if(f){fprintf(f,"%s ok=%d gold=%lld granted=%d message=%s\n",step,ok,(long long)robin.gold,(int)granted.size(),message.c_str());fclose(f);}
  }
 };
 for(int h=0;h<3;++h) {
  const auto weapon=Pool(0,h),armor=Pool(1,h),companions=Pool(2,h);
  ok=ok&&!weapon.empty()&&!armor.empty()&&(int)companions.size()==gTotalCrew;
  for(const auto& c:weapon)ok=ok&&c.type==ITEM_SWORD+h;
  for(const auto& c:armor)ok=ok&&c.type%3==h&&c.type>=ITEM_HELM&&c.type<=ITEM_BOOTS;
  for(int k=0;k<4;++k)ok=ok&&!ShopCatalog::CanPurchase(ShopCatalog::Supply(k,h));
 }
 for(int i=0;i<TOTALIAPPRODUCT;++i)ok=ok&&!IapCanPurchase(i);
 trace("pools and IAP");
 ok=ok&&ShopCatalog::Forbidden("inven_20")&&ShopCatalog::Forbidden("SHOP_CASTLE_LEVEL_UP");
 long long last=100,gold=10;
 ok=ok&&!ShopCatalog::ClaimDaily(200,100,1,false,last,gold,1000)&&last==100&&gold==10;
 ok=ok&&ShopCatalog::ClaimDaily(200,100,1,true,last,gold,1000);
 ok=ok&&!ShopCatalog::ClaimDaily(200,100,1,true,last,gold,1000)&&last==200&&gold==11;
 trace("daily");
 robin.stage=0;robin.castle=0;robin.castleProgress.version=1;robin.castleProgress.owned=1;
 robin.demoSeen[DEMO_TUTORIAL_END]=true;
 const long long cost=GetBoxPrice(BOX_PAID0,GRADE_NORMAL);
 robin.gold=cost-1;const long long lowGold=robin.gold;
 ok=ok&&!ShopPurchaseExistingBox(BOX_PAID0)&&robin.gold==lowGold;
 trace("insufficient");
 robin.gold=cost*4;
 for(int i=0;i<TOTALINVENTORY;++i){memset(&robin.inven[i],0,sizeof(ITEM));robin.inven[i].type=ITEM_SWORD;robin.inven[i].count=1;}
 const long long fullGold=robin.gold;
 lastPurchaseTime={};
 ok=ok&&ShopPurchaseExistingBox(BOX_PAID0)&&GetMaxInven()>TOTALINVENTORY&&InventoryUsed()>TOTALINVENTORY;
 trace("full legacy array grows for purchase");
 InventoryClearOverflow();robin.gold=fullGold;
 for(int i=0;i<TOTALINVENTORY;++i){memset(&robin.inven[i],0,sizeof(ITEM));robin.inven[i].type=EMPTY;}
 lastPurchaseTime={};ok=ok&&ShopPurchaseExistingBox(BOX_PAID0)&&!granted.empty();
 trace("grant");
 long long rewardGold=0;
 for(const ITEM& item:granted) {
  if(item.type==ITEM_GOLD)rewardGold+=item.count;
  else if(IsEquipItemType(item.type)||item.type==ITEM_CREW)ok=ok&&GetItemCount(item.type,item.detail,item.grade)>0;
 }
 ok=ok&&robin.gold==fullGold-cost+rewardGold;
 ok=ok&&rewardGold<=ShopTreasure::GoldReward(0,1000000);
 trace("grant accounting");
 const long long paidGold=robin.gold;
 ok=ok&&!ShopPurchaseExistingBox(BOX_PAID0)&&robin.gold==paidGold;
 trace("duplicate");
 // Every premium tier must charge gems, reject insufficient gems even when
 // gold is plentiful, and leave both currencies intact on duplicate attempts.
 for(int tier=1;tier<6;++tier){
  for(int i=0;i<TOTALINVENTORY;++i){memset(&robin.inven[i],0,sizeof(ITEM));robin.inven[i].type=EMPTY;}
  const long long price=GetBoxPrice(BOX_PAID0+tier,GRADE_NORMAL);
  robin.gold=700;robin.coin=price-1;lastPurchaseTime={};
  ok=ok&&!ShopPurchaseExistingBox(BOX_PAID0+tier)&&robin.gold==700&&robin.coin==price-1;
  robin.coin=price;lastPurchaseTime={};
  ok=ok&&ShopPurchaseExistingBox(BOX_PAID0+tier)&&robin.coin==0&&!granted.empty();
  long long goldDrop=0;for(const auto& item:granted)if(item.type==ITEM_GOLD)goldDrop+=item.count;
  ok=ok&&robin.gold==700+goldDrop&&goldDrop<=ShopTreasure::GoldReward(tier,1000000);
  const long long afterGold=robin.gold,afterGems=robin.coin;
  ok=ok&&!ShopPurchaseExistingBox(BOX_PAID0+tier)&&robin.gold==afterGold&&robin.coin==afterGems;
 }
 trace("premium gems charges and duplicate guards");
 // Fixed self-test grants only: no live price, invented random distribution,
 // or sellable development SKU is created for the proposed supplies.
 // Isolate this case from random box loot: repeated companion/material drops
 // can otherwise reach their stack cap before these independent grant checks.
 for(int i=0;i<TOTALINVENTORY;++i){memset(&robin.inven[i],0,sizeof(ITEM));robin.inven[i].type=EMPTY;}
 for(int h=0;h<3;++h)for(int kind=0;kind<4;++kind) {
  const auto pool=Pool(kind,h);
  if(pool.empty()){ok=false;continue;}
  const auto item=pool.front();
  const bool received=GetItem(item.type,1,item.detail,GRADE_NORMAL,1,false)!=0;
  ok=ok&&received&&GetItemCount(item.type,item.detail,GRADE_NORMAL)>0;
  if(!received||GetItemCount(item.type,item.detail,GRADE_NORMAL)<=0)trace("fixed supply grant mismatch");
 }
 trace("fixed development supply grants");
 robin.castle=0;robin.castleProgress.owned=1;
 for(int i=0;i<5;++i)robin.castleProgress.parts[0][i]=5;
 robin.gold=CastleMenuModel::GoldPrice(1);robin.coin=777;
 const int previousCapacity=GetMaxInven();
 CastleMenuOpen();CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_NEXT);
 // All castles are already owned in the current design. Selection is free;
 // upgrades still consume gold exactly once through the confirmation handler.
 robin.castleIncomeTs=MC_knlCurrentTimeStamp();
 CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_SELECT);
 ok=ok&&robin.castle==1&&robin.gold==CastleMenuModel::GoldPrice(1)&&robin.coin==777&&GetMaxInven()>=previousCapacity;
 trace("free owned castle selection");
 const long long beforeUpgrade=robin.gold;
 const int level=robin.castleProgress.parts[1][3];
 const int upgradeCost=CastleMenuModel::UpgradeCost(1,level,false);
 CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_ROW+3);
 robin.castleIncomeTs=MC_knlCurrentTimeStamp();
 CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_UPGRADE);CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);
 ok=ok&&level<5&&robin.castleProgress.parts[1][3]==level+1&&robin.gold==beforeUpgrade-upgradeCost;
 const long long afterUpgrade=robin.gold;
 trace("single gold upgrade");
 CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_CONFIRM);
 ok=ok&&robin.gold==afterUpgrade;
 CastleMenuCommand(TOUCH_FUNC_CASTLE_NEW_PAID_UPGRADE);
 ok=ok&&robin.coin==777&&robin.gold==afterUpgrade;
 trace("gold-only castle runtime and automatic capacity");
 robin=*saved;InventoryRestoreOverflow(savedOverflow);for(int i=0;i<PLAYERALL;++i)ao[i]=savedActors[i];crewCnt=savedCrewCount;
 gMobileCastleVisual=savedVisual;CastleMenuOpen();
 lastPurchaseTime=savedTime;message=savedMessage;
 SharedRewardClose();purchasing=resultOpen=false;detail=-1;granted.clear();NetMarkDirty();transactionReview=previousReview;
 return ok;
}
#include "ShopStorefrontReview.inc"

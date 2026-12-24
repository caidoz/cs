#include "AsyncSiege.h"
namespace AsyncSiegeUi {
static bool open=false;
static int page=0,pointer=-1,pressed=-1;
static bool autoPublish=false;
static bool sudden=false,encounterSent=false,expeditionEntry=false;
static int retryEncounter=0,revealFrames=0;
static long long safetyTarget=0;
static std::string safetyName;
static float downX=0,downY=0;
struct Target{int command,x,top,w,h;bool has(float px,float py)const{return px>=x&&px<=x+w&&py<=top&&py>=top-h;}};
static std::vector<Target> targets;
static void text(const std::string& value,int x,int top,int w,int h,PixelTextStyle::Size role=PixelTextStyle::Small){DrawUiTextBox(value.c_str(),x,top,w,h,0xFFFFFF,UiTextSizeZoom(role));}
static void button(int command,const char* value,int x,int top,int w,int h,bool enabled=true){UiAction::Button b;b.text=value;b.surface=UiAction::Secondary;b.fill=0x17333F;b.enabled=enabled;DrawUiActionButton(x,top,w,h,b);if(enabled)targets.push_back({command,x,top,w,h});}
static void act(int command){
 if(command>=100&&command<103){AsyncSiege::chooseDamage(command-100);return;}
 if(command==1){open=false;safetyTarget=0;AsyncSiege::cancelStart();return;}if(AsyncSiege::busy)return;
 if(command==40){Nickname::openRequested=true;return;}
 if(command==8){safetyTarget=0;return;}
 if(command==9&&safetyTarget>0){AsyncSiege::request("report",safetyTarget);return;}
 if(command==30&&safetyTarget>0){AsyncSiege::request(AsyncSiege::blockedList?"unblock":"block",safetyTarget);return;}
 if(command==31){AsyncSiege::request(AsyncSiege::blockedList?"list":"blocked");return;}
 if(command>=20&&command<23){const int index=page*3+command-20;if(index<(int)AsyncSiege::opponents.size()){safetyTarget=AsyncSiege::opponents[index].id;safetyName=AsyncSiege::opponents[index].name;}return;}
 if(command==50&&AsyncSiege::practiceAvailable){open=false;autoPublish=false;AsyncSiege::cancelStart();Funnel::Mark(Funnel::SiegePractice);MergeRouletteBeginSiege();AsyncSiege::completeEncounter();return;}
 if(command==2){if(AsyncSiege::practiceAvailable){act(50);return;}if(!AsyncSiege::preparing())AsyncSiege::beginEncounterRequest(true);}
 else if(command==5)page=(page+1)%std::max(1,((int)AsyncSiege::opponents.size()+2)/3);
 else if(command==6&&AsyncSiege::pendingOpponent>0)AsyncSiege::request("start",AsyncSiege::pendingOpponent);
 else if(command==7&&!AsyncSiege::pendingBattle.empty()){AsyncSiege::battle=AsyncSiege::pendingBattle;AsyncSiege::finish("abandon");}
}
}
void AsyncSiegeOpen(){
 if(!FeatureAvailability::pvp())return;
 Funnel::Mark(Funnel::SiegeOpen);
 if(robin.railStory<18||!EarlyModeUnlocked(EarlyProgression::Siege))return;
 AsyncSiegeUi::sudden=false;AsyncSiegeUi::open=true;AsyncSiegeUi::page=0;AsyncSiegeUi::pointer=AsyncSiegeUi::pressed=-1;AsyncSiegeUi::targets.clear();AsyncSiegeUi::safetyTarget=0;
 AsyncSiege::cancelStart();AsyncSiege::result=0;AsyncSiege::registered=false;AsyncSiege::blockedList=false;AsyncSiege::opponents.clear();AsyncSiege::notice.clear();
 AsyncSiege::pendingBattle.clear();AsyncSiege::pendingOpponent=0;
 AsyncSiege::practiceAvailable=NetLoginUsesLocalData();AsyncSiegeUi::autoPublish=!AsyncSiege::practiceAvailable;
 if(AsyncSiege::practiceAvailable)AsyncSiege::notice=u8"서버에 연결할 수 없어 연습 대전을 이용합니다.";
 else if(robin.nickname.empty()){Nickname::openRequested=true;AsyncSiege::notice=u8"먼저 성주의 이름을 등록해 주세요.";}
 mustRefresh=true;
}
void AsyncSiegeEncounterOpen(bool expedition){
 if(!FeatureAvailability::pvp()){if(expedition)MergeRouletteContinueNormalExpedition();else MergeRouletteContinueNormalSortie();return;}
 AsyncSiegeOpen();if(!AsyncSiegeUi::open)return;
 using namespace AsyncSiegeUi;expeditionEntry=expedition;sudden=true;encounterSent=false;retryEncounter=revealFrames=0;
 autoPublish=false;SaveGame();NetCheckpoint();NetFlush();
 if(AsyncSiege::practiceAvailable){
  // Offline practice scheduling has a separate clock hash, never combat RNG.
  const auto n=(unsigned long long)std::chrono::steady_clock::now().time_since_epoch().count();
  AsyncSiege::result=(n^(n>>23))%100<15?3:4;autoPublish=false;encounterSent=true;
 }
}
bool AsyncSiegeIsOpen(){return AsyncSiegeUi::open;}
bool AsyncSiegeBack(){if(!AsyncSiegeUi::open)return false;if(!AsyncSiegeUi::sudden&&!AsyncSiege::damageCardCount())AsyncSiegeUi::act(1);return true;}
bool AsyncSiegeDraw(){
 using namespace AsyncSiegeUi;
 if(!FeatureAvailability::pvp()&&AsyncSiege::result==2&&!AsyncSiege::battle.empty()&&!MergeRouletteActive()){open=true;sudden=autoPublish=false;}
 if(!FeatureAvailability::pvp()&&open&&!AsyncSiege::walletInFlight()&&AsyncSiege::battle.empty()&&AsyncSiege::pendingBattle.empty()&&!AsyncSiege::damageCardCount()){
  const bool continueDeparture=sudden,expedition=expeditionEntry;
  open=sudden=autoPublish=false;targets.clear();AsyncSiege::cancelStart();
  if(continueDeparture){if(expedition)MergeRouletteContinueNormalExpedition();else MergeRouletteContinueNormalSortie();}
  return false;
 }
 if(AsyncSiege::damageCardCount()>0&&!MergeRouletteActive()){open=true;sudden=autoPublish=false;}
 if(!open)return false;
 if(AsyncSiege::damageCardCount()>0){
  targets.clear();ResetRectPoint();SetAlpha(32);MemRect(0,DY,DX,DY,0x101820);static const char* cards[3]={u8"카드 1",u8"카드 2",u8"카드 3"};const int count=AsyncSiege::damageCardCount();
  DrawUiDialog(u8"상대 구조물 파손",u8"뒤집힌 카드 한 장을 선택하세요.",AsyncSiege::notice.c_str(),count,cards,nullptr,nullptr,nullptr);
  for(int n=0;n<count;++n){int x,y,w,h;UiDialogButtonRect(n,count,&x,&y,&w,&h);targets.push_back({100+n,x,y,w,h});}
  return true;
 }
 if(autoPublish&&!AsyncSiege::busy&&!robin.nickname.empty()){autoPublish=false;AsyncSiege::publish();}
 if(sudden){
  if(AsyncSiege::result==4){open=sudden=false;AsyncSiege::result=0;if(expeditionEntry)MergeRouletteContinueNormalExpedition();else MergeRouletteContinueNormalSortie();AsyncSiege::completeEncounter();return false;}
  if((AsyncSiege::result==2||AsyncSiege::result==3)&&++revealFrames>=45){
   const bool practice=AsyncSiege::result==3;AsyncSiege::result=0;
   if(practice){AsyncSiege::battle.clear();Funnel::Mark(Funnel::SiegePractice);MergeRouletteBeginSiege();}
   else if(MergeRouletteBeginAsyncSiege(AsyncSiege::snapshot,AsyncSiege::opponentName,AsyncSiege::opponentPicture))Funnel::Mark(Funnel::SiegeOnline);
   else{AsyncSiege::notice=u8"상대 진형을 확인하지 못했습니다. 다시 연결합니다.";AsyncSiege::result=-2;retryEncounter=180;revealFrames=0;return true;}
   open=sudden=false;AsyncSiege::completeEncounter();return false;
  }
  if(retryEncounter>0)--retryEncounter;
  if(AsyncSiege::result==-2&&!retryEncounter){encounterSent=false;retryEncounter=300;}
  if(!encounterSent&&!autoPublish&&!AsyncSiege::busy&&!AsyncSiege::preparing()){
   if(AsyncSiege::practiceAvailable){AsyncSiege::result=3;encounterSent=true;}
   else encounterSent=AsyncSiege::beginEncounterRequest();
  }
  targets.clear();ResetRectPoint();SetAlpha(32);MemRect(0,DY,DX,DY,0x101820);const float s=DX/640.f;const int top=DY/2+(int)(120*s);
  const bool found=AsyncSiege::result==2||AsyncSiege::result==3;
  text(found?u8"전방에 다른 영주의 성이 나타났습니다!":u8"원정 출발",24*s,top,592*s,60*s,PixelTextStyle::Large);
  if(found){MergeRouletteOriginalPreview(AsyncSiege::result==2?AsyncSiege::opponentCastle:robin.castle,170*s,top-80*s,300*s,180*s);{GameLocalization::RawScope raw;text(AsyncSiege::result==3?u8"연습 대전 · 출정비와 보상 없음":AsyncSiege::opponentName,24*s,top-280*s,592*s,60*s);}if(AsyncSiege::result==2){char cost[128];std::snprintf(cost,sizeof(cost),u8"출정비 %lld 골드 · 약탈 가능 %lld 골드",AsyncSiege::entryFee,AsyncSiege::quotedLoot);text(cost,24*s,top-350*s,592*s,70*s);}}
  else text(AsyncSiege::notice.empty()?u8"성을 출발시키고 있습니다.":AsyncSiege::notice,24*s,top-100*s,592*s,100*s);
  mustRefresh=true;return true;
 }
 if(AsyncSiege::result==3){AsyncSiege::result=0;act(50);if(!open)return false;}
 if(AsyncSiege::result==2){AsyncSiege::result=0;if(MergeRouletteBeginAsyncSiege(AsyncSiege::snapshot,AsyncSiege::opponentName,AsyncSiege::opponentPicture)){Funnel::Mark(Funnel::SiegeOnline);AsyncSiege::completeEncounter();open=false;return false;}AsyncSiege::finish("abandon");AsyncSiege::notice=u8"상대 진형을 불러오지 못했습니다. 새로고침해 주세요.";}
 targets.clear();ResetRectPoint();SetAlpha(32);MemRect(0,DY,DX,DY,0x101820);const float s=DX/640.f;const auto r=RetroUi::Dialog(DX,DY);DrawUiPopupFrame(r.x,r.top,r.w,r.h);mustRefresh=true;
 text(u8"공성전",r.x+80*s,r.top-12*s,r.w-160*s,42*s,PixelTextStyle::Large);const auto close=RetroUi::Close(r,DX);const int backCommand=safetyTarget>0?8:AsyncSiege::blockedList?31:1;UiAction::Button back;back.surface=UiAction::PopupClose;back.enabled=backCommand==1||!AsyncSiege::busy;DrawUiActionButton(close.x,close.top,close.w,close.h,back);if(back.enabled)targets.push_back({backCommand,close.x,close.top,close.w,close.h});
 if(safetyTarget>0){
  {GameLocalization::RawScope raw;text(safetyName,28*s,r.top-100*s,584*s,48*s,PixelTextStyle::Medium);}
  text(u8"부적절한 닉네임은 신고하고 상대를 차단할 수 있습니다.",28*s,r.top-172*s,584*s,96*s);
  button(9,u8"닉네임 신고",48*s,r.top-300*s,544*s,48*s,!AsyncSiege::busy);
  button(30,AsyncSiege::blockedList?u8"차단 해제":u8"상대 차단",48*s,r.top-368*s,544*s,48*s,!AsyncSiege::busy);
  text(AsyncSiege::notice,28*s,r.top-530*s,584*s,100*s);return true;
 }
 text(u8"보유 히어로 전원 · 선택한 동료 최대 3명",28*s,r.top-68*s,584*s,42*s);
 text(u8"실시간 대전 아님",28*s,r.top-110*s,584*s,38*s);
 const bool enabled=!AsyncSiege::busy&&!AsyncSiege::preparing()&&!autoPublish;
 char wallet[100];std::snprintf(wallet,sizeof(wallet),u8"보유 골드 %lld",(long long)robin.gold);text(wallet,28*s,r.top-166*s,584*s,40*s);
 if(!AsyncSiege::pendingBattle.empty()&&!AsyncSiege::blockedList){
  text(u8"중단된 대전은 같은 상대 진형으로 처음부터 재시작",28*s,r.top-228*s,584*s,56*s);
  button(6,u8"대전 재시작",28*s,r.top-290*s,274*s,48*s,enabled);button(7,u8"대전 포기",318*s,r.top-290*s,282*s,48*s,enabled);
 }else{
  page=std::min(page,std::max(0,((int)AsyncSiege::opponents.size()-1)/3));
  if(AsyncSiege::blockedList)for(int row=0;row<3;++row){const int index=page*3+row;if(index>=(int)AsyncSiege::opponents.size())break;const auto& o=AsyncSiege::opponents[index];const int top=r.top-(228+row*104)*s;
   DrawRenewalPanel(28*s,top,572*s,96*s,0x152A35,0x60727F);
   MergeRouletteOriginalPreview(o.castle,34*s,top-4*s,110*s,86*s);
   {GameLocalization::RawScope raw;text(o.name,150*s,top-4*s,274*s,36*s,PixelTextStyle::Medium);}char line[120];std::snprintf(line,sizeof(line),u8"진형 %d칸 · 등록 %d회",o.grid,o.version);text(line,150*s,top-45*s,274*s,38*s);
   button(20+row,u8"차단 해제",440*s,top-26*s,144*s,40*s,enabled);
  }
  if(!AsyncSiege::blockedList){
   const bool needsName=!AsyncSiege::practiceAvailable&&robin.nickname.empty();
   text(needsName?u8"먼저 성주의 이름을 등록해 주세요.":AsyncSiege::practiceAvailable?u8"연습 대전 · 보상 없음":u8"방어 진형을 자동으로 등록합니다.",28*s,r.top-244*s,584*s,68*s,PixelTextStyle::Medium);
   text(AsyncSiege::practiceAvailable?u8"가상 상대와 싸웁니다. 출정비와 보상이 없습니다.":u8"공격을 누르면 서버에 상대를 요청합니다.",28*s,r.top-324*s,584*s,92*s);
   if(needsName)button(40,u8"이름 설정",48*s,r.top-440*s,544*s,56*s,!AsyncSiege::busy);
   else button(AsyncSiege::practiceAvailable?50:2,AsyncSiege::practiceAvailable?u8"연습 대전":u8"공격",48*s,r.top-440*s,544*s,56*s,enabled&&(AsyncSiege::practiceAvailable||AsyncSiege::registered));
  }else if(AsyncSiege::opponents.size()>3)button(5,u8"다음 상대",28*s,r.top-550*s,274*s,46*s,enabled);
 }
 if(!AsyncSiege::blockedList)button(31,u8"차단 목록",318*s,r.top-550*s,282*s,46*s,enabled&&!AsyncSiege::practiceAvailable);
 text(AsyncSiege::busy?u8"서버와 연결 중입니다.":AsyncSiege::notice,28*s,r.top-606*s,584*s,68*s);
 return true;
}
bool AsyncSiegeReviewPractice(){
#ifdef GAMEDEBUG
 if(!AsyncSiegeIsOpen())return false;
 const bool fixture=getenv("CS_CASTLE_REVIEW_PATH")||getenv("CS_MERGE_REVIEW");
 if(!fixture)return false;
 for(const auto& r:AsyncSiegeUi::targets)if(r.command==50){
  Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;if(!core)return false;
  cocos2d::Touch t;t.setTouchInfo(964,r.x+r.w/2,DY-r.top+r.h/2);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);return true;
 }
#endif
 return false;
}
bool AsyncSiegeTouch(int phase,int id,float x,float y){
 using namespace AsyncSiegeUi;if(AsyncSiege::walletInFlight())return true;if(!open)return false;if(sudden)return true;
 if(phase==0){pointer=id;pressed=-1;downX=x;downY=y;for(auto target:targets)if(target.has(x,y))pressed=target.command;}
 else if(id==pointer){if(std::abs(x-downX)>12*DX/640.f||std::abs(y-downY)>12*DX/640.f)pressed=-1;
  if(phase==2||phase==3){const int command=pressed;bool hit=false;for(auto target:targets)if(target.command==command&&target.has(x,y))hit=true;pointer=pressed=-1;if(phase==2&&hit)act(command);}}
 return true;
}

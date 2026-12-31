#include "RetroLobbyIcons.inc"
#include "Data/LobbyLiveOps.h"
#include "SeasonPass.h"
namespace LiveOpsUi {
static int first[2]={0,0},selected=-1,column=0,owner=-1,pressed=-1,downFirst=0;
static float downY=0;static bool dragged=false;
static bool ProductionCatalog(){
#if CS_STORE_RELEASE
 return true;
#elif defined(GAMEDEBUG)
 const char* account=getenv("CS_QA_ACCOUNT_PATH");
 return getenv("CS_QA_RETAIL_CATALOG")&&account&&std::string(account).find("/output/rail-story/qa10h-liveops-")!=std::string::npos;
#else
 return false;
#endif
}
static bool OfferVisible(int c,int entry){
 if(!c&&entry>=1&&entry<=3)return IapProductVisible(IAP_ADV_PASS+entry-1)||SeasonPass::owned(robin.progressionOwned[entry-1],MC_knlCurrentTimeStamp());
 if(!c)return true;
 if(entry==0)return IapProductVisible(IAP_STARTER);
 if(entry==3)return ShopMonthlyUnlocked(0)&&(IapProductVisible(IAP_PASS_GROWTH)||IapGrowthPass());
 if(entry==4)return ShopMonthlyUnlocked(1)&&(IapProductVisible(IAP_PASS_HEART)||IapHeartPass());
 if(entry==12)return IapProductVisible(IAP_GRID_32);
 if(entry==5){for(int p=0;p<3;++p)if(IapProductVisible(IAP_ADV_PASS+p)||SeasonPass::owned(robin.progressionOwned[p],MC_knlCurrentTimeStamp()))return true;return false;}
 if(entry==13||entry==14){for(int h=0;h<3;++h)if(IapProductVisible(IAP_ROBIN_GROWTH+h))return true;return false;}
 return true;
}
static int CatalogCount(int c){int count=0;for(int n=0;n<LobbyLiveOps::DisplayCount(c,ProductionCatalog());++n)if(OfferVisible(c,LobbyLiveOps::DisplayIndex(c,n,ProductionCatalog())))++count;return count;}
static int CatalogIndex(int c,int index){for(int n=0;n<LobbyLiveOps::DisplayCount(c,ProductionCatalog());++n){const int entry=LobbyLiveOps::DisplayIndex(c,n,ProductionCatalog());if(OfferVisible(c,entry)&&index--==0)return entry;}return -1;}
static bool Visible(){return !active&&drawHandle==MD_LOBBY&&titleLobbyClock<0&&lobbyUiEntryClock<0&&lobbyDepartureAge<0&&popUpCnt==0&&!LoadoutOpen()&&!DebugControlsOpen()&&!RewardPopup::open()&&!entryChoiceOpen&&!resumePromptOpen&&!quitPromptOpen;}
static float RailScale(){return DX/640.f*(AdaptiveUi::wideLobby()?AdaptiveUi::lobbyUiScale():1.f);}
static int Slots(){return AdaptiveUi::wideLobby()?AdaptiveUi::lobbyEventSlots():std::max(1,std::min(9,(int)(((DY-AdaptiveUi::portraitTopInset(DX,DY))/(DX/640.f)-150-PortraitGame::lobby(DX,DY).ground/(DX/640.f)-256)/132)));}
static Box Rail(int c){const float s=RailScale();const int surface=AdaptiveUi::wideLobby()?(int)AdaptiveUi::state().layout.width:DX,drift=AdaptiveUi::wideLobby()?(int)(16*DX/640.f):0;return {c?surface-(int)(80*s)+drift:(int)(8*s)-drift,AdaptiveUi::wideLobby()?AdaptiveUi::lobbyRailTop():DY-(int)(132*s)-AdaptiveUi::portraitTopInset(DX,DY),(int)((c?80:96)*s),(int)((24+c*24+std::min(Slots(),CatalogCount(c))*132)*s)};}
static Box Tile(int c,int n){Box b=Rail(c);const float s=RailScale();b.y-=(int)((24+c*24+n*132)*s);b.h=(int)((c?126:112)*s);return b;}
static Box Modal(){const auto r=RetroUi::Dialog(DX,DY);return {r.x,r.top,r.w,r.h};}
static Box Close(){const auto r=RetroUi::Close(RetroUi::Dialog(DX,DY),DX);return {r.x,r.top,r.w,r.h};}
static Box Go(){Box b=Modal();const float s=DX/640.f;b.x+=(int)(28*s);b.y-=b.h-(int)(120*s);b.w-=(int)(56*s);b.h=(int)(50*s);return b;}
static void Fit(const char* text,int x,int y,int width,float size,int color=0xF2EBD8){const float s=DX/640.f;SetFontColor(color);FittedTextStrSolid(text,x,y,width,(int)(20*s),size*s,CENTER,true);}
static const char* RouteName(LobbyLiveOps::Route r){switch(r){case LobbyLiveOps::Castle:return u8"성 성장 메뉴";case LobbyLiveOps::Crew:return u8"동료 메뉴";case LobbyLiveOps::Equipment:return u8"영웅 / 장비 메뉴";case LobbyLiveOps::Shop:return u8"기존 상점";default:return u8"원정 준비";}}
static bool Claimable(int c,int entry){
 if(c==0&&LobbyLiveOps::At(c,entry).route==LobbyLiveOps::Monsters)return MonsterJournal::claimable(robin.monsterJournal);
 if(c==0&&entry==4)return GrowthJourneyHasClaimable();
 if(!c)return entry<4&&ProgressionHasClaimable(entry==0?7:entry-1);
 if(entry==3||entry==4)return ShopHasClaimableSupply();
 if(entry==5)return ProgressionHasClaimable(0)||ProgressionHasClaimable(1)||ProgressionHasClaimable(2);
 if(entry==14)return ProgressionHasClaimable(3)||ProgressionHasClaimable(4)||ProgressionHasClaimable(5);
 if(entry==13)return ProgressionHasClaimable(8);
 return false;
}
static void PaintShortcut(int x,int top,int size,int tag){RetroLobbyArt::Draw(tag,{x,top,size,size},false);}
static int ShortcutTag(int c,int entry){return (!c&&LobbyLiveOps::At(c,entry).route==LobbyLiveOps::Monsters)?6:c*18+entry+(c==0&&entry>=10?1:0);}
static int WarmShortcuts(){
 int created=0;
 for(int c=0;c<2;++c)for(int entry=0;entry<LobbyLiveOps::Count(c);++entry){
  UiAction::Icon art;art.tag=ShortcutTag(c,entry);if(art.tag==32)continue;
  art.paint=PaintShortcut;art.staticArtwork=true;created+=WarmStaticUiArtwork(art,77);
 }
 return created;
}
static void Draw(bool departing=false){
 const bool arriving=(titleLobbyClock>=0||lobbyUiEntryClock>=0)&&!active&&drawHandle==MD_LOBBY&&popUpCnt==0&&!LoadoutOpen()&&!RewardPopup::open();
 if(!Visible()&&!departing&&!arriving){selected=-1;owner=-1;return;}const float s=DX/640.f;
 if(departing||arriving){selected=-1;owner=-1;}
 for(int c=0;c<2;++c){Box rail=Rail(c);first[c]=std::max(0,std::min(CatalogCount(c)-Slots(),first[c]));
  char page[60];std::snprintf(page,sizeof(page),u8"<%s %d/%d>",c?u8"패키지":u8"이벤트",(first[c]+Slots()-1)/Slots()+1,(CatalogCount(c)+Slots()-1)/Slots());
  
  for(int n=0;n<std::min(Slots(),CatalogCount(c));++n){const int entry=CatalogIndex(c,first[c]+n);const auto& e=LobbyLiveOps::At(c,entry);Box b=Tile(c,n);
   const auto motion=GetLobbyUiMotion(LobbyUiMotion::Side,n+1);if(motion.alpha<=.001f)continue;
   b=lobbySideMotionBox(b,motion);
   const int alpha=m_lgrpAlpha;SetAlpha((int)(alpha*motion.alpha));
   const bool held=owner>=0&&pressed==first[c]+n&&!dragged&&column==c;
   UiAction::Button ui;ui.content=UiAction::IconText;ui.surface=UiAction::Shortcut;std::string caption=GameLocalization::render(c?e.name:entry==0?u8"출석":e.shortName);
   if(c){for(const std::string suffix:{std::string(u8"\ud328\ud0a4\uc9c0"),std::string("Package"),std::string("package")}){const auto at=caption.find(suffix);if(at!=std::string::npos)caption.erase(at,suffix.size());}while(!caption.empty()&&caption.back()==' ')caption.pop_back();}
   ui.text=caption.c_str();ui.textZoom=.72f*motion.scale;ui.iconSize=77*motion.scale;ui.compactCaption=true;ui.captionLift=(c?8:10)*motion.scale;ui.pressed=held;
   // Keep authored atlas slots stable after removing the duplicate siege tile.
   ui.primary.tag=ShortcutTag(c,entry);
   ui.primary.staticArtwork=ui.primary.tag!=32;
   ui.claimable=Claimable(c,entry);
   ui.primary.paint=PaintShortcut;
   DrawUiActionButton(b.x,b.y-(int)(6*s),b.w,b.h-(int)(6*s),ui);
   SetAlpha(alpha);
  }
 }
 if(selected>=0&&!OfferVisible(column,selected))selected=-1;
 if(selected<0)return;
 ResetRectPoint();SetAlpha(24);MemRect(0,DY,DX,DY,0x000000);SetAlpha(ALPHA_MAX);
 const Box b=Modal();DrawUiPopupFrame(b.x,b.y,b.w,b.h);const auto& e=LobbyLiveOps::At(column,selected);const int cx=b.x+b.w/2;
 if(column&&(selected==3||selected==4)){
  ShopMonthlyDraw(b.x+(int)(12*s),b.y-(int)(48*s),b.w-(int)(24*s),b.h-(int)(60*s),selected==4?1:0);
  const Box close=Close();DrawUiPopupClose(close.x,close.y,close.w);return;
 }
 Fit(e.name,cx,b.y-(int)(24*s),b.w-(int)(136*s),.78f,0xDEE3E8);
 const Box close=Close();DrawUiPopupClose(close.x,close.y,close.w);
 if(column){
  DrawShopPackageArt(selected,cx-(int)(48*s),b.y-(int)(54*s),(int)(96*s));
  // Show the contents as tangible rewards instead of a paragraph-only proposal.
  static const int gems[18]={2000,200,500,0,0,1000,1200,2400,4000,0,300,1200,0,0,300,0,300,500};
  static const int gold[18]={0,10000,20000,0,0,30000,0,0,0,2000,10000,30000,0,0,10000,10000,10000,20000};
  static const int energy[18]={300,0,0,0,0,0,0,0,0,10,20,50,0,0,0,20,30,30};
  const int values[]={gems[selected],gold[selected],energy[selected]};
  const int gap=(int)(8*s),cw=(b.w-(int)(64*s))/3;
  for(int i=0;i<3;++i){const int left=b.x+(int)(24*s)+i*(cw+gap),top=b.y-(int)(158*s);
   DrawRewardIconCard(i==2?ITEM_HEART:ITEM_GOLD,0,GRADE_NORMAL,values[i],left,top,cw,(int)(78*s),true,i==0?UiAction::GemResource:UiAction::NoResource);
  }
  Fit(e.cycle,cx,b.y-(int)(252*s),b.w-(int)(40*s),.43f,0xB6C9CA);
  Fit(e.condition,cx,b.y-(int)(282*s),b.w-(int)(40*s),.43f);
  Fit(selected==0?u8"보석 2,000 · 에너지 300 · 계정 1회":e.reward,cx,b.y-(int)(318*s),b.w-(int)(40*s),.46f,0xFFE0A2);
  Fit(selected==0?u8"1,100원 · 계정 1회 · 판매 준비 중":e.terms,cx,b.y-(int)(354*s),b.w-(int)(40*s),.39f,0xB6C9CA);
  const Box go=Go();DrawUiButton(go.x,go.y,go.w,go.h,u8"패키지 상점",0);
  Fit(u8"판매 준비 상품은 미리보기입니다",cx,b.y-b.h+(int)(50*s),b.w-32,.36f,0xA9BBC7);return;
 }
 Fit(u8"이벤트 운영안",cx,b.y-(int)(72*s),b.w-(int)(40*s),.48f,0xAEB8C3);
 const char* heads[]={u8"운영 / 구매 한도",u8"해금 조건",u8"진행 방법",u8"보상 / 구성",u8"안내"};const char* lines[]={e.cycle,e.condition,e.goal,e.reward,e.terms};
 for(int i=0;i<5;++i){const int y=b.y-(int)((108+i*58)*s);Fit(heads[i],cx,y,b.w-(int)(48*s),.39f,0x8795A4);Fit(lines[i],cx,y-(int)(22*s),b.w-(int)(48*s),.51f);}
 const Box go=Go();char text[100];std::snprintf(text,sizeof(text),u8"%s 바로가기",RouteName(e.route));DrawUiButton(go.x,go.y,go.w,go.h,text,0);
 Fit(u8"신규 보상과 상품은 정식 개최 / 출시 후 이용",cx,b.y-b.h+(int)(50*s),b.w-(int)(40*s),.36f,0xA9BBC7);
}
static void Navigate(){if(selected<0||!OfferVisible(column,selected)){selected=-1;return;}const auto r=column?LobbyLiveOps::Shop:LobbyLiveOps::At(column,selected).route;const bool package=column!=0;const int entry=selected;selected=-1;
 if(r==LobbyLiveOps::Monsters){MonsterJournalOpen();return;}
 if(!package&&entry==4){GrowthJourneyOpen();return;}
 if(r==LobbyLiveOps::Expedition){entryChoiceOpen=true;return;}
 const int key=r==LobbyLiveOps::Castle?TOUCH_FUNC_POPUP_CASTLEMENU:r==LobbyLiveOps::Crew?TOUCH_FUNC_POPUP_CREWLIST:r==LobbyLiveOps::Equipment?TOUCH_FUNC_COLLECTIONS:TOUCH_FUNC_SHOP;
 touchFunc(key);PlayKey(PLAYER);systemKey=0;
 if(package){
  ShopOpenPackageTab(entry);
  if(entry==0)ProgressionOpenFromLobby(9);
  else if(entry==3||entry==4)ProgressionOpenFromLobby(10+entry-3);
  else if(entry==5){int view=0;for(int p=0;p<3;++p)if(ProgressionHasClaimable(p)){view=p;break;}ProgressionOpenFromLobby(view);}
  else if(entry==14){int view=3;for(int who=0;who<3;++who)if(ProgressionHasClaimable(3+who)){view=3+who;break;}ProgressionOpenFromLobby(view);}
 }else if(entry<4){ShopOpenPackageTab(0);ProgressionOpenFromLobby(entry==0?7:entry-1);}
}
static bool Touch(int phase,int id,float x,float y){
 if(!Visible())return false;const float s=DX/640.f;
 if(selected>=0){
  const bool monthly=column&&(selected==3||selected==4);
  const auto monthlyCommand=[&](){for(int i=touchIndex-1;i>=0;--i)if(x>=touchRect[i][0]&&x<=touchRect[i][0]+touchRect[i][2]&&y<=touchRect[i][1]&&y>=touchRect[i][1]-touchRect[i][3]){const int cmd=touchRect[i][4];if(cmd==TOUCH_FUNC_SHOP_MONTHLY_CLAIM||(cmd>=TOUCH_FUNC_SHOP_IAP&&cmd<TOUCH_FUNC_SHOP_IAP+TOTALIAPPRODUCT))return cmd;}return -1;};
  if(phase==0){if(owner>=0)return true;owner=id;pressed=Close().has(x,y)?1:monthly?monthlyCommand():Go().has(x,y)?2:0;}
  else if(owner==id&&(phase==2||phase==3)){const int p=pressed;owner=-1;pressed=-1;if(phase==2&&p==1&&Close().has(x,y))selected=-1;
   else if(phase==2&&monthly&&p>=0&&p==monthlyCommand()){if(p==TOUCH_FUNC_SHOP_MONTHLY_CLAIM)ShopMonthlyClaim();else IapBuy(p-TOUCH_FUNC_SHOP_IAP);}
   else if(phase==2&&!monthly&&p==2&&Go().has(x,y))Navigate();}return true;}
 if(phase==0){if(owner>=0)return true;int c=-1;for(int i=0;i<2;++i)if(Rail(i).has(x,y))c=i;if(c<0)return false;
  owner=id;column=c;downY=y;downFirst=first[c];dragged=false;pressed=-1;
  for(int n=0;n<std::min(Slots(),CatalogCount(c));++n)if(Tile(c,n).has(x,y))pressed=first[c]+n;
  if(pressed<0&&y>Rail(c).y-24*s)pressed=x<Rail(c).x+Rail(c).w/2?-2:-3;return true;}
 if(owner!=id)return false;
 if(phase==1){if(std::abs(y-downY)>10*s)dragged=true;if(dragged)first[column]=std::max(0,std::min(CatalogCount(column)-Slots(),downFirst+(int)std::round((y-downY)/(132*RailScale()))));}
 if(phase==2||phase==3){if(phase==2&&!dragged){if(pressed>=0){const int n=pressed-first[column];if(n>=0&&n<Slots()&&Tile(column,n).has(x,y)){selected=CatalogIndex(column,pressed);if((column==0&&(selected<=4||LobbyLiveOps::At(0,selected).route==LobbyLiveOps::Monsters))||(column==1&&LobbyLiveOps::ActualProduct(selected)))Navigate();}}
   else if(pressed==-2||pressed==-3)first[column]=std::max(0,std::min(CatalogCount(column)-Slots(),first[column]+(pressed==-2?-Slots():Slots())));}
  owner=-1;pressed=-1;}return true;
}
}

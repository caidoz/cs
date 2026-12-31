//---- 성 금고 수거 (로비) ----
//
//성은 들어와 있지 않은 동안에도 골드를 쌓는다(Func_Item 의 CastleIncome*:
//시간에 비례해 차고, 생산 시설이 올리는 상한에서 멈춘다). 전에는 성 메뉴
//안의 글자 단추로만 걷을 수 있어서 로비에서는 쌓인 것이 보이지 않았다.
//
//여기서는 로비에 금고 단추(아이콘) 하나를 두고, 누르면 걷은 것이 제자리로
//날아간다. 옛 뽑기의 "요약 카드가 하단 메뉴로 날아가는 연출"
//Resource collection feedback follows the shared reward presentation:
//  · 골드  → 상단 자원 띠의 골드 동전 자리(portraitTopbarGlyph)
//  · 장비  → 하단 메뉴 '영웅'(장비·컬렉션)
//  · 동료  → 하단 메뉴 '동료'
//
//무엇을 주는가는 골드가 기준이다(BalanceConfig 의 VAULT_*): 상한 대비 찬
//비율이 VAULT_GEAR_PCT 를 넘고 장비를 가진 플레이어면 히어로 라인 장비 카드
//한 장, 가득 찼고 동료를 가진 플레이어면 보유 동료 조각 하나를 얹는다. 없는
//종류는 주지 않는다 - 날아갈 메뉴가 그 사람에게는 아직 빈 방이다.
//
//지급은 누르는 순간 끝난다(저장도 그때). 연출은 그림일 뿐이라 앱이 중간에
//꺼져도 잃는 것이 없다. 상단 숫자만 동전이 닿을 때 오르도록 날아가는 중인
//골드(gLobbyGoldInFlight)를 표시에서 뺀다.
namespace CastleVault {
enum { FlyFrames=40, Stagger=4, HoldFrames=12, FadeFrames=10 };
struct Flight {
 int type=0,detail=0,grade=0,lv=1; long long count=1;
 float sx=0,sy=0,tx=0,ty=0,z0=1,z1=1; int start=0; bool arrived=false;
};
static std::vector<Flight> flights;
static int age=-1,finger=-1,pulse=0;
static bool pressed=false;
//검증용 - 마지막 수거에서 무엇이 나갔나.
static long long lastGold=0; static int lastGear=0,lastCrew=0;

// 성이 생산한 재화는 전투 시작 바로 위에서 수령한다. 터치와 비행 시작점도 공유한다.
inline Box box(){return lobbyUtilityBox(layout(),0);}
inline bool busy(){return age>=0;}
inline float ease(float t){t=std::max(0.f,std::min(1.f,t));return t<.5f?4*t*t*t:1-std::pow(-2*t+2,3.f)/2;}
inline int percent(){const long long cap=CastleIncomeCap();return cap>0?(int)std::min(100LL,CastleIncomeNow()*100/cap):0;}
inline bool ownsGear(){
 for(int i=0;i<GetMaxInven();++i)if(robin.inven[i].type!=EMPTY&&IsEquipItemType(robin.inven[i].type))return true;
 for(int e=0;e<TOTALEQUIP;++e)if(ao[PLAYER].equip[e].type!=EMPTY&&IsEquipItemType(ao[PLAYER].equip[e].type))return true;
 return false;
}
//보유 동료 중 하나(가방 칸 번호). 동료 카드는 lv 0 이 '미획득'이고(GetItem 이 얻는 순간
//lv 1 로 올린다) count 는 그 위에 쌓인 조각 수라 0 일 수 있다. 주인 히어로를 아직 못
//얻은 동료는 거른다.
inline int ownedCrew(){
 std::vector<int> owned;
 for(int i=0;i<GetMaxInven();++i){const ITEM& it=robin.inven[i];
  if(it.type==ITEM_CREW&&it.lv>=1&&MergeCrewAvailable(it.detail))owned.push_back(i);}
 return owned.empty()?-1:owned[Random((int)owned.size())];
}
struct Plan{long long gold=0;int percent=0;bool gear=false,crew=false;};
inline Plan plan(){
 Plan p;p.gold=CastleIncomeNow();p.percent=percent();
 p.gear=p.gold>0&&p.percent>=VAULT_GEAR_PCT&&ownsGear();
 p.crew=p.gold>0&&p.percent>=VAULT_CREW_PCT&&ownedCrew()>=0;
 return p;
}
inline void navCenter(int i,float* x,float* y){const Box nav=lobbyBottomNav();*x=nav.x+nav.w*(i+.5f)/5;*y=nav.y-nav.h*.5f;}
inline bool collect(){
 if(busy()||RewardPopup::open())return false;
 const Plan p=plan();
 ITEM materialRewards[4];const int materialCount=CastleMaterialIncomeNow(materialRewards,4);
 if(p.gold<=0&&materialCount==0){message=u8"아직 쌓인 보급품이 없습니다";PlayMusic(M_ERROR);return false;}
 if(robin.gold>GOLD_MAX-p.gold){message=u8"골드 보유 한도를 확인해주세요.";PlayMusic(M_ERROR);return false;}
 const Box b=box();const float s=DX/640.f,cx=b.x+b.w*.5f,cy=b.y-b.h*.5f;
 const auto materialStamp=robin.castleRepair.materialIncomeTs;
 const long long got=CastleIncomeTake();   //여기서 골드가 들어가고 금고 시계가 다시 선다
 if(got!=p.gold||(got==0&&robin.castleRepair.materialIncomeTs==materialStamp))return false;
 flights.clear();age=0;lastGold=got;lastGear=lastCrew=0;
 const Box coin=portraitTopbarGlyph(0);const float gx=coin.x+coin.w*.5f,gy=coin.y-coin.h*.5f;
 const int coins=(int)std::max((long long)VAULT_COIN_MIN,std::min((long long)VAULT_COIN_MAX,got/50));
 for(int i=0;i<coins;++i){
  Flight f;f.type=ITEM_GOLD;f.count=got/coins+(i==coins-1?got%coins:0);
  const float a=i*2.399f,r=b.w*.2f*(i%3)*.5f;   //단추 안에서 조금씩 흩어져 출발
  f.sx=cx+std::cos(a)*r;f.sy=cy+std::sin(a)*r;f.tx=gx;f.ty=gy;
  f.z0=1.15f*s;f.z1=.7f*s;f.start=i*Stagger;flights.push_back(f);
 }
 gLobbyGoldInFlight=got;
 int tail=coins*Stagger+6;
 if(p.gear){
  const long long power=std::max(0LL,GetCombatPower(&ao[PLAYER]));
  const MergeExpedition::Row& row=MergeExpedition::rowFor(power);
  const int type=treeEquipment[Random(GearCount)][0].type;
  if(type!=EMPTY){
   const int lv=std::max(1,std::min(GetEquipMaxLevel(),row.gearLevel));
   const int detail=MakeItemDetail(type,lv),grade=MakeItemGrade(type,lv,detail);
   if(GetItem(type,lv,detail,grade,1,0)){   //가방이 가득 차면 장비만 조용히 거른다. 골드는 이미 들어갔다
    Flight f;f.type=type;f.detail=detail;f.grade=grade;f.lv=lv;f.count=1;
    f.sx=cx;f.sy=cy;navCenter(1,&f.tx,&f.ty);f.z0=.30f*s;f.z1=.11f*s;f.start=tail;tail+=8;
    flights.push_back(f);lastGear=1;
   }
  }
 }
 if(p.crew){
  const int idx=ownedCrew();
  if(idx>=0){
   const ITEM c=robin.inven[idx];
   if(GetItem(ITEM_CREW,std::max(1,(int)c.lv),c.detail,c.grade,1,0)){   //같은 동료의 조각 하나(count +1)
    Flight f;f.type=ITEM_CREW;f.detail=c.detail;f.grade=c.grade;f.lv=std::max(1,(int)c.lv);f.count=1;
    f.sx=cx;f.sy=cy;navCenter(3,&f.tx,&f.ty);f.z0=.30f*s;f.z1=.11f*s;f.start=tail;tail+=8;
    flights.push_back(f);lastCrew=1;
   }
  }
 }
 if(got>0||materialCount>0){
  std::vector<RewardPopup::Entry> summary;RewardPopup::Entry gold;gold.type=ITEM_GOLD;gold.count=got;if(got>0)summary.push_back(gold);
  for(int m=0;m<materialCount;++m){RewardPopup::Entry e;e.type=materialRewards[m].type;e.detail=materialRewards[m].detail;e.count=materialRewards[m].count;summary.push_back(e);}
  for(const auto& f:flights)if(f.type!=ITEM_GOLD){RewardPopup::Entry e;e.type=f.type;e.detail=f.detail;e.grade=f.grade;e.lv=f.lv;e.count=f.count;summary.push_back(e);}
  RewardPopup::drawButton=rewardButton;RewardPopup::onClose=nullptr;RewardPopup::showCollection(u8"성 생산 자원",summary,u8"\ud655\uc778");
  RewardPopup::summaryNote=u8"재료는 1시간마다 생산 · 최대 8회분 누적";
 }
 // Supply is reviewed in the reward popup; nothing flies to navigation/HUD.
 flights.clear();age=-1;gLobbyGoldInFlight=0;
 SaveGame();NetCheckpoint();PlayMusic(M_COIN);message.clear();
 return true;
}
inline void drawButton(){
 if(LoadoutOpen())return;
 Box b=box();b.y+=(int)GetLobbyUiMotion(LobbyUiMotion::Lower).y;const float s=DX/640.f;const Plan p=plan();
 ITEM materials[4];const bool ready=(p.gold>0||CastleMaterialIncomeNow(materials,4)>0)&&!busy()&&!RewardPopup::open();
 const Box d=b;
 // The chest is the collection action, not a currency glyph. Use the same
 // action-icon size/zoom as the adjacent expedition boot; amount still formats gold.
 UiAction::Button ui;ui.content=UiAction::IconText;ui.fill=RaisedButton::Green;ui.enabled=ready;ui.amount=p.gold;
 ui.command=TOUCH_FUNC_CASTLE_INCOME;
 ui.sizeRole=UiAction::LobbyStartSize;
 ui.widthRole=UiAction::MediumWidth; // Match the adjacent expedition button, even for small current amounts.
 ui.claimable=ready;
 ui.title=u8"\uc790\uc6d0\uc0dd\uc0b0";
 ui.inlineTitle=false;
 ui.primary.paint=[](int x,int top,int n,int){portraitGlyph(11,{x,top,n,n});};
 char amount[64];std::snprintf(amount,sizeof(amount),"%lld",p.gold);ui.text=amount;
 DrawUiActionButton(d.x,d.y,d.w,d.h,ui);
}
//자원 띠와 하단 메뉴 위에 그린다 - 도착점이 그 위에 있다.
inline void drawFlights(){
 if(!busy())return;
 ++age;bool allDone=true,coinLanded=false;
 const float s=DX/640.f;
 for(auto& f:flights){
  const int e=age-f.start;
  if(e<0){allDone=false;continue;}
  const float u=ease(e/(float)FlyFrames);
  //위로 볼록한 2차 곡선. 동전은 높이, 카드는 낮게 뜬다.
  const float mx=(f.sx+f.tx)*.5f,my=std::max(f.sy,f.ty)+(f.type==ITEM_GOLD?70.f:50.f)*s;
  const float x=(1-u)*(1-u)*f.sx+2*(1-u)*u*mx+u*u*f.tx;
  const float y=(1-u)*(1-u)*f.sy+2*(1-u)*u*my+u*u*f.ty;
  const float z=f.z0+(f.z1-f.z0)*u;
  if(e>=FlyFrames&&!f.arrived){
   f.arrived=true;
   if(f.type==ITEM_GOLD){gLobbyGoldInFlight=std::max(0LL,gLobbyGoldInFlight-f.count);coinLanded=true;}
   else PlayMusic(M_ITEM);
  }
  const int after=e-FlyFrames;
  if(after>=HoldFrames+FadeFrames)continue;
  allDone=false;
  int alpha=32;if(after>HoldFrames)alpha=32*(HoldFrames+FadeFrames-after)/FadeFrames;
  SetAlpha(std::max(1,alpha));
  if(f.type==ITEM_GOLD){const float half=ITEMICONSIZE*z*.5f;DrawIcon(ICON_GOLD,(int)(x-half),(int)(y+half),z,0,false,false,1);}
  else{const float w=240*z,h=332*z;DrawItemCard(f.type,f.detail,f.grade,f.lv,(long)f.count,false,(int)(x-w*.5f),(int)(y+h*.5f),0,z,false,0,0,0,0);}
  SetAlpha(32);
 }
 if(coinLanded)PlayMusic(M_COIN);
 if(allDone){flights.clear();age=-1;gLobbyGoldInFlight=0;}
}
//로비 터치. 단추 위에서 떼면 걷는다. 디버그 외형 미리보기의 도구줄이 같은 구석을
//쓰므로 그때는 비킨다.
inline bool touch(int phase,int id,float x,float y){
 if(LoadoutOpen()||popUpCnt>0||(DebugControlsOpen()&&LobbyCastleDebugActive()))return false;
 const Box b=box();
 if(phase==0){if(finger>=0||!b.has(x,y))return false;finger=id;pressed=true;return true;}
 if(finger!=id)return false;
 if(phase==1){pressed=b.has(x,y);return true;}
 finger=-1;const bool hit=pressed&&phase==2&&b.has(x,y);pressed=false;
 if(hit){PlayMusic(M_BUTTON);collect();}
 return true;
}
}

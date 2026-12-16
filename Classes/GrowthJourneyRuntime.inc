// Included by Core.cpp. Persistent progression and independent challenge journals.
#include "JourneyChallengeModel.h"
#include "ProgressionEconomy.h"
#include <map>
#include <memory>
namespace JourneyUi {
static_assert(ITEM_CREW==JourneyChallenge::CrewType,"JC1 card identity must follow the stable inventory enum");
static bool open=false,inRun=false,paused=false;
static int page=0,selected=0,pointer=-1,pressed=-1;
static int chosenTier[3]={};
static int checkpointAge=0;
static float downX=0,downY=0,accumulator=0;
static bool moved=false;
static std::string notice;
static JourneyChallenge::Run run;
struct Target {int cmd;float x,top,w,h;bool has(float px,float py)const{return px>=x&&px<=x+w&&py<=top&&py>=top-h;}};
static std::vector<Target> targets;
static std::map<int,int> held;
static int today(){return Progression::day(MC_knlCurrentTimeStamp());}
static void recordWin(){if(run.status==1){run.day=std::max(run.day,today());GrowthJourneyRecordActivity();}}
static bool validCatalog(const JourneyChallenge::Run& value){for(int n=0;n<value.cardCount;++n){const auto& card=value.cards[n];if(value.mode==0&&(card.type<0||card.type>=ITEM_NECK||card.detail>=itemStartCnt[card.type+1]-itemStartCnt[card.type]))return false;}return true;}
static const char* modeName(int mode){return mode==0?u8"장비만 던전":mode==1?u8"동료만 던전":u8"질주하는 성";}
static const char* milestoneName(int n){const char* names[]={u8"첫 진형 확장 자금",u8"거너 합류",u8"두 번째 진형 확장 자금",u8"세 번째 진형 확장 자금",u8"부메랑헌터 합류"};return names[n];}
static void text(const std::string& value,int x,int top,int w,int h,PixelTextStyle::Size role=PixelTextStyle::Medium){DrawUiTextBox(value.c_str(),x,top,w,h,0xFFFFFF,UiTextSizeZoom(role));}
static void button(int cmd,const std::string& value,float x,float top,float w,float h,bool enabled=true,bool claim=false){
 UiAction::Button b;b.text=value.c_str();b.surface=claim?UiAction::Raised:UiAction::Secondary;b.fill=claim?0x72B62F:0x17333F;b.enabled=enabled;b.claimable=claim&&(cmd==4||(cmd>=20&&cmd<25));
 DrawUiActionButton((int)x,(int)top,(int)w,(int)h,b);if(enabled)targets.push_back({cmd,x,top,w,h});
}
static void checkpoint(){
 if(inRun){const auto value=run.encode();if(value.size()<sizeof(robin.journeyChallenge))std::snprintf(robin.journeyChallenge,sizeof(robin.journeyChallenge),"%s",value.c_str());}
 SaveGame();NetCheckpoint();
}
static void close(){held.clear();pointer=pressed=-1;open=inRun=paused=false;targets.clear();mustRefresh=true;}
static bool reward(){
 if(run.status!=1)return false;
 const int day=run.day,mode=run.mode;
 if(day<=0||today()<day)return false;
 if(robin.growthJourney.rewardDay[mode]>=day){notice=u8"오늘의 보상은 이미 받았습니다.";return true;}
 const long long gold=GrowthJourney::rewardGold(mode,run.tier);
 if(robin.gold>GOLD_MAX-gold){notice=u8"골드 보유 한도를 확인해 주세요.";return false;}
 ITEM loot[2]={};loot[0].type=ITEM_GOLD;loot[0].lv=1;loot[0].count=gold;
 loot[1].type=mode==0?ITEM_HAMMER:ITEM_IRON;loot[1].detail=mode==1?5:0;loot[1].lv=1;loot[1].count=run.tier+1;
 const std::unique_ptr<ROBINDATA> before(new ROBINDATA(robin));
 if(!GetItem(loot[0].type,1,0,0,loot[0].count,false)||!GetItem(loot[1].type,1,loot[1].detail,0,loot[1].count,false)){robin=*before;notice=u8"보상을 받을 공간이 부족합니다.";return false;}
 robin.growthJourney.rewardDay[mode]=day;robin.growthJourney.bestTier[mode]=std::max(robin.growthJourney.bestTier[mode],run.tier);
 robin.journeyChallenge[0]=0;inRun=false;
 SaveGame();if(!NetCheckpoint()){notice=u8"저장에 실패했습니다. 잠시 후 다시 시도해 주세요.";return false;}
 close();SharedCollectionShow(modeName(mode),loot,2);return true;
}
static bool claim(int n){
 if(!GrowthJourney::claimable(robin.growthJourney,n))return false;
 const int gems=GrowthJourney::gems(n);
 if(gems&&robin.coin>9000000000000000000LL-gems)return false;
 robin.coin+=gems;robin.growthJourney.claims|=1<<n;SaveGame();
 if(!NetCheckpoint()){notice=u8"저장에 실패했습니다. 잠시 후 다시 시도해 주세요.";return false;}
 close();
 if(gems)SharedRewardShow(nullptr,0,-1,0,gems);
 return true;
}
static void begin(int mode){
 if(!GrowthJourney::unlocked(robin.growthJourney,mode)||today()<=0)return;
 if(robin.journeyChallenge[0]){JourneyChallenge::Run saved;if(saved.decode(robin.journeyChallenge)&&validCatalog(saved)){if(saved.mode!=mode)return;run=saved;checkpointAge=run.age;inRun=true;paused=true;held.clear();return;}notice=u8"저장된 도전을 읽지 못했습니다.";return;}
 run.begin(mode,std::min(chosenTier[mode],GrowthJourney::tier(robin.growthJourney,mode)),today(),(unsigned)(MC_knlCurrentTimeStamp()^(mode+1)*2654435761u));
 if(mode!=GrowthJourney::CastleShooter){
  std::vector<JourneyChallenge::Card> cards;
  for(int i=0;i<GetMaxInven();++i){const auto& item=robin.inven[i];if(item.count<=0||item.lv<=0)continue;
   const bool allowed=mode==0?(item.type>=ITEM_SWORD&&item.type<ITEM_NECK):(item.type==ITEM_CREW&&item.detail>=0&&item.detail<64&&MergeCrewAvailable(item.detail));
   if(!allowed)continue;
   JourneyChallenge::Card c;c.type=item.type;c.detail=item.detail;c.grade=item.grade;c.power=8+4*GetItemStar(item.type,item.detail,item.grade)+std::min(12,(int)item.cooldown);
   auto same=std::find_if(cards.begin(),cards.end(),[&](const JourneyChallenge::Card& other){return mode==0?other.type==c.type:other.detail==c.detail;});
   if(same==cards.end())cards.push_back(c);else if(c.power>same->power)*same=c;
  }
  std::stable_sort(cards.begin(),cards.end(),[](const JourneyChallenge::Card& a,const JourneyChallenge::Card& b){return a.power>b.power;});
  run.cardCount=std::min(6,(int)cards.size());for(int i=0;i<run.cardCount;++i)run.cards[i]=cards[i];
  if(!run.cardCount){notice=mode==0?u8"먼저 장비를 획득해 주세요.":u8"먼저 전투 동료를 획득해 주세요.";return;}
 }
 inRun=true;paused=true;accumulator=0;checkpointAge=0;selected=0;held.clear();checkpoint();
}
static void act(int cmd){
 if(cmd==1){if(inRun){paused=true;held.clear();checkpoint();}else close();return;}
 if(cmd==2){paused=false;return;}
 if(cmd==3){robin.journeyChallenge[0]=0;inRun=false;paused=false;held.clear();checkpoint();return;}
 if(cmd==4){if(!reward())return;if(inRun){robin.journeyChallenge[0]=0;inRun=false;checkpoint();}return;}
 if(cmd==5){page=(page+1)%GrowthJourney::Milestones;return;}
 if(cmd==6){robin.journeyChallenge[0]=0;notice=u8"저장된 도전을 종료했습니다.";checkpoint();return;}
 if(cmd>=10&&cmd<13){begin(cmd-10);return;}
 if(cmd>=70&&cmd<73){const int mode=cmd-70;chosenTier[mode]=(chosenTier[mode]+1)%(GrowthJourney::tier(robin.growthJourney,mode)+1);return;}
 if(cmd>=20&&cmd<25){claim(cmd-20);return;}
 if(cmd>=50&&cmd<53){selected=cmd-50;return;}
 if(cmd>=100&&cmd<112){if(run.place(selected,cmd-100))checkpoint();return;}
 if(cmd==40){if(run.attack()){recordWin();checkpoint();}return;}
}
static void drawRun(){
 const float s=DX/640.f;const auto panel=RetroUi::Dialog(DX,DY);const float top=panel.top;
 char line[160];std::snprintf(line,sizeof(line),u8"%s · %d단계",modeName(run.mode),run.tier+1);text(line,16*s,top-12*s,608*s,42*s,PixelTextStyle::Large);
 std::snprintf(line,sizeof(line),u8"내구도 %d · %s %d",std::max(0,run.hp),run.mode==2?u8"격파":u8"웨이브",run.mode==2?run.wave:std::min(3,run.wave+1));text(line,20*s,top-60*s,600*s,36*s);
 if(run.status||paused){
  text(run.status==1?u8"도전 성공":run.status==2?u8"다시 도전해 보세요":u8"도전 일시정지",40*s,top-180*s,560*s,80*s,PixelTextStyle::Large);
  if(run.status==1){const bool available=robin.growthJourney.rewardDay[run.mode]<run.day&&today()>=run.day;
   if(available){std::snprintf(line,sizeof(line),u8"오늘 첫 승리 보상 · 골드 %lld",GrowthJourney::rewardGold(run.mode,run.tier));text(line,32*s,top-270*s,576*s,60*s);
    DrawRewardIconCard(ITEM_GOLD,0,0,GrowthJourney::rewardGold(run.mode,run.tier),208*s,top-344*s,94*s,110*s,false);
    DrawRewardIconCard(run.mode==0?ITEM_HAMMER:ITEM_IRON,run.mode==1?5:0,0,run.tier+1,338*s,top-344*s,94*s,110*s,false);
   }else text(u8"오늘의 보상은 이미 받았습니다.",32*s,top-300*s,576*s,72*s);
   button(4,available?u8"보상 확인":u8"확인",100*s,top-500*s,440*s,64*s,true,available);}
  else {if(!run.status){text(run.mode==2?u8"좌우로 이동하고 점프로 적을 피하세요. 포탄은 자동 발사됩니다.":u8"카드를 선택한 뒤 칸을 누르세요. 같은 카드를 겹치면 강화됩니다. 진형 공격으로 3웨이브를 돌파하세요.",40*s,top-265*s,560*s,96*s,PixelTextStyle::Small);button(2,u8"계속하기",100*s,top-380*s,440*s,64*s);}button(3,u8"도전 종료",100*s,top-470*s,440*s,64*s);}
  return;
 }
 if(run.mode==2){
  std::snprintf(line,sizeof(line),u8"목표 %d · 남은 시간 %d초",15+3*run.tier,std::max(0,90-run.age/60));text(line,24*s,top-104*s,400*s,36*s,PixelTextStyle::Small);
  const float ground=top-580*s;
  SetSectionClip(20*s,top-148*s,600*s,436*s,false);
  MemRect(20*s,ground+4*s,600*s,4*s,0x8A8F87);
  MergeRouletteOriginalPreview(robin.castle,(run.x-38)*s,ground+(run.y+74)*s,76*s,74*s,true);
  for(auto e:run.enemies)if(e.hp){const int npc=(int)e.x%3==0?148:(int)e.x%3==1?20:34,cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];const float fit=std::min(60.f/std::max(1,(int)cmfMotionImgSize[cmf][2]),64.f/std::max(1,(int)cmfMotionImgSize[cmf][3]))*s;DrawCmfDetail(cmf,0,e.x*s,ground+e.y*s,LEFT,fit,false,true);}
  for(auto b:run.shots)if(b.alive)MemRect((b.x-3)*s,ground+b.y*s,6*s,14*s,0xFFE07A);
  UnSectionClip(false);
  button(60,u8"왼쪽",24*s,top-604*s,180*s,56*s);button(61,u8"점프",230*s,top-604*s,180*s,56*s);button(62,u8"오른쪽",436*s,top-604*s,180*s,56*s);
 }else{
  const int npc=20+run.wave*7,cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];DrawCmfDetailShadow(cmf,0,470*s,top-210*s,LEFT,.42f*s);
  DrawCmfDetailShadow(ao[ROBIN].cmf,0,100*s,top-210*s,RIGHT,.55f*s);
  if(run.mode==1)for(int n=0;n<std::min(4,run.cardCount);++n){const int crew=run.cards[n].detail,npc=crewData[crew*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];DrawCmfDetailShadow(cmf,0,(160+n*58)*s,top-210*s,RIGHT,.28f*s);}
  std::snprintf(line,sizeof(line),u8"적 HP %d · 공격력 %d · 행동 %d/48",std::max(0,run.foeHp),run.power(),run.turn);text(line,24*s,top-215*s,592*s,40*s,PixelTextStyle::Small);
  for(int i=0;i<12;++i){const float x=(32+(i%4)*146)*s,y=top-(268+(i/4)*76)*s;button(100+i,"",x,y,138*s,68*s);
   if(run.board[i]>=0){const auto c=run.cards[run.board[i]];DrawIcon(GetItemIcon(c.type,c.detail,c.grade),x+8*s,y-8*s,.8f*s,false,false,false,true);std::snprintf(line,sizeof(line),"+%d",1<<run.levels[i]);text(line,x+54*s,y-10*s,80*s,42*s);}
  }
  for(int i=0;i<3;++i){const float x=(32+i*196)*s,y=top-506*s;const int n=run.choice(i);button(50+i,selected==i?u8"선택됨":u8"선택",x,y,184*s,64*s);
   if(n>=0){auto c=run.cards[n];DrawIcon(GetItemIcon(c.type,c.detail,c.grade),x+8*s,y-8*s,.8f*s,false,false,false,true);}
  }
  button(40,u8"진형 공격",32*s,top-594*s,576*s,64*s,run.power()>0,true);
 }
 button(1,u8"일시정지",440*s,top-102*s,176*s,42*s);
}
}
void GrowthJourneyRecordActivity(){
 if(GrowthJourney::active(robin.growthJourney,Progression::day(MC_knlCurrentTimeStamp())))NetMarkDirty();
}
void GrowthJourneyDrawLobby(){
 // Entry uses the existing authored event rail, without overlapping construction.
}
bool GrowthJourneyIsOpen(){return JourneyUi::open;}
void GrowthJourneyOpen(){if(robin.railStory<18)return;GrowthJourney::initialize(robin.growthJourney);JourneyUi::open=true;JourneyUi::notice.clear();JourneyUi::page=0;mustRefresh=true;}
bool GrowthJourneyHasClaimable(){for(int n=0;n<GrowthJourney::Milestones;++n)if(GrowthJourney::claimable(robin.growthJourney,n))return true;return false;}
bool GrowthJourneyDraw(){
 using namespace JourneyUi;if(!open)return false;
 targets.clear();ResetRectPoint();SetAlpha(32);MemRect(0,DY,DX,DY,0x101820);const float s=DX/640.f;const auto r=RetroUi::Dialog(DX,DY);DrawUiPopupFrame(r.x,r.top,r.w,r.h);mustRefresh=true;
 if(inRun){
  if(!paused&&!run.status&&run.mode==2){const float dt=cocos2d::Director::getInstance()->getDeltaTime();if(running&&std::isfinite(dt)&&dt>0&&dt<.25f){accumulator+=dt;int move=0;bool jump=false;for(auto p:held){move+=p.second==60?-1:p.second==62?1:0;jump|=p.second==61;}while(accumulator>=1.f/60){run.step(std::max(-1,std::min(1,move)),jump);accumulator-=1.f/60;}if(run.status==1)recordWin();if(run.age-checkpointAge>=300||run.status){checkpoint();checkpointAge=run.age;}}}
  drawRun();return true;
 }
 text(u8"성장 여정",r.x,r.top-8*s,r.w,44*s,PixelTextStyle::Large);
 button(1,u8"닫기",460*s,r.top-10*s,136*s,40*s);
 char line[180];std::snprintf(line,sizeof(line),u8"플레이 %d일 · 일반전/도전 승리로 하루 인정",robin.growthJourney.activeDays);text(line,28*s,r.top-60*s,584*s,48*s,PixelTextStyle::Small);
 JourneyChallenge::Run saved;const bool hasSaved=robin.journeyChallenge[0]!=0,validSaved=hasSaved&&saved.decode(robin.journeyChallenge)&&validCatalog(saved);
 for(int m=0;m<3;++m){const bool ready=GrowthJourney::unlocked(robin.growthJourney,m);std::snprintf(line,sizeof(line),u8"%s · %d일차",modeName(m),GrowthJourney::modeDay(m));text(line,32*s,r.top-(120+m*76)*s,278*s,36*s,PixelTextStyle::Small);
  std::snprintf(line,sizeof(line),u8"%d단계",chosenTier[m]+1);button(70+m,line,318*s,r.top-(116+m*76)*s,88*s,48*s,ready);
  button(10+m,ready?(validSaved&&saved.mode==m?u8"도전 이어하기":u8"도전 시작"):u8"잠김",420*s,r.top-(116+m*76)*s,180*s,48*s,ready&&(!hasSaved||(validSaved&&saved.mode==m)));
 }
 text(u8"첫 승리 보상은 모드마다 하루 1회 · 이후에는 연습",24*s,r.top-350*s,592*s,42*s,PixelTextStyle::Small);
 {const int n=page;const float top=r.top-410*s;std::snprintf(line,sizeof(line),GrowthJourney::hero(n)>0?u8"목표 약 %d일 · %s":u8"%d일 · %s",GrowthJourney::milestoneDay(n),milestoneName(n));text(line,32*s,top,576*s,36*s,PixelTextStyle::Medium);
  const int gems=GrowthJourney::gems(n),hero=GrowthJourney::hero(n);
  if(gems)DrawRewardIconCard(ITEM_GOLD,0,0,gems,273*s,top-44*s,94*s,110*s,false,UiAction::GemResource);
  else {if(IsGetHero(hero))std::snprintf(line,sizeof(line),u8"Lv.%d · 강화 조각 %d개",HeroGrowthLevel(hero),HeroGrowthAvailableFragments(hero));else std::snprintf(line,sizeof(line),u8"해금 조각 %d / 100",HeroFragmentCount(hero));text(line,32*s,top-50*s,576*s,36*s,PixelTextStyle::Medium);text(IsGetHero(hero)?u8"합류 완료 · 장비 메뉴에서 조각으로 강화":u8"100개를 모으면 자동으로 합류합니다",32*s,top-92*s,576*s,42*s,PixelTextStyle::Small);text(u8"무료 상자 · 출석 · 지역 완주",32*s,top-136*s,576*s,42*s,PixelTextStyle::Small);}
  if(gems){const bool ready=GrowthJourney::claimable(robin.growthJourney,n),done=(robin.growthJourney.claims&(1<<n))!=0;button(20+n,done?u8"수령 완료":u8"받기",440*s,top-62*s,160*s,48*s,ready,ready);}
 }
 if(robin.journeyChallenge[0])button(6,u8"도전 포기",24*s,r.top-600*s,164*s,52*s);
 button(5,u8"다음 목표",220*s,r.top-600*s,240*s,52*s);
 if(!notice.empty())text(notice,24*s,r.top-552*s,592*s,42*s,PixelTextStyle::Small);
 return true;
}
bool GrowthJourneyTouch(int phase,int id,float x,float y){
 using namespace JourneyUi;
 if(!open)return false;
 if(SharedRewardOpen())return false;
 if(phase==0){for(const auto& r:targets)if(r.has(x,y)){if(inRun&&!paused&&!run.status&&run.mode==2&&r.cmd>=60&&r.cmd<=62){held[id]=r.cmd;return true;}pointer=id;pressed=r.cmd;downX=x;downY=y;moved=false;break;}return true;}
 if(held.count(id)){if(phase==2||phase==3)held.erase(id);else if(phase==1){bool inside=false;for(const auto& r:targets)if(r.cmd==held[id]&&r.has(x,y))inside=true;if(!inside)held.erase(id);}return true;}
 if(id==pointer){moved|=std::abs(x-downX)>12*DX/640.f||std::abs(y-downY)>12*DX/640.f;if(phase==2||phase==3){int cmd=pressed;bool hit=false;for(auto r:targets)if(r.cmd==cmd&&r.has(x,y))hit=true;pointer=pressed=-1;if(phase==2&&!moved&&hit)act(cmd);}}
 return true;
}
bool GrowthJourneyBack(){if(!JourneyUi::open)return false;JourneyUi::act(1);return true;}
bool GrowthJourneyKeyboard(int code,bool down){
 using namespace JourneyUi;using Key=cocos2d::EventKeyboard::KeyCode;
 if(!open)return false;
 if(code==(int)Key::KEY_ESCAPE){if(down)GrowthJourneyBack();return true;}
 if(!inRun||paused||run.status||run.mode!=2)return false;
 const int command=code==(int)Key::KEY_LEFT_ARROW||code==(int)Key::KEY_A?60:code==(int)Key::KEY_RIGHT_ARROW||code==(int)Key::KEY_D?62:code==(int)Key::KEY_SPACE||code==(int)Key::KEY_UP_ARROW||code==(int)Key::KEY_W?61:-1;
 if(command<0)return false;const int id=-1000-code;if(down)held[id]=command;else held.erase(id);return true;
}
void GrowthJourneySuspend(){if(JourneyUi::inRun){JourneyUi::paused=true;JourneyUi::held.clear();JourneyUi::checkpoint();}}
bool GrowthJourneyCombatRunning(){return JourneyUi::open&&JourneyUi::inRun;}

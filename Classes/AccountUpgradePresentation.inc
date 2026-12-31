#include "AccountUpgradeStars.h"
#include "ResourceHeaderLayout.h"
#include "AccountLevelModel.h"
#include "AdaptiveLayout.h"
#include "CoreClass.h"
#include "SocialAuth.h"
#include "CastleTutorialModel.h"
#include "GrowthJourney.h"
#include "RailStoryModel.h"
#include <deque>
namespace AccountUpgradeFx {
struct UpgradeEvent {bool compact=false;int beforeLevel=0,afterLevel=0,stars=0;long long before=0,after=0,energy=0;float age=0,x=.5f,y=.45f;std::string title,detail;};
static std::deque<UpgradeEvent> queue;
static int finger=-1;static bool pressed=false;
constexpr int Confirm=1900001180;
static float ease(float t){t=std::max(0.f,std::min(1.f,t));return 1-(1-t)*(1-t)*(1-t);}
// Display-only timeline: fill each level, hold its full meter, then carry over.
constexpr float Flight=.62f,Fill=.72f,FullHold=.20f;
struct MeterFrame {int level;long long total;bool full=false;float glow=0;};
static float filledAt(const UpgradeEvent& e){return Flight+Fill*(e.afterLevel-e.beforeLevel+1)+FullHold*(e.afterLevel-e.beforeLevel);}
static float celebrationAt(const UpgradeEvent& e){return filledAt(e)+.18f;}
static MeterFrame meterFrame(const UpgradeEvent& e,float age){
 float t=age-Flight;long long start=e.before;
 for(int level=e.beforeLevel;level<=e.afterLevel;++level){
  const bool crossing=level<e.afterLevel;
  const long long end=crossing?AccountLevel::next(level):e.after;
  if(t<Fill){const float u=ease(t/Fill);return {level,start+(long long)((end-start)*u),false,t>0?std::sin(u*3.14159265f):0.f};}
  t-=Fill;
  if(crossing&&t<FullHold)return {level,end,true,std::sin(t/FullHold*3.14159265f)};
  if(!crossing)return {level,end,false,0};
  t-=FullHold;start=end;
 }
 return {e.afterLevel,e.after,false,0};
}
static bool visible(){return (drawHandle==MD_LOBBY||drawHandle==MD_GAMEMENU)&&!(RailStoryOverlayActive()&&RailStoryModel::intro(robin.railStory))&&!MergeRoulettePreparationOpen()&&!CastleConstructionPresentationActive()&&!SharedRewardOpen()&&!GrowthJourneyIsOpen()&&!SocialAuth::modal();}
}
bool AccountUpgradeActive(){return !AccountUpgradeFx::queue.empty()&&!AccountUpgradeFx::queue.front().compact&&AccountUpgradeFx::visible();}
void AccountUpgradeReset(){AccountUpgradeFx::queue.clear();AccountUpgradeFx::finger=-1;}
void AccountUpgradeAward(int kind,int rarity,int level,const char* title,const char* detail,float x,float y){
 AccountGrowthAward(AccountUpgrade::stars(kind,rarity,level),title,detail,x,y);
 if(kind==AccountUpgrade::Hero&&!AccountUpgradeFx::queue.empty())AccountUpgradeFx::queue.back().compact=true;
}
void AccountGrowthAward(int stars,const char* title,const char* detail,float x,float y){
 if(stars<=0)return;
 using namespace AccountUpgradeFx;UpgradeEvent e;e.beforeLevel=AccountLevel::bounded(robin.lv);e.before=AccountLevel::normalizedTotal(robin.lv,robin.exps);
 e.stars=stars;const auto energy=robin.heart;
 AccountLevelGain(e.stars,false);e.afterLevel=robin.lv;e.after=robin.exps;e.energy=robin.heart-energy;
 e.title=title?title:u8"업그레이드 완료";e.detail=detail?detail:"";
 e.x=x<0?.5f:x/std::max(1,(int)DX);e.y=y<0?.45f:y/std::max(1,(int)DY);
 if(!queue.empty()&&queue.back().age==0&&queue.back().title==e.title){auto& last=queue.back();last.after=e.after;last.afterLevel=e.afterLevel;last.stars+=e.stars;last.energy+=e.energy;}
 else queue.push_back(e); // Presentation only. Caller checkpoints stars with the upgrade.
}
bool AccountUpgradeTouch(int phase,int id,float x,float y){
 using namespace AccountUpgradeFx;if(queue.empty()||queue.front().compact||!visible())return false;
 const float s=DX/640.f;const int left=(int)(80*s),top=DY/2-(int)(125*s),width=(int)(480*s),height=(int)(64*s);
 const bool inside=x>=left&&x<left+width&&y<=top&&y>top-height;
 if(phase==0&&finger<0){finger=id;pressed=inside&&queue.front().age>=celebrationAt(queue.front())+.2f;}
 if((phase==2||phase==3)&&finger==id){const bool close=phase==2&&pressed&&inside;finger=-1;pressed=false;if(close){queue.pop_front();PlayMusic(M_UI_CONFIRM);}}
 return true;
}
void AccountUpgradeDraw(float delta){
 using namespace AccountUpgradeFx;if(!visible())return;
 // A tall settings modal owns its header; the idle meter must stay behind it.
 if(queue.empty())for(int i=0;i<popUpCnt;++i)
  if(popUp[i].type==POPUPTYPE_OPTION||popUp[i].type==POPUPTYPE_OPTION_LANGUAGE)return;
 const float s=DX/640.f;UpgradeEvent* event=queue.empty()?nullptr:&queue.front();
 if(event&&std::isfinite(delta)&&delta>0)event->age+=std::min(.1f,delta);
 const float age=event?event->age:10.f;
 long long total=robin.exps;int level=AccountLevel::bounded(robin.lv);
 const MeterFrame meter=event?meterFrame(*event,age):MeterFrame{level,total,false,0};
 if(event){total=meter.total;level=meter.level;}
 const bool maximum=level==AccountLevel::Max;
 const long long need=maximum?1:AccountLevel::next(level)-AccountLevel::floor(level),current=maximum?1:std::max(0LL,total-AccountLevel::floor(level));
 const int oldAlpha=m_lgrpAlpha;SetAlpha(32);SetColor(0);
 // Shared star meter keeps its existing profile entry and reward-flight destination.
 {AdaptiveUi::HeaderScope header;
 const int x=(int)(ResourceHeaderLayout::Cells[0].x*s),top=ResourceHeaderLayout::top(DX,DY),w=(int)(ResourceHeaderLayout::Cells[0].w*s),h=(int)(ResourceHeaderLayout::Height*s);
 if(!event)SetRectPoint(x,top,w,h,TOUCH_FUNC_POPUP_LVUPREWARD);
 char label[96];
 if(maximum)snprintf(label,sizeof(label),"MAX");
 else snprintf(label,sizeof(label),"%s",UiAction::Sizing::amount(current).c_str());
 BarUi::View meterBar;meterBar.x=x;meterBar.top=top;meterBar.w=w;meterBar.h=h;meterBar.frameHeight=(int)(ResourceHeaderLayout::FrameHeight*s);meterBar.text=label;meterBar.fontPixels=ResourceHeaderLayout::AmountPixels;meterBar.headerNumbers=true;meterBar.levelFontPixels=ResourceHeaderLayout::LevelPixels;meterBar.color=0xF6E6B8;
 meterBar.icon=ICON_STAR;meterBar.iconSize=(int)(ResourceHeaderLayout::StarSize*s);meterBar.iconInset=(int)(8*s);meterBar.iconPulse=event?1.f+.10f*meter.glow:1.f;meterBar.level=level+1;
 meterBar.fillColor=0xF4C542;meterBar.progress=(float)std::min(1.,current/(double)need);meterBar.full=meter.full;meterBar.shine=event&&age>=Flight&&age<filledAt(*event);
 meterBar.progressInset=(int)((ResourceHeaderLayout::BarX-ResourceHeaderLayout::Cells[0].x)*s);
 BarDraw(meterBar);
 }

 if(!event){SetAlpha(oldAlpha);return;}
 if(age<1.25f){
  const int count=std::min(10,std::max(3,event->stars/3));
  for(int i=0;i<count;++i){const float t=(age-i*.035f)/.65f;if(t<0||t>1)continue;const float u=ease(t);
   const float sx=event->x*DX+(i%3-1)*16*s,sy=event->y*DY+(i/3)*12*s;
   float tx=ResourceHeaderLayout::StarCenterX*s,ty=ResourceHeaderLayout::top(DX,DY)-ResourceHeaderLayout::StarCenterDrop*s;
   float destinationScale=1.f;
   if(AdaptiveUi::wideLobby()&&AdaptiveUi::state().uiScale==1){const float k=AdaptiveUi::headerUiScale();destinationScale=k;tx=AdaptiveUi::headerInfoOffset()+tx*k;ty=DY-(DY-ty)*k;}
   const float px=sx+(tx-sx)*u+std::sin(t*3.14159265f)*50*s,py=sy+(ty-sy)*u;
   // Start visibly large, expand during takeoff, then join the header star
   // at its actual displayed size and shared centre. Rewards/timing are unchanged.
   const float growth=.85f+.70f*ease(t/.30f)-.55f*ease((t-.45f)/.55f);
   const float size=ResourceHeaderLayout::StarSize*s*growth*(1+(destinationScale-1)*u);
   DrawIcon(ICON_STAR,px-size/2,py+size/2,size/(float)ITEMICONSIZE,COLOR_WHITE,false,false,true);
  }
  SetFontColor(0xF2D17C);char text[64];snprintf(text,sizeof(text),u8"성장 별 +%d",event->stars);CenterTextStrSolid(text,event->x*DX,event->y*DY-40*s,.75f*s);
 }
 if(event->compact&&age>=celebrationAt(*event)){queue.pop_front();SetFontColor(COLOR_WHITE);SetAlpha(oldAlpha);return;}
 if(!event->compact&&age>=celebrationAt(*event)){
  SetAlpha(18);MemRect(0,DY,DX,DY,0x000000);SetAlpha(32);
  const int left=(int)(48*s),top=DY/2+(int)(150*s),width=DX-(int)(96*s),height=(int)(360*s);
  MemRect(left,top,width,height,0x10252D);MemRectFrame(left,top,width,height,0x728A82);
  for(int i=0;i<14;++i){const float a=i*.4488f,r=(90+std::fmod((age-celebrationAt(*event))*55+i*11,70))*s;const int px=DX/2+(int)(std::cos(a)*r),py=top-(int)(60*s)+(int)(std::sin(a)*r*.25f);MemRect(px,py,3*s,3*s,i%2?0xE6C65B:0x7CCCB2);}
  SetFontColor(0xF2D17C);CenterTextStrSolid(event->title.c_str(),DX/2,top-24*s,UiTextSizeZoom(PixelTextStyle::Large)*s);
  SetFontColor(COLOR_WHITE);CenterTextStrSolid(event->detail.c_str(),DX/2,top-72*s,UiTextSizeZoom(PixelTextStyle::Medium)*s);
  char line[128];snprintf(line,sizeof(line),u8"성장 별 +%d",event->stars);CenterTextStrSolid(line,DX/2,top-112*s,UiTextSizeZoom(PixelTextStyle::Medium)*s);
  if(event->afterLevel>event->beforeLevel){
   snprintf(line,sizeof(line),u8"성주 레벨 UP!  Lv.%d → Lv.%d",event->beforeLevel+1,event->afterLevel+1);SetFontColor(0xF2D17C);CenterTextStrSolid(line,DX/2,top-156*s,UiTextSizeZoom(PixelTextStyle::Medium)*s);
   snprintf(line,sizeof(line),u8"레벨업 보상  번개 +%lld",event->energy);SetFontColor(COLOR_WHITE);CenterTextStrSolid(line,DX/2,top-197*s,UiTextSizeZoom(PixelTextStyle::Small)*s);
  }else{SetFontColor(0xA5BEB8);CenterTextStrSolid(u8"별이 모이면 성주 레벨이 올라갑니다",DX/2,top-173*s,UiTextSizeZoom(PixelTextStyle::Small)*s);}
  DrawUiButton((int)(80*s),DY/2-(int)(125*s),(int)(480*s),(int)(64*s),u8"확인",Confirm,false,age>=celebrationAt(*event)+.2f);
 }
 SetFontColor(COLOR_WHITE);SetAlpha(oldAlpha);
}
bool AccountUpgradeNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_ACCOUNT_UPGRADE_REVIEW"))return false;
 using namespace AccountUpgradeFx;
 static int scenario=0,phase=0,wait=0;static bool pending=false,done=false,flight=false,filled=false,full=false,filling=false;
 static long long expected=0,energy=0;static int expectedLevel=0;
 const auto trace=[&](const std::string& text){FILE* f=fopen((std::string(path)+"phases.log").c_str(),"a");if(f){fprintf(f,"%s\n",text.c_str());fclose(f);}};
 const auto capture=[&](const char* step){char name[100];snprintf(name,sizeof(name),"upgrade-%d-%s.png",scenario,step);pending=true;cocos2d::utils::captureScreen([](bool,const std::string&){pending=false;},std::string(path)+name);};
 if(pending||done)return true;
 if(getenv("CS_ACCOUNT_UPGRADE_COLD")){
  long long stars=0,gold=0,heart=0;int level=0;FILE* f=fopen((std::string(path)+"expected.txt").c_str(),"r");
  const bool read=f&&fscanf(f,"%d %lld %lld %lld",&level,&stars,&gold,&heart)==4;if(f)fclose(f);
  trace(read&&robin.lv==level&&robin.exps==stars&&robin.gold==gold&&robin.heart==heart&&!AccountUpgradeActive()?"PASS cold restart keeps stars, level and reward without replay":"FAIL cold upgrade checkpoint");
  trace("DONE account upgrade cold review");done=true;return true;
 }
 if(phase==0){
  if(scenario==0){
   UpgradeEvent probe;probe.beforeLevel=0;probe.before=98;probe.afterLevel=3;probe.after=AccountLevel::floor(3)+10;
   for(int i=0;i<3;++i){const auto frame=meterFrame(probe,Flight+Fill*(i+1)+FullHold*i+FullHold/2);
    if(!frame.full||frame.level!=i||frame.total!=AccountLevel::next(i)){trace("FAIL multi-level meter skips full boundary");done=true;return true;}}
   const auto end=meterFrame(probe,filledAt(probe)+1);
   if(end.level!=3||end.total!=probe.after){trace("FAIL multi-level carry-over");done=true;return true;}
   probe.beforeLevel=probe.afterLevel=AccountLevel::Max;probe.before=probe.after=AccountLevel::floor(AccountLevel::Max);
   if(meterFrame(probe,2).level!=AccountLevel::Max){trace("FAIL maximum meter");done=true;return true;}
   trace("PASS multi-level full holds, exact carry-over and maximum meter");
  }
  NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  robin.lv=0;robin.exps=scenario==6?20:AccountLevel::next(0)-2;robin.heart=100;robin.gold=1000000;robin.hammer=1000;
  bool ok=false;
  if(scenario==0){
   GetItem(ITEM_SWORD,1,0,0,1,false);int index=GetInvenIdx(ITEM_SWORD,0,0);
   if(index>=0){for(int i=0;i<2;++i){auto material=EquipmentEnhanceMaterial(&robin.inven[index],i);if(material.count)GetItem(material.type,1,material.detail,0,material.count,false);}
    touchFunc(TOUCH_FUNC_COLLECTIONS);PlayKey(PLAYER);systemKey=0;menuItem=index;menuDepth=1;
    ok=EnhanceEquipmentInventory(index);
   }
  }else if(scenario==1){
   robin.heroFragments[ROBIN]=102;robin.charData[ROBIN].exps=0;SetPlayerHero(ROBIN);
   touchFunc(TOUCH_FUNC_COLLECTIONS);PlayKey(PLAYER);systemKey=0;
   ok=UpgradeHeroFragments(ROBIN);
  }else if(scenario==5){
   for(int i=0;i<GetMaxInven();++i){robin.inven[i]={};robin.inven[i].type=EMPTY;}robin.count=0;
   for(int h=0;h<TOTALPLAYER;++h)for(int slot=0;slot<TOTALEQUIP;++slot){robin.charData[h].equip[slot]={};robin.charData[h].equip[slot].type=EMPTY;ao[h].equip[slot]=robin.charData[h].equip[slot];}
   ITEM base={};base.type=ITEM_SWORD;base.detail=0;base.lv=1;base.count=1;
   const int needed=EquipmentMergeRequired(&base);
   for(int i=0;i<needed;++i)GetItem(ITEM_SWORD,1,0,0,1,false);
   GetItem(ITEM_IRON,1,5,0,1000,false);GetItem(ITEM_IRON,1,6,0,1000,false);GetItem(ITEM_ESSENCE,1,18,0,1000,false);
   touchFunc(TOUCH_FUNC_COLLECTIONS);PlayKey(PLAYER);systemKey=0;
   ok=needed>0&&MergeItems(true)==1;
  }else{
   const int kind=scenario==2?1:scenario==3?2:3;
   ok=CastleConstructionReviewPrepare(kind,0,true);
   const auto before=robin.exps;ok=CastleConstructionCommit()&&robin.exps==before&&ok;
   CastleConstructionAcknowledge(); // Only acknowledge the prepared, already-paid receipt.
  }
  if(!ok||queue.size()!=1||robin.lv!=(scenario==6?0:1)||robin.exps<=(scenario==6?20:AccountLevel::floor(1))||robin.heart!=(scenario==6?100:105)){trace("FAIL committed upgrade stars or overflow level reward");done=true;return true;}
  expected=robin.exps;expectedLevel=robin.lv;energy=robin.heart;flight=filled=full=filling=false;wait=0;phase=1;
  trace("PASS real upgrade commits stars and level reward exactly once scenario="+std::to_string(scenario));
  return true;
 }
 if(phase==1){
  if(queue.empty()){trace("FAIL missing upgrade presentation");done=true;return true;}
  const float age=queue.front().age;
  if(!flight&&age>.35f&&age<.7f){flight=true;capture("flight");return true;}
  if(!filling&&age>=Flight+.25f&&age<Flight+Fill){filling=true;capture("filling");return true;}
  if(!full&&meterFrame(queue.front(),age).full){full=true;capture("full-meter");trace("PASS full meter visibly holds before level rollover");return true;}
  if(!filled&&age>=celebrationAt(queue.front())+.25f){filled=true;capture("celebration");return true;}
  if(age<celebrationAt(queue.front())+.4f||!filled)return true;
  if(queue.front().afterLevel>queue.front().beforeLevel&&!full){trace("FAIL skipped full meter before rollover");done=true;return true;}
  Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
  if(!core){trace("FAIL upgrade Core input");done=true;return true;}
  cocos2d::Touch input;const float s=DX/640.f;input.setTouchInfo(991,DX/2,DY-(DY/2-157*s));core->onTouchBegan(&input,nullptr);core->onTouchEnded(&input,nullptr);core->onTouchEnded(&input,nullptr);
  if(AccountUpgradeActive()||robin.exps!=expected||robin.lv!=expectedLevel||robin.heart!=energy){trace("FAIL upgrade confirmation repeated payout");done=true;return true;}
  trace("PASS Core confirmation and repeated release never grant again");phase=2;wait=0;return true;
 }
 if(phase==2&&++wait>=8){
  if(++scenario<7){phase=0;return true;}
  NetSuspend();FILE* f=fopen((std::string(path)+"expected.txt").c_str(),"w");if(f){fprintf(f,"%d %lld %lld %lld",(int)robin.lv,(long long)robin.exps,robin.gold,robin.heart);fclose(f);}
  trace("DONE account upgrade native review");done=true;
 }
 return true;
#else
 (void)path;return false;
#endif
}

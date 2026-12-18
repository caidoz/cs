#include "AccountUpgradeStars.h"
#include "ResourceHeaderLayout.h"
#include "AccountLevelModel.h"
#include "AdaptiveLayout.h"
#include "CoreClass.h"
#include "SocialAuth.h"
#include "CastleTutorialModel.h"
#include "GrowthJourney.h"
#include <deque>
namespace AccountUpgradeFx {
struct UpgradeEvent {int beforeLevel=0,afterLevel=0,stars=0;long long before=0,after=0,energy=0;float age=0,x=.5f,y=.45f;std::string title,detail;};
static std::deque<UpgradeEvent> queue;
static int finger=-1;static bool pressed=false;
constexpr int Confirm=1900001180;
static float ease(float t){t=std::max(0.f,std::min(1.f,t));return 1-(1-t)*(1-t)*(1-t);}
static bool visible(){return (drawHandle==MD_LOBBY||drawHandle==MD_GAMEMENU)&&!CastleConstructionPresentationActive()&&!SharedRewardOpen()&&!GrowthJourneyIsOpen()&&!SocialAuth::modal();}
}
bool AccountUpgradeActive(){return !AccountUpgradeFx::queue.empty()&&AccountUpgradeFx::visible();}
void AccountUpgradeReset(){AccountUpgradeFx::queue.clear();AccountUpgradeFx::finger=-1;}
void AccountUpgradeAward(int kind,int rarity,int level,const char* title,const char* detail,float x,float y){
 using namespace AccountUpgradeFx;UpgradeEvent e;e.beforeLevel=AccountLevel::bounded(robin.lv);e.before=AccountLevel::normalizedTotal(robin.lv,robin.exps);
 e.stars=AccountUpgrade::stars(kind,rarity,level);const auto energy=robin.heart;
 AccountLevelGain(e.stars,false);e.afterLevel=robin.lv;e.after=robin.exps;e.energy=robin.heart-energy;
 e.title=title?title:u8"업그레이드 완료";e.detail=detail?detail:"";
 e.x=x<0?.5f:x/std::max(1,(int)DX);e.y=y<0?.45f:y/std::max(1,(int)DY);
 if(!queue.empty()&&queue.back().age==0&&queue.back().title==e.title){auto& last=queue.back();last.after=e.after;last.afterLevel=e.afterLevel;last.stars+=e.stars;last.energy+=e.energy;}
 else queue.push_back(e); // Presentation only. Caller checkpoints stars with the upgrade.
}
bool AccountUpgradeTouch(int phase,int id,float x,float y){
 using namespace AccountUpgradeFx;if(queue.empty()||!visible())return false;
 const float s=DX/640.f;const int left=(int)(80*s),top=DY/2-(int)(125*s),width=(int)(480*s),height=(int)(64*s);
 const bool inside=x>=left&&x<left+width&&y<=top&&y>top-height;
 if(phase==0&&finger<0){finger=id;pressed=inside&&queue.front().age>=1.5f;}
 if((phase==2||phase==3)&&finger==id){const bool close=phase==2&&pressed&&inside;finger=-1;pressed=false;if(close){queue.pop_front();PlayMusic(M_UI_CONFIRM);}}
 return true;
}
void AccountUpgradeDraw(float delta){
 using namespace AccountUpgradeFx;if(!visible())return;
 const float s=DX/640.f;UpgradeEvent* event=queue.empty()?nullptr:&queue.front();
 if(event&&std::isfinite(delta)&&delta>0)event->age+=std::min(.1f,delta);
 const float age=event?event->age:10.f;
 long long total=robin.exps;int level=AccountLevel::bounded(robin.lv);
 if(event){total=event->before+(long long)((event->after-event->before)*ease((age-.62f)/.66f));level=AccountLevel::advance(event->beforeLevel,total);}
 const bool maximum=level==AccountLevel::Max;
 const long long need=maximum?1:AccountLevel::next(level)-AccountLevel::floor(level),current=maximum?1:std::max(0LL,total-AccountLevel::floor(level));
 const int oldAlpha=m_lgrpAlpha;SetAlpha(32);SetColor(0);
 // Shared star meter keeps its existing profile entry and reward-flight destination.
 {AdaptiveUi::HeaderScope header;
 const int x=(int)(12*s),top=DY-(int)(10*s),w=(int)(ResourceHeaderLayout::Cells[0].w*s),h=(int)(ResourceHeaderLayout::Height*s);
 MemRect(x+3*s,top-3*s,w-6*s,h-6*s,0x10252D);
 if(!event)SetRectPoint(x,top,w,h,TOUCH_FUNC_POPUP_LVUPREWARD);
 DrawIcon(ICON_STAR,(int)(ResourceHeaderLayout::StarX*s),top-(int)(ResourceHeaderLayout::StarDrop*s),ResourceHeaderLayout::StarSize*s/(float)ITEMICONSIZE,COLOR_WHITE,false,false,true);
 char label[96];snprintf(label,sizeof(label),"%d",level+1);
 DrawUiOutlinedText(label,(int)(17*s),top-(int)(15*s),(int)(38*s),(int)(26*s),24,0x333333);
 const int bx=(int)(ResourceHeaderLayout::BarX*s),by=top-(int)(ResourceHeaderLayout::BarDrop*s),bw=(int)(ResourceHeaderLayout::BarWidth*s),bh=(int)(ResourceHeaderLayout::BarHeight*s);
 MemRect(bx,by,bw,bh,0x493F24);MemRect(bx+2,by-2,(int)((bw-4)*std::min(1.,current/(double)need)),bh-4,0xFFD447);
 if(maximum)snprintf(label,sizeof(label),"MAX");
 else if(need<1000)snprintf(label,sizeof(label),"%lld/%lld",current,need);
 else snprintf(label,sizeof(label),"%s",UiAction::Sizing::amount(current).c_str());
 DrawUiOutlinedText(label,bx,by,bw,bh,24,0xFFFFFF);
 }

 if(!event){SetAlpha(oldAlpha);return;}
 if(age<1.25f){
  const int count=std::min(10,std::max(3,event->stars/3));
  for(int i=0;i<count;++i){const float t=(age-i*.035f)/.65f;if(t<0||t>1)continue;const float u=ease(t);
   const float sx=event->x*DX+(i%3-1)*16*s,sy=event->y*DY+(i/3)*12*s;
   float tx=ResourceHeaderLayout::StarCenterX*s,ty=DY-(ResourceHeaderLayout::Top+ResourceHeaderLayout::StarCenterDrop)*s;
   if(AdaptiveUi::wideLobby()&&AdaptiveUi::state().uiScale==1){const float k=AdaptiveUi::headerUiScale();tx=AdaptiveUi::headerInfoOffset()+tx*k;ty=DY-(DY-ty)*k;}
   const float px=sx+(tx-sx)*u+std::sin(t*3.14159265f)*50*s,py=sy+(ty-sy)*u;
   DrawIcon(ICON_STAR,px-ITEMICONSIZE*.25f*s,py+ITEMICONSIZE*.25f*s,.5f*s,COLOR_WHITE,false,false,true);
  }
  SetFontColor(0xF2D17C);char text[64];snprintf(text,sizeof(text),u8"성장 별 +%d",event->stars);CenterTextStrSolid(text,event->x*DX,event->y*DY-40*s,.75f*s);
 }
 if(age>=1.3f){
  SetAlpha(18);MemRect(0,DY,DX,DY,0x000000);SetAlpha(32);
  const int left=(int)(48*s),top=DY/2+(int)(150*s),width=DX-(int)(96*s),height=(int)(360*s);
  MemRect(left,top,width,height,0x10252D);MemRectFrame(left,top,width,height,0x728A82);
  for(int i=0;i<14;++i){const float a=i*.4488f,r=(90+std::fmod((age-1.3f)*55+i*11,70))*s;const int px=DX/2+(int)(std::cos(a)*r),py=top-(int)(60*s)+(int)(std::sin(a)*r*.25f);MemRect(px,py,3*s,3*s,i%2?0xE6C65B:0x7CCCB2);}
  SetFontColor(0xF2D17C);CenterTextStrSolid(event->title.c_str(),DX/2,top-24*s,UiTextSizeZoom(PixelTextStyle::Large)*s);
  SetFontColor(COLOR_WHITE);CenterTextStrSolid(event->detail.c_str(),DX/2,top-72*s,UiTextSizeZoom(PixelTextStyle::Medium)*s);
  char line[128];snprintf(line,sizeof(line),u8"성장 별 +%d",event->stars);CenterTextStrSolid(line,DX/2,top-112*s,UiTextSizeZoom(PixelTextStyle::Medium)*s);
  if(event->afterLevel>event->beforeLevel){
   snprintf(line,sizeof(line),u8"성주 레벨 UP!  Lv.%d → Lv.%d",event->beforeLevel+1,event->afterLevel+1);SetFontColor(0xF2D17C);CenterTextStrSolid(line,DX/2,top-156*s,UiTextSizeZoom(PixelTextStyle::Medium)*s);
   snprintf(line,sizeof(line),u8"레벨업 보상  번개 +%lld",event->energy);SetFontColor(COLOR_WHITE);CenterTextStrSolid(line,DX/2,top-197*s,UiTextSizeZoom(PixelTextStyle::Small)*s);
  }else{SetFontColor(0xA5BEB8);CenterTextStrSolid(u8"별이 모이면 성주 레벨이 올라갑니다",DX/2,top-173*s,UiTextSizeZoom(PixelTextStyle::Small)*s);}
  DrawUiButton((int)(80*s),DY/2-(int)(125*s),(int)(480*s),(int)(64*s),u8"확인",Confirm,false,age>=1.5f);
 }
 SetFontColor(COLOR_WHITE);SetAlpha(oldAlpha);
}
bool AccountUpgradeNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_ACCOUNT_UPGRADE_REVIEW"))return false;
 using namespace AccountUpgradeFx;
 static int scenario=0,phase=0,wait=0;static bool pending=false,done=false,flight=false,filled=false;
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
  NewGame();robin.railStory=18;robin.demoSeen[DEMO_TUTORIAL_END]=true;CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);
  robin.lv=0;robin.exps=98;robin.heart=100;robin.gold=1000000;robin.hammer=1000;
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
  if(!ok||queue.size()!=1||robin.lv!=1||robin.exps<=100||robin.heart!=105){trace("FAIL committed upgrade stars or overflow level reward");done=true;return true;}
  expected=robin.exps;expectedLevel=robin.lv;energy=robin.heart;flight=filled=false;wait=0;phase=1;
  trace("PASS real upgrade commits stars and level reward exactly once scenario="+std::to_string(scenario));
  return true;
 }
 if(phase==1){
  if(queue.empty()){trace("FAIL missing upgrade presentation");done=true;return true;}
  const float age=queue.front().age;
  if(!flight&&age>.35f&&age<.7f){flight=true;capture("flight");return true;}
  if(!filled&&age>=1.55f){filled=true;capture("celebration");return true;}
  if(age<1.7f||!filled)return true;
  Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
  if(!core){trace("FAIL upgrade Core input");done=true;return true;}
  cocos2d::Touch input;const float s=DX/640.f;input.setTouchInfo(991,DX/2,DY-(DY/2-157*s));core->onTouchBegan(&input,nullptr);core->onTouchEnded(&input,nullptr);core->onTouchEnded(&input,nullptr);
  if(AccountUpgradeActive()||robin.exps!=expected||robin.lv!=expectedLevel||robin.heart!=energy){trace("FAIL upgrade confirmation repeated payout");done=true;return true;}
  trace("PASS Core confirmation and repeated release never grant again");phase=2;wait=0;return true;
 }
 if(phase==2&&++wait>=8){
  if(++scenario<6){phase=0;return true;}
  NetSuspend();FILE* f=fopen((std::string(path)+"expected.txt").c_str(),"w");if(f){fprintf(f,"%d %lld %lld %lld",(int)robin.lv,(long long)robin.exps,robin.gold,robin.heart);fclose(f);}
  trace("DONE account upgrade native review");done=true;
 }
 return true;
#else
 (void)path;return false;
#endif
}

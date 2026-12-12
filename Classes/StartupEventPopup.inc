// Session announcements only. Opening or dismissing never grants a reward.
namespace StartupEventPopup {
struct Entry {const char* title;const char* body;int icon;int view;};
static const Entry entries[]={
 {u8"오늘의 출석",u8"출석 달력에서 오늘 받을 수 있는\n보상을 확인해 주세요.",0,7},
 {u8"매일 무료 보급",u8"무료 상자가 준비되어 있습니다.\n상점에서 보급품을 받아 주세요.",31,8},
 {u8"성장 여정",u8"모험을 이어가며 새로운 기능을 열고\n성장 목표와 보상을 확인해 보세요.",4,-1}
};
static bool prepared=false,visible=false;
static long long account=-1;
static std::vector<int> queue;
static int cursor=0,owner=-1,pressed=0;
static float downX=0,downY=0;
static bool moved=false;
constexpr int Next=1900000840,Details=1900000841;
bool safe(){return CastleCompletionScene::safe()&&!CastleCompletionScene::open()&&!HeroUnlockPresentation::open()&&!quitPromptOpen&&curMenu==MENU_PLAY&&!RailStoryActive();}
bool open(){return visible&&safe();}
void advance(){visible=false;owner=-1;pressed=0;++cursor;}
void draw(){
 if(account!=gNetUserId){account=gNetUserId;prepared=visible=false;queue.clear();cursor=0;owner=-1;}
 if(!safe()){visible=false;owner=-1;return;}
 // Other native reviews retain their authored input sequence.
 if(!getenv("CS_STARTUP_EVENTS_REVIEW")&&(getenv("CS_CASTLE_REVIEW_PATH")||getenv("CS_MERGE_REVIEW")))return;
 if(!prepared){prepared=true;for(int i=0;i<3;++i)if(entries[i].view<0||ProgressionHasClaimable(entries[i].view))queue.push_back(i);}
 if(cursor>=(int)queue.size())return;
 visible=true;ResetRectPoint();const int alpha=m_lgrpAlpha;const float s=DX/640.f;
 SetAlpha(15);MemRect(0,DY,DX,DY,0);SetAlpha(ALPHA_MAX);
 const auto p=RetroUi::Dialog(DX,DY);const auto close=RetroUi::Close(p,DX);
 DrawUiPopupFrame(p.x,p.top,p.w,p.h);const auto& e=entries[queue[cursor]];
 DrawUiPopupClose(close.x,close.top,close.w);
 DrawUiTextBox(u8"이벤트 안내",p.x+24*s,p.top-28*s,p.w-112*s,36*s,0xFFFFFF,UiTextSizeZoom(PixelTextStyle::Large));
 const int artSize=(int)(128*s);RetroLobbyArt::Draw(e.icon,{DX/2-artSize/2,p.top-(int)(90*s),artSize,artSize},false);
 DrawUiTextBox(e.title,p.x+24*s,p.top-242*s,p.w-48*s,40*s,0xFFFFFF,UiTextSizeZoom(PixelTextStyle::Large));
 DrawUiTextBox(e.body,p.x+24*s,p.top-296*s,p.w-48*s,96*s,0xFFFFFF,UiTextSizeZoom(PixelTextStyle::Medium));
 const int bottom=p.top-p.h;
 UiAction::Button details;details.text=u8"자세히 보기";details.command=Details;details.surface=UiAction::Secondary;
 DrawUiActionButton(p.x+24*s,bottom+148*s,p.w-48*s,48*s,details);
 UiAction::Button next;next.text=cursor+1<(int)queue.size()?u8"다음 안내":u8"모험 시작";next.command=Next;next.fill=0x56AC69;
 DrawUiActionButton(p.x+24*s,bottom+84*s,p.w-48*s,48*s,next);
 SetAlpha(alpha);
}
bool touch(int phase,int id,float x,float y){
 if(!open())return false;
 const auto close=RetroUi::Close(RetroUi::Dialog(DX,DY),DX);
 auto command=[&](){if(x>=close.x&&x<=close.x+close.w&&y<=close.top&&y>=close.top-close.h)return Next;return GetTouchFunc(x,y);};
 if(phase==0&&owner<0){owner=id;pressed=command();downX=x;downY=y;moved=false;}
 if(owner==id&&(std::abs(x-downX)>8||std::abs(y-downY)>8))moved=true;
 if(owner==id&&(phase==2||phase==3)){
  const int action=phase==2&&!moved&&pressed==command()?pressed:0;owner=-1;pressed=0;
  if(action==Next||action==Details){const int view=entries[queue[cursor]].view;advance();PlayMusic(M_UI_CONFIRM);
   if(action==Details){if(view<0)GrowthJourneyOpen();else {touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;ProgressionOpen(view);}}
  }
 }
 return true;
}
}
bool StartupEventNativeReview(const char* path){
#ifdef GAMEDEBUG
 if(!getenv("CS_STARTUP_EVENTS_REVIEW"))return false;
 static int phase=0,wait=0;static bool captured=false;
 auto trace=[&](bool pass,const char* msg){FILE* f=fopen((std::string(path)+"phases.log").c_str(),"a");if(f){fprintf(f,"%s %s\n",pass?"PASS":"FAIL",msg);fclose(f);}};
 if(phase==0){GotoLobby();robin.railStory=18;robin.heroUnlockSeen=6;CastleTutorialLoad(CastleTutorial::Done);while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);titleLobbyClock=-1;phase=1;return true;}
 if(++wait<25)return true;wait=0;
 if(phase==1){if(!StartupEventPopup::open())return true;
  trace(!StartupEventPopup::queue.empty(),"startup event queue opens on settled lobby");phase=2;
 }
 if(phase==2&&StartupEventPopup::open()){
  if(!captured){captured=true;cocos2d::utils::captureScreen([](bool,const std::string&){},std::string(path)+"startup-event.png");return true;}
  int cmd=StartupEventPopup::cursor==0?StartupEventPopup::Details:StartupEventPopup::Next;
  for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==cmd){const int before=StartupEventPopup::cursor;const auto gold=robin.gold;const float x=touchRect[i][0]+touchRect[i][2]/2,y=touchRect[i][1]-touchRect[i][3]/2;
   Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
   if(!core)return true;cocos2d::Touch touch;touch.setTouchInfo(91,x,DY-y);core->onTouchBegan(&touch,nullptr);core->onTouchEnded(&touch,nullptr);
   trace(StartupEventPopup::cursor==before+1&&robin.gold==gold,"startup event release advances exactly once without reward");break;}
  if(cmd==StartupEventPopup::Details&&StartupEventPopup::cursor==1){trace(ProgressionActiveView()==StartupEventPopup::entries[StartupEventPopup::queue[0]].view,"startup details opens actual event destination");while(popUpCnt)ClosePopUp();ProgressionOpen(-1);GotoLobby();}
  if(StartupEventPopup::cursor>=(int)StartupEventPopup::queue.size())phase=3;
 }else if(phase==3){MergeRouletteLobbyTimedEntry();trace(!StartupEventPopup::open()&&StartupEventPopup::cursor==(int)StartupEventPopup::queue.size(),"lobby return does not replay startup announcements");trace(true,"startup events complete");phase=4;}
 return true;
#else
 return false;
#endif
}

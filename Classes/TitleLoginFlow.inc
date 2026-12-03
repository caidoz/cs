// Title controls are separate from artwork and survive InitMenu during bootstrap.
namespace TitleLogin {
static bool requested=false;
static bool resetPending=false;
static int ticks=0;
static bool ready=false;
static float railProgress=0;
static int stageTicks=0;
static int lastStage=-1;
static std::chrono::steady_clock::time_point started;
static double elapsed=0;
static constexpr double TravelSeconds=3.0;
static void DrawRail(int x,int w){
 const int stage=ready?NET_LOGIN_FINISHED:NetLoginDisplayState();
 const char* labels[]={"서버에 연결하고 있습니다", "계정을 확인하고 있습니다", "모험 데이터를 불러오고 있습니다", "성으로 출발할 준비가 끝났습니다"};
 const int cy=24;
 SetFontColor(COLOR_WHITE);
 CenterTextStrSolid(stageTicks>480&&stage!=NET_LOGIN_FINISHED?"연결이 지연되고 있습니다. 잠시 기다려 주세요.":labels[stage],DX/2,110,.48f);
 // Solid pixel rails and sleepers, without a conventional percentage bar.
 for(int i=0;i<w;i+=16)MemRect(x+i,cy+1,4,13,0x46545D);
 MemRect(x,cy, w,2,0x91A3AA);
 MemRect(x,cy-8,w,2,0x647780);
 const int trainX=x+6+int((w-54)*railProgress);
 // Keep the engine about 44 logical pixels wide, anchored on the same rail.
 const auto EngineRect=[&](int px,int py,int rw,int rh,int color){
  MemRect(trainX+int((px-trainX)*.52f),cy+int((py-cy)*.52f),
   Max(1,int(rw*.52f)),Max(1,int(rh*.52f)),color);
 };
 const int ink=0xDBE6DC;
 const int cut=0x14212B;
 // A compact steam engine: cab, boiler, chimney and stepped cowcatcher.
 EngineRect(trainX,cy+54,30,5,ink);
 EngineRect(trainX+3,cy+49,24,30,ink);
 EngineRect(trainX+8,cy+44,14,14,cut);
 EngineRect(trainX+27,cy+39,40,19,ink);
 EngineRect(trainX+64,cy+35,8,13,ink);
 EngineRect(trainX+51,cy+53,10,16,ink);
 EngineRect(trainX+48,cy+57,16,5,ink);
 EngineRect(trainX+34,cy+45,10,6,ink);
 EngineRect(trainX,cy+22,76,5,ink);
 EngineRect(trainX+72,cy+19,7,4,ink);
 EngineRect(trainX+77,cy+15,6,4,ink);
 // Hollow stepped pixel rims with full rotating spokes and an offset coupling rod.
 const float angle=railProgress*(w-54)/4.2f+float(elapsed)*1.4f;
 for(int wheel=0;wheel<3;++wheel){
  const int wx=trainX+12+wheel*24,wy=cy+9;
  EngineRect(wx-8,wy+5,16,10,ink);
  EngineRect(wx-5,wy+8,10,16,ink);
  EngineRect(wx-5,wy+5,10,10,cut);
  for(int spoke=0;spoke<4;++spoke){const float a=angle+spoke*1.5707963f;
   for(int r=1;r<=6;++r)EngineRect(wx+int(cos(a)*r)-1,wy+int(sin(a)*r)+1,2,2,ink);}
  EngineRect(wx-2,wy+2,4,4,ink);
 }
 const int crankX=int(cos(angle)*4),crankY=int(sin(angle)*4);
 EngineRect(trainX+12+crankX,cy+10+crankY,48,2,ink);
 // A few square puffs drift back from the chimney.
 for(int i=0;i<3;++i){const int age=(int(elapsed*18)+i*13)%40;
  const int size=age<20?4:3;
  EngineRect(trainX+54-age/3,cy+62+age/3,size,size,ink);}
}
static void Button(int x,int y,int w,int h,const char* label,int command,bool enabled){
 UiButtonStyle style;style.fill=0x29483E;
 const float oldX=uiSceneMotionX;
 if(drawHandle==MD_TITLE&&titleLobbyClock<0){const int slot=command==TOUCH_FUNC_TITLE_LOGIN_GOOGLE?0:command==TOUCH_FUNC_TITLE_LOGIN_APPLE?1:2;uiSceneMotionX=DX*(1.f-TitleEntranceEase(.80f+slot*.13f,1.65f+slot*.13f));}
 DrawUiButton(x,y,w,h,label,command,false,enabled,style);uiSceneMotionX=oldX;
}
static void Draw(){
 ResetRectPoint();
 const int w=Min(DX-48,320),h=44,gap=10,x=(DX-w)/2;
 const int guestY=Max(86,Min(150,DY/9));
 if(resetPending){Button(x,guestY,w,h,"초기화 중",TOUCH_FUNC_TITLE_RESET_SAVE,false);return;}
 if(requested){
  DrawRail(32,DX-64);return;
 }
 int row=1;
#if CC_TARGET_PLATFORM != CC_PLATFORM_IOS
 Button(x,guestY+(h+gap)*row++,w,h,"Google 로그인",TOUCH_FUNC_TITLE_LOGIN_GOOGLE,NetLoginProviderAvailable(LOGIN_GOOGLE));
#endif
#if CC_TARGET_PLATFORM != CC_PLATFORM_ANDROID
 Button(x,guestY+(h+gap)*row++,w,h,"Apple 로그인",TOUCH_FUNC_TITLE_LOGIN_APPLE,NetLoginProviderAvailable(LOGIN_APPLE));
#endif
 Button(x,guestY,w,h,"게스트 로그인",TOUCH_FUNC_TITLE_LOGIN_GUEST,true);
#if !defined(CS_STEAM_PC)
 Button(DX-110,DY-14,96,36,"Reset",TOUCH_FUNC_TITLE_RESET_SAVE,true);
#endif
 if(titleEntranceClock<1.95f&&titleLobbyClock<0)ResetRectPoint();
}
}
bool TitleLoginBusy(){return drawHandle==MD_TITLE&&(TitleLogin::requested||TitleLogin::resetPending);}
void TitleLoginReset(){
 if(drawHandle!=MD_TITLE||TitleLoginBusy())return;
 if(NetBootstrapPoll()==NETRESULT_NONE)NetChooseLogin(LOGIN_GUEST);
 TitleLogin::resetPending=true;TitleLogin::ticks=0;touchDisable=false;
}
void TitleLoginStart(int provider){
 if(drawHandle!=MD_TITLE||TitleLoginBusy()||!NetLoginProviderAvailable(provider))return;
 if(NetBootstrapPoll()==NETRESULT_NONE && !NetChooseLogin(provider))return;
 TitleLogin::started=std::chrono::steady_clock::now();TitleLogin::elapsed=0;TitleLogin::requested=true;TitleLogin::ticks=0;TitleLogin::railProgress=0;TitleLogin::lastStage=-1;TitleLogin::stageTicks=0;curMenu=MENU_LOADING;touchDisable=false;PlayMusic(M_SELECT);
}
void TitleLoginStep(bool dataReady){
 TitleLogin::ready=dataReady;
 if(drawHandle!=MD_TITLE){TitleLogin::requested=false;TitleLogin::resetPending=false;TitleLogin::ticks=0;return;}
 if(TitleLogin::resetPending){
  if(!dataReady)return; // Finish loading first so an old save cannot overwrite reset.
  gCombatStatusTest=false;NewGame();GotoTitle();curMenu=MENU_LOGIN;
  TitleLogin::requested=false;TitleLogin::resetPending=false;TitleLogin::ticks=0;
  return;
 }
 if(!TitleLogin::requested)return;
 curMenu=MENU_LOADING;++TitleLogin::ticks;
 const double previousElapsed=TitleLogin::elapsed;
 TitleLogin::elapsed=std::chrono::duration<double>(std::chrono::steady_clock::now()-TitleLogin::started).count();
 const int stage=dataReady?NET_LOGIN_FINISHED:NetLoginDisplayState();
 if(stage!=TitleLogin::lastStage){TitleLogin::lastStage=stage;TitleLogin::stageTicks=0;}
 ++TitleLogin::stageTicks;
 const float targets[]={.12f,.38f,.70f,1.f};
 const float target=targets[stage];
 // Wall-clock pacing is independent of redraw rate and bootstrap stalls.
 const float advance=float(Min(.1,TitleLogin::elapsed-previousElapsed)/TitleLogin::TravelSeconds);
 TitleLogin::railProgress=Min(target,TitleLogin::railProgress+advance);
 if(dataReady && TitleLogin::elapsed>=TitleLogin::TravelSeconds && TitleLogin::railProgress>=1.f){
  NetRememberGuestLogin();TitleLogin::requested=false;TitleLogin::ticks=0;
  BeginTitleLobbyMotion();GotoLobby();
 }
}

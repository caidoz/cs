#include "UiViewportSizing.h"
// Title controls are separate from artwork and survive InitMenu during bootstrap.
namespace TitleLogin {
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
static constexpr bool AppleFirst=false;
#else
static constexpr bool AppleFirst=true;
#endif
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
static int process=0,resource=0;
static double processStarted=0;
static const int loginImages[]={PORTRAIT_NIGHT_IMG,PORTRAIT_CAMPFIRE_IMG,HYBRID_TITLE_LOGO_IMG,LOBBY_NAV_SHOP_IMG,LOBBY_NAV_EQUIP_IMG};
static const char* Status(){
 static const char* online[]={"Connecting to the server...","Checking your account...","Loading your castle...","Checking game resources...","Preparing images...","Preparing the lobby...","Ready to play"};
 if(NetLoginUsesLocalData()){
  if(process==0)return "Checking this device...";
  if(process==1)return "Checking your guest account...";
  if(process==2)return "Loading saved progress...";
 }
 return online[process];
}
static void DrawRail(int x,int w){
 const int cy=72+AdaptiveUi::portraitBottomInset(DX,DY);
 SetFontColor(COLOR_WHITE);
 const bool delayed=elapsed-processStarted>8.0&&process<6;
 FittedTextStrSolid(delayed?"This is taking longer than usual. Please wait.":Status(),DX/2,cy+92,DX-64,40,.48f,CENTER);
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
 if(drawHandle==MD_TITLE&&titleLobbyClock<0){const int first=AppleFirst?TOUCH_FUNC_TITLE_LOGIN_APPLE:TOUCH_FUNC_TITLE_LOGIN_GOOGLE;const int second=AppleFirst?TOUCH_FUNC_TITLE_LOGIN_GOOGLE:TOUCH_FUNC_TITLE_LOGIN_APPLE;const int slot=command==first?0:command==second?1:2;uiSceneMotionX=DX*(1.f-TitleEntranceEase(.80f+slot*.13f,1.65f+slot*.13f));}
 if(command==TOUCH_FUNC_TITLE_LOGIN_APPLE||command==TOUCH_FUNC_TITLE_LOGIN_GOOGLE||command==TOUCH_FUNC_TITLE_LOGIN_GUEST){
  UiAction::Button b;b.surface=UiAction::SignInProvider;b.text=label;b.command=command;b.enabled=enabled;
  if(command!=TOUCH_FUNC_TITLE_LOGIN_GUEST)b.primary.image=UiSignInProviderImage(command==TOUCH_FUNC_TITLE_LOGIN_APPLE);
  DrawUiActionButton(x,y,w,h,b);
 }else DrawUiButton(x,y,w,h,label,command,false,enabled,style);
 uiSceneMotionX=oldX;
}
static void Draw(){
 AdaptiveUi::TitleScope adaptiveTitle;
 GameLocalization::RawScope englishLogin;
 UnSectionClip(false);ResetRectPoint();
 // Remote bootstrap opens MENU_LOGIN before the legacy title-frame switch can
 // clear its initial input lock. Visible, settled login controls own that lock.
 if(drawHandle==MD_TITLE&&titleEntranceClock>=1.95f&&titleLobbyClock<0&&!requested&&!resetPending)touchDisable=false;
 const bool large=AdaptiveUi::enabled();const float uiScale=large?AdaptiveUi::lobbyUiScale():1.f;
 const auto& viewport=AdaptiveUi::state();
 const int safeTop=AdaptiveUi::portraitTopInset(DX,DY),safeBottom=AdaptiveUi::portraitBottomInset(DX,DY);
 const auto group=UiViewportSizing::title(DY-safeTop-safeBottom,viewport.layout.width*viewport.dpPerLogical,viewport.layout.height*viewport.dpPerLogical,viewport.dpPerLogical,large,uiScale);
 const int h=group.height,w=group.width,gap=group.gap,x=(DX-w)/2,guestY=safeBottom+std::max(group.bottom,40+h+gap+h);
 SetFontColor(COLOR_WHITE);
 FittedTextStrSolid("\u00a9 2026 BIG PIXEL. All rights reserved.",DX/2,safeBottom+28,DX-32,17,.50f,CENTER);
 if(!requested&&!resetPending){
  const char* labels[]={"Terms of Service","Privacy Policy"};
  const int commands[]={TOUCH_FUNC_TITLE_TERMS_SERVICE,TOUCH_FUNC_TITLE_TERMS_PRIVACY};
  for(int i=0;i<2;++i){UiAction::Button legal;legal.surface=UiAction::AuthenticationLink;legal.text=labels[i];legal.command=commands[i];
   DrawUiActionButton(x+i*w/2,safeBottom+40+h,w/2,h,legal);}
 }
 if(!requested&&!resetPending){
  UiAction::Button settings;settings.content=UiAction::IconText;settings.sizeRole=UiAction::HeaderToolSize;settings.command=TOUCH_FUNC_TITLE_OPTION;
  settings.primary.paint=DrawUiSettingsArtwork;
  const float settingsOffset=AdaptiveUi::state().uiOffsetX;AdaptiveUi::state().uiOffsetX=0;
  const int settingsEdge=56;
  const float settingsMotion=uiSceneMotionX;
  if(drawHandle==MD_TITLE&&titleLobbyClock<0)uiSceneMotionX=DX*(1.f-TitleEntranceEase(.45f,1.75f));
  DrawUiActionButton(DX-16-settingsEdge,DY-safeTop-16,settingsEdge,settingsEdge,settings);
  uiSceneMotionX=settingsMotion;
  AdaptiveUi::state().uiOffsetX=settingsOffset;
 }
 if(resetPending){Button(x,guestY,w,h,"Resetting...",TOUCH_FUNC_TITLE_RESET_SAVE,false);return;}
 if(requested){
  if(SocialAuth::busy()){
   SetFontColor(COLOR_WHITE);FittedTextStrSolid(SocialAuth::message.c_str(),DX/2,guestY+148,DX-64,60,.65f,CENTER);
   Button(x,guestY,w,h,"Cancel sign-in",1900000903,true);return;
  }
  DrawRail(32,DX-64);return;
 }
 Button(x,guestY+(h+gap)*(AppleFirst?1:2),w,h,"Sign in with Google",TOUCH_FUNC_TITLE_LOGIN_GOOGLE,NetLoginProviderAvailable(LOGIN_GOOGLE));
 Button(x,guestY+(h+gap)*(AppleFirst?2:1),w,h,"Sign in with Apple",TOUCH_FUNC_TITLE_LOGIN_APPLE,NetLoginProviderAvailable(LOGIN_APPLE));
 Button(x,guestY,w,h,"Continue as Guest",TOUCH_FUNC_TITLE_LOGIN_GUEST,true);
 if(!SocialAuth::message.empty()){SetFontColor(COLOR_WHITE);FittedTextStrSolid(SocialAuth::message.c_str(),DX/2,guestY+3*(h+gap)+30,DX-48,40,.48f,CENTER);}
#if defined(GAMEDEBUG) && !CS_STORE_RELEASE && !defined(CS_STEAM_PC)
 if(!getenv("CS_HIDE_DEBUG"))Button(DX-110,DY-safeTop-76,96,36,"Reset",TOUCH_FUNC_TITLE_RESET_SAVE,true);
#endif
 if(titleEntranceClock<1.95f&&titleLobbyClock<0)ResetRectPoint();
}
}
bool TitleLoginBusy(){return drawHandle==MD_TITLE&&(TitleLogin::requested||TitleLogin::resetPending);}
void TitleLoginReset(){
#if defined(GAMEDEBUG) && !CS_STORE_RELEASE
 if(drawHandle!=MD_TITLE||TitleLoginBusy())return;
 if(NetBootstrapPoll()==NETRESULT_NONE)NetChooseLogin(LOGIN_GUEST);
 TitleLogin::resetPending=true;TitleLogin::ticks=0;touchDisable=false;
#endif
}
void TitleLoginStart(int provider){
 if(drawHandle!=MD_TITLE||TitleLoginBusy()||!NetLoginProviderAvailable(provider))return;
 if((provider!=LOGIN_GUEST||NetBootstrapPoll()==NETRESULT_NONE)&&!NetChooseLogin(provider))return;
 TitleLogin::started=std::chrono::steady_clock::now();TitleLogin::elapsed=0;TitleLogin::process=0;TitleLogin::resource=0;TitleLogin::processStarted=0;TitleLogin::requested=true;TitleLogin::ticks=0;TitleLogin::railProgress=0;TitleLogin::lastStage=-1;TitleLogin::stageTicks=0;curMenu=MENU_LOADING;touchDisable=false;PlayMusic(M_SELECT);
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
 if(!SocialAuth::busy()&&!SocialAuth::message.empty()&&NetBootstrapPoll()==NETRESULT_NONE){TitleLogin::requested=false;curMenu=MENU_LOGIN;return;}
 curMenu=MENU_LOADING;++TitleLogin::ticks;
 const double previousElapsed=TitleLogin::elapsed;
 TitleLogin::elapsed=std::chrono::duration<double>(std::chrono::steady_clock::now()-TitleLogin::started).count();
 const int state=NetLoginDisplayState();
 bool complete=false;
 switch(TitleLogin::process){
 case 0:complete=dataReady||state>=NET_LOGIN_ACCOUNT;break;
 case 1:complete=dataReady||state>=NET_LOGIN_DATA;break;
 case 2:complete=dataReady;break;
 case 3:case 4:{
  const int extras=sizeof(TitleLogin::loginImages)/sizeof(TitleLogin::loginImages[0]);
  const int count=BUFFER_CARDFRAME_IMG+extras;
  // Verify all bootstrap resources in small batches; create any missing caches.
  for(int budget=0;budget<24&&TitleLogin::resource<count;++budget){
   const int slot=TitleLogin::resource;
   const int img=slot<BUFFER_CARDFRAME_IMG?slot:TitleLogin::loginImages[slot-BUFFER_CARDFRAME_IMG];
   if(!RuntimeImageAvailable(img)){++TitleLogin::resource;continue;}
   if(TitleLogin::process==3){if(!sprite[img])LoadImg(img);if(!sprite[img])break;}
   else {if(!texture[img])LoadTexture(img);if(!texture[img])break;}
   ++TitleLogin::resource;
  }
  complete=TitleLogin::resource>=count;break;
 }
 case 5:
  if(cmfLoaded[curHero]!=curHero)CmfRead(curHero,curHero);
  UpdateGameBgm();complete=dataReady;break;
 case 6:complete=dataReady;break;
 }
 if(complete&&TitleLogin::process<6&&TitleLogin::elapsed-TitleLogin::processStarted>=.4){
  ++TitleLogin::process;TitleLogin::resource=0;TitleLogin::processStarted=TitleLogin::elapsed;
  CCLOG("Title loading %d: %s",TitleLogin::process,TitleLogin::Status());
 }
 const float target=(TitleLogin::process+1)/7.f;
 // Wall-clock pacing is independent of redraw rate and bootstrap stalls.
 const float advance=float(Min(.1,TitleLogin::elapsed-previousElapsed)/TitleLogin::TravelSeconds);
 TitleLogin::railProgress=Min(target,TitleLogin::railProgress+advance);
 if(dataReady && TitleLogin::process==6 && TitleLogin::elapsed>=TitleLogin::TravelSeconds && TitleLogin::railProgress>=1.f){
  if(!SocialAuth::session)NetRememberGuestLogin();TitleLogin::requested=false;TitleLogin::ticks=0;
  BeginTitleLobbyMotion();GotoLobby();
 }
}

// Included once by Core.cpp. Window changes are committed between frames,
// never during a draw, a quote, or an input callback.
#include <map>
#include <chrono>
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
#include "platform/android/jni/JniHelper.h"
#endif
#if CC_TARGET_PLATFORM == CC_PLATFORM_IOS
float GetAdaptiveBackingScale();
#endif
void MergeRouletteAdaptiveBackdropDraw();
void MergeRouletteAdaptiveWorldTouch(int,int,float,float);
bool MergeRouletteAdaptiveWideLobby();
bool MergeRouletteAdaptiveMenuRequested();
bool MergeRouletteAdaptiveControlAt(float,float);
namespace AdaptiveUi {
bool wideLobby(){return enabled()&&!centeredMenu()&&MergeRouletteAdaptiveWideLobby()&&!JourneyUi::open&&!SocialAuth::modal()&&!Mailbox::modal()&&!NicknameUi::active();}
static float lastFrameW=0,lastFrameH=0;
static bool preferLeft=true,preferenceLoaded=false,pendingSwap=false;
struct Finger {float x,y;bool world=false,swap=false;};
static std::map<int,Finger> fingers;
static Core* inputCore=nullptr;
static bool cancelling=false;
static float foldCenter=0,foldWidth=0,horizontalCenter=0,horizontalWidth=0;
static bool platformDirty=false,lastMenuRequested=false,lastTabletopRequested=false,lastWideSiege=false;
static float density(){
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
 return std::max(.5f,cocos2d::JniHelper::callStaticFloatMethod("org/cocos2dx/cpp/AppActivity","getWindowDensity"));
#elif CC_TARGET_PLATFORM == CC_PLATFORM_IOS
 return std::max(1.f,::GetAdaptiveBackingScale());
#elif CC_TARGET_PLATFORM == CC_PLATFORM_WIN32
 // Explicit desktop device simulation supplies density separately from pixels.
 if(const char* value=std::getenv("CS_PREVIEW_DENSITY"))return std::max(.5f,std::min(4.f,(float)atof(value)));
 return 1.f;
#else
 return 1.f;
#endif
}
void configure(bool initial){
 auto* view=cocos2d::Director::getInstance()->getOpenGLView();if(!view)return;
 const auto frame=view->getFrameSize();
 if(frame.width<1||frame.height<1)return;
 float horizontal=horizontalCenter,horizontalGap=horizontalWidth;
#ifdef GAMEDEBUG
 if(const char* f=std::getenv("CS_ADAPTIVE_HORIZONTAL_FOLD"))horizontal=(float)atof(f);
#endif
 const bool menuRequested=drawHandle!=MD_LOGO&&(popUpCnt>0||JourneyUi::open||SocialAuth::modal()||Mailbox::modal()||NicknameUi::active()||SocialHubIsOpen()||AsyncSiegeIsOpen()||GameDetailOverlayOpen()||NetTermsPending()||MergeRouletteAdaptiveMenuRequested());
 const bool tabletopRequested=horizontal>0&&(drawHandle==MD_PLAY||drawHandle==MD_BOSSRAID)&&!menuRequested;
 const bool wideSiegeRequested=MergeRouletteAdaptiveWideSiege()&&!menuRequested&&!tabletopRequested;
 if(!initial&&frame.width==lastFrameW&&frame.height==lastFrameH&&!pendingSwap&&!platformDirty&&menuRequested==lastMenuRequested&&tabletopRequested==lastTabletopRequested&&wideSiegeRequested==lastWideSiege)return;
 lastWideSiege=wideSiegeRequested;
 lastTabletopRequested=tabletopRequested;
 lastMenuRequested=menuRequested;
 platformDirty=false;
 if(!preferenceLoaded){if(auto* prefs=cocos2d::UserDefault::getInstance())preferLeft=prefs->getBoolForKey("adaptive_controls_left_v2",true);preferenceLoaded=true;}
 // Cancel every held sequence through its existing owner, under the old layout.
 // Cancellation is never a release and cannot confirm a purchase or attack.
 if(inputCore&&!fingers.empty()){
  const auto held=fingers;cancelling=true;
  for(const auto& f:held){cocos2d::Touch t;t.setTouchInfo(f.first,f.second.x,state().layout.height-f.second.y);inputCore->onTouchCancelled(&t,nullptr);}
  cancelling=false;fingers.clear();
 }
 if(pendingSwap){preferLeft=!preferLeft;pendingSwap=false;if(auto* prefs=cocos2d::UserDefault::getInstance()){prefs->setBoolForKey("adaptive_controls_left_v2",preferLeft);prefs->flush();}}
 const float d=density();
 Layout next=calculate(frame.width/d,frame.height/d,state().layout.split,preferLeft,foldCenter,foldWidth);
#if CC_TARGET_PLATFORM == CC_PLATFORM_WIN32
 // Desktop window pixels are not device dp. Resizing a phone preview must
 // never silently enable the 1280px tablet canvas and halve every native actor.
 const char* previewMode=std::getenv("CS_PREVIEW_ADAPTIVE");
 const bool adaptivePreview=previewMode&&std::string(previewMode)=="1";
 if(!adaptivePreview||(std::getenv("CS_QA_SINGLE_VIEW")&&std::getenv("CS_QA_ACCOUNT_PATH"))){next=Layout();next.height=640*frame.height/frame.width;next.logicalHeight=(int)std::round(next.height);}
#endif
#if defined(CS_STEAM_PC)
 next=Layout();next.height=850;next.logicalHeight=850;
#endif
 if(wideSiegeRequested)next=siegeLayout(next,frame.height/frame.width,foldCenter,foldWidth);
 const float baseWidth=next.width;
 const float baseHeader=next.split?std::min((next.width-24)/640.f,std::max(1.45f,48.f/((frame.width/d)/next.width)/56.f)):1.f;
 if(horizontal>0&&(drawHandle==MD_PLAY||drawHandle==MD_BOSSRAID)&&!menuRequested)next=tabletopLayout(frame.width/d,frame.height/d,horizontal,horizontalGap);
 if(menuRequested)next=centeredMenuLayout(next,frame.width/d,frame.height/d);
 next.headerScale=baseHeader*next.width/baseWidth;
 const bool bufferSizeChanged=!gScreenBuffer||(int)state().layout.width!=(int)next.width||DY!=next.logicalHeight;
 state().layout=next;state().dpPerLogical=(frame.width/d)/next.width;state().ready=true;++state().revision;
 lastFrameW=frame.width;lastFrameH=frame.height;
 const auto previousDesign=view->getDesignResolutionSize();
 if(initial||previousDesign.width!=next.width||previousDesign.height!=next.height)view->setDesignResolutionSize(next.width,next.height,
#if defined(CS_STEAM_PC)
 ResolutionPolicy::SHOW_ALL
#else
 ResolutionPolicy::EXACT_FIT
#endif
 );
 DX=640;DY=next.logicalHeight;SCREENRATIO=UpDiv(DY*100*100/DX,100);REALDY=PLAYAREA_Y;STATUSWIN_Y=DY-REALDY;xOffset=(DX-PLAYAREA_X)/2;
 is_key_pressed=is_touchkey_pressed=is_key_released=false;is_press_finished=is_release_finished=true;isTouchKey=0;
 if(!initial){
  // Opening a portrait menu changes input/layout state, not the render-target
  // dimensions. Keep its GPU storage instead of destroying/reallocating it.
  if(bufferSizeChanged){
   if(gScreenBuffer){gScreenBuffer->removeFromParent();gScreenBuffer->release();gScreenBuffer=nullptr;}
   if(gScreenLayer){gScreenLayer->release();gScreenLayer=nullptr;}
   InitScreenBuffer();
  }
  SetScreenRatio();ResetRectPoint();
 }
 mustRefresh=true;
 CCLOG("Adaptive viewport %dx%d => %s %.0fx%.0f controls=%s",(int)frame.width,(int)frame.height,next.split?"split":"portrait",next.width,next.height,preferLeft?"left":"right");
}
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
extern "C" JNIEXPORT void JNICALL Java_org_cocos2dx_cpp_AppActivity_nativeSafeInsetsChanged(JNIEnv*,jclass){platformDirty=true;}
extern "C" JNIEXPORT void JNICALL Java_org_cocos2dx_cpp_AppActivity_nativeAdaptiveSurface(JNIEnv*,jclass,jint width,jint height,jfloat center,jfloat gap,jfloat horizontal,jfloat horizontalGap){
 auto* view=cocos2d::Director::getInstance()->getOpenGLView();if(!view||width<1||height<1)return;
 if(foldCenter!=center||foldWidth!=gap||horizontalCenter!=horizontal||horizontalWidth!=horizontalGap){foldCenter=center;foldWidth=gap;horizontalCenter=horizontal;horizontalWidth=horizontalGap;platformDirty=true;}
 view->setFrameSize(width,height);
}
#endif
void beginFrame(){
 state().siegeMode=MergeRouletteAdaptiveWideSiege;state().siegeEnemyTurn=MergeRouletteAdaptiveSiegeEnemyTurn;
 configure(false);
 static int lastStamp=0;static auto opened=std::chrono::steady_clock::now();
 state().popupOpen=lastMenuRequested;
 const int stamp=state().popupOpen?1+popUpCnt*100000+curMenu*100+(popUpCnt?popUp[popUpCnt-1].type:0)+ (GameDetailOverlayOpen()?10000000:0):0;
 const auto now=std::chrono::steady_clock::now();
 if(stamp&&stamp!=lastStamp)opened=now;
 lastStamp=stamp;
 const float t=std::min(1.f,std::chrono::duration<float>(now-opened).count()/.18f);
 state().popupScale=stamp?.12f+.88f*(1-std::pow(1-t,3.f)):1.f;
}
void visit(cocos2d::Node* node){
 if((!enabled()&&!popupAnimating()&&!panning()&&!movingControls())||state().bypass||gRenderTarget!=gScreenBuffer){node->visit();return;}
 const auto old=node->getPosition();const float sx=node->getScaleX(),sy=node->getScaleY();float x=old.x,y=old.y;point(x,y);
 node->setPosition(x,y);node->setScaleX(sx*scale());node->setScaleY(sy*scale());node->visit();node->setPosition(old);node->setScaleX(sx);node->setScaleY(sy);
}
void transformedVertex(float& x,float& y){if(gRenderTarget==gScreenBuffer)point(x,y);}
cocos2d::Vec2 controlPoint(cocos2d::Touch* touch){auto p=touch->getLocation();if(enabled()&&!wideLobby())p.x-=controlOrigin();return p;}
bool pointer(int phase,int id,float& x,float& y){
 if(popupAnimating()){if(phase>=2)fingers.erase(id);return true;}
 if(!enabled()){if(phase==0)fingers[id]={x,y,false,false};else if(phase>=2)fingers.erase(id);return false;}
 const auto& l=state().layout;
 if(wideSiege()){
  if(phase==0)fingers[id]={x,y,false,false};
  else {auto held=fingers.find(id);if(held!=fingers.end()){held->second.x=x;held->second.y=y;}}
  if(phase>=2)fingers.erase(id);
  const float origin=controlOrigin();
  return x<origin||x>=origin+640;
 }
 if(l.tabletop&&phase==0&&y>l.controlsHeight&&y<l.worldBottom)return true;
 if(phase==0)fingers[id]={x,y,!centeredMenu()&&x>=l.worldX&&x<l.worldX+l.worldWidth&&(!l.tabletop||y>=l.worldBottom),!centeredMenu()&&!l.tabletop&&switchContains(x,y)};
 if(phase==0&&MergeRouletteAdaptiveControlAt(x,y))fingers[id].world=false;
 if(phase==0&&wideLobby())fingers[id]={x,y,GetTouchFunc((int)x,(int)y)==0&&x>16+80*lobbyUiScale()&&x<l.width-16-80*lobbyUiScale()&&y>std::max(320.f,(float)lobbyActionTop()+40)&&y<l.height-150,false};
 auto found=fingers.find(id);if(found==fingers.end())return true;
 auto f=found->second;found->second.x=x;found->second.y=y;
 if(f.swap){if(phase==2&&!cancelling&&switchContains(x,y))pendingSwap=true;}
 else if(f.world){
  // Reconstruct the same world camera used for this frame.
  WorldScope camera(state().ground,(float)DY);
  const float wx=(x-(wideLobby()?0:l.worldX)-state().worldDx)/state().worldScale,wy=(y-state().worldDy)/state().worldScale;
  MergeRouletteAdaptiveWorldTouch(phase,id,wx,wy);
 }
 if(phase>=2)fingers.erase(id);
 if(l.tabletop&&!f.world)y=std::min(y,l.controlsHeight);
 return f.world||f.swap||(!centeredMenu()&&!wideLobby()&&(x<l.controlsX||x>=l.controlsX+640));
}
void drawBackdrop(){
 if(!enabled())return;
 {Bypass bypass;const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2;UnSectionClip(true);SetAlpha(32);MemRect(0,(int)state().layout.height,(int)state().layout.width,(int)state().layout.height,0x080F20);clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;}
 if(centeredMenu())return; // Each menu owns the frame that opens from centre.
 if(!wideLobby()&&drawHandle!=MD_PLAY&&drawHandle!=MD_BOSSRAID&&drawHandle!=MD_TITLE)MergeRouletteAdaptiveBackdropDraw();
}
void drawSwitch(){
 if(!enabled()||centeredMenu()||tabletop()||wideLobby()||wideSiege()||drawHandle==MD_LOGO)return;
 Bypass bypass;const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2;UnSectionClip(true);
 UiAction::Button button;button.surface=UiAction::Secondary;button.content=UiAction::Text;button.text=preferLeft?u8"조작부 →":u8"← 조작부";
 DrawUiActionButton((int)state().layout.worldX+16,(int)state().layout.height-16,160,switchHeight(),button);
 clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;
}
}

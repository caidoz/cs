#pragma once
#include <algorithm>
#include <cmath>
#include "PortraitSafeInsets.h"
namespace cocos2d {class Node;class Vec2;class Touch;}
bool MergeRouletteAdaptiveWideSiege();
bool MergeRouletteAdaptiveSiegeEnemyTurn();

// Presentation only. Combat, inventory ownership and economic clocks never
// depend on this model. All coordinates below are bottom-up game coordinates.
namespace AdaptiveUi {
constexpr float LobbyGroundFraction=.31f;
struct Layout {
 bool split=false,leftHand=false,centeredMenu=false,tabletop=false,horizontalFold=false;
 float width=640,height=850,controlsX=0,worldX=0,worldWidth=640,gap=0;
 float controlsHeight=0,worldBottom=0,worldHeight=0,headerScale=0;
 int logicalHeight=850,battleHeight=850;
};
inline Layout calculate(float widthDp,float heightDp,bool wasSplit,bool leftHand,float seamFraction=0,float seamWidthFraction=0){
 Layout l;l.leftHand=leftHand;
 const float threshold=wasSplit?576.f:600.f;
 l.split=widthDp>=threshold&&heightDp>=threshold;
 if(!l.split){l.height=640*heightDp/std::max(1.f,widthDp);l.logicalHeight=(int)std::round(l.height);return l;}
 // One half for the canonical 640px control canvas, one half for the world.
 // Keep this same split in ordinary menus and both large-screen orientations.
 const float fraction=.5f;
 l.width=640/fraction;l.height=l.width*heightDp/widthDp;l.logicalHeight=(int)std::round(l.height);
 l.gap=16;
 // A vertical separating fold is supplied as fractions of the current surface.
 if(seamFraction>0){
  l.gap=std::max(l.gap,l.width*seamWidthFraction+16);
  const float edge=l.width*seamFraction;
  const float available=std::min(edge-l.gap/2,l.width-edge-l.gap/2);
  if(available<l.width*.30f){l.split=false;l.width=640;l.height=640*heightDp/widthDp;l.logicalHeight=(int)std::round(l.height);return l;}
  const float fractionAvailable=leftHand?seamFraction-seamWidthFraction/2:1-seamFraction-seamWidthFraction/2;
  l.width=648/std::max(.1f,fractionAvailable);l.height=l.width*heightDp/widthDp;l.logicalHeight=(int)std::round(l.height);
  l.gap=std::max(16.f,l.width*seamWidthFraction+16);
  const float center=l.width*seamFraction;
  l.controlsX=leftHand?0:center+l.gap/2;l.worldX=leftHand?center+l.gap/2:0;
  l.worldWidth=leftHand?l.width-l.worldX:center-l.gap/2;
  return l;
 }
 l.worldWidth=l.width-640-l.gap;
 l.controlsX=leftHand?0:l.width-640;l.worldX=leftHand?640+l.gap:0;
 return l;
}
inline Layout siegeLayout(Layout l,float aspect,float seam=0,float seamWidth=0){
 if(!l.split||l.tabletop)return l;
 l.width=std::max(1280.f,l.width);
 if(seam>0)l.width=std::max(l.width,648.f/std::max(.1f,std::min(seam-seamWidth/2,1-seam-seamWidth/2)));
 l.height=l.width*aspect;l.logicalHeight=(int)std::round(l.height);
 l.controlsX=l.worldX=0;l.worldWidth=l.width;return l;
}
inline Layout centeredMenuLayout(Layout l,float widthDp,float heightDp){
 if(!l.split)return l;
 l.centeredMenu=true;l.battleHeight=l.logicalHeight;
 const float aspect=heightDp/std::max(1.f,widthDp);
 l.width=std::max(704.f,850.f/std::max(.1f,aspect));
 l.height=l.width*aspect;l.logicalHeight=(int)std::round(l.height);
 l.controlsX=(l.width-640)*.5f;l.worldX=0;l.worldWidth=l.width;l.gap=0;
 return l;
}
// Horizontal HALF_OPENED fold: the whole lower panel owns controls.
inline Layout tabletopLayout(float widthDp,float heightDp,float fold,float gapFraction){
 Layout l;l.height=640*heightDp/std::max(1.f,widthDp);l.logicalHeight=(int)std::round(l.height);l.battleHeight=l.logicalHeight;
 if(widthDp<280||heightDp<=widthDp||fold<.3f||fold>.7f)return l;
 l.split=true;l.tabletop=true;l.horizontalFold=true;l.gap=std::max(16.f,l.height*gapFraction+16);
 l.controlsHeight=l.height*(1-fold)-l.gap/2;l.worldBottom=l.controlsHeight+l.gap;l.worldHeight=l.height-l.worldBottom;
 return l;
}
struct State {
 bool fixedCombatActors=false;float worldPanY=0,controlPanY=0;
 bool (*siegeMode)()=nullptr;bool (*siegeEnemyTurn)()=nullptr;
 Layout layout;int worldDepth=0,backgroundDepth=0,bypass=0,headerDepth=0;bool heightFocused=false;float cameraLeft=0,cameraRight=640,cameraTop=0;float ground=336,worldScale=1,worldDy=0,worldDx=0,uiOffsetX=0,uiScale=1,uiAnchorX=0,uiAnchorY=0,dpPerLogical=1,popupScale=1;
 unsigned revision=0;bool ready=false,popupOpen=false;
};
inline State& state(){static State s;return s;}
inline bool enabled(){return state().layout.split;}
inline int portraitTopInset(int width,int height){return enabled()?0:PortraitSafeInsets::calculate(width,height).top;}
inline int portraitBottomInset(int width,int height){return enabled()?0:PortraitSafeInsets::calculate(width,height).bottom;}
inline bool centeredMenu(){return enabled()&&state().layout.centeredMenu;}
inline bool wideSiege(){return enabled()&&!centeredMenu()&&!state().layout.tabletop&&state().siegeMode&&state().siegeMode();}
inline float siegeSideX(bool enemy){return enemy?state().layout.width-640.f:0.f;}
inline float controlOrigin(){return wideSiege()?siegeSideX(state().siegeEnemyTurn&&state().siegeEnemyTurn()):state().layout.controlsX;}
inline bool splitControls(){return enabled()&&!centeredMenu();}
inline bool tabletop(){return enabled()&&state().layout.tabletop;}
inline bool uprightGrid(){return enabled()&&!tabletop()&&!wideSiege();}
inline bool popupAnimating(){return state().popupOpen&&!state().headerDepth&&state().popupScale<.999f;}
inline int menuWidth(){return centeredMenu()?(int)(state().layout.width*.90f):640;}
inline int menuLeft(){return (640-menuWidth())/2;}
inline int menuRight(){return menuLeft()+menuWidth();}
inline float minimumTouch(){return 48.f/std::max(.1f,state().dpPerLogical);}
inline int switchHeight(){return (int)std::ceil(std::max(48.f,minimumTouch()));}
inline bool switchContains(float x,float y){const auto& l=state().layout;return x>=l.worldX+16&&x<=l.worldX+176&&y<=l.height-16&&y>=l.height-16-switchHeight();}
inline float lobbyUiScale(){return enabled()?std::min(2.f,std::max(1.35f,minimumTouch()/64.f)):1.f;}
inline float headerUiScale(){return state().layout.headerScale>0?state().layout.headerScale:enabled()?std::min((state().layout.width-24)/640.f,std::max(1.45f,minimumTouch()/56.f)):1.f;}
inline float headerInfoOffset(){return enabled()?std::min(state().layout.width*.5f-260*headerUiScale(),state().layout.width-24-636*headerUiScale()):0.f;}
inline bool headerToolsStacked(){return false;}
inline float headerToolX(int slot){const float k=headerUiScale();const float right=state().layout.width-12-56*k;const float left=right-((slot==1&&!headerToolsStacked())?56*k+16:0);return (left-headerInfoOffset())/k;}
inline float headerToolDrop(int slot){return slot==1&&headerToolsStacked()?56+16/headerUiScale():0.f;}
inline int lobbyButtonHeight(int base){return (int)std::ceil(std::max(base*lobbyUiScale(),enabled()?minimumTouch():0.f));}
inline int lobbyNavTop(){return lobbyButtonHeight(74)+12;}
inline int lobbyActionTop(){return lobbyNavTop()+24+lobbyButtonHeight(64);}
inline int lobbyRegionTop(){return (int)(state().layout.height-(66*headerUiScale()+18));}
inline int lobbyRailTop(){const float k=headerUiScale();const float tools=130*k;return (int)(state().layout.height-std::max(100*k+32,tools+32));}
inline int lobbyEventSlots(){const float k=lobbyUiScale();const float available=lobbyRailTop()-3*(lobbyButtonHeight(110)+16)-24*k-32;return std::max(1,std::min(3,(int)(available/(108*k))));}
inline int lobbyRailBottom(){return lobbyRailTop()-(int)((24+108*lobbyEventSlots())*lobbyUiScale());}
inline int lobbyShortcutTop(int row){return lobbyRailBottom()-16-row*(lobbyButtonHeight(96)+16);}

bool wideLobby();
inline bool inWorld(){return state().worldDepth>0;}
inline bool inBackground(){return enabled()&&inWorld()&&state().backgroundDepth>0;}
inline int sceneLeft(){if(centeredMenu()&&!inWorld())return (int)std::floor(-state().layout.controlsX);return enabled()&&inWorld()&&!inBackground()&&!wideLobby()?(int)std::floor(-state().worldDx/state().worldScale):0;}
inline int sceneWidth(){if(centeredMenu()&&!inWorld())return (int)std::ceil(state().layout.width);return enabled()&&inWorld()?(int)std::ceil((wideLobby()||inBackground()?state().layout.width:state().layout.worldWidth)/std::max(.01f,state().worldScale)):640;}
inline bool panning(){return inWorld()&&std::abs(state().worldPanY)>.001f;}
inline bool movingControls(){return !inWorld()&&std::abs(state().controlPanY)>.001f;}
inline int sceneTop(int fallback){return enabled()&&inWorld()?(int)std::ceil((state().layout.height-state().worldDy-state().worldPanY)/state().worldScale):panning()?(int)std::ceil(fallback-state().worldPanY):fallback;}
inline int sceneBottom(int fallback){return enabled()&&inWorld()?(int)std::floor((-state().worldDy-state().worldPanY)/state().worldScale):panning()?(int)std::floor(fallback-state().worldPanY):fallback;}
inline void point(float& x,float& y){
 const auto& s=state();if(s.bypass)return;
 if(!s.layout.split&&!popupAnimating()){if(panning())y+=s.worldPanY;else if(movingControls())y+=s.controlPanY;return;}
 if(inWorld()){x=x*s.worldScale+(inBackground()?0:(wideLobby()||wideSiege()?0:s.layout.worldX)+s.worldDx);y=y*s.worldScale+s.worldDy+s.worldPanY;}
 else {x=s.uiAnchorX+(x-s.uiAnchorX)*s.uiScale+s.uiOffsetX+(wideLobby()?0:controlOrigin());y=s.uiAnchorY+(y-s.uiAnchorY)*s.uiScale+s.controlPanY;}
 if(!inWorld()&&popupAnimating()){x=s.layout.width/2+(x-s.layout.width/2)*s.popupScale;y=s.layout.height/2+(y-s.layout.height/2)*s.popupScale;}
}
inline float scale(){return (enabled()||popupAnimating())&&!state().bypass?(inWorld()?state().worldScale:state().uiScale*(popupAnimating()?state().popupScale:1.f)):1.f;}
struct WorldScope {
 float oldScale,oldDy,oldDx;
 WorldScope(float ground,float ceiling):oldScale(state().worldScale),oldDy(state().worldDy),oldDx(state().worldDx){
  auto& s=state();++s.worldDepth;
  if(enabled()&&s.worldDepth==1){
   s.ground=ground;s.worldScale=std::min(s.layout.worldWidth/std::max(300.f,s.cameraRight-s.cameraLeft),(s.layout.height*.72f-64)/std::max(300.f,(s.cameraTop>ground?s.cameraTop:ceiling)-ground));
   s.worldDx=(s.layout.worldWidth-(s.cameraRight-s.cameraLeft)*s.worldScale)/2-s.cameraLeft*s.worldScale;
   if(s.heightFocused&&!wideLobby()){
    s.worldScale=(s.layout.height*.72f-16)/std::max(300.f,s.cameraTop-ground);
    // The castle recedes behind the foreground actors. Fit the roof vertically;
    // keep the enemy visible on the right rather than shrinking the whole world.
    s.worldDx=s.layout.worldWidth-16-s.cameraRight*s.worldScale;
   }

   s.worldDy=s.layout.height*.28f-ground*s.worldScale;
   if(s.layout.tabletop){
    const float lower=std::min(144.f,s.layout.worldHeight*.25f);
    s.worldScale=std::min(s.layout.worldWidth/std::max(300.f,s.cameraRight-s.cameraLeft),std::max(80.f,s.layout.worldHeight-lower-96)/std::max(300.f,(s.cameraTop>ground?s.cameraTop:ceiling)-ground));
    s.worldDx=(s.layout.worldWidth-(s.cameraRight-s.cameraLeft)*s.worldScale)/2-s.cameraLeft*s.worldScale;
    s.worldDy=s.layout.worldBottom+lower-ground*s.worldScale;
   }
   if(wideLobby()){s.worldScale=1;s.worldDx=0;s.worldDy=s.layout.height*LobbyGroundFraction-ground;}
   if(s.fixedCombatActors){s.worldScale=1;s.worldDx=(s.layout.worldWidth-640.f)/2;
    s.worldDy=(s.layout.tabletop?s.layout.worldBottom+std::min(144.f,s.layout.worldHeight*.25f):s.layout.height*.28f)-ground;}
   if(wideSiege()){s.worldScale=1;s.worldDx=(s.layout.width-640.f)/2;s.worldDy=0;}
  }
 }
 ~WorldScope(){auto& s=state();--s.worldDepth;s.worldScale=oldScale;s.worldDy=oldDy;s.worldDx=oldDx;}
};
struct PanScope {float old;PanScope(float y):old(state().worldPanY){state().worldPanY=y;}~PanScope(){state().worldPanY=old;}};
struct ControlPanScope {float old;ControlPanScope(float y):old(state().controlPanY){state().controlPanY=y;}~ControlPanScope(){state().controlPanY=old;}};
struct PreviewScope {
 float oldScale,oldDy,oldDx;bool active;
 PreviewScope(float x,float top,float width,float height):oldScale(state().worldScale),oldDy(state().worldDy),oldDx(state().worldDx),active(enabled()){
  if(!active)return;auto& s=state();++s.worldDepth;
  s.worldScale=std::min(s.layout.worldWidth/width,(s.layout.height-80)/height);
  s.worldDx=(s.layout.worldWidth-width*s.worldScale)/2-x*s.worldScale;
  s.worldDy=(s.layout.height+height*s.worldScale)/2-top*s.worldScale;
 }
 ~PreviewScope(){if(!active)return;auto& s=state();--s.worldDepth;s.worldScale=oldScale;s.worldDy=oldDy;s.worldDx=oldDx;}
};
struct Bypass {Bypass(){++state().bypass;}~Bypass(){--state().bypass;}};
struct ControlScope {int depth;ControlScope():depth(state().worldDepth){state().worldDepth=0;}~ControlScope(){state().worldDepth=depth;}};
struct SiegeSideScope {
 float old;
 SiegeSideScope(bool enemy):old(state().uiOffsetX){state().uiOffsetX+=siegeSideX(enemy)-controlOrigin();}
 ~SiegeSideScope(){state().uiOffsetX=old;}
};
struct BackgroundScope {BackgroundScope(){++state().backgroundDepth;}~BackgroundScope(){--state().backgroundDepth;}};
struct HeaderScope {
 float offset,zoom,x,y;
 HeaderScope():offset(state().uiOffsetX),zoom(state().uiScale),x(state().uiAnchorX),y(state().uiAnchorY){++state().headerDepth;if(enabled()){state().uiOffsetX=headerInfoOffset()-(wideLobby()?0:controlOrigin());state().uiScale=headerUiScale();state().uiAnchorX=0;state().uiAnchorY=state().layout.height;}}
 ~HeaderScope(){state().uiOffsetX=offset;state().uiScale=zoom;state().uiAnchorX=x;state().uiAnchorY=y;--state().headerDepth;}
};
struct TitleScope {float old;TitleScope():old(state().uiOffsetX){if(wideLobby())state().uiOffsetX=(state().layout.width-640)/2;}~TitleScope(){state().uiOffsetX=old;}};
// Runtime functions are implemented once in Core.cpp.
void configure(bool initial=false);
void beginFrame();
void drawBackdrop();
void drawSwitch();
bool pointer(int phase,int id,float& x,float& y);
cocos2d::Vec2 controlPoint(cocos2d::Touch* touch);
void visit(cocos2d::Node* node);
void transformedVertex(float& x,float& y);
}

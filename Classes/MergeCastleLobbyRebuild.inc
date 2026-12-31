int castleRoomLevel(int c,int room);
// Facilities remain independently upgradeable behind the chassis' alpha holes.
#include "MergeCastleOriginal.inc"
#include "MergeCastleMist.inc"
float battleRailLift(){
 const float s=DX/640.f;
 const int c=siegeHullStage>=0?siegeHullStage:std::max(0,std::min(9,run.stage));
 const auto& wheels=MistCastle::wheelAnchors[c];
 const int contact=std::max(wheels[0][1]+wheels[0][2],wheels[1][1]+wheels[1][2]);
 const bool lobby=drawHandle==MD_LOBBY&&!active&&!nativeTitleIsolate;
 const int ground=lobby?PortraitGame::lobby(DX,DY).ground:PortraitGame::battle(DX,DY).ground;
 return ground-(1445-contact)*castleDisplayScale(c)-34*s;
}
float entryElapsed=-1.f;
constexpr float StartEventDuration=3.2f;
float startEventElapsed=-1.f;
bool startEventActive(){return startEventElapsed>=0.f&&startEventElapsed<StartEventDuration;}
unsigned panicSeed=0;
int drawnFrontCover=-1;
Box drawnFrontCoverBounds={0,0,0,0};
Box drawnFrontInnerBounds={0,0,0,0};
float castleWheelTravel=0.f;
float titleCastleWheelTravel=0.f;
float castleWheelAngle(float radius){return std::fmod(castleWheelTravel/std::max(1.f,radius)*57.2957795f,360.f);}
float drawnWheelContact[2]={};
void drawPortraitWheel(int c,int x,int baseline,float z,float angle,int side=0){
 const int img=PORTRAIT_WHEEL_FIRST_IMG+c;if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto& crop=PortraitCastleArt::WheelCrops[c];
 const float diameter=PortraitCastleArt::WheelSize(c)*z;
 const int center=(int)std::round(baseline-diameter*.08f);
 if(review&&std::getenv("CS_WHEEL_CONTACT_REVIEW"))angle=0;
 RotateImage(crop.w,crop.h,crop.x,crop.y,x,center,false,angle,0,0,diameter/crop.h,cocos2d::Vec2(.5f,.5f),sprite[img],img);
 // Register the opaque rim, rather than the padded texture, to one diameter.
 renderSprite[getSpriteIdx]->setScaleX(diameter/crop.w);
 drawnWheelContact[side]=renderSprite[getSpriteIdx]->getBoundingBox().getMinY();
}
void drawPortraitFarWheels(int c,const Box& hull,float z,float travel,bool mirror=false,bool rollLeft=false,int tint=0xABB3C0){
 const int img=PORTRAIT_WHEEL_FIRST_IMG+c;if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 // drawPortraitWheel registers the opaque rim to WheelSize, excluding padding.
 const float angle=(mirror||rollLeft?-1.f:1.f)*std::fmod(std::max(0.f,travel)/std::max(1.f,PortraitCastleArt::WheelSize(c)*z*.5f)*57.2957795f,360.f);
 const int previous=baseColor;SetColor(tint);
 const float depth=PortraitCastleArt::Sizes[c].w/256.f;
 const int count=PortraitCastleArt::WheelCount(c);
 for(int i=0;i<count;++i){const float at=PortraitCastleArt::WheelAt(c,i);
  const int x=hull.x+(int)(hull.w*(mirror?1.f-at:at))+(int)((mirror?-1.f:1.f)*StarterCastleRig::FarWheelDx*depth*z);
  const int baseline=hull.y-hull.h+(int)(StarterCastleRig::FarWheelDy*depth*z);
  drawPortraitWheel(c,x,baseline,z,angle,1);
 }
 SetColor(previous);
}
bool entering(){return entryElapsed>=0&&entryElapsed<MergeCastleTransition::Duration;}
void drawWorld(const Layout& l,bool combat);
int castleRoomLevel(int c,int room){
 const int preview=LobbyCastleDebugFacilityLevel(c,room);
 return std::min(5,preview>=0?preview:(int)robin.castleProgress.rooms[c][room]);
}
//---- 대포가 놓인 자리 ----
//
//데크에 서는 사람들이 이 앞(오른쪽)에 선다. 그리는 쪽과 세우는 쪽이
//같은 상자를 봐야 사람이 포신에 겹치지 않는다.
bool portraitLobbyWorld(){return !active&&!nativeTitleIsolate&&!siegeActive;}
bool portraitAssembledSample(){return review&&run.stage==0&&std::getenv("CS_PORTRAIT_SAMPLE_ASSEMBLED")&&std::getenv("CS_PORTRAIT_SAMPLE_ASSETS");}
float portraitCannonFootX(int c){
 if(review&&c==0&&std::getenv("CS_PORTRAIT_SAMPLE_ASSETS"))
  if(const char* foot=std::getenv("CS_PORTRAIT_SAMPLE_FOOT_X"))return (float)std::atof(foot);
 return CastleTurrets::Of(c).foot;
}
int portraitHullImage(int c){
 const bool forced=(LobbyCastleDebugActive()&&LobbyCastleDebugInterior())||campAllCrewPreview()||(review&&std::getenv("CS_PORTRAIT_INTERIOR"));
 return portraitLobbyWorld()&&!titleCampOnly&&popUpCnt==0&&(forced||starterInteriorReveal>=.999f)?PORTRAIT_INTERIOR_FIRST_IMG+c:PORTRAIT_CASTLE_FIRST_IMG+c;
}
PortraitCastleArt::Size portraitHullSize(int c){
 if(review&&c==0&&std::getenv("CS_PORTRAIT_SAMPLE_ASSETS")){
  const int img=PORTRAIT_CASTLE_FIRST_IMG;if(!sprite[img])LoadImg(img);
  if(sprite[img]){const auto s=sprite[img]->getTexture()->getContentSizeInPixels();return {(int)s.width,(int)s.height};}
 }
 return PortraitCastleArt::Sizes[c];
}
// The extra left hull is a render scope; gameplay keeps the right target hull.
bool siegeDrawingOwnCastle=false;
bool siegeOwnerSnapshotVerified=false;
bool portraitCastleMirrored(){return siegeActive&&!siegeDrawingOwnCastle;}
bool portraitTurretFiring(){return turretFire.running()&&(!siegeActive||portraitCastleMirrored()==Siege::swapped);}
float portraitCastleZoom(const Layout& l){
 if(raidCastleView)return raidCastleZoom;
 const float battleZoom=PortraitGame::battleCastleScale(DX,PortraitCastleArt::BattleReferenceAssemblyHeight);
 if(!portraitLobbyWorld())return battleZoom;
 // Width fixes world scale. Aspect ratio changes the viewport, never hull size.
 const float base=(1.21f*.95f*.97f)*(DX-32*l.scale)/(PortraitCastleArt::MaxAssemblyRatio*PortraitCastleArt::Sizes[18].w);
 const float moving=lobbyWorldTravel(run.stage);return base*(1-moving)+battleZoom*moving;
}
float portraitRailGauge(float worldZoom){
 const int c=std::max(0,std::min(18,siegeHullStage>=0?siegeHullStage:run.stage));
 return StarterCastleRig::FarWheelDy*(PortraitCastleArt::Sizes[c].w/256.f)*(worldZoom>0?worldZoom:portraitCastleZoom(layout()));
}
Box portraitCastleBox(const Layout& l){
 if(raidCastleView)return raidCastleHull;
 const int c=std::max(0,std::min(18,siegeHullStage>=0?siegeHullStage:run.stage));
 const auto size=portraitHullSize(c);const float z=portraitCastleZoom(l);
 if(portraitAssembledSample())return {portraitLobbyWorld()?(int)(8*l.scale):DX/3-(int)(size.w*z),l.ground+(int)(size.h*z),(int)(size.w*z),(int)(size.h*z)};
 const float wheel=PortraitCastleArt::WheelSize(c)*z;
 const int gun=PORTRAIT_TURRET_FIRST_IMG+c;if(!sprite[gun])LoadImg(gun);
 //거리 눈금 전투에서는 눈금이 화면 오른쪽을 넓게 쓰도록 성이 더 왼쪽에 선다.
 const auto& entrance=CastleEntrance::Doors[c];
 int battleX=(fieldBattleView()?(int)(DX*.22f):DX/3)-(int)(size.w*z);
 if(!siegeActive)battleX=std::max(battleX,(int)(16*l.scale-size.w*z*entrance.x/entrance.sourceW));
 Box b={battleX,l.ground+(int)(wheel*.58f+size.h*z),(int)(size.w*z),(int)(size.h*z)};
 if(!siegeActive)b.y+=PortraitGame::battleRailOffset(DX,portraitRailGauge(z));
 if(portraitLobbyWorld()){
  const float gunWidth=c==0?StarterCastleRig::W*z:sprite[gun]?sprite[gun]->getTexture()->getContentSizeInPixels().width*z:100*z;
  const float left=std::min(0.f,b.w*.15f-wheel*.5f);
  const float right=std::max((float)b.w,b.w*PortraitCastleArt::FrontWheelAt(c)+gunWidth-portraitCannonFootX(c)*z);
  const float parked=((AdaptiveUi::wideLobby()?AdaptiveUi::state().layout.width:DX)-(right-left))*.5f-left;
  const float destination=supplyDeparture?supplyDepartureHull.x:battleX-(AdaptiveUi::enabled()?48*l.scale:0);
  b.x=(int)(parked*(1-lobbyWorldTravel(c))+destination*lobbyWorldTravel(c));
 }
 if(adaptiveCloseBattle())b.x-=(int)(48*l.scale);
 if(portraitCastleMirrored())b.x=DX-b.x-b.w;return b;
}
Box castleCannonBox(const Layout& l){
 const int c=std::max(0,std::min(18,siegeHullStage>=0?siegeHullStage:run.stage));
 const int img=PORTRAIT_TURRET_FIRST_IMG+c;if(!sprite[img])LoadImg(img);if(!sprite[img])return {0,0,0,0};
 const auto size=sprite[img]->getTexture()->getContentSizeInPixels();const Box hull=portraitCastleBox(l);
 const float z=portraitCastleZoom(l);const int w=(int)((c==0?StarterCastleRig::W:size.width)*z),h=(int)((c==0?StarterCastleRig::H:size.height)*z);
 const float at=PortraitCastleArt::FrontWheelAt(c);
 // Register the left mount once, then reflect its full bounds. Flooring both
 // axle fractions separately can move the mirrored muzzle by one pixel.
 const bool mirror=portraitCastleMirrored();
 const int leftHull=mirror?DX-hull.x-hull.w:hull.x;
 const int axle=leftHull+(int)(hull.w*at);
 const int foot=(int)(portraitCannonFootX(c)*z);
 const int bottom=hull.y-hull.h+(int)(PortraitCastleArt::CannonBaseFromFloor(c)*z);
 const int left=axle-foot;
 return {mirror?DX-left-w:left,bottom+h,w,h};
}

// Draw only the articulated turret; the mounting strip and castle stay fixed.
void turretPart(int img,int sx,int sy,int sw,int sh,const Box& b,float angle=0,float ax=.5f,float ay=.5f,bool flip=false,int color=0xFFFFFF,bool animatedBeam=false,float rapidAngle=-1){
 if(!sprite[img])LoadImg(img);if(!sprite[img]||sw<=0||sh<=0)return;
 if(img>=ITEM_SERIES_FIRST_IMG&&img<=ITEM_SERIES_LAST_IMG){sx+=ItemSeries::AtlasX(img-ITEM_SERIES_FIRST_IMG);sy+=ItemSeries::AtlasY(img-ITEM_SERIES_FIRST_IMG);}
 GetSpriteIndex(img);
 if(getSpriteIdx==totalRenderCnt){
  renderSprite[getSpriteIdx]=cocos2d::Sprite::createWithTexture(sprite[img]->getTexture());renderSprite[getSpriteIdx]->retain();renderSpriteIndex[getSpriteIdx]=getSpriteTexture;
  if(sameRenderSpriteCur[img]<3000)sameRenderSpriteArr[img][sameRenderSpriteCur[img]]=totalRenderCnt;
  ++sameRenderSpriteMax[img];++sameRenderSpriteCur[img];++totalRenderCnt;
 }
 auto* sp=renderSprite[getSpriteIdx];sp->setTexture(sprite[img]->getTexture());
 sp->setTextureRect(cocos2d::Rect(sx,sy,sw,sh));sp->setAnchorPoint({ax,ay});
 sp->setPosition({b.x+b.w*ax,b.y-b.h*(1-ay)});sp->setScale(std::min(b.w/(float)sw,b.h/(float)sh));
 if(animatedBeam){sp->setScaleX(b.w/(float)sw);sp->setScaleY(b.h/(float)sh);}
 sp->setRotation(angle);sp->setFlippedX(flip);sp->setFlippedY(false);sp->setColor(cocos2d::Color3B::WHITE);sp->setOpacity(m_lgrpAlpha*255/32);
 sp->setGLProgram(cocos2d::GLProgramCache::getInstance()->getGLProgram(cocos2d::GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP));
 sp->setColor(cocos2d::Color3B((color>>16)&255,(color>>8)&255,color&255));
 if(rapidAngle>=0)ApplyRapidBarrelEffect(sp,rapidAngle);
 AfterSpriting(sp);
}
float catapultAngle(int age,int release){
 return StarterCastleRig::angle(age,release);
}
void drawMountedPortraitGun(int img,const Box& b,const Box& hull,bool mirror,float recoil=0,float rapidAngle=-1){
 if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto dim=sprite[img]->getTexture()->getContentSizeInPixels();
 const int split=(int)(dim.height*.72f);const float z=std::min(b.w/dim.width,b.h/dim.height);
 // Draw the whole mount in front of the near deck; barrel recoil is independent.
 turretPart(img,0,split,(int)dim.width,(int)dim.height-split,
  {b.x,b.y-(int)(split*z),b.w,(int)((dim.height-split)*z)},0,.5f,.5f,mirror);
 Box barrel={b.x+(int)((mirror?1:-1)*recoil),b.y,b.w,(int)(split*z)};
 turretPart(img,0,0,(int)dim.width,split,barrel,0,.5f,.5f,mirror,0xFFFFFF,false,rapidAngle);
}
float raidLaserRecoil(int c,int age,float scale){
 if(!raidCastleView||c!=18||!portraitTurretFiring())return 0;
 const int t=age-turretFire.release;
 if(t<0||t>=54)return 0;
 return 24.f*scale*(t<6?t/6.f:std::exp(-(t-6)/14.f));
}
TurretAttack::Point cannonMuzzle(const Layout& l,int c,bool mirror,int age=-1,int barrel=-1){
 const Box b=castleCannonBox(l);
 if(c==0){
  const auto p=StarterCastleRig::cup(age);const float z=portraitCastleZoom(l);
  const float left=portraitCastleMirrored()?DX-b.x-b.w:b.x;
  const float x=left+p.x*z;
  return {mirror?DX-x:x,b.y-p.y*z};
 }
 const float left=portraitCastleMirrored()?DX-b.x-b.w:b.x;
 const auto port=CastleTurrets::Muzzle(c,barrel);
 float x=left+b.w*port.x,y=b.y-b.h*port.y;
 x-=raidLaserRecoil(c,age<0?turretFire.age:age,l.scale);
 if(TurretAttack::kind(c)==TurretAttack::Rapid){
  const int shot=std::max(0,barrel);
  const float a=Gatling::angle(age,turretFire.release,turretFire.launch(turretFire.count-1))+shot*1.04719755f;
  x=left+b.w*(167.f/184.f+14.5f/184.f*.67f*std::cos(a));
  y=b.y-b.h*(35.f/111.f+27.f/111.f*.67f*std::sin(a));
 }
 return {mirror?DX-x:x,y};
}
int drawnPortraitTurret=-1;
void drawCastleCannon(const Layout& l,int c,bool mirror){
 (void)c;const int stage=std::max(0,std::min(18,siegeHullStage>=0?siegeHullStage:run.stage));
 const int img=PORTRAIT_TURRET_FIRST_IMG+stage;if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 drawnPortraitTurret=img;
 const auto dim=sprite[img]->getTexture()->getContentSizeInPixels();const Box b=castleCannonBox(l);
 if(stage==0){
  using namespace StarterCastleRig;
  const bool firing=(active||raidCastleView)&&portraitTurretFiring()&&turretFire.castle==0;
  const int age=firing?turretFire.age:-1;const float z=portraitCastleZoom(l),angle=catapultAngle(age,turretFire.release);
  turretPart(img,0,0,StarterCastleRig::W,StarterCastleRig::H,b,0,.5f,.5f,mirror);
  turretPart(img,StarterCastleRig::W,0,StarterCastleRig::W,StarterCastleRig::H,b,mirror?-angle:angle,mirror?1.f-PivotX/(float)StarterCastleRig::W:PivotX/(float)StarterCastleRig::W,1.f-PivotY/(float)StarterCastleRig::H,mirror);
  // The loaded stone sits in front of the moving cup and lifting arm.
  const float loaded=loadAlpha(age,turretFire.release,turretFire.impact());
  if(loaded>0){const auto p=cannonMuzzle(l,0,mirror,age);const int alpha=m_lgrpAlpha;SetAlpha((int)(alpha*loaded));
   turretPart(img,RockX,RockY,RockW,RockH,{(int)(p.x-RockDrawW*z*.5f),(int)(p.y+RockDrawH*z*.5f),(int)(RockDrawW*z),(int)(RockDrawH*z)},mirror?-angle:angle);SetAlpha(alpha);}
  // The articulated carriage sits on the near deck plane and stays in front of its edge.
  return;
 }
 const float z=portraitCastleZoom(l);const Box hull=portraitCastleBox(l);
 const bool rapid=TurretAttack::kind(stage)==TurretAttack::Rapid&&((active&&run.attacking)||raidCastleView)&&portraitTurretFiring()&&turretFire.castle==stage;
 const float phase=rapid?Gatling::angle(turretFire.age,turretFire.release,turretFire.launch(turretFire.count-1)):-1;
 const auto kind=TurretAttack::kind(stage);
 const float kick=kind==TurretAttack::Rapid?2.5f:kind==TurretAttack::Mortar?11.f:kind==TurretAttack::Shell?8.f+stage*.15f:kind==TurretAttack::Missiles?3.f:kind==TurretAttack::Laser?2.f:4.f;
 const float recoil=raidCastleView&&stage==18?raidLaserRecoil(stage,turretFire.age,l.scale):portraitTurretFiring()?kick*l.scale*turretFire.recoil():0;
 drawMountedPortraitGun(img,b,hull,mirror,recoil,phase);

}

Box lobbyEntryArea(const Layout& l){const auto p=PortraitGame::lobby(DX,DY);const int w=(int)(360*l.scale);return {(DX-w)/2,p.startTop-(int)(10*l.scale),w,(int)(64*l.scale)};}
//출정 단추 둘. 이름은 단추 위(영역의 윗부분)에 두고, 이 네모는 누르는 단추 자리다.
int lobbyStartLift(const Layout& l){return AdaptiveUi::wideLobby()?AdaptiveUi::lobbyButtonHeight(64)/2:UiAction::Sizing::px(24,l.scale);}
Box lobbyStart(const Layout& l){
 if(AdaptiveUi::wideLobby()){const float k=AdaptiveUi::lobbyUiScale();const int w=(int)(264*k),rise=lobbyStartLift(l);return {((int)AdaptiveUi::state().layout.width-w)/2,AdaptiveUi::lobbyActionTop()+rise,w,AdaptiveUi::lobbyButtonHeight(64)+rise};}
 Box b=lobbyEntryArea(l);b.w=UiAction::Sizing::px(400.f*2/3,l.scale);b.x=(DX-b.w)/2;
 b.y=UiAction::Sizing::px(200,l.scale)+AdaptiveUi::portraitBottomInset(DX,DY);b.h=UiAction::Sizing::px(80,l.scale);return b;
}
Box lobbyUtilityBox(const Layout& l,int slot){if(AdaptiveUi::wideLobby()){const Box start=lobbyStart(l);const float k=AdaptiveUi::lobbyUiScale();const int gap=(int)(16*k),w=(int)(176*k);return {slot?start.x+start.w+gap:start.x-w-gap,start.y,w,AdaptiveUi::lobbyButtonHeight(64)};}const int w=UiAction::Sizing::px(140,l.scale),gap=UiAction::Sizing::px(16,l.scale);return {(DX-2*w-gap)/2+slot*(w+gap),UiAction::Sizing::px(DY/l.scale<1000?312:320,l.scale)+AdaptiveUi::portraitBottomInset(DX,DY),w,lobbyStart(l).h};}

//원정 단추: 옛 "이어서" 줄의 오른쪽. 왼쪽은 행동력 게이지다.
//PVP 디버그(공성전) 버튼. 오른쪽 위, 나가기 자리 아래.
Box lobbyModeBox(const Layout& l,int mode){return mode?lobbyUtilityBox(l,1):lobbyStart(l);}
Box lobbyPvp(const Layout& l){if(AdaptiveUi::wideLobby()){const float k=AdaptiveUi::lobbyUiScale();return {(int)AdaptiveUi::state().layout.width-(int)(88*k),AdaptiveUi::lobbyShortcutTop(1),(int)(80*k),AdaptiveUi::lobbyButtonHeight(96)};}const float s=l.scale;return {DX-(int)(88*s),l.ground-(int)portraitCameraY+(int)(125*s),UiAction::Sizing::px(UiAction::Sizing::MinWidth,s),UiAction::Sizing::px(UiAction::Sizing::ShortcutHeight,s)};}
Box lobbySocial(const Layout& l){Box b=lobbyPvp(l);if(AdaptiveUi::wideLobby()){b.y=AdaptiveUi::lobbyShortcutTop(0);return b;}b.y+=UiAction::Sizing::px(UiAction::Sizing::ShortcutHeight,l.scale)+(int)(16*l.scale);return b;}
struct CastleMap {
 float sx[4],sy[4],dx[4],dy[4];
 float x(float p) const {int k=p<sx[1]?0:p<sx[2]?1:2;return dx[k]+(p-sx[k])*(dx[k+1]-dx[k])/(sx[k+1]-sx[k]);}
 float y(float p) const {int k=p<sy[1]?0:p<sy[2]?1:2;return dy[k]+(p-sy[k])*(dy[k+1]-dy[k])/(sy[k+1]-sy[k]);}
};
CastleMap castleMap(const Layout& l,int c){
 const auto& f=MergeCastleArt::Chassis[c];const auto* holes=MergeCastleArt::Holes[c];
 int left=holes[0].x,top=holes[0].y,right=left,bottom=top;
 for(int i=0;i<5;++i){left=std::min(left,holes[i].x);top=std::min(top,holes[i].y);right=std::max(right,holes[i].x+holes[i].w);bottom=std::max(bottom,holes[i].y+holes[i].h);}
 // All castle skins occupy the first castle's fixed exterior bounds.
 // Board growth and artillery upgrades never resize the castle itself.
 const Box bounds=OriginalCastle::box(48,83,1000,1252);
 const float zx=bounds.w/(float)f.w,zy=bounds.h/(float)f.h;
 const float outerLeft=bounds.x;
 const float innerLeft=outerLeft+(left-f.x)*zx;
 const float innerRight=outerLeft+(right-f.x)*zx;
 return {{(float)f.x,(float)left,(float)right,(float)(f.x+f.w)},
         {(float)f.y,(float)top,(float)bottom,(float)(f.y+f.h)},
         {outerLeft,innerLeft,innerRight,outerLeft+bounds.w},
         {(float)bounds.y,bounds.y-(top-f.y)*zy,bounds.y-(bottom-f.y)*zy,(float)(bounds.y-bounds.h)}};
}
Box roomBox(const Layout& l,int room){
 const auto p=OriginalCastle::rooms()[room];
 return OriginalCastle::box((int)p[0].x,(int)p[0].y,(int)(p[1].x-p[0].x),(int)(p[2].y-p[0].y));
}
Box lobbyBottomNav();
bool lobbyDebugTouch(const Layout& l,float x,float y){
 if(!DebugControlsOpen() || !LobbyCastleDebugActive())return false;
 // Keep the dock, HUD, debug toolbar and ordinary lobby buttons accessible.
 if(y>=DY-28*_2X || (x<=288*_2X&&y<=DY-30*_2X&&y>=DY-54*_2X)
    ||LobbyCastleDebugHit(x,y)||lobbyBottomNav().has(x,y)||lobbyStart(l).has(x,y)||lobbyModeBox(l,0).has(x,y)||lobbyModeBox(l,1).has(x,y))return false;
 const int c=LobbyCastleDebugCastle();
 for(int room=0;room<4;++room)if(roomBox(l,room).has(x,y)){LobbyCastleDebugCycle(c,room);return true;}
 if(castleCannonBox(l).has(x,y)){LobbyCastleDebugCycle(c,-1);return true;}
 const float nativeY=OriginalCastle::H-(y-OriginalCastle::lift())/OriginalCastle::zoom();
 bool body=false;
 for(auto span:OriginalCastle::spans(OriginalCastle::outline(),nativeY)){
  const Box b=OriginalCastle::box((int)span.a,(int)nativeY,(int)(span.b-span.a)+1,1);
  if(x>=b.x&&x<=b.x+b.w){body=true;break;}
 }
 for(int wheel=0;wheel<2;++wheel){
  const Box b=OriginalCastle::box(wheel?867:27,1204,198,198);
  const float dx=(x-b.x-b.w*.5f)/(b.w*.5f),dy=(y-b.y+b.h*.5f)/(b.h*.5f);
  body=body||dx*dx+dy*dy<=1.f;
 }
 if(body){LobbyCastleDebugCommand(TOUCH_FUNC_LOBBY_CASTLE_NEXT);run.stage=LobbyCastleDebugCastle();}
 else StageBgDebugNextBackdrop();
 return true;
}
int drawnFrontRimParts=0;
int drawnPortraitInterior=-1;
int drawnPortraitWheelBaseline=0;
Box drawnPortraitInteriorBounds={0,0,0,0};
Box portraitInteriorBox(int castle,const Box& hull){
 // The paired textures have identical canvases and alpha silhouettes.
 // One destination rect prevents a one-pixel jump from independent rounding.
 (void)castle;return hull;
}
void drawPortraitHabitatShell(int castle,const Box& hull){
 const bool forced=lobbyDepartureAge<0&&portraitHullImage(castle)==PORTRAIT_INTERIOR_FIRST_IMG+castle;
 const float reveal=forced?1.f:std::max(0.f,std::min(1.f,starterInteriorReveal));
 const int alpha=m_lgrpAlpha;
 const bool lens=starterInteriorFinger>=0&&starterInteriorAxis!=2&&starterInteriorReveal<.999f&&lobbyDepartureAge<0&&!forced;
 const float radius=(72.f+48.f*std::min(1.f,starterInteriorHeld/3.f))*DX/640.f;
 if(reveal<1){
  SetAlpha(lens?alpha:(int)(alpha*(1-reveal)));
  SetCastleRevealMask(lens,starterInteriorTouchX,starterInteriorTouchY,radius,true);
  portraitImage(PORTRAIT_CASTLE_FIRST_IMG+castle,hull);SetCastleRevealMask(false);
 }
 if(reveal>0||lens){
  const Box b=portraitInteriorBox(castle,hull);SetAlpha(lens?alpha:(int)(alpha*reveal));
  SetCastleRevealMask(lens,starterInteriorTouchX,starterInteriorTouchY,radius,false);
  portraitImage(PORTRAIT_INTERIOR_FIRST_IMG+castle,b);
  DrawCastleRoomLevelLayers(castle,b.x,b.y,b.w,b.h);SetCastleRevealMask(false);
  drawnPortraitInterior=PORTRAIT_INTERIOR_FIRST_IMG+castle;drawnPortraitInteriorBounds=b;
 }
 SetAlpha(alpha);
 return;
}
void drawCastleHull(const Layout& l,bool combat){
 (void)combat;const int c=std::max(0,std::min(18,siegeHullStage>=0?siegeHullStage:run.stage));
 const Box hull=portraitCastleBox(l);
 // Match the title hull's eased displacement; retain the final phase when parked.
 if(titleCampOnly)titleCastleWheelTravel=(hull.x+hull.w+20*l.scale)*TitleEntranceEase(0.f,2.4f)+TitleCruise::distance(titleEntranceClock)*l.scale;
 castleWheelTravel=titleCampOnly?castleScrollSeconds*110.f*l.scale+titleCastleWheelTravel:visualCastleScrollSeconds()*110.f*l.scale;
 drawnPortraitWheelBaseline=hull.y-hull.h;drawnPortraitTurret=-1;
 if(!nativeTitleBodyOnly&&!portraitAssembledSample())drawPortraitFarWheels(c,hull,portraitCastleZoom(l),castleWheelTravel,portraitCastleMirrored());
 drawnPortraitInterior=-1;
 if(portraitLobbyWorld()&&!titleCampOnly){drawPortraitHabitatShell(c,hull);drawCastleResidents(l,c,hull);}   //바퀴와 포대보다 뒤
 else portraitImage(portraitHullImage(c),hull,portraitCastleMirrored());
 if(portraitAssembledSample())return;
 if(!combat)LobbyCastleDamage::drawDamage(c,hull);
 if(!nativeTitleBodyOnly){
  const int img=PORTRAIT_WHEEL_FIRST_IMG+c;if(!sprite[img])LoadImg(img);
  if(sprite[img]){const auto sz=sprite[img]->getTexture()->getContentSizeInPixels();const float z=portraitCastleZoom(l);
   const int count=PortraitCastleArt::WheelCount(c);for(int i=0;i<count;++i){const float at=PortraitCastleArt::WheelAt(c,i);
    drawPortraitWheel(c,hull.x+(int)(hull.w*(portraitCastleMirrored()?1.f-at:at)),hull.y-hull.h,z,(portraitCastleMirrored()?-1.f:1.f)*castleWheelAngle(PortraitCastleArt::WheelSize(c)*z*.5f));}}
 }
 // Lobby doorway and boarding actors belong behind the turret carriage.
 if(combat&&!siegeActive&&castleSortieDoorOpen()>0)drawCampGateBack(campGateBox(l),1);
 if(combat||titleCampOnly||nativeTitleBodyOnly)drawCastleCannon(l,c,portraitCastleMirrored());
}

Box lobbyBottomNav(){const float s=DX/640.f;
 if(AdaptiveUi::wideLobby()){const int w=(int)(640*AdaptiveUi::lobbyUiScale());return {((int)AdaptiveUi::state().layout.width-w)/2,AdaptiveUi::lobbyNavTop()+AdaptiveUi::lobbyButtonHeight(80)-AdaptiveUi::lobbyButtonHeight(74),w,AdaptiveUi::lobbyButtonHeight(80)};}
 const int h=(int)(88*s),full=UiAction::Sizing::navigationHeight(h,true);
 return {0,AdaptiveUi::portraitBottomInset(DX,DY)+full-(int)(6*s),DX,h};}
void classicLobbyNavIcon(int index,const Box& b){
 if(index==2){
  // The atlas tile includes purple paint behind its swords. Use the original transparent icon.
  const int img=LOBBY_NAV_ADVENTURE_IMG;if(!sprite[img])LoadImg(img);if(!sprite[img])return;
  const int width=106,height=98; // Original visible bounds; transparent canvas padding must not shrink the icon.
  const float z=std::min(b.w/(float)width,b.h/(float)height);
  artCut(img,{16,19,width,height},
   {b.x+(int)((b.w-width*z)*.5f),b.y-(int)((b.h-height*z)*.5f),(int)(width*z),(int)(height*z)});
  return;
 }
 //옛 하단 메뉴 타일에서 그림만 도려낸 것(tools/art/extract_classic_lobby_icons.py). 타일 바탕이 남으면
 //아이콘 테두리 처리가 네모 상자를 그린다.
 static const int bounds[5][4]={{16,16,96,96},{16,16,96,96},{0,0,1,1},{12,16,104,96},{12,16,104,96}};
 const auto& r=bounds[index];const float z=std::min(b.w/(float)r[2],b.h/(float)r[3]);
 const int img=LEGACY_LOBBY_ICONS_IMG;if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 artCut(img,{index*128+r[0],r[1],r[2],r[3]},
  {b.x+(int)((b.w-r[2]*z)*.5f),b.y-(int)((b.h-r[3]*z)*.5f),(int)(r[2]*z),(int)(r[3]*z)});
}
void drawLobbyStartButton(const Box& b){
 const int quote=EarlyBattleEntryCost();char cost[16];if(quote)std::snprintf(cost,sizeof(cost),"%d",quote);else std::snprintf(cost,sizeof(cost),u8"무료");
 auto ui=sortieButton(u8"\ubaa8\ud5d8\uc2dc\uc791",ICON_EVENT_2SWORD,quote,RaisedButton::Yellow);ui.text=cost;ui.sizeRole=UiAction::LobbyStartSize;ui.inlineTitle=false;
 DrawUiActionButton(b.x,b.y,b.w,b.h,ui);
 Box exp=lobbyUtilityBox(layout(),1);exp.y+=b.y-lobbyStart(layout()).y;
 std::snprintf(cost,sizeof(cost),"%d",MergeExpedition::Cost);
 ui=sortieButton(u8"\uc6d0\uc815",GetItemIcon(ITEM_GREAVES,0,GRADE_NORMAL),MergeExpedition::Cost,RaisedButton::Blue);ui.text=cost;
 ui.content=UiAction::IconText;ui.amount=MergeExpedition::Cost; // Same icon/amount layout and number fitting as resource production.
 const bool locked=!EarlyModeUnlocked(EarlyProgression::Expedition);
 // Keep the expedition's blue identity while the existing padlock and native gate explain its lock.
 ui.primary.image=0;
 ui.primary.paint=[](int x,int top,int n,int){const float z=1.36f;const int extra=(int)(n*(z-1)*.5f);DrawIcon(GetItemIcon(ITEM_GREAVES,0,GRADE_NORMAL),x-extra,top+extra,n*z/(float)ITEMICONSIZE,0,false,false,1.f);};
 ui.sizeRole=UiAction::LobbyStartSize;
 ui.inlineTitle=false;
 DrawUiActionButton(exp.x,exp.y,exp.w,exp.h,ui);
 if(locked&&!UiAction::inputBounds().empty()){const auto face=UiAction::inputBounds().back().face;const int size=(int)(32*DX/640.f);UiAction::Icon lock;lock.image=ICON_EVENT_LOCK;DrawUiOutlinedIcon(lock,face.x+(face.w-size)/2,face.top-(face.h-size)/2,size);}
}
void drawLobbyBottomNav(float drop=0.f,bool interactive=true){
 if(std::chrono::steady_clock::now()<featureNoticeUntil&&!featureNotice.empty()){const float z=DX/640.f;DrawUiPanel((int)(24*z),DY-(int)(156*z)-AdaptiveUi::portraitTopInset(DX,DY),DX-(int)(48*z),(int)(64*z),0x162632,0x68818D);DrawUiTextBox(featureNotice.c_str(),(int)(36*z),DY-(int)(164*z)-AdaptiveUi::portraitTopInset(DX,DY),DX-(int)(72*z),(int)(48*z),0xFFFFFF,.8f*z);}

 if(!MergeRouletteLobbyDockVisible()&&lobbyDepartureAge<0&&lobbyUiExitClock<0)return;
 if(lobbyDepartureAge>=0)interactive=false;
 Box nav=lobbyBottomNav();nav.y-=(int)drop;const float s=DX/640.f;

 struct NavItem{const char* text;int command,icon;};
 static const NavItem items[5]={{u8"상점",TOUCH_FUNC_SHOP,0},{u8"\uC7A5\uBE44",TOUCH_FUNC_COLLECTIONS,1},{u8"모험",TOUCH_FUNC_LOBBY_ADVENTURE,2},{u8"\uB3D9\uB8CC",TOUCH_FUNC_POPUP_CREWLIST,3},{u8"\uC131",TOUCH_FUNC_POPUP_CASTLEMENU,4}};
 int selected=curMenu==MENU_SHOP?0:2;if(popUpCnt>0){const int t=popUp[0].type;if(t==POPUPTYPE_CREWLIST||t==POPUPTYPE_CREWUPGRADE)selected=3;else if(t==POPUPTYPE_COLLECTIONS)selected=1;else if(t==POPUPTYPE_SHOPINFO||t==POPUPTYPE_EVENTSHOP)selected=0;else if(t==POPUPTYPE_CASTLEMENU)selected=4;}
 const int gap=std::max(1,(int)(2*s)),available=nav.w-5*gap;
 int cursor=nav.x,weight=0;
 for(int i=0;i<5;++i){
  const int nextWeight=weight+(i==selected?5:4),width=available*nextWeight/21-available*weight/21;
  const Box base={cursor,nav.y,width,nav.h};cursor+=width+gap;weight=nextWeight;
  const bool current=i==selected;
  const int lift=current?(int)(6*s):-(int)(UiAction::Sizing::navigationHeight(nav.h,true)-nav.h-6*s);
  Box b={base.x,base.y+lift,base.w,base.h};
  if(interactive&&UiButtonPressed(b.x,b.y,b.w,UiAction::Sizing::navigationHeight(b.h,current)))b.y-=std::max(1,(int)(2*s));
  const int savedAlpha=m_lgrpAlpha;
  SetAlpha(32);
  UiAction::Button ui;ui.content=UiAction::IconText;ui.surface=UiAction::LobbyNavigation;ui.navigationIndex=i;ui.selected=current;ui.command=interactive?items[i].command:0;
  ui.text=items[i].text;
  ui.primary.tag=items[i].icon;ui.primary.paint=[](int x,int top,int n,int tag){const int prior=m_lgrpAlpha;if(tag==3&&!CrewFeatureUnlocked())SetAlpha(prior/2);classicLobbyNavIcon(tag,{x,top,n,n});SetAlpha(prior);};
  DrawUiActionButton(b.x,b.y,b.w,b.h,ui);
  if(i==3&&!CrewFeatureUnlocked()){const auto art=UiAction::primaryIconBounds();const int size=(int)(48*s);UiAction::Icon lock;lock.image=ICON_EVENT_LOCK;DrawUiOutlinedIcon(lock,art.x+(art.w-size)/2,art.top-(art.h-size)/2,size);}
  SetAlpha(savedAlpha);
 }
}

void drawLobbyControls(const Layout& l,float exit=0.f,bool interactive=false){
 const int drop=(int)(280*l.scale*exit);Box start=lobbyStart(l);
 start.y-=drop;
 // Keep the start action below the wheels, clear of all five room interiors.
 drawLobbyStartButton(start);
 drawLobbyBottomNav((float)drop,interactive);
 if(interactive){
  // The portrait scene draws the siege shortcut; this branch owns only input.
  for(int i=0;i<4;++i){const Box b=roomBox(l,i);
   const int top=std::min(b.y,DY-(int)(78*l.scale));
   const int bottom=std::max(b.y-b.h,l.arenaBottom+(int)(12*l.scale));
   if(top>bottom)SetRectPoint(b.x,top,b.w,top-bottom,TOUCH_FUNC_POPUP_CASTLEMENU);}
 }
}

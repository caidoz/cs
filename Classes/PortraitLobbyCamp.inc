#include "Data/CastleNativeEntrances.h"
// Resting party is sourced from actual inventory, never the combat-review roster.
#include "OutdoorCompanionScale.h"
#include "WorldActorScale.h"
int campDrawnCrew[3]={-1,-1,-1},campDrawnCrewCount=0,campFireFrame=0;
int campStoryNpc=-1;bool campStoryHero=false;
float campFireDrawX=0,campFireDrawY=0,campFireDrawScale=1;
int campReviewScenario=-1,campNativeReviewStage=-1;
std::vector<LobbyCamp::Owned> portraitCampOwned(){
 std::vector<LobbyCamp::Owned> owned;
 if(titleCampOnly)return owned;
 if(SupplyScene::preview){for(int c:SupplyScene::previewCrew)owned.push_back({c,MergeTrees::Star(c),1});return owned;}
 if(RailStoryOpeningCast())return owned; // Story actors do not come from the owned-companion roster.
 if(campAllCrewPreview()){for(int id=0;id<64;++id)owned.push_back({id,MergeTrees::Star(id),1});return owned;}
 if(review&&(std::getenv("CS_PORTRAIT_CAMP_REVIEW")||std::getenv("CS_BASE_CAMP_REVIEW")||std::getenv("CS_CALM_CAMP_REVIEW"))&&campReviewScenario>=0){
  if(campReviewScenario==1)owned.push_back({0,MergeTrees::Star(0),1});
  if(campReviewScenario>=2)for(int id:{0,5,17,38,63})owned.push_back({id,MergeTrees::Star(id),1});
  return owned;
 }
 for(int i=0;i<GetMaxInven();++i){const ITEM& item=robin.inven[i];
  if(item.type==ITEM_CREW&&item.lv>0&&item.detail>=0&&item.detail<64)owned.push_back({item.detail,MergeTrees::Star(item.detail),(int)item.lv});
 }
 return owned;
}
constexpr float CampPatrolSpeed=32.f; // Logical pixels per second, independent of combat stats.
constexpr float CampPatrolTempo=.35f; // Resting outdoor party strolls; combat and boarding keep native timing.
float campGatherAge=0;
#include "CampfireObject.inc"
int campInteriorCount=0,campOutsideCount=0;bool campFireDrawn=false,campHeroInside=false;
float campHeroX=0,campPatrolX[3]={},campPatrolY[3]={};
unsigned campDrawnHeroMask=0;
float campPartyX[3]={},campPartyRecallX[3]={};
bool campShowHeroParty(){return !titleCampOnly&&!RailStoryOpeningCast()&&!RailStoryConversationActive()&&!RailStoryConversationReturning();}
int campHeroPartyCount(){int count=0;for(int h=0;h<3;++h)if(IsGetHero(h))++count;return count;}
float lobbyRecallGround=0,lobbyRecallCamera=0,lobbyRecallReveal=1;
// Walk across the foreground of the hull instead of squeezing beside it.
float campViewportWidth(){return AdaptiveUi::wideLobby()?AdaptiveUi::state().layout.width:(float)DX;}
float campPatrolLeft(const Layout& l){const Box hull=portraitCastleBox(l);return std::max(48*l.scale,hull.x+hull.w*.18f);}
float campPatrolRight(const Layout& l){const Box hull=portraitCastleBox(l);return std::min(campViewportWidth()-48*l.scale,std::max(campPatrolLeft(l)+120*l.scale,hull.x+hull.w*.90f));}
float campPatrolAmplitude(const Layout& l){return std::min(32*l.scale,(campPatrolRight(l)-campPatrolLeft(l))*.10f);}
float campFirePosition(const Layout& l){const Box hull=portraitCastleBox(l),gun=castleCannonBox(l);
 const float edge=AdaptiveUi::wideLobby()?std::max(hull.x+hull.w,gun.x+gun.w):(float)(hull.x+hull.w);
 return std::min(campViewportWidth()-76*l.scale,std::max(400*l.scale,edge+76*l.scale));}
float campHeroPresentationReferenceHeight();
float campOutsidePositionAt(const Layout& l,int actor,float age,int* facing=nullptr,bool* walking=nullptr,int* walkTick=nullptr){
 const float left=campPatrolLeft(l),right=campPatrolRight(l),s=l.scale;
 const float fraction=actor==0?.10f:actor==1?.36f:actor==2?.63f:.88f;
 static const float offsets[4]={-88,-43,43,88};
 float from=std::min(campViewportWidth()-34*s,campFirePosition(l)+offsets[std::max(0,std::min(3,actor))]*s);
 float center=left+(right-left)*fraction,radius=campPatrolAmplitude(l),begin=2.6f+actor*.75f;
 if(AdaptiveUi::wideLobby()&&campShowHeroParty()&&campHeroPartyCount()>1){
  const float offset=actor==0?-90.f:46.f+54.f*(actor-1);
  from=center=std::min(campViewportWidth()-34*s,campFirePosition(l)+offset*s);radius=6*s;begin=0;
 }else if(campShowHeroParty()&&campHeroPartyCount()>1){
  from=center=(actor==0?104:400+68*(std::max(1,std::min(3,actor))-1))*s;radius=6*s;begin=0;
 }
 const int walkingHero=actor>=4?actor-4:hero.type;
 if(actor>=4){int slot=1;for(int h=0;h<walkingHero;++h)if(h!=hero.type&&IsGetHero(h))++slot;from=center=campOutsidePositionAt(l,0,0)+96*slot*s;radius=6*s;begin=0;}
 const float travelTick=std::max(0.f,(age-begin)*FPS*CampPatrolTempo);
 const int tick=(int)std::floor(travelTick);float distance=0;bool hasWalk=false;
 if(walkTick)*walkTick=tick;
 if(actor==0||actor>=4){const OBJECT saved=ao[PLAYER];ao[PLAYER]=hero;if(walkingHero!=hero.type){ao[PLAYER].type=ao[PLAYER].cmf=walkingHero;std::memcpy(ao[PLAYER].equip,robin.charData[walkingHero].equip,sizeof(ao[PLAYER].equip));}distance=travelTick*GetSpeed(PLAYER)*(88*s/campHeroPresentationReferenceHeight())*WorldActorScale::Multiplier;ao[PLAYER]=saved;hasWalk=true;}
 else{const auto owned=LobbyCamp::highestOwned(portraitCampOwned());if(actor-1<(int)owned.size()){
  const int npc=crewData[owned[actor-1].id*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
  int count=0;const signed short* motions=nullptr;hasWalk=CrewWalkMotion(cmf,npc,count,motions);
  if(hasWalk){const float a=NativeActorTravel::cycleDistance(motions+count,count,tick),b=NativeActorTravel::cycleDistance(motions+count,count,tick+1);
   distance=(a+(b-a)*(travelTick-tick))*OutdoorCompanionScale::zoom(s)*WorldActorScale::Multiplier;}
 }}
 if(walking)*walking=hasWalk&&age>=begin;
 if(!hasWalk){if(facing)*facing=1;return from;}
 distance=std::min(distance,std::max(0.f,age-begin)*CampPatrolSpeed*s);
 // Heroes settle into their lobby seat instead of pacing forever, especially
 // in the six-pixel party lanes. Boarding uses its separate native run path.
 if(actor==0||actor>=4){
  const float approach=std::abs(center-from);
  if(walking)*walking=hasWalk&&age>=begin&&distance<approach;
  if(facing)*facing=center>=from?1:-1;
  return from+(center>=from?1.f:-1.f)*std::min(distance,approach);
 }
 return NativeActorTravel::patrol(from,center,radius,distance,facing);
}
float campOutsidePosition(const Layout& l,int actor){return campOutsidePositionAt(l,actor,campGatherAge);}
float campOutsideVelocity(const Layout& l,int actor){return (campOutsidePositionAt(l,actor,campGatherAge+.05f)-campOutsidePosition(l,actor))/.05f;}
void captureLobbyDeparture(){
 const Layout l=layout();lobbyRecallGround=l.ground;lobbyRecallCamera=portraitCameraY;lobbyRecallReveal=starterInteriorReveal;
 for(int i=0;i<4;++i){lobbyRecallX[i]=campOutsidePosition(l,i);lobbyRecallY[i]=l.ground+20*l.scale;}
 lobbyRecallX[0]=campHeroX;
 for(int h=0;h<3;++h)campPartyRecallX[h]=campPartyX[h];
 for(int i=0;i<3;++i)if(campPatrolX[i]>0)lobbyRecallX[i+1]=campPatrolX[i];
}
//---- 성 안의 동료 ----
//
//실내가 보일 때는 밖에서 걷는 사람을 뺀 보유 동료 모두가 방에 선다. 방 자리는 실내 그림의 방 상자
//(CastleInteriorParts, 그림 픽셀)를 그대로 쓴다. 한 방에 앞뒤 두 줄까지만 서고 방 밖(성 앞)에는 세우지
//않는다. 방이 모자란 작은 성은 등급이 높은 동료부터 자리를 잡는다. 디버그의 "동료 전원"은 64명을 모두
//가진 것으로 친다.
int campResidentCount=0,campResidentHidden=0,campResidentRooms=0,campResidentDrawn=0;
std::vector<int> campResidentIds(){
 const auto owned=portraitCampOwned();const auto outside=LobbyCamp::highestOwned(owned);
 const int indoor=run.stage==0&&outside.size()>=2?1:0;
 std::vector<LobbyCamp::Owned> inside;
 for(const auto& item:owned){
  if(item.id<0||item.id>=64||item.level<=0||item.star<=0)continue;
  bool skip=false;
  for(int i=indoor;i<(int)outside.size();++i)skip|=outside[i].id==item.id;
  for(const auto& q:inside)skip|=q.id==item.id;
  if(!skip)inside.push_back(item);
 }
 std::sort(inside.begin(),inside.end(),[](const LobbyCamp::Owned& a,const LobbyCamp::Owned& b){return a.star!=b.star?a.star>b.star:a.id<b.id;});
 std::vector<int> ids;for(const auto& q:inside)ids.push_back(q.id);
 return ids;
}
void drawCastleResidents(const Layout& l,int castle,const Box& hull){
 campResidentCount=campResidentHidden=campResidentRooms=campResidentDrawn=0;
 if(drawnPortraitInterior<0||titleCampOnly||active||nativeTitleIsolate||siegeActive)return;
 const auto ids=campResidentIds();if(ids.empty())return;
 const float s=l.scale;
 struct Room {float x,top,w,h;int cols,rows;std::vector<int> who;};
 std::vector<Room> rooms;
 const float k=hull.w/(2.f*std::max(1,PortraitCastleArt::Sizes[castle].w));   //실내 그림 픽셀 -> 화면
 for(int i=CastleInteriorParts::Begin(castle);i<CastleInteriorParts::End(castle);++i){
  const auto& p=CastleInteriorParts::Parts[i];
  if(!p.structure)rooms.push_back({hull.x+p.x*k,hull.y-p.y*k,p.w*k,p.h*k,1,1,{}});
 }
 if(rooms.empty())return;
 //조금 좁혀서 모두 들어가면 좁히고, 그래도 모자라면 넉넉한 간격 그대로 둔다.
 const auto seats=[&](float step){
  int capacity=0;
  for(auto& r:rooms){
   r.rows=std::max(1,std::min(2,(int)(r.h/(26*s))));
   r.cols=std::max(1,(int)((r.w-8*s)/(step*s)));capacity+=r.cols*r.rows;
  }
  return capacity;
 };
 float slot=30*s;
 if(seats(30.f)<(int)ids.size()){if(seats(25.f)>=(int)ids.size())slot=25*s;else seats(30.f);}
 for(int id:ids){
  Room* best=nullptr;float fill=2;
  for(auto& r:rooms){const int cap=r.cols*r.rows;if((int)r.who.size()>=cap)continue;
   const float f=(r.who.size()+.5f)/cap;if(f<fill){fill=f;best=&r;}}
  if(best)best->who.push_back(id);else ++campResidentHidden;
 }
 //긴 누름의 둥근 창으로 보는 동안에는 창 안에 든 사람만 그린다.
 const bool lens=starterInteriorFinger>=0&&starterInteriorAxis!=2&&starterInteriorReveal<.999f&&lobbyDepartureAge<0&&!campAllCrewPreview();
 const float radius=(72.f+48.f*std::min(1.f,starterInteriorHeld/3.f))*s;
 const bool open=portraitHullImage(castle)==PORTRAIT_INTERIOR_FIRST_IMG+castle&&lobbyDepartureAge<0;
 //둥근 창으로 보는 동안에는 열림 값이 0 이지만 창 안은 실내이므로 또렷하게 그린다.
 const float shown=open||lens?1.f:std::max(0.f,std::min(1.f,starterInteriorReveal));
 const float residentZoom=NativeArtworkScale::room(castle,k,s);
 const float referenceHeight=NativeArtworkScale::interior().height*residentZoom;
 const int alpha=m_lgrpAlpha,cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2;
 for(const auto& r:rooms){
  const int n=(int)r.who.size();if(!n)continue;
  ++campResidentRooms;
  const int used=(n+r.cols-1)/r.cols;
  const float left=r.x+4*s,usable=std::max(slot,r.w-8*s);
  const float floor=r.top-r.h+r.h*.05f+2*s;
  const float rise=std::min(15*s,r.h*.15f);
  const float height=referenceHeight;
  for(int row=used-1;row>=0;--row){   //뒷줄부터
   const int inRow=std::min(r.cols,n-row*r.cols);const float pitch=usable/inRow;
   for(int col=0;col<inRow;++col){
    const int id=r.who[row*r.cols+col];
    const int npc=crewData[id*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
    if(cmf<0||cmf>=MAXCMF)continue;
    if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
    float x=left+pitch*(col+.5f)+(row%2?pitch*.22f:-pitch*.04f);
    const float foot=floor+row*rise;
    //옆이 비어 있으면 걷는 그림이 있는 사람은 제 자리 둘레를 거닌다.
    const float roam=std::max(0.f,std::min(16*s,(pitch-slot)*.5f));
    const int walk=roam>3*s?crewWalkMotion(id,ticks+id*3):-1;
    int nativeDirection=1;
    if(walk>=0){int count=0;const signed short* motions=nullptr;if(CrewWalkMotion(cmf,npc,count,motions))x=NativeActorTravel::patrol(x,x,roam,NativeActorTravel::cycleDistance(motions+count,count,ticks+id*3)*residentZoom,&nativeDirection);}
    const int idle=crewIdleMotion(id,ticks+id*24);
    int motion=walk>=0?walk:idle>=0?idle:crewPos[npc*5];
    if(motion<0||motion>=cmf_m_cnt[cmf])motion=crewPos[npc*5];
    const int dir=walk>=0?(nativeDirection>0?RIGHT:LEFT):(id%2?LEFT:RIGHT);
    ++campResidentCount;
    if(lens){
     const float dx=x-starterInteriorTouchX,dy=foot+height*.5f-starterInteriorTouchY;
     if(dx*dx+dy*dy>radius*radius)continue;
    }
    const float z=residentZoom;
    clipX=std::max(cx,(int)r.x);clipX2=std::min(cx2,(int)(r.x+r.w));
    clipY=std::min(cy,(int)r.top);clipY2=std::max(cy2,(int)(r.top-r.h));
    if(clipX2>clipX&&clipY>clipY2&&(int)(alpha*shown)>0){SetAlpha((int)(alpha*shown));DrawCmfDetailShadow(cmf,motion,(int)x,(int)foot,dir,z);++campResidentDrawn;}
    clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;
   }
  }
 }
 SetAlpha(alpha);
}
float campCrewReferenceHeight(int id){
 const int npc=crewData[id*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
 if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
 const int stand=crewPos[npc*5];
 return (float)std::max(1,(int)cmfMotionImgSize[cmf][stand*4+3]);
}
// One frozen native-source reference for every outdoor companion.
// Never normalize each identity to the requested presentation height.
float campCrewPresentationReferenceHeight(){return NativeArtworkScale::crew().height;}
// Convert only at the legacy draw adapter; catalog metadata never sets yard size.
float campOutdoorCrewHeight(const Layout& l){return OutdoorCompanionScale::zoom(l.scale)*campCrewPresentationReferenceHeight();}
float campCrewZoomSeen[64]={};
void campCrewSprite(int id,int motion,float x,float foot,float height,int dir,bool shadow=true){
 const int npc=crewData[id*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];if(cmf<0||cmf>=MAXCMF)return;
 if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
 if(motion<0||motion>=cmf_m_cnt[cmf])motion=crewPos[npc*5];
 const float z=height/campCrewPresentationReferenceHeight()*WorldActorScale::Multiplier;
 campCrewZoomSeen[id]=z;
 if(shadow)DrawCmfDetailShadow(cmf,motion,(int)x,(int)foot,dir,z);else DrawCmfDetail(cmf,motion,(int)x,(int)foot,dir,z,0,false);
}
float campHeroReferenceHeight(int who=-1){
 // Outdoor heroes keep their own established neutral reference, independent of rooms.
 const int cmf=who>=ROBIN&&who<=MAXX?who:hero.cmf;
 if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
 const int motion=GetHeroLoopMotion(cmf,HEROLOOP_NEUTRAL,0);
 return (float)std::max(1,(int)cmfMotionImgSize[cmf][std::max(0,motion)*4+3]);
}
// Preserve the captain baseline once, then share its pixel scale across heroes.
float campHeroPresentationReferenceHeight(){return campHeroReferenceHeight(ROBIN);}
float campHeroZoomSeen[3]={};
void campHeroSprite(float x,float foot,float height,bool running,int dir,bool shadow=true,bool walking=true,int who=-1){
 OBJECT resident=hero;
 if(who>=ROBIN&&who<=MAXX&&who!=hero.type){resident.type=resident.cmf=who;std::memcpy(resident.equip,robin.charData[who].equip,sizeof(resident.equip));}
 if(resident.cmf<0||resident.cmf>=MAXCMF)return;if(cmfLoaded[resident.cmf]!=resident.cmf)CmfRead(resident.cmf,resident.cmf);
 // Expanded hero poses advance at 30 Hz, matching the shared neutral cadence.
 const int walkTicks=lobbyDepartureAge<0&&!titleCampOnly?(int)(ticks*CampPatrolTempo):ticks;
 int motion=running?GetHeroLoopMotion(resident.cmf,HEROLOOP_RUN,ticks/2):GetHeroLoopMotion(resident.cmf,HEROLOOP_WALK,walkTicks/2);
 if(motion<0||titleCampOnly||(!running&&!walking))motion=heroNeutralMotion(resident);
 // Keep one actor scale while its authored body/weapon bounds animate.
 const float zoom=height/campHeroPresentationReferenceHeight()*WorldActorScale::Multiplier;
 if(resident.type>=0&&resident.type<3)campHeroZoomSeen[resident.type]=zoom;
 if(running&&shadow&&!titleCampOnly&&heroGroundGait(resident.cmf,motion))drawRunningDust((int)x,(int)foot,dir,zoom,ticks);
 DrawPlayer(&resident,motion,(int)x,(int)foot,dir,zoom,0,false,shadow);
 campDrawnHeroMask|=1u<<resident.type;
}
//---- 출정 탑승: 뛰어와서, 뛰어올라, 성문으로 들어간다 ----
//
//크기는 줄이지 않는다. 성의 문 자리에 아치 성문이 열리고, 문 안으로 들어간 몸만 아치에 잘려 어두워진다.
int campBoardedCount=0;float campBoardHeight=0,campBoardRise=0;   //검증용
Box campGateBox(const Layout& l){
 const Box hull=portraitCastleBox(l);const auto& d=CastleEntrance::Doors[std::max(0,std::min(18,run.stage))];
 return {hull.x+(int)(hull.w*d.x/(float)d.sourceW),hull.y-(int)(hull.h*d.y/(float)d.sourceH),
  std::max(1,(int)(hull.w*d.w/(float)d.sourceW)),std::max(1,(int)(hull.h*d.h/(float)d.sourceH))};
}
int campDoorSlot=0;
void drawCampDoorPatch(const Box& g,int sx,int sw,float x,float width,int color=0xFFFFFF){
 if(width<=0||sw<=0)return;
 static cocos2d::Texture2D* texture=nullptr;
 if(!texture)texture=cocos2d::Director::getInstance()->getTextureCache()->addImage("res/castle-native-entrances.png");
 if(!texture)return;
 static std::vector<cocos2d::Sprite*> quads;
 if(campDoorSlot>=(int)quads.size()){auto* q=cocos2d::Sprite::createWithTexture(texture);q->retain();quads.push_back(q);}
 auto* q=quads[campDoorSlot++];const auto& d=CastleEntrance::Doors[std::max(0,std::min(18,run.stage))];
 const float left=std::max(x,(float)clipX),right=std::min(x+width,(float)clipX2),upper=std::min((float)g.y,(float)clipY),lower=std::max((float)(g.y-g.h),(float)clipY2);
 if(right<=left||upper<=lower)return;
 q->setTextureRect({sx+(left-x)*sw/width,d.atlasY+(g.y-upper)*d.atlasH/g.h,(right-left)*sw/width,(upper-lower)*d.atlasH/g.h});q->setAnchorPoint({0,1});
 q->setPosition({left,upper});q->setScaleX(width/sw);q->setScaleY(g.h/(float)d.atlasH);
 q->setColor({(unsigned char)(color>>16),(unsigned char)(color>>8),(unsigned char)color});q->setOpacity(m_lgrpAlpha*255/32);
 AuditDrawnTexture(texture);VisitConversationSceneSprite(q);
}
void drawCampGateBack(const Box& g,float show){
 campDoorSlot=0;if(show<=0)return;
 const auto& d=CastleEntrance::Doors[std::max(0,std::min(18,run.stage))];
 drawCampDoorPatch(g,d.atlasX+CastleEntrance::HoleOffset,d.atlasW,(float)g.x,(float)g.w,0x100E14);
}
void drawCampGateDoors(const Box& g,float show,float open){
 if(show<=0)return;
 const auto& d=CastleEntrance::Doors[std::max(0,std::min(18,run.stage))];
 // Open passages stay open; closed doors retain their own authored leaves.
 if(d.passage)return;
 const int half=d.atlasW/2;const float left=g.w*half/(float)d.atlasW,right=g.w-left,fold=1.f-.90f*open;
 drawCampDoorPatch(g,d.atlasX,half,(float)g.x,left*fold);
 drawCampDoorPatch(g,d.atlasX+half,d.atlasW-half,g.x+g.w-right*fold,right*fold);
}
struct CampBoard {float x,y,alpha,size;bool ground,gate;int dir;};
CampBoard campBoard(float t,float from,float ground,float doorX,float doorFoot,float s){
 const float side=from>doorX?1.f:-1.f,takeoff=doorX+side*std::min(64*s,std::abs(from-doorX));
 CampBoard b={doorX,doorFoot,1,1,false,false,side>0?LEFT:RIGHT};
 if(t<BaseCamp::BoardRun){const float q=t/BaseCamp::BoardRun;b.x=from+(takeoff-from)*q;b.y=ground;b.ground=true;}
 else if(t<BaseCamp::BoardJump){const float q=(t-BaseCamp::BoardRun)/(BaseCamp::BoardJump-BaseCamp::BoardRun);
  b.x=takeoff+(doorX-takeoff)*q;b.y=ground+(doorFoot-ground)*q+4*q*(1-q)*58*s;}
 else{const float q=(t-BaseCamp::BoardJump)/(1.f-BaseCamp::BoardJump);b.gate=true;b.alpha=1.f-BaseCamp::ease(q,.30f,1.f);}
 return b;
}
float campBoardActorZoom(const Layout& l){
 const int castle=std::max(0,std::min(18,run.stage));
 const Box hull=portraitCastleBox(l);
 const float pixelScale=hull.w/(2.f*std::max(1,PortraitCastleArt::Sizes[castle].w));
 const float outside=std::max(88.f/campHeroPresentationReferenceHeight(),63.f/campCrewPresentationReferenceHeight())*l.scale;
 // Boarding uses one source-pixel scale for the whole party, at every path phase.
 return std::max(outside,NativeArtworkScale::room(castle,pixelScale,l.scale))*1.25f;
}
float campBoardActorHeight(const Layout& l,float outsideHeight,float referenceHeight=NativeArtworkScale::interior().height){
 (void)outsideHeight;
 return referenceHeight*campBoardActorZoom(l);
}
void drawPortraitLobbyCamp(const Layout& l){
 campStoryNpc=-1;campStoryHero=false;
 campDrawnHeroMask=0;
 campBoardedCount=0;campBoardHeight=0;
 campDrawnCrewCount=campInteriorCount=campOutsideCount=0;campFireDrawn=campHeroInside=false;for(int& id:campDrawnCrew)id=-1;
 for(int i=0;i<3;++i)campPatrolX[i]=campPatrolY[i]=0;
 if(active||nativeTitleIsolate||siegeActive)return;
 CampfireWorldScope campfireWorld;
 const auto selected=LobbyCamp::highestOwned(portraitCampOwned());const float s=l.scale;const Box hull=portraitCastleBox(l);
 const float foot=l.ground+20*s;const bool departing=lobbyDepartureAge>=0;
 const int indoor=run.stage==0&&selected.size()>=2?1:0;
 const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2;
 auto restore=[&](){clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;};
 if(titleCampOnly){
  const float center=std::max(390*s,std::min(campViewportWidth()-155*s,hull.x+hull.w+130*s));
  campfire.draw(center,foot-10*s,s);
  campHeroSprite(center-90*s,foot,88*s,false,RIGHT);
  campFireDrawn=true;restore();return;
 }
 //첫 성은 그림의 문 자리. 큰 성은 문 그림의 위치가 제각각이라 바퀴 위 바닥 판(데크) 높이에 성문을 낸다.
 const float fireX=campFirePosition(l),fireY=foot-10*s;
 // Reuse the shipped chest icon as stowed cargo after the first earnings.
 // Cargo is scenery only: it has no touch region or reward transaction.
 if(!departing&&!RailStoryOpeningCast()&&robin.gold>0){
  const float cargoX=std::min(campViewportWidth()-94*s,fireX+104*s);
  const int stacks=robin.gold>=10000?3:robin.gold>=1000?2:1;
  for(int i=0;i<stacks;++i){const int column=i%2,row=i/2;
   portraitGlyph(11,{(int)(cargoX+column*27*s),(int)(foot+(28+row*22)*s),(int)(32*s),(int)(32*s)});
  }
 }
 const float fireVisibility=departing?1.f-BaseCamp::ease(lobbyDepartureAge,.55f,1.25f):1.f;
 if(fireVisibility>0){
  SetAlpha((int)(32*fireVisibility));
  campfire.draw(fireX,fireY,s);
  SetAlpha(32);campFireDrawn=true;
 }
 const Box gate=campGateBox(l);
 const float doorX=gate.x+gate.w*.5f,doorFoot=gate.y-gate.h;
 const float show=BaseCamp::gateShow(lobbyDepartureAge),open=BaseCamp::gateOpen(lobbyDepartureAge);
 drawCampGateBack(gate,show);
 //문 안으로 들어가는 몸은 아치 안쪽만 그린다.
 const auto throughGate=[&](){const Box hole=gate;
  clipX=std::max(cx,hole.x);clipX2=std::min(cx2,hole.x+hole.w);clipY=std::min(cy,hole.y);clipY2=std::max(cy2,hole.y-hole.h);};
 const float heroAt=BaseCamp::boarding(lobbyDepartureAge,0);
 if(!departing){
  int nativeDirection=1;bool walking=false;campHeroX=campOutsidePositionAt(l,0,campGatherAge,&nativeDirection,&walking);
  if(campShowHeroParty())campHeroX=std::min(campHeroX,DX-(64+96*(campHeroPartyCount()-1))*s);
  if(hero.type>=0&&hero.type<3)campPartyX[hero.type]=campHeroX;
  campHeroSprite(campHeroX,foot,88*s,false,walking?(nativeDirection<0?LEFT:RIGHT):(campHeroX<fireX?RIGHT:LEFT),true,walking);
  campStoryHero=RailStoryOpeningCast();
 }else if(heroAt<1.f){
  const CampBoard b=campBoard(heroAt,lobbyRecallX[0],lobbyRecallY[0]+l.ground-lobbyRecallGround,doorX,doorFoot,s);
  campHeroX=b.x;campBoardHeight=campBoardActorHeight(l,88,campHeroPresentationReferenceHeight())*b.size;campBoardRise=std::max(campBoardRise,b.y-foot);
  if(b.gate)throughGate();
  SetAlpha((int)(32*b.alpha));campHeroSprite(b.x,b.y,campBoardActorHeight(l,88,campHeroPresentationReferenceHeight())*b.size,b.ground,b.dir,b.ground);SetAlpha(32);restore();
 }else{campHeroInside=true;++campBoardedCount;}
 for(int i=0;i<(int)selected.size();++i){
  const int id=selected[i].id;const bool resident=i<indoor;const float at=resident?1.f:BaseCamp::boarding(lobbyDepartureAge,i+1);
  if(departing&&!resident&&at>=1.f){++campBoardedCount;continue;}   //성 안으로 들어갔다
  if(resident){
   //방 안의 사람은 drawCastleResidents 가 그렸다. 여기서는 셋 중 안에 있는 한 명으로만 센다.
   if(drawnPortraitInterior>=0)campDrawnCrew[campDrawnCrewCount++]=id;
  }else{
   const int actor=i+1;int nativeDirection=1,walkTick=0;bool nativeWalking=false;const float from=departing?lobbyRecallX[actor]:campOutsidePositionAt(l,actor,campGatherAge,&nativeDirection,&nativeWalking,&walkTick);
   CampBoard b={from,foot,1,1,true,false,RIGHT};
   if(departing)b=campBoard(at,from,lobbyRecallY[actor]+l.ground-lobbyRecallGround,doorX,doorFoot,s);
   float x=b.x;const float y=b.y;
   const int walk=crewWalkMotion(id,departing?ticks/2+i*3:walkTick);
   const bool walking=walk>=0&&(departing||nativeWalking);
   // Characters without native walking frames rest in place, then hop while boarding.
   if(walk<0&&!departing)x=campOutsidePositionAt(l,actor,0);
   const int dir=departing?b.dir:walking?(nativeDirection<0?LEFT:RIGHT):(x<fireX?RIGHT:LEFT);
   if(b.gate)throughGate();
   SetAlpha((int)(32*b.alpha));
   campCrewSprite(id,walking?walk:crewIdleMotion(id,ticks+i*24),x,y+(departing&&!walking&&b.ground?std::abs(std::sin(ticks*.6f))*3*s:0),(departing?campBoardActorHeight(l,63,campCrewPresentationReferenceHeight()):campOutdoorCrewHeight(l))*b.size,dir,b.ground);
   SetAlpha(32);restore();
   campPatrolX[i]=x;campPatrolY[i]=y;++campOutsideCount;campDrawnCrew[campDrawnCrewCount++]=id;
  }
 }
 restore();
 campInteriorCount=campResidentCount;
 if(campShowHeroParty()){
  int slot=0;
  for(int h=0;h<3;++h){
   if(h==hero.type||!IsGetHero(h))continue;
   ++slot;
   if(!departing){
    int nativeDirection=1;bool walking=false;campPartyX[h]=campOutsidePositionAt(l,4+h,campGatherAge,&nativeDirection,&walking);
    campHeroSprite(campPartyX[h],foot,88*s,false,walking?(nativeDirection<0?LEFT:RIGHT):(campPartyX[h]<fireX?RIGHT:LEFT),true,walking,h);
   }else{
    const float at=BaseCamp::boarding(lobbyDepartureAge,slot);
    if(at>=1.f)continue;
    const CampBoard b=campBoard(at,campPartyRecallX[h],lobbyRecallGround+20*s+l.ground-lobbyRecallGround,doorX,doorFoot,s);
    if(b.gate)throughGate();
    SetAlpha((int)(32*b.alpha));campHeroSprite(b.x,b.y,campBoardActorHeight(l,88,campHeroPresentationReferenceHeight())*b.size,b.ground,b.dir,b.ground,true,h);SetAlpha(32);restore();
   }
  }
 }
 drawCampGateDoors(gate,show,open);
}

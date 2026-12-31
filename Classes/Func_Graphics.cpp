#include "TutorialPointerPresentation.h"
#include "CastleRoomGrowth.h"
#include "Core.h"
#include "AdaptiveLayout.h"
#include "Data/CastleRoomLevelArt.h"
#include "Data/ChestCatalog.h"
#include <chrono>
#include "TitleLobbyMotion.h"
#include "AccountLevelModel.h"
#include "GameSfx.h"
#include "Func_MergeRoulette.h"
#include "Func.h"
#include "Text.h"
#include "GoldAmountFormat.h"
#include "NativeGearIcons.h"
#include "ItemSeriesCatalog.h"
#include "GridItemCatalog.h"
#include "Data/WeaponCardBounds.h"
#include "NativeArtworkScale.h"
#include "ItemSeriesArt.h"
#include "ApprovedRuntimeImages.h"
#include <unordered_map>
#include <unordered_set>
#include <map>
#include <sstream>
#include "QuietCardStyle.h"
#include "RaisedButtonStyle.h"
#include "HeroFragmentGrowth.h"
#include "TitleLobbyMotion.h"
// Opaque pixel-cut surfaces keep the scene from showing through the card.
static void CardSurfaceMesh(int,int,int,int,int,int,int);
static bool CollectUiSolidRect(int,int,int,int,int);
static bool uiStaticCapture=false,uiCoverageCapture=false;
static bool DrawCachedUiArtwork(const UiAction::Icon&,int,int,int,bool);
static cocos2d::GLProgram* UiCoverageProgram();
static bool uiEquipmentPrewarming=false;
static int uiEquipmentWarmCreated=0;
static bool DrawCachedUiVisual(const std::string&,int,int,int,int,bool,const std::function<void(int,int,bool)>&);
static void CardSurface(int x,int top,int w,int h,int radius,int shape,int color){
 if(w<=0||h<=0)return;
 static const bool slow=getenv("CS_UI_SLOW_CARD_SURFACE")!=nullptr;
 if(!slow){CardSurfaceMesh(x,top,w,h,radius,shape,color);return;}
 const int r=Max(0,Min(radius,Min(w,h)/3));
 if(!r){MemRect(x,top,w,h,color);return;}
 MemRect(x,top-r,w,h-2*r,color);
 for(int row=0;row<r;++row){
  const float d=r-row-.5f;
  const int cut=shape==0?Max(0,(int)(r-std::sqrt(Max(0.f,r*r-d*d)))):r-row;
  const int left=shape==3?cut:cut,right=shape==3?0:cut;
  MemRect(x+left,top-row,w-left-right,1,color);
  MemRect(x+right,top-h+row+1,w-left-right,1,color);
 }
}
void DrawMenuBackdropCrop(cocos2d::Texture2D*,int,int,int,int,int,int,int,int);
static void PaintCastleRoomLevelArt(int castle,int room,int level,int x,int top,int width,int height,bool includeBase){
 if(castle<0||castle>=19||room<0||room>=CastleRoomGrowth::Count(castle)||width<=0||height<=0)return;
 const int part=CastleInteriorParts::Begin(castle)+room;
 const auto& p=CastleInteriorParts::Parts[part];level=CastleRoomLevelArt::Level(level);
 const float z=Min(width/(float)p.w,height/(float)p.h);
 const int w=Max(1,(int)(p.w*z)),h=Max(1,(int)(p.h*z));
 if(includeBase){
  const int base=CASTLE_INTERIOR_PART_FIRST_IMG+CastleInteriorParts::ImageIndex(part);
  if(!sprite[base])LoadImg(base);if(!sprite[base])return;
  DrawImage(p.w,p.h,0,0,x+(width-w)/2,top-(height-h)/2,false,0,0,0,0,z,sprite[base],base);
 }
 if(!level)return;
 const int img=CASTLE_ROOM_LEVEL_FIRST_IMG+castle;
 if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const int sx=(level-1)*CastleRoomLevelArt::Stride[castle],sy=CastleRoomLevelArt::Y(castle,room);
 // The native image path shares the lobby's reveal mask and tint state.
 DrawImage(p.w,p.h,sx,sy,x+(width-w)/2,top-(height-h)/2,false,0,0,0,0,z,sprite[img],img);
}
void DrawCastleRoomLevelArt(int castle,int room,int level,int x,int top,int width,int height){
 PaintCastleRoomLevelArt(castle,room,level,x,top,width,height,true);
}
void DrawCastleRoomLevelLayers(int castle,int x,int top,int width,int height){
 if(castle<0||castle>=19)return;
 const int img=PORTRAIT_INTERIOR_FIRST_IMG+castle;
 if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto native=sprite[img]->getTexture()->getContentSizeInPixels();
 // Keep the authored castle, shell and every unselected room on the base pass.
 for(int room=0;room<CastleRoomGrowth::Count(castle);++room){
  const int level=CastleMenuModel::ActualRoomLevel(robin.castleProgress,castle,room);if(level<=0)continue;
  const auto& p=CastleRoomGrowth::Room(castle,room);
  const int left=x+(int)std::lround(p.x*width/native.width),upper=top-(int)std::lround(p.y*height/native.height);
  const int w=(int)std::lround((p.x+p.w)*width/native.width)-(left-x);
  const int h=(int)std::lround((p.y+p.h)*height/native.height)-(top-upper);
  PaintCastleRoomLevelArt(castle,room,level,left,upper,w,h,false);
 }
}
// Presentation-only precious-metal glints. Independent of game/receipt clocks.
void DrawShopPremiumArtworkEffect(int x,int top,int width,int height,int rank,bool deckFrame){
 if(rank<1||width<12||height<12||x+width<clipX||x>clipX2||top<clipY2||top-height>clipY)return;
 rank=std::min(rank,3);
 static const auto born=std::chrono::steady_clock::now();
 const float seconds=std::chrono::duration<float>(std::chrono::steady_clock::now()-born).count();
 static std::vector<cocos2d::DrawNode*> pool;static unsigned lastFrame=0;static size_t slot=0;
 const unsigned currentFrame=cocos2d::Director::getInstance()->getTotalFrames();
 if(lastFrame!=currentFrame){slot=0;lastFrame=currentFrame;}
 if(slot==pool.size()){auto* node=cocos2d::DrawNode::create();node->retain();pool.push_back(node);}
 auto* shine=pool[slot++];shine->clear();
 static const float chest[][2]={{.30f,.20f},{.74f,.27f},{.22f,.69f},{.78f,.72f},{.50f,.42f}};
 static const float wall[][2]={{.13f,.20f},{.86f,.27f},{.10f,.78f},{.90f,.83f},{.50f,.13f}};
 const float scale=std::min(width,height)/154.f,cycle=4.4f-rank*.35f,life=.55f+rank*.06f;
 for(int i=0;i<rank+2;++i){
  const float age=std::fmod(seconds+i*.73f+rank*.19f,cycle);if(age>=life)continue;
  const float pulse=std::sin(age/life*3.14159265f),r=(3.f+3.f*pulse+rank*.5f)*scale;
  const float px=x+(deckFrame?wall[i][0]:chest[i][0])*width,py=top-(deckFrame?wall[i][1]:chest[i][1])*height+age*2*scale;
  if(px-r*1.5f<clipX||px+r*1.5f>clipX2||py+r*1.5f>clipY||py-r*1.5f<clipY2)continue;
  const auto star=[&](float radius,float thickness,const cocos2d::Color4F& color){
   shine->drawTriangle({px-thickness,py},{px+thickness,py},{px,py+radius},color);
   shine->drawTriangle({px-thickness,py},{px,py-radius},{px+thickness,py},color);
   shine->drawTriangle({px,py-thickness},{px-radius,py},{px,py+thickness},color);
   shine->drawTriangle({px,py-thickness},{px,py+thickness},{px+radius,py},color);
  };
  const float alpha=pulse*m_lgrpAlpha/32.f;
  star(r*1.45f,2.2f*scale,{1.f,.70f,.22f,alpha*.20f});
  star(r,std::max(.7f,1.1f*scale),{1.f,.92f,.65f,alpha*.86f});
  shine->drawDot({px,py},std::max(.7f,1.f*scale),{1.f,1.f,.95f,alpha});
 }
 AdaptiveUi::visit(shine);
}
// A continuous backlight, painted BEFORE artwork so only the surrounding aura
// and rotating rays remain visible. Geometry is clipped away from text/actions.
void DrawShopPremiumArtworkAura(int x,int top,int width,int height,int rank,bool deckFrame){
 if(rank<1||width<12||height<12)return;
 const float left=std::max(clipX,x-14),right=std::min(clipX2,x+width+14);
 const float upper=std::min(clipY,top),lower=std::max(clipY2,top-height-6);
 if(right<=left||upper<=lower)return;
 rank=std::min(rank,3);
 static const auto born=std::chrono::steady_clock::now();
 const float seconds=std::chrono::duration<float>(std::chrono::steady_clock::now()-born).count();
 static std::vector<cocos2d::DrawNode*> pool;static unsigned lastFrame=0;static size_t slot=0;
 const unsigned currentFrame=cocos2d::Director::getInstance()->getTotalFrames();
 if(lastFrame!=currentFrame){slot=0;lastFrame=currentFrame;}
 // DrawNode's vertex shader already premultiplies RGB by opacity. ONE avoids
 // applying that opacity a second time and making the backlight disappear.
 if(slot==pool.size()){auto* node=cocos2d::DrawNode::create();node->retain();node->setBlendFunc({GL_ONE,GL_ONE});pool.push_back(node);}
 auto* aura=pool[slot++];aura->clear();
 const auto polygon=[&](const cocos2d::Vec2* points,int count,const cocos2d::Color4F& color){
  cocos2d::Vec2 p[12],q[12];for(int n=0;n<count;++n)p[n]=points[n];
  for(int side=0;side<4&&count;++side){
   const float edge=side==0?left:side==1?right:side==2?lower:upper;
   const auto coordinate=[&](const cocos2d::Vec2& v){return side<2?v.x:v.y;};
   const auto inside=[&](const cocos2d::Vec2& v){return side==0||side==2?coordinate(v)>=edge:coordinate(v)<=edge;};
   int out=0;auto previous=p[count-1];bool wasInside=inside(previous);
   for(int n=0;n<count;++n){const auto current=p[n];const bool isInside=inside(current);
    if(wasInside!=isInside){const float t=(edge-coordinate(previous))/(coordinate(current)-coordinate(previous));q[out++]=previous+(current-previous)*t;}
    if(isInside)q[out++]=current;previous=current;wasInside=isInside;
   }
   count=out;for(int n=0;n<count;++n)p[n]=q[n];
  }
  if(count>=3)aura->drawSolidPoly(p,count,color);
 };
 const float cx=x+width*.5f,cy=top-height*.5f,pulse=.94f+.06f*std::sin(seconds*1.8f);
 const float rx=width*(deckFrame?.61f:.65f)*pulse,ry=height*.65f*pulse,alpha=m_lgrpAlpha/32.f;
 const auto color=[&](float angle,float opacity){
  if(rank==1)return cocos2d::Color4F(.59f,.24f,1.f,opacity*alpha);
  if(rank==2)return cocos2d::Color4F(1.f,.63f,.13f,opacity*alpha);
  const float mix=.5f+.5f*std::sin(angle+seconds*.7f);
  return cocos2d::Color4F(.68f+.32f*mix,.22f+.50f*mix,1.f-.72f*mix,opacity*alpha);
 };
 for(int ring=0;ring<8;++ring){
  const float r=1.f-ring*.09f,opacity=(rank==1?.018f:rank==2?.047f:.068f)*(1.f+ring*.025f);
  for(int n=0;n<32;++n){const float a=n*6.2831853f/32,b=(n+1)*6.2831853f/32;
   const cocos2d::Vec2 tri[]={{cx,cy},{cx+std::cos(a)*rx*r,cy+std::sin(a)*ry*r},{cx+std::cos(b)*rx*r,cy+std::sin(b)*ry*r}};
   polygon(tri,3,color((a+b)*.5f,opacity));
  }
 }
 if(rank>=2)for(int n=0;n<(rank==3?12:8);++n){
  const float a=seconds*.18f+n*6.2831853f/(rank==3?12:8),spread=rank==3?.09f:.065f;
  const cocos2d::Vec2 ray[]={{cx+std::cos(a)*rx*.25f,cy+std::sin(a)*ry*.25f},
   {cx+std::cos(a-spread)*rx,cy+std::sin(a-spread)*ry},
   {cx+std::cos(a)*rx*1.08f,cy+std::sin(a)*ry*1.08f},
   {cx+std::cos(a+spread)*rx,cy+std::sin(a+spread)*ry}};
  polygon(ray,4,color(a,(rank==3?.24f:.15f)*(.85f+.15f*std::sin(seconds+n))));
 }
 AdaptiveUi::visit(aura);
}
// Connected castle walls and a corner spire; cells remain the live BattleShape.
void DrawBattleGridProductArtwork(int expansion,int x,int top,int width,int height){
 if(width<1||height<1)return;
 const int tier=std::max(1,std::min(4,expansion))-1;
 static const char* paths[]={"res/battle-deck-castle-tier-1-v5.png","res/battle-deck-castle-tier-2-v5.png","res/battle-deck-castle-tier-3-v5.png","res/battle-deck-castle-tier-4-v5.png"};
 auto* frame=cocos2d::Director::getInstance()->getTextureCache()->addImage(paths[tier]);if(!frame)return;
 frame->setAliasTexParameters();const auto native=frame->getContentSizeInPixels();
 const float scale=std::min(width/native.width,height/native.height);
 const int w=(int)(native.width*scale),h=(int)(native.height*scale),left=x+(width-w)/2,upper=top-(height-h)/2;
 // Three UI slices reserve most vertical space for the live deck, while the
 // connected battlements/spire and gate remain compact decorative caps.
 const int sy1=(int)(native.height*.43f),sy2=(int)(native.height*.72f);
 const int cap=(int)(h*.31f),foot=(int)(h*.18f),bay=h-cap-foot;
 if(expansion==4)DrawShopPremiumArtworkAura(left,upper,w,h,3,true);
 DrawMenuBackdropCrop(frame,0,0,(int)native.width,sy1,left,upper,w,cap);
 DrawMenuBackdropCrop(frame,0,sy1,(int)native.width,sy2-sy1,left,upper-cap,w,bay);
 DrawMenuBackdropCrop(frame,0,sy2,(int)native.width,(int)native.height-sy2,left,upper-cap-bay,w,foot);
 DrawAccountBattleGridPreview(expansion,left+(int)(w*.17f),upper-cap-8,std::max(1,(int)(w*.69f)),std::max(1,bay-16));
 if(expansion>=3)DrawShopPremiumArtworkEffect(left,upper,w,h,expansion-1,true);
}
// Unframed 64px pixel shortcuts share a small palette and coarse material highlights.
void DrawLobbyShortcutArtwork(int x,int top,int size,int tag){
 const int saved=baseColor;const float z=size/64.f;
 bool heroPackage=tag==32; // Package index 14 is hero growth; index 13 is treasure.
#ifdef GAMEDEBUG
 if(getenv("CS_HERO_PACKAGE_ICON_BEFORE"))heroPackage=false;
#endif
 if(heroPackage){
  int who=0;for(int h=0;h<3;++h)if(ProgressionHasClaimable(3+h)){who=h;break;}
  // Match the existing hero-growth destination's first claimable/default hero.
  static const char* paths[]={"res/product-banner-robin.png","res/product-banner-diana.png","res/product-banner-maxx.png"};
  auto* texture=cocos2d::Director::getInstance()->getTextureCache()->addImage(paths[who]);
  if(texture){texture->setAliasTexParameters();const auto dim=texture->getContentSizeInPixels();const float scale=std::min(size/dim.width,size/dim.height);
   DrawMenuBackdropCrop(texture,0,0,(int)dim.width,(int)dim.height,x+(int)((size-dim.width*scale)/2),top-(int)((size-dim.height*scale)/2),(int)(dim.width*scale),(int)(dim.height*scale));SetColor(saved);return;}
 }
 UiSolidBatch solids;
 const auto box=[&](int a,int b,int w,int h,int c){MemRect(x+(int)(a*z),top-(int)(b*z),std::max(1,(int)(w*z)),std::max(1,(int)(h*z)),baseColor?baseColor:c);};
 if(tag==36){ // Red postbox, letter slot and a single bright envelope.
  box(10,11,46,43,0x171923);box(15,7,36,48,0x171923);box(13,12,40,39,0xB92E35);
  box(14,14,3,36,0xFF9470);box(17,16,32,3,0xEA6452);box(45,19,6,29,0x852932);
  box(18,9,30,5,0xFFAE7C);box(15,15,6,32,0xE95049);box(25,22,20,7,0x54232C);
  box(27,24,16,2,0x1B1C26);box(26,33,18,12,0xFFF0C9);box(29,35,12,2,0xD59D70);
  box(32,37,6,2,0xD59D70);box(27,34,16,2,0xFFFFE6);box(27,43,16,2,0xB98358);
  box(18,48,31,4,0x73232B);box(20,49,24,2,0xE15845);box(26,53,16,7,0x562E37);box(20,59,28,3,0x171923);
 }else if(tag==0){ // Attendance calendar: one strong check, no miniature text.
  box(8,12,48,44,0x171923);box(11,15,42,38,0xFFF0CD);box(11,15,42,11,0xDC4A3C);
  box(12,28,3,21,0xFFFFEB);box(49,28,3,23,0xB48552);box(15,29,34,20,0xF4DFA8);
  box(13,16,38,3,0xFF9A68);box(13,21,38,3,0xAA342B);box(14,27,36,3,0xD9B77A);box(18,7,5,13,0x171923);box(41,7,5,13,0x171923);
  box(19,8,3,9,0xFFE08A);box(42,8,3,9,0xFFE08A);
  box(19,37,6,6,0x46794F);box(24,42,6,6,0x46794F);box(29,37,6,6,0x46794F);box(34,32,6,6,0x46794F);
  box(12,51,40,3,0xD39B58);
 }else if(tag>=18){ // Substantial gift box, broad ribbon and two simple bow loops.
  const int colors[]={0xDA7740,0x418FC6,0x9673C6,0x4FA67C};const int face=colors[(tag-18)%4];
  box(9,24,46,33,0x171923);box(12,27,40,27,face);box(13,29,5,22,0xF0B968);
  box(7,20,50,12,0x171923);box(10,23,44,6,face);box(29,22,9,32,0xFFE099);
  box(16,8,15,14,0x171923);box(34,8,15,14,0x171923);box(19,11,9,8,0xF2BC62);box(37,11,9,8,0xF2BC62);
  box(28,15,10,10,0xFFE099);box(39,33,11,18,0xA94D2E);box(18,33,10,17,0xE8974E);
  box(12,24,15,2,0xFFD78C);box(39,24,13,2,0xFFD78C);box(30,26,2,25,0xFFF3BA);
  box(35,28,3,23,0xD29A43);box(20,12,7,2,0xFFF0A9);box(38,12,7,2,0xFFF0A9);
  box(12,52,40,3,0x75412D);
  if(tag>18){solids.finish();const int icons[]={ICON_STAR,ICON_EVENT_THOR,ICON_EVENT_BLUEJEWEL,ICON_EVENT_CROWN};DrawIcon(icons[(tag-18)%4],x+(int)(18*z),top-(int)(32*z),18*z/(float)ITEMICONSIZE,0,false,false,true);}
 }else{
  static const int icons[]={ICON_EVENT_CROWN,ICON_EVENT_BLUEFLAG,ICON_EVENT_CLOVER,ICON_EVENT_REDBOOK,ICON_EVENT_SWORD,ICON_EVENT_MUSHROOM,ICON_EVENT_TROPHY,ICON_EVENT_GOLDSHEILD,ICON_EVENT_2SWORD,ICON_EVENT_HEART,ICON_EVENT_REDJEWEL,ICON_EVENT_GREENPOUCH,ICON_EVENT_CLOCK,ICON_EVENT_REDFLAG,ICON_EVENT_KEY,ICON_EVENT_BLUEJEWEL,ICON_EVENT_THOR};
  solids.finish();DrawIcon(icons[std::max(0,std::min(16,tag-1))],x+size/8,top-size/8,(size*3/4)/(float)ITEMICONSIZE,0,false,false,true);
 }
 SetColor(saved);
}
static bool DrawNativeCardScene(int x,int top,int w,int h,int radius,int shape,int backgroundIndex){
 if(w<=0||h<=0)return false;
 const int img=CARDBG_IMG;if(!sprite[img])LoadImg(img);
 cocos2d::Texture2D* texture=sprite[img]?sprite[img]->getTexture():nullptr;
 if(!texture)return false;
 const int sw=198,sh=288,index=Max(0,Min(16,backgroundIndex));
 const float z=Max(w/(float)sw,h/(float)sh);
 const int cropW=Min(sw,Max(1,(int)(w/z))),cropH=Min(sh,Max(1,(int)(h/z)));
 const int sx=(index%5)*sw+(sw-cropW)/2,sy=(index/5)*sh+(sh-cropH)/2;
 const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2;
 static const bool slow=getenv("CS_UI_SLOW_CARD_SURFACE")!=nullptr;
 static std::vector<cocos2d::V3F_C4B_T2F> vertices;
 static std::vector<unsigned short> indices;
 vertices.clear();indices.clear();
 const unsigned char opacity=(unsigned char)(m_lgrpAlpha*255/32);
 const float premultiply=texture->hasPremultipliedAlpha()?opacity/255.f:1.f;
 const int tint=baseColor?baseColor:0xFFFFFF;
 const cocos2d::Color4B fill((unsigned char)(((tint>>16)&255)*premultiply),(unsigned char)(((tint>>8)&255)*premultiply),(unsigned char)((tint&255)*premultiply),opacity);
 const auto band=[&](int left,int upper,int width,int height){
  clipX=Max(cx,left);clipX2=Min(cx2,left+width);clipY=Min(cy,upper);clipY2=Max(cy2,upper-height);
  if(clipX2<=clipX||clipY<=clipY2)return;
  if(slow){DrawMenuBackdropCrop(texture,sx,sy,cropW,cropH,x,top,w,h);return;}
  const int l=Max(x,clipX),r=Min(x+w,clipX2),t=Min(top,clipY),b=Max(top-h,clipY2);if(l>=r||t<=b)return;
  const unsigned short first=(unsigned short)vertices.size();
  const float xy[4][2]={{(float)l,(float)t},{(float)r,(float)t},{(float)r,(float)b},{(float)l,(float)b}};
  for(const auto& p:xy){cocos2d::V3F_C4B_T2F v;v.vertices={p[0],p[1],0};v.colors=fill;v.texCoords={(sx+(p[0]-x)*cropW/w)/texture->getPixelsWide(),(sy+(top-p[1])*cropH/h)/texture->getPixelsHigh()};vertices.push_back(v);}
  for(int i:{0,1,2,0,2,3})indices.push_back(first+i);
 };
 const int r=Max(0,Min(radius,Min(w,h)/3));
 band(x,top-r,w,h-2*r);
 for(int row=0;row<r;++row){const float d=r-row-.5f;
  const int cut=shape==0?Max(0,(int)(r-std::sqrt(Max(0.f,r*r-d*d)))):r-row;
  const int right=shape==3?0:cut;
  band(x+cut,top-row,w-cut-right,1);band(x+right,top-h+row+1,w-cut-right,1);
 }
 clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;
 if(!slow&&!vertices.empty()){
  static std::vector<cocos2d::Sprite*> pool;static unsigned stamp=~0u;static size_t slot=0;
  const unsigned frame=cocos2d::Director::getInstance()->getTotalFrames();if(stamp!=frame){stamp=frame;slot=0;}
  if(slot==pool.size()){auto* q=cocos2d::Sprite::createWithTexture(texture);q->retain();pool.push_back(q);}
  auto* q=pool[slot++];q->setTexture(texture);q->cocos2d::Node::setContentSize({(float)DX,(float)DY});q->setAnchorPoint({0,0});q->setPosition({0,0});q->setScale(1);q->setColor(cocos2d::Color3B::WHITE);q->setOpacity(255);
  q->setGLProgram(cocos2d::GLProgramCache::getInstance()->getGLProgram(grayScale?"grayscale":cocos2d::GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP));
  cocos2d::TrianglesCommand::Triangles triangles;triangles.verts=vertices.data();triangles.indices=indices.data();triangles.vertCount=(int)vertices.size();triangles.indexCount=(int)indices.size();
  cocos2d::PolygonInfo info;info.setTriangles(triangles);info.setRect(cocos2d::Rect(0,0,(float)DX,(float)DY));q->setPolygonInfo(info);
  if(uiCoverageCapture){if(auto* coverage=UiCoverageProgram())q->setGLProgram(coverage);}
  AuditDrawnTexture(texture);VisitConversationSceneSprite(q);
 }
 return true;
}
void DrawUnitCardFrame(int x,int top,int w,int h,int rank,bool selected,bool locked){
 if(w<16||h<20)return;
 const int p=Max(1,DX/640),r=Max(6*p,Min(w,h)/12);
 const int colors[]={0x77B7DE,0x7BAFE7,0xB38BEA,0xE9BA5F,0xE9A3E1,0xF0D17C};
 const int rim=locked?0x8698AA:selected?0xFFE284:colors[Max(0,Min(5,rank-1))];
 CardSurface(x,top-4*p,w,h,r,0,0x090F1A);
 CardSurface(x,top,w,h-3*p,r,0,0x1A273D);
 CardSurface(x+p,top-p,w-2*p,h-5*p,r-p,0,0xE5F0F6);
 CardSurface(x+3*p,top-3*p,w-6*p,h-9*p,Max(0,r-3*p),0,rim);
 CardSurface(x+6*p,top-6*p,w-12*p,h-15*p,Max(0,r-6*p),0,locked?0x34465B:0x28557C);
 const int body=Max(1,h-21*p);
 for(int band=0;band<8;++band){
  const int shade=locked?0x34465B:0x28557C;
  const int step=band*2;
  MemRect(x+7*p,top-9*p-band*body/8,w-14*p,Max(1,body/8),shade+step*0x010101);
 }
 const int footer=Min(h/3,48*p);
 MemRect(x+6*p,top-h+footer+8*p,w-12*p,footer,0x192C46);
 if(selected)MemRect(x+r,top-2*p,w-2*r,2*p,0xFFF4B8);
}
std::string CrewCollectionDisplayName(const char* name,int width,float zoom){
 static std::unordered_map<std::string,std::string> cache;
 const std::string full=GameLocalization::render(name?name:""),key=full+"\n"+std::to_string(option.language)+":"+std::to_string(width)+":"+std::to_string((int)(zoom*1000));
 GameLocalization::RawScope localizedName;
 const auto found=cache.find(key);if(found!=cache.end())return found->second;
 std::string stem=full,shown=full;
 const float textZoom=UiTextSizeZoom(PixelTextStyle::Small)*zoom;
 const int twoLines=(int)std::ceil(2*UiTextLineHeight(textZoom));
 while(!stem.empty()&&UiWrappedTextHeight(shown.c_str(),width,textZoom)>twoLines){
  size_t cut=stem.size()-1;while(cut>0&&((unsigned char)stem[cut]&0xC0)==0x80)--cut;
  stem.resize(cut);shown=stem+"...";
 }
 cache.emplace(key,shown);return shown;
}
void DrawCrewCollectionFrame(int x,int top,int w,int h,int rank,bool locked){
 const float z=h/216.f;const int p=Max(1,DX/640),r=Max(4,(int)(8*z));
 const int rim=locked?0x607383:QuietCard::Color(rank);
 CardSurface(x,top-4*p,w,h,r,0,0x070E17);
 CardSurface(x,top,w,h-3*p,r,0,0x0D1B29);
 CardSurface(x+p,top-p,w-2*p,h-5*p,r-p,0,rim);
 CardSurface(x+4*p,top-4*p,w-8*p,h-11*p,Max(0,r-4*p),0,0x102330);
 const int body=Min(h-16*p,(int)(126*z));
 for(int band=0;band<10;++band){
  const int shade=locked?0x263642:0x2B4E68,step=(9-band)*2;
  MemRect(x+6*p,top-6*p-band*(body-6*p)/10,w-12*p,Max(1,(body-6*p)/10),shade+step*0x010101);
 }
 MemRect(x+8*p,top-7*p,w-16*p,p,locked?0x8B9AA5:0xCCE7EF);
 MemRect(x+5*p,top-12*p,p,body-20*p,locked?0x687C8A:0x8DBDD0);
 const int alpha=m_lgrpAlpha;SetAlpha(alpha*8/32);
 CardSurface(x+w/4,top-(int)(45*z),w/2,(int)(66*z),Min(w/4,(int)(33*z)),0,locked?0x5F7180:0x90D6EA);SetAlpha(alpha);
 const int foot=top-body;
 MemRect(x+4*p,foot,w-8*p,Max(1,h-body-7*p),0x10202D);
 MemRect(x+8*p,foot,w-16*p,p,locked?0x455968:rim);
}
void DrawUnitCardProgress(int x,int top,int w,int h,long long have,long long need){
 if(w<8||h<6)return;
 char amount[80];if(need>0)snprintf(amount,sizeof(amount),"%lld / %lld",have,need);else snprintf(amount,sizeof(amount),"MAX");
 BarUi::View bar;bar.x=x;bar.top=top;bar.w=w;bar.h=h;bar.frameHeight=h;bar.text=amount;
 bar.progress=need>0?(float)std::min(1.,std::max(0.,have/(double)need)):1.f;
 bar.fillColor=need>0&&have>=need?0x45DF32:0x2CA6EE;bar.fontPixels=Min(18,Max(10,h-3));
 BarDraw(bar);
}

void DrawIllustratedCardFrame(int x,int top,int w,int h,int rank,bool selected,int itemType,int backgroundIndex,int borderTint){
 if(w<8||h<8)return;
 const bool equipment=itemType>=ITEM_SWORD&&itemType<ITEM_NECK;
 if(!uiStaticCapture&&equipment&&rank>=1&&rank<=6&&backgroundIndex==rank-1&&borderTint<0&&baseColor==0&&grayScale==0
  &&(uiEquipmentPrewarming||(drawHandle==MD_LOBBY&&curMenu==MENU_COLLECTIONS&&popUpCnt>0&&x>=clipX&&x+w<=clipX2&&top<=clipY&&top-h-4*Max(1,DX/640)>=clipY2))){
  std::ostringstream key;key<<"equipment:"<<w<<':'<<h<<':'<<rank<<':'<<selected<<':'<<DX;
  if(DrawCachedUiVisual(key.str(),x,top,w,h,uiEquipmentPrewarming,[=](int left,int upper,bool){DrawIllustratedCardFrame(left,upper,w,h,rank,selected,ITEM_SWORD,backgroundIndex,-1);})||uiEquipmentPrewarming)return;
 }
 const int p=Max(1,DX/640),edge=Max(2*p,Min(6*p,Min(w,h)/24));
 const bool gold=itemType==ITEM_GOLD,energy=itemType==ITEM_HEART;
 const bool material=itemType>=ITEM_GEM&&itemType<=ITEM_QUEST;
 const int shape=gold?0:energy?3:material?2:1;
 const int radius=material?0:Max(3*p,Min(w,h)/(gold?5:12));
 const int border=borderTint>=0?borderTint:gold?0xD7AF66:energy?0xE3C457:QuietCard::Color(rank);
 const int fill=gold?0x322A1C:energy?0x2E2C1B:material?0x2B2531:0x202B37;
 const int motif=gold?0x443A25:energy?0x434028:material?0x3C3343:0x2C3A48;
 CardSurface(x,top,w,h,radius,shape,0x0D141B);
 CardSurface(x+p,top-p,w-2*p,h-2*p,Max(0,radius-p),shape,border);
 const int inset=edge+p,iw=w-2*inset,ih=h-2*inset;
 CardSurface(x+inset,top-inset,iw,ih,Max(0,radius-inset),shape,fill);
 // Original 198x288 card atlas cells; preserve the item's native background selection.
 const int alpha=m_lgrpAlpha;
 if(DrawNativeCardScene(x+inset,top-inset,iw,ih,Max(0,radius-inset),shape,backgroundIndex)){
  SetAlpha(alpha*10/32);CardSurface(x+inset,top-inset,iw,ih,Max(0,radius-inset),shape,fill);
  // A quiet lower band preserves labels and quantity meters over the room floor.
  SetAlpha(alpha*23/32);const int band=Max(8*p,ih/4),savedTop=clipY;
  clipY=Min(clipY,top-h+inset+band);
  CardSurface(x+inset,top-inset,iw,ih,Max(0,radius-inset),shape,fill);clipY=savedTop;
  SetAlpha(alpha);
 }else if(iw>16*p&&ih>20*p){MemRect(x+inset+iw/8,top-h+inset+ih/4,iw*3/4,2*p,motif);}
 // The narrow top highlight reads as a solid bar rather than a hairline.
 const int rail=Max(radius,edge*2);
 if(w>2*rail)MemRect(x+rail,top-p,w-2*rail,p,borderTint>=0?border:0xD8D0B9);
 const int count=QuietCard::Rank(rank),tick=Max(2,Min(5,w/24));
 if(w>60*p)for(int k=0;k<count;++k)MemRect(x+w-Max(inset,radius)-(k+1)*(tick+2*p),top-h+inset+3*p,tick,2*p,border);
 if(material){
  for(int side=0;side<2;++side)for(int end=0;end<2;++end){
   const int cx=side?x+w-edge-p:x+p,cy=end?top-h+edge+p:top-p;
   MemRect(cx,cy,edge,edge,border);
  }
 }
 if(selected){
  const int len=Min(12*p,Min(w,h)/4),offset=Max(p,radius);
  MemRect(x+offset,top-p,len,2*p,0xFFF0BC);
  MemRect(x+w-offset-len,top-h+3*p,len,2*p,0xFFF0BC);
 }
}
void DrawQuietCardFrameColor(int x,int top,int w,int h,int rank,bool selected,int itemType,int borderTint){
 DrawIllustratedCardFrame(x,top,w,h,rank,selected,itemType,QuietCard::Rank(rank)-1,borderTint);
}
void DrawQuietCardFrame(int x,int top,int w,int h,int rank,bool selected,int itemType){
 DrawQuietCardFrameColor(x,top,w,h,rank,selected,itemType,-1);
}
// Castle room/facade overlays share the registered body silhouette.
#include "Data.h"
#include "Data/SwordSprites.h"
#include "BattleMobileCastle.h"
// The duel scene and live resource cards share the player's grid-top rail anchor.
#include "Data/InventoryCannonSprites.h"
#include "Data/HybridSd3d.h"
#include "Data/HybridCastleFleet.h"
#include "Data/MountedCannonSprites.h"
#include "Data/IndividualCastleV4.h"
#include "AuthoredCastleTone.inc"
#include "StageBackgroundSeam.inc"
#include "CastleRoomUpgradeBlend.inc"
#include "CastleFacilityTone.inc"
#include "LobbyCampLighting.inc"
#include "CastleAmbientShader.inc"
#include "RapidBarrelEffect.inc"
static void ApplyRasterFilter(cocos2d::Sprite* s,int index) {
 const bool regional=index>=STAGEBG_FIRST_IMG && index<STAGEBG_FIRST_IMG+STAGEBG_PER_REGION*STAGEBG_REGION_CNT && (index-STAGEBG_FIRST_IMG)%STAGEBG_PER_REGION<3;
 const bool smooth=index==MENU_RENEWAL_ROOM_IMG||index==MENU_RENEWAL_DUNGEON_IMG||regional||IsAuthoredCastleImage(index)||(index>=HYBRID_PARTS_IMG && index<=HYBRID_FLEET_LAST_IMG) || index==TITLE_IMG ||
   (index>=LOBBY_NAV_SHOP_IMG && index<=LOBBY_NAV_DUNGEON_IMG);
 // Retouched grid equipment and held swords use the character sprite filter.
 if(smooth || (index>=BOX0_IMG&&index<=BOX32_IMG) || (index>=SHOP_GEM_BUNDLE_FIRST_IMG&&index<SHOP_GEM_BUNDLE_FIRST_IMG+6) || index==TURRET_IRONBALL_IMG || (index>=ITEM_SERIES_FIRST_IMG&&index<=ITEM_SERIES_LAST_IMG))s->getTexture()->setAntiAliasTexParameters();else s->getTexture()->setAliasTexParameters();
}

static_assert(sizeof(textId) / sizeof(textId[0]) == TEXT_LENGTH,
    "Text.h must include every image-name slot declared in ImgDef.h");

//배경 시계의 실체. 헤더는 extern 으로만 들고 있다 - 까닭은 거기 적어 두었다.
namespace StageBg {
float s_travel = 0.0f;
double s_totalTravelSeconds = 0.0;
float s_clock  = 0.0f;
int   s_region = 0;
int s_scene=0;
int   s_regionPick = -1;
//몇 바퀴째인가(0~6). 열다섯 지역을 한 번 다 돌면 한 단 오른다.
//그 단이 곧 몬스터 색이고, 배경도 같은 색으로 물든다.
int   s_cycleColor = 0;
}

void BattleMobileCastleUpdate(float delta)
{
	BattleMobileCastle::Update(delta);
}

void StageBridgeHpDraw(void)
{
	if (drawHandle != MD_PLAY) return;
	const int inventoryWidth=GetStageInventoryWidth();
	BattleMobileCastle::DrawDuelHpBars(GetStageSceneGroundY(),inventoryWidth);
	StageHeroUltDraw();
}

void DrawFortressStatusCard(int x,int y,int width,long long hp,long long maxHp,long long shield,long long maxShield,const char* title)
{
 BattleMobileCastle::DrawDuelHpBar(x,y,width,hp,maxHp,title,false,shield,maxShield);
}

void DrawInventoryCannonIcon(int castle,int level,int x,int y,int width,int height)
{
 if(castle<0||castle>=10||width<=0||height<=0)return;
 (void)level;const int img=PORTRAIT_TURRET_FIRST_IMG+castle;
 if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto f=sprite[img]->getTexture()->getContentSizeInPixels();
 const float z=Min(width/f.width,height/f.height);
 DrawImage((int)f.width,(int)f.height,0,0,x+(width-f.width*z)/2,y-(height-f.height*z)/2,false,0,0,0,0,z,sprite[img],img);
}
void DrawInventoryCannonThumbnail(int castle,int level,int x,int y,int width,int height)
{
 DrawInventoryCannonIcon(castle,level,x,y,width,height);
}

//배경이 흐르는 시계. 로비 · 출정 준비 · 전투가 같은 선로를 쓰므로
//화면과 상관없이 한 자리에서 굴린다.
//
//[언제 달리나]
//성은 열차다. 바퀴는 늘 돈다(WheelAngleNow 가 frame 만 본다). 그러니
//선로도 늘 흘러야 한다 - 바퀴는 도는데 땅이 서 있으면 헛도는 것으로
//보인다.
//
//예전에는 자동 전투가 켜졌을 때만 흘렸다. 그러면 웨이브 사이 룰렛이
//열릴 때마다 세계가 멈춰 섰다. 싸움은 달리면서 하는 것이고, 무엇을
//살지 고르는 동안에도 열차는 간다.
//배경 세트를 눈으로 넘겨 보는 버튼. GAMEDEBUG 에서만 Core::Run 이 부른다.
//
//지역은 판 번호가 정하므로(StageBg::SetRegionForStage) 그냥은 지금 판의
//지역 하나밖에 못 본다. 일곱 벌을 다 확인하려면 잠시 붙잡을 길이 있어야
//한다. 한 바퀴 돌면 다시 판을 따르는 자리로 돌아온다.
//
//맨 마지막에 그려 무엇에도 안 가린다. 터치도 마지막에 걸어 두므로
//(GetTouchFunc 가 늦게 등록된 것부터 찾는다) 아래에 깔린 것에 안 먹힌다.
void StageBgDebugNextRegion(void)
{
	StageBg::DebugNextRegion();
}
void StageBgDebugNextBackdrop(void){
 StageBg::s_regionPick=(StageBg::CurRegion()+1)%STAGEBG_REGION_CNT;
 StageBg::s_region=StageBg::s_regionPick;
}

static bool sDebugControlsOpen=false;
void DebugControlsToggle(void){
 if(getenv("CS_HIDE_DEBUG")){sDebugControlsOpen=false;return;}
#if defined(CS_STEAM_PC)
 return;
#endif
 sDebugControlsOpen=!sDebugControlsOpen;
 if(!sDebugControlsOpen)LobbyCastleDebugEnd();
 else if(drawHandle==MD_LOBBY){
  if(!LobbyCastleDebugActive())LobbyCastleDebugCommand(TOUCH_FUNC_LOBBY_CASTLE_DEBUG);
  LobbyCastleDebugCommand(TOUCH_FUNC_LOBBY_CASTLE_HIDE);
 }
}
bool DebugControlsOpen(void){
 if(getenv("CS_HIDE_DEBUG"))return false;
#if defined(CS_STEAM_PC)
 return false;
#endif
#ifdef GAMEDEBUG
 return sDebugControlsOpen;
#else
 return false;
#endif
}
void SceneBackgroundReviewAt(int sample){
 if(!getenv("CS_CASTLE_REVIEW_PATH"))return;
 StageBg::s_regionPick=0;
 StageBg::s_travel=(1088.0f/15.4f)*(sample*.25f);
}
bool AllRegionBackgroundReviewAt(int sample){
 if(!getenv("CS_CASTLE_REVIEW_PATH"))return false;
 StageBg::s_regionPick=StageBg::s_region=sample/2;
 StageBg::s_travel=(1088.0f/15.4f)*(sample%2?.98f:.18f);
 for(int slot=0;slot<5;++slot){
  const int img=StageBg::Img(slot);if(!sprite[img])LoadImg(img);
  if(!sprite[img] || sprite[img]->getContentSize().width<2)return false;
 }
 return true;
}
void StageBgDebugDrawButton(void)
{
 if(MergeRoulettePreparationOpen())return;
#ifndef GAMEDEBUG
 return;
#endif
#if defined(CS_STEAM_PC)
 return;
#endif
 if(SharedRewardOpen()||CastleConstructionPresentationActive()||RailStoryConversationActive()||RailStoryConversationReturning())return;
 if(getenv("CS_HIDE_DEBUG"))return;
 if(drawHandle!=MD_LOBBY && drawHandle!=MD_PLAY && !getenv("CS_DEBUG_CONTROLS"))return;
 //손가락으로 누르는 크기다. 높이 24단위(48px) 아래로 내려가면 터치가 자주 빗나간다.
 const int y=drawHandle==MD_LOBBY?(AdaptiveUi::wideLobby()?AdaptiveUi::lobbyRailTop()-(int)(140*AdaptiveUi::lobbyUiScale()):DY-AdaptiveUi::portraitTopInset(DX,DY)-272*DX/640):DY-30*_2X,h=24*_2X;
 DrawUiButton(4*_2X,y,48*_2X,h,sDebugControlsOpen?"닫기":"디버그",TOUCH_FUNC_DEBUG_TOGGLE,sDebugControlsOpen);
 if(!sDebugControlsOpen)return;
 LobbyCastleDebugDraw();RailDayDebugDraw();
 if(drawHandle==MD_LOBBY){
  const bool all=MergeRouletteDebugAllCrew();
  DrawUiButton(4*_2X,y-h-3*_2X,80*_2X,h,all?"동료 전원 끄기":"동료 전원",TOUCH_FUNC_DEBUG_ALLCREW,all);
 }
 DrawUiButton(56*_2X,y,44*_2X,h,"PVP",TOUCH_FUNC_PVP_TEST);
 DrawUiButton(104*_2X,y,54*_2X,h,"최대 강화",TOUCH_FUNC_DEBUG_MAXSTATUS);
 DrawUiButton(162*_2X,y,48*_2X,h,"적 공격",TOUCH_FUNC_DEBUG_ENEMYATTACK);
 if(drawHandle==MD_LOBBY)return; // Backgrounds are selected by tapping the backdrop.
	char str[32];

	//왼쪽 위. 오른쪽 같은 높이에는 제목 화면의 이어하기 카드가 있어서,
	//마지막에 등록되는 이 버튼이 그 터치를 가로챈다. 왼쪽 그 자리는 버전
	//글자뿐이라 눌릴 것이 없다.
	const int w = 96 * _2X;
	const int x = 4 * _2X;
	const int backgroundY = y-h-3*_2X;
	const int pick = StageBg::DebugRegionPick();

	if (pick >= 0)
		sprintf(str, "배경 %d 고정", pick + 1);
	else
		sprintf(str, "배경 %d (판)", StageBg::CurRegion() + 1);

	//붙잡아 둔 동안은 켜진 것으로 보인다. 색을 따로 쓰지 않는다 - 디버그
	//버튼도 다른 버튼과 같은 것이어야 어느 것이 눌리는지 한눈에 읽힌다.
	DrawUiButton(x, backgroundY, w, h, str, TOUCH_FUNC_DEBUG_STAGEBG, pick >= 0);
}

//배경이 지금까지 흘려보낸 거리. 바퀴가 이 거리를 굴러야 미끄러지지 않는다.
float StageBgRailTravelPx(void)
{
	return StageBg::RailTravelPx();
}

void StageBgUpdate(float delta)
{
	static bool loadedDistance = false;
	static double lastSavedDistance = 0.0;
	static float defaultsRetrySeconds = 0.0f;
	cocos2d::UserDefault* defaults = nullptr;
	defaultsRetrySeconds -= Max(0.0f, delta);
	if (defaultsRetrySeconds <= 0.0f) {
		defaults = cocos2d::UserDefault::getInstance();
		// Missing/unwritable storage returns null on Windows. Retry at most
		// once a second while it is unavailable, without stopping the world.
		if (!defaults) {
			defaultsRetrySeconds = 1.0f;
			static bool warned = false;
			if (!warned) { CCLOG("Castle travel settings unavailable; retaining session distance"); warned = true; }
		}
	}
	if (!loadedDistance && defaults) {
		const double saved = defaults->getDoubleForKey("castle_total_travel_seconds_v1", 0.0);
		// Include travel accumulated while storage was temporarily unavailable.
		StageBg::s_totalTravelSeconds += saved;
		lastSavedDistance = saved;
		loadedDistance = true;
		CCLOG("Castle travel settings loaded");
	}
	StageBg::SetRegionForStage(robin.stage);
	const float before = StageBg::s_travel;
	//몬스터가 서 있으면 멈춘다(StageCastleRolling). 전에는 판에 들어와
	//있기만 하면 흘러서, 한 마리와 오래 싸울수록 이동거리가 늘었다.
	StageBg::Update(delta, StageCastleRolling());
	StageBg::s_totalTravelSeconds += StageBg::s_travel - before;
	if (defaults && loadedDistance && StageBg::s_totalTravelSeconds - lastSavedDistance >= 10.0) {
		defaults->setDoubleForKey(
			"castle_total_travel_seconds_v1", StageBg::s_totalTravelSeconds);
		defaults->flush();
		lastSavedDistance = StageBg::s_totalTravelSeconds;
	}
}

//타격 줌을 잠시 꺼두는 중첩 카운터. 월드를 그리는 도중이지만 좌표가 이미
//화면 절대좌표인 것들(전체화면 이펙트, 레터박스, DX/2 기준으로 놓는 강타격 연출)에 쓴다.
//이런 것들에 월드 변환을 걸면 줌 중심에서 멀수록 크게 밀려나고, 소프트웨어 클리핑이
//밀려난 좌표로 텍스처 사각형을 다시 잡으면서 화면이 통째로 뭉개진다.
static int hitZoomHold = 0;

void HitZoomPause(void)
{
	hitZoomHold++;
}

void HitZoomResume(void)
{
	if (hitZoomHold > 0)
		hitZoomHold--;
}

//공격 줌/연출 줌이 걸려 있는가. 월드를 그리는 중이고 배율이 1이 아닐 때만 좌표를 손댄다.
//1.0f와의 비교는 부동소수 오차 때문에 여유를 준다. 안 그러면 줌이 다 풀린 뒤에도
//곱셈이 계속 걸려 화면 전체가 1픽셀씩 미세하게 떨린다.
bool HitZoomOn(void)
{
 if(battleSceneZoom>1.001f)return worldDrawing&&!hitZoomHold&&gRenderTarget==gScreenBuffer;

	//3일 보스전은 로빈과 여섯 동료, 보스를 한눈에 보면서 조작하는 모드다.
	//공격/스킬/상태이상 포커스가 걸려도 월드 확대는 적용하지 않는다.
	//판 전투(MD_PLAY)도 뺀다. 한 자리에 서서 서로 치는 싸움이라 칠
	//때마다 화면이 커졌다 작아지면 발판과 격자까지 같이 흔들린다.
	return drawHandle != MD_BOSSRAID && drawHandle != MD_PLAY
		&& worldDrawing && !hitZoomHold && (hitZoom > 1.001f);
}

//화면좌표를 타격 줌이 걸린 자리로 옮긴다. 줌 중심에서 hitZoom배 만큼 밀어낸다.
//스프라이트의 배율(zoom)은 호출한 쪽에서 따로 곱한다.
void HitZoomPoint(int* x, int* y)
{
	if (!HitZoomOn())
		return;

	*x = (int)(hitZoomCX + ((float)*x - hitZoomCX) * hitZoom);
	*y = (int)(hitZoomCY + ((float)*y - hitZoomCY) * hitZoom);
}

//줌 중심을 옮긴다. 인자는 화면좌표다.
//이미 줌이 걸려 있으면 새 지점으로 반쯤만 당겨온다. 그대로 옮기면 공격자가
//움직이거나 다음 공격으로 넘어갈 때 화면이 툭툭 튄다.
static void HitZoomSetCenter(int x, int y)
{
	//줌 중심이 화면 밖으로 나가면 확대된 월드가 화면을 못 덮어 가장자리가 빈다.
	x = Max(0, Min(DX, x));
	y = Max(0, Min(DY, y));

	if (hitZoom > 1.001f) {
		hitZoomCX += ((float)x - hitZoomCX) / 2;
		hitZoomCY += ((float)y - hitZoomCY) / 2;
	}
	else {
		hitZoomCX = (float)x;
		hitZoomCY = (float)y;
	}
}

//포커스 대상의 화면 X를 중앙으로 보내기 위한 실제 확대 중심을 계산한다.
//HitZoomPoint()는 중심 자체를 고정하고 주변을 벌리는 방식이므로 대상 좌표를
//그대로 중심으로 주면 카메라는 이동하지 않는다. 아래 역산으로 필요한 이동을
//만들되, 디오라마의 왼쪽 끝이 0보다 오른쪽으로 들어와 빈 공간이 보이지 않게 한다.
static void HitZoomSetFocusCenter(int focusX, int focusY, float targetZoom)
{
	float screenCenterX = (float)DX / 2;
	float dioramaLeft = (float)xOffset + (float)DX / 2
		- (float)DIORAMASIZE_X * dioramaZoom / 2;
	float translationX;
	float centerX;

	if (targetZoom <= 1.001f) {
		HitZoomSetCenter(focusX, focusY);
		return;
	}

	//확대 뒤 좌표는 x * zoom + translation이다.
	translationX = screenCenterX - (float)focusX * targetZoom;

	//---- 화면 밖으로 밀리지 않게 ----
	//
	//판 전투의 배경은 화면 폭을 꽉 채운다. 디오라마 폭으로 막으면 그
	//폭이 화면보다 좁아서 확대할 때마다 그림이 왼쪽으로 끌려간다.
	//여기서는 화면 양 끝이 빈 자리 없이 덮이는 범위로만 막는다.
	if (drawHandle == MD_PLAY)
		translationX = Max((float)DX * (1.0f - targetZoom),
			Min(translationX, 0.0f));
	else
		//디오라마 왼쪽 끝: dioramaLeft * zoom + translation <= 0
		translationX = Min(translationX, -dioramaLeft * targetZoom);
	centerX = translationX / (1.0f - targetZoom);

	HitZoomSetCenter((int)centerX, focusY);
	//X축은 매 프레임 포커스 대상을 정확히 따라가야 하므로 기존의 절반 보간을
	//적용하지 않는다. Y축의 부드러운 이동은 HitZoomSetCenter()에 그대로 둔다.
	hitZoomCX = centerX;
}

//연출 줌을 건다. obj는 ao[] 인덱스이고, 그 대상을 FOCUSZOOMHOLD 동안 당겨 본다.
//데모의 EFFECT_FOCUS처럼 카메라를 옮기는 자리에서 같이 불러주면 된다.
//공격 줌이 걸려 있는 동안에는 무시한다 - 전투 연출이 우선이고, 두 줌이 같은
//hitZoom을 두고 싸우면 배율이 눈에 띄게 튄다.
void SetFocusZoom(int obj)
{
	if (obj < 0 || obj >= TOTALOBJECT)
		return;

	if (hitZoomFrame > 0)
		return;

	focusZoomObj = obj;
	focusZoomFrame = FOCUSZOOMHOLD;
	focusZoomMax = FOCUSZOOMMAX;
}

void ClearFocusZoom(void)
{
	focusZoomObj = -1;
	focusZoomFrame = 0;
	focusZoomMax = FOCUSZOOMMAX;
}

//난입/소환 액션이 완전히 끝났을 때 전투 포커스를 즉시 기본 화면으로 돌린다.
void ClearCombatZoom(void)
{
	ClearFocusZoom();
	hitZoomFrame = 0;
	hitStopFrame = 0;
	hitZoom = 1.0f;
	hitZoomCX = (float)DX / 2;
	hitZoomCY = (float)DY / 2;
}

//----------------------------------------------------------------------
// 연출 줌 요청 큐
//
// 인게임에서는 동료 등장, 장비 장착, 몬스터 소환, 상자 드랍이 한꺼번에
// 몰린다. 이벤트마다 그 자리에서 줌을 걸면 마지막 호출이 이기고, 매 프레임
// 대상이 바뀌면 카메라가 경련한다. 그래서 즉시 걸지 않고 여기 쌓아 두었다가
// HitZoomUpdate()가 프레임마다 하나만 골라 실행한다.
//
// 같은 우선순위가 여럿이면 하나를 고르지 않고 그것들을 다 담는 줌을 건다.
// "누구를 볼 것인가" 문제가 아예 사라지고, 정보량도 더 많다.
//----------------------------------------------------------------------
typedef struct {
	int obj;
	int priority;
	int ttl;
} FOCUSZOOMREQ;

static FOCUSZOOMREQ focusReq[FOCUSZOOM_MAXREQ];
static int focusReqCnt = 0;
static int focusZoomCool = 0;

void RequestFocusZoom(int obj, int priority)
{
	int i, worst = -1;

	//등장 연출(REGENMOVE) 중인 놈은 아직 active가 아니다. 소환은 바로 그 순간에
	//요청이 들어오므로 여기서 걸러버리면 몬스터 소환은 영영 줌이 안 걸린다.
	if (obj < 0 || obj >= TOTALOBJECT)
		return;

	if (!ao[obj].active && ao[obj].moveHandler != REGENMOVE)
		return;

	//같은 대상이 이미 있으면 더 높은 우선순위로만 올린다.
	for (i = 0; i < focusReqCnt; i++) {
		if (focusReq[i].obj == obj) {
			if (priority > focusReq[i].priority)
				focusReq[i].priority = priority;
			focusReq[i].ttl = FOCUSZOOM_REQTTL;
			return;
		}
	}

	if (focusReqCnt < FOCUSZOOM_MAXREQ) {
		focusReq[focusReqCnt].obj = obj;
		focusReq[focusReqCnt].priority = priority;
		focusReq[focusReqCnt].ttl = FOCUSZOOM_REQTTL;
		focusReqCnt++;
		return;
	}

	//꽉 찼으면 가장 덜 중요한 것을 밀어낸다.
	for (i = 0; i < focusReqCnt; i++) {
		if (worst < 0 || focusReq[i].priority < focusReq[worst].priority)
			worst = i;
	}

	if (worst >= 0 && priority > focusReq[worst].priority) {
		focusReq[worst].obj = obj;
		focusReq[worst].priority = priority;
		focusReq[worst].ttl = FOCUSZOOM_REQTTL;
	}
}

void ClearFocusZoomRequest(void)
{
	focusReqCnt = 0;
	focusZoomCool = 0;
}

static void FocusZoomDropRequest(int idx)
{
	if (idx < 0 || idx >= focusReqCnt)
		return;

	focusReq[idx] = focusReq[focusReqCnt - 1];
	focusReqCnt--;
}

//쌓인 요청 중 하나를 골라 실제 줌으로 옮긴다.
static void FocusZoomPickRequest(void)
{
	int i, best = -1;
	int minX, maxX, minY, maxY;
	float boxW;

	//나이를 먹이고, 대상이 사라졌거나 너무 오래된 것은 버린다.
	for (i = focusReqCnt - 1; i >= 0; i--) {
		focusReq[i].ttl--;

		if (focusReq[i].ttl <= 0
			|| (!ao[focusReq[i].obj].active
				&& ao[focusReq[i].obj].moveHandler != REGENMOVE))
			FocusZoomDropRequest(i);
	}

	//쿨다운은 요청이 있든 없든 흐른다. 큐가 비었을 때 멈춰 있으면
	//한참 뒤에 들어온 첫 요청이 이유 없이 쿨다운을 다 기다린다.
	if (focusZoomCool > 0)
		focusZoomCool--;

	if (focusReqCnt == 0 || focusZoomCool > 0)
		return;

	//이미 무언가를 보고 있으면 끝날 때까지 기다린다.
	if (focusZoomFrame > 0 || hitZoomFrame > 0)
		return;

	//전투 시퀀스가 도는 중에는 연출을 얹지 않는다. 끝나면 그때 하나씩 푼다.
	if ((drawHandle == MD_PLAY || drawHandle == MD_BATTLE)
		&& (attackDelay || attackSequence != ATTACKSEQUENCE_READY))
		return;

	//등장 연출이 끝나 제자리에 선 것만 고른다. 연출 중에는 좌표가 화면 밖이라
	//그대로 당기면 엉뚱한 곳을 본다.
	for (i = 0; i < focusReqCnt; i++) {
		if (!ao[focusReq[i].obj].active)
			continue;

		if (best < 0 || focusReq[i].priority > focusReq[best].priority)
			best = i;
	}

	if (best < 0)
		return;

	//같은 우선순위끼리는 전부 담는다.
	minX = maxX = (int)ao[focusReq[best].obj].x;
	minY = maxY = (int)ao[focusReq[best].obj].y;

	for (i = 0; i < focusReqCnt; i++) {
		if (focusReq[i].priority != focusReq[best].priority
			|| !ao[focusReq[i].obj].active)
			continue;

		minX = Min(minX, (int)ao[focusReq[i].obj].x);
		maxX = Max(maxX, (int)ao[focusReq[i].obj].x);
		minY = Min(minY, (int)ao[focusReq[i].obj].y);
		maxY = Max(maxY, (int)ao[focusReq[i].obj].y);
	}

	//담을 것이 넓으면 그만큼 덜 당긴다. 화면 밖으로 밀어내면 안 보여준 것만 못하다.
	boxW = (float)(maxX - minX) + 96.0f * _2X;

	focusZoomMax = (float)(DX - 2 * xOffset) / boxW;
	focusZoomMax = Min(FOCUSZOOMMAX, Max(1.0f, focusZoomMax));

	//대상이 하나면 그 대상을 따라간다(움직여도 화면 중앙에 남는다).
	//여럿이면 무게중심에 고정한다 - 하나를 쫓으면 나머지가 밀려 나간다.
	if (minX == maxX && minY == maxY)
		focusZoomObj = focusReq[best].obj;
	else {
		focusZoomObj = -1;
		focusZoomWX = (float)(minX + maxX) / 2;
		focusZoomWY = (float)(minY + maxY) / 2;
	}

	focusZoomFrame = FOCUSZOOMHOLD;
	focusZoomCool = FOCUSZOOMCOOL;

	//쓴 요청은 비운다. 낮은 우선순위는 다음 차례를 기다린다.
	for (i = focusReqCnt - 1; i >= 0; i--) {
		if (focusReq[i].priority == focusReq[best].priority)
			FocusZoomDropRequest(i);
	}

	//1배와 다를 게 없으면 굳이 걸지 않는다.
	if (focusZoomMax <= 1.001f)
		ClearFocusZoom();
}

//지금 공격 중인 아군을 찾는다. 없으면 -1.
//pObj->attack은 공격이 시작될 때 켜지고 스킬표의 _END에서 꺼지므로
//공격의 시작과 끝을 그대로 알려준다.
/* 이번 턴에 공격 줌을 써도 되는가.
 *
 * 룰렛이 셋 다 같은 동료로 맞은 턴에서만 쓴다.
 *
 * 한 라운드에 동료가 여러 번 치는데 1~2개짜리 평타까지 화면을 당기니
 * 예닐곱 번씩 줌이 들락거려 어지러웠다. 셋이 맞는 것은 그 라운드의 한
 * 장면이므로 그때만 당긴다.
 *
 * 히어로 턴은 룰렛이 정하는 것이 아니므로 지금까지대로 둔다.
 *
 * 상태이상이 걸리는 순간은 이 판단을 거치지 않는다. HitZoomUpdate 가
 * statusApplyFxFrame 을 먼저 보고 더 강하게(STATUSZOOMMAX) 당긴다. */
static bool RouletteZoomAllowed(void)
{
	if (turn < CREW || turn >= CREW + MAXCREW)
		return true;

	return GetSameRouletteCnt(turn - CREW) >= 3;
}

static int HitZoomAttacker(void)
{
	int i;

	switch (drawHandle) {
	case MD_PLAY:
	case MD_BATTLE:
		break;

	case MD_BOSSRAID:
		//---- 보스전 ----
		//
		//보스전은 턴이 없다. 여섯이 저마다 제 시계로 친다. 치는 놈을 아무나
		//무는 방식(아래 attack 검사)을 그대로 쓰면 카메라가 쉬지 않고
		//흔들려서 아무것도 안 보인다.
		//
		//사람이 눌러서 판을 세운 그 스킬 하나만 본다. 멈춘 이유와 보는
		//대상이 같아야 한다.
		//
		//여기서 값을 내주면 나머지는 일반 전투와 같은 길로 간다.
		//
		//    HitZoomGetCombatView  맞는 적까지 한 화면에 담는다
		//    HitZoomUpdate         들어갈 때/나올 때 속도가 다르다
		//    DrawDiorama           이 값을 최전면에 그린다
		//
		//스킬이 끝나면 -1 이 되고, 그 세 가지가 한꺼번에 제자리로 돌아간다.
		{
			const int owner = GetBossRaidSkillFreezeOwner();

			if (owner < 0 || !ao[CREW + owner].active
				|| ao[CREW + owner].dead)
				return -1;

			return CREW + owner;
		}

	default:
		return -1;
	}

	if (!RouletteZoomAllowed())
		return -1;

	for (i = PLAYER; i < TOTALCHAR; i++) {
		if (ao[i].active && ao[i].attack)
			return i;
	}

	//CREWSUMMON은 동료 본체가 등장해서 접근하고 공격한다. 등장 순간부터
	//피해가 끝날 때까지 attack을 유지하므로 히어로와 같은 줌 대상으로 본다.
	for (i = CREW; i < PLAYERALL; i++) {
		if (ao[i].active && ao[i].attack
			&& ao[i].currentSkill >= 0 && ao[i].currentSkill < gTotalSkill
			&& SkillKind(ao[i].currentSkill) == CREWSUMMON)
			return i;
	}

	//동료 스킬로 호출된 디아나/MAXX는 공용 SOLDIER 칸에서 공격한다.
	//기존 TOTALCHAR 검색 범위 밖이라 히어로 공격 줌에서 빠져 있었다.
	if (ao[SOLDIER].active && ao[SOLDIER].attack
		&& (ao[SOLDIER].type == DIANA || ao[SOLDIER].type == MAXX
			|| (ao[SOLDIER].type >= ENEMY_SNAIL && ao[SOLDIER].type < gTotalEnemy)))
		return SOLDIER;

	return -1;
}

//현재 공격자와 실제로 데미지를 받고 있는 몬스터가 한 화면에 들어오도록
//X축 포커스와 허용 줌을 계산한다. 아직 히트가 없으면 공격자만 바라본다.
static void HitZoomGetCombatView(int attacker, float* focusWX, float* zoomMax)
{
	int i;
	int minX = (int)ao[attacker].x;
	int maxX = minX;
	bool targetFound = false;
	float viewWidth;

	//첫 타격 마크가 생기기 전에도 공격자와 현재 타겟을 함께 담는다.
	int attackTarget = ao[attacker].target;
	if (attackTarget >= ENEMY && attackTarget < NEUTRAL
		&& ao[attackTarget].active && !ao[attackTarget].dead) {
		minX = Min(minX, (int)ao[attackTarget].x);
		maxX = Max(maxX, (int)ao[attackTarget].x);
		targetFound = true;
	}

	for (i = 0; i < TOTALHITMARK; i++) {
		int target = dmgInfo[i].pos;

		//총탄은 owner가 공격 히어로가 아니라 탄환의 mom/별도 슬롯으로
		//기록될 수 있다. 공격 연출 중 발생한 적의 피격은 소유자와 관계없이
		//카메라에 포함해야 유도미사일과 부메랑 타격도 놓치지 않는다.
		if (dmgInfo[i].type == 0)
			continue;
		//막타로 active가 먼저 꺼진 경우에도 데미지 숫자가 남아 있는 동안은
		//마지막 피격 위치를 보여준다.
		if (target < ENEMY || target >= NEUTRAL)
			continue;

		minX = Min(minX, (int)ao[target].x);
		maxX = Max(maxX, (int)ao[target].x);
		targetFound = true;
	}

	*focusWX = targetFound ? (float)(minX + maxX) / 2 : ao[attacker].x;
	viewWidth = (float)(maxX - minX) + 96.0f * _2X;
	*zoomMax = Min(HITZOOMMAX,
		Max(1.0f, (float)(DX - 2 * xOffset) / viewWidth));
}

//한 프레임 진행. 공격이 시작되면 공격자를 중심으로 당기고, 공격이 진행되는
//동안 물고 있다가, 공격이 끝나면 놓는다. 들어갈 때와 나올 때의 속도가 다르다.
void HitZoomUpdate(void)
{
	//MD_BATTLE은 고정된 전투 화면 구성을 유지해야 하므로 캐릭터 공격 줌과
	//그에 딸린 히트스톱을 사용하지 않는다. 상자 드랍 등의 연출 줌은 유지한다.
	int attacker;
	int statusObj = -1;

	//상태이상은 대부분 공격의 데미지 판정 안에서 걸린다. 일반 포커스 큐는
	//공격 시퀀스가 끝날 때까지 기다리기 때문에, 그 사이 0.5초짜리 적용 연출이
	//먼저 끝나 버렸다. 적용 타이머가 살아 있는 동안에는 공격 줌보다 우선해서
	//대상을 직접 바라본다. 이러면 캐릭터 정지/점멸과 카메라가 같은 프레임을 쓴다.
	//살아 있는 적용 타이머를 모은다. 카메라는 그중 하나만 본다.
	//
	//주인이 죽거나 빠졌는데 타이머만 남으면, 그 개체의 MoveObj 가 매 프레임
	//일찍 돌아오면서 아무도 그 타이머를 줄이지 않는다. 그러면 턴이 영영
	//안 넘어간다. 그런 것은 여기서 지운다.
	//중첩 팝은 멈춤 없이 흘려보낸다. 화면을 굳히지 않으므로 여기서 먼저
	//줄이고 아래 판단에는 넣지 않는다.
	for (int i = PLAYER; i < NEUTRAL; i++) {
		if (statusStackFxFrame[i] <= 0)
			continue;

		if (!ao[i].active || ao[i].dead)
			statusStackFxFrame[i] = 0;
		else
			statusStackFxFrame[i]--;
	}

	//부여와 해제를 같은 자리에서 몬다. 해제도 부여를 거꾸로 돌리는 연출이라
	//같은 길이 동안 월드를 멈추고 대상을 봐야 한다.
	for (int i = PLAYER; i < NEUTRAL; i++) {
		if (statusApplyFxFrame[i] <= 0 && statusRecoverFxFrame[i] <= 0)
			continue;

		if (!ao[i].active || ao[i].dead) {
			statusApplyFxFrame[i] = 0;
			statusRecoverFxFrame[i] = 0;
			continue;
		}

		//부여가 있으면 그쪽을 먼저 본다. 해제는 기다렸다 나온다.
		if (statusObj < 0 || (statusApplyFxFrame[i] > 0
			&& statusApplyFxFrame[statusObj] <= 0))
			statusObj = i;
	}

	if (statusObj >= 0) {
		float nextZoom = Min(STATUSZOOMMAX,
			hitZoom + (STATUSZOOMMAX - 1.0f) / FOCUSZOOMINFRAME);

		HitZoomSetFocusCenter(xOffset + (int)ao[statusObj].x - rx,
			STATUSWIN_Y + (rh - 4) * TSIZE - (int)ao[statusObj].y - ry,
			nextZoom);

		//진행 중이던 공격 줌이 다음 프레임에 다시 대상을 빼앗지 않게 한다.
		hitZoomFrame = 0;
		//상태이상 관찰 중에는 월드 갱신을 완전히 멈춘다. 타이머는 여기서
		//직접 진행해 MoveObj가 멈춰도 60프레임 뒤 정상적으로 빠져나간다.
		hitStopFrame = 1;
		hitZoom = nextZoom;

		//살아 있는 타이머를 전부 진행시킨다.
		//
		//전에는 카메라가 보는 하나만 줄였다. 둘이 동시에 걸리면 뒤엣것은
		//앞엣것이 끝날 때까지 그대로 멈춰 있고, 그동안 그 개체의 MoveObj 가
		//매 프레임 일찍 돌아와 턴이 안 넘어갔다.
		int remain = 0;

		for (int i = PLAYER; i < NEUTRAL; i++) {
			if (statusApplyFxFrame[i] > 0) {
				statusApplyFxFrame[i]--;

				if (statusApplyFxFrame[i] > 0)
					remain++;
				else
					statusApplyFxFrame[i] = 0;
			}

			if (statusRecoverFxFrame[i] > 0) {
				statusRecoverFxFrame[i]--;

				if (statusRecoverFxFrame[i] > 0)
					remain++;
				else
					statusRecoverFxFrame[i] = 0;
			}
		}

		//다 끝난 프레임에 정지 플래그까지 같이 풀어, 다음 동료의 MoveObj 가
		//같은 프레임부터 다시 진행되게 한다.
		if (remain == 0)
			hitStopFrame = 0;

		return;
	}

	attacker = (drawHandle == MD_BATTLE) ? -1 : HitZoomAttacker();

	//쌓인 연출 요청 중 하나를 고른다. 공격 줌이 걸려 있으면 안에서 알아서 기다린다.
	FocusZoomPickRequest();

	//어떤 이유로 attack이 안 풀려도 화면이 확대된 채 굳지 않게 상한을 둔다.
	if (attacker >= 0 && hitZoomFrame < HITZOOMMAXHOLD) {
		float focusWX;
		float combatZoomMax;
		float nextZoom;

		HitZoomGetCombatView(attacker, &focusWX, &combatZoomMax);
		if (hitZoom > combatZoomMax)
			nextZoom = combatZoomMax;
		else
			nextZoom = Min(combatZoomMax,
				hitZoom + (HITZOOMMAX - 1.0f) / HITZOOMINFRAME);

		HitZoomSetFocusCenter(xOffset + (int)focusWX - rx,
			STATUSWIN_Y + (rh - 4) * TSIZE - (int)ao[attacker].y - ry,
			nextZoom);

		hitZoomFrame++;
		//줌이 실제로 변하는 진입 구간에서만 모션을 절반 속도로 한다.
		//최대 배율에 도달한 뒤까지 계속 늦추면 전투 텀이 과하게 길어진다.
		if (fabsf(nextZoom - hitZoom) > 0.001f)
			hitStopFrame++;
		else
			hitStopFrame = 0;

		//공격이 시작되면 연출 줌은 자리를 내준다.
		ClearFocusZoom();

		hitZoom = nextZoom;
	}
	//연출 줌(EFFECT_FOCUS, 요청 큐). 대상이 사라지면 바로 놓는다.
	else if (focusZoomFrame > 0
		&& (focusZoomObj < 0 || ao[focusZoomObj].active)) {
		float wx = focusZoomWX;
		float wy = focusZoomWY;

		hitZoomFrame = 0;
		hitStopFrame = 0;

		//대상이 하나면 따라가고, 여럿을 담은 것이면 무게중심에 고정한다.
		if (focusZoomObj >= 0) {
			wx = ao[focusZoomObj].x;
			wy = ao[focusZoomObj].y;
		}

		float nextZoom = Min(focusZoomMax,
			hitZoom + (focusZoomMax - 1.0f) / FOCUSZOOMINFRAME);
		HitZoomSetFocusCenter(xOffset + (int)wx - rx,
			STATUSWIN_Y + (rh - 4) * TSIZE - (int)wy - ry,
			nextZoom);

		focusZoomFrame--;

		hitZoom = nextZoom;
	}
	else {
		hitZoomFrame = 0;
		hitStopFrame = 0;	//공격이 끝나면 속도를 원래대로 돌린다
		ClearFocusZoom();

		if (hitZoom > 1.0f) {
			hitZoom -= (HITZOOMMAX - 1.0f) / HITZOOMOUTFRAME;
			if (hitZoom < 1.0f)
				hitZoom = 1.0f;
		}
	}
}

// Optional review trace stays outside bundled Resources (the caller supplies
// an absolute output path). Record successful loads as well as missing art so
// resource pruning can be checked against actual renderer requests.
static std::unordered_map<unsigned int,std::string> auditTextureNames;
static std::unordered_set<unsigned long long> auditTextureEdges;
static const std::string& AssetDrawAuditPath(){
 // Review configuration is supplied before process launch, never changed by
 // gameplay. Avoid a CRT environment scan for every submitted sprite.
 static const std::string path=[](){const char* p=getenv("CS_ASSET_DRAW_AUDIT");return p?std::string(p):std::string();}();
 return path;
}
static void RegisterAuditTexture(const std::string& name,cocos2d::Texture2D* tex){
 const auto& path=AssetDrawAuditPath();if(!tex||path.empty())return;
 static bool started=false;
 if(!started){FILE* file=fopen(path.c_str(),"ab");if(file){fprintf(file,"BEGIN\n");fclose(file);}started=true;}
 auditTextureNames[tex->getName()]=name;
}
void AuditDrawnTexture(cocos2d::Texture2D* tex){
 const auto& auditPath=AssetDrawAuditPath();if(auditPath.empty()||!tex)return;const char* path=auditPath.c_str();
 const unsigned int source=tex->getName();
 const unsigned int dest=gRenderTarget?gRenderTarget->getSprite()->getTexture()->getName():0;
 const unsigned long long edge=((unsigned long long)dest<<32)|source;
 if(!auditTextureEdges.insert(edge).second)return;
 if(!auditTextureNames.count(source)){
  std::istringstream lines(cocos2d::Director::getInstance()->getTextureCache()->getCachedTextureInfo());std::string line;
  while(std::getline(lines,line)){
   const auto end=line.find('"',1),id=line.find(" id=");
   if(line.empty()||line[0]!='"'||end==std::string::npos||id==std::string::npos)continue;
   if((unsigned int)strtoul(line.c_str()+id+4,nullptr,10)==source){
    std::string name=line.substr(1,end-1);std::replace(name.begin(),name.end(),'\\','/');
    const auto res=name.rfind("/res/");if(res!=std::string::npos)name=name.substr(res+1);
    auditTextureNames[source]=name;break;
   }
  }
 }
 FILE* file=fopen(path,"ab");if(!file)return;
 auto name=auditTextureNames.find(source);
 if(name!=auditTextureNames.end())fprintf(file,"NAME\t%u\t%s\n",source,name->second.c_str());
 fprintf(file,"EDGE\t%u\t%u\n",dest,source);fclose(file);
}
static void AuditRuntimeImage(const std::string& name, bool loaded)
{
	const char* path = getenv("CS_ASSET_AUDIT");
	if (!path || !*path) return;
	FILE* audit = fopen(path, "ab");
	if (audit) {
		fprintf(audit, "%s\t%s\n", loaded ? "OK" : "MISSING", name.c_str());
		fclose(audit);
	}
}

#include "WeaponArtworkView.h"
#include "RangedArtworkAxisReview.h"
#include "NativeArtworkScale.inc"
bool RuntimeImageAvailable(int index){return index>=0&&index<TOTALIMG&&RuntimeImageApproved(GetResourceName(RES_IMG,index));}
void LoadImg(int index)
{
	std::string fileName;
	fileName.clear();


	//�̹����� �׳� �о �ε��ϴ� ���?
	if (index < TOTALIMG) {
		fileName = GetResourceName(RES_IMG, index);
		if (!RuntimeImageApproved(fileName)) {AuditRuntimeImage(fileName,false);return;}
		sprite[index] = Sprite::create(fileName);
        if(sprite[index]&&index>=ITEM_SERIES_FIRST_IMG&&index<=ITEM_SERIES_LAST_IMG){
            const int id=index-ITEM_SERIES_FIRST_IMG;
            sprite[index]->setTextureRect(Rect(ItemSeries::AtlasX(id),ItemSeries::AtlasY(id),ItemSeries::Size,ItemSeries::Size));
        }
		if(sprite[index]&&WeaponArtworkView::Id(index)>=0){const auto& q=WeaponArtworkView::Legacy[WeaponArtworkView::Id(index)];sprite[index]->setContentSize(Size(q.w,q.h));}
        if(sprite[index])RegisterAuditTexture(fileName,sprite[index]->getTexture());
		AuditRuntimeImage(fileName, sprite[index] != nullptr);
		if (!sprite[index]) {
			cocos2d::log("LoadImg failed: index=%d, file=%s, resolved=%s", index,
				fileName.c_str(), FileUtils::getInstance()->fullPathForFilename(fileName).c_str());
			return;
		}

		sprite[index]->retain();
		sprite[index]->getTexture()->setAliasTexParameters();
	}
}

void LoadTexture(int index)
{
	std::string fileName;

	//�̹����� �׳� �о �ε��ϴ� ���?
	if (index < TOTALIMG) {
		fileName = GetResourceName(RES_IMG, index);
		if (!RuntimeImageApproved(fileName)) return;
		texture[index] = Director::getInstance()->getTextureCache()->addImage(fileName);
		RegisterAuditTexture(fileName,texture[index]);
		AuditRuntimeImage(fileName, texture[index] != nullptr);

		//그림 파일이 없으면 여기서 널이 온다. 그냥 두면 바로 아래 retain 에서
		//부팅이 통째로 죽는다. 그림 한 장이 빠졌다고 게임이 안 뜨면 안 된다.
		if (!texture[index]) {
			cocos2d::log("LoadTexture failed: index=%d, file=%s", index, fileName.c_str());
			return;
		}

		//texture[index]->setDefaultAlphaPixelFormat(kCCTexture2DPixelFormat_RGBA4444);
		texture[index]->retain();
		//sprite[index]->setAnchorPoint(Vec2(0, 0));
		texture[index]->setAliasTexParameters();
	}
}

void LoadSpriteFromTexture(int textureIdx)
{
	GetSpriteIndex(textureIdx);
	//renderSprite[spriteIdx]->autorelease();

	//만약 이미지를 추가해야 된다면
	if (getSpriteIdx == totalRenderCnt) {
		renderSprite[getSpriteIdx] = Sprite::createWithTexture(texture[textureIdx]);
		renderSprite[getSpriteIdx]->retain();
		renderSpriteIndex[getSpriteIdx] = getSpriteTexture;

		if(sameRenderSpriteCur[textureIdx]<3000)sameRenderSpriteArr[textureIdx][sameRenderSpriteCur[textureIdx]] = totalRenderCnt;
		sameRenderSpriteMax[textureIdx]++;
		sameRenderSpriteCur[textureIdx]++;
		totalRenderCnt++;
	}
	//기존것을 쓴다면
	ApplyRasterFilter(renderSprite[getSpriteIdx],getSpriteTexture);
	renderSprite[getSpriteIdx]->setOpacity((int)(m_lgrpAlpha * EMPTY / 32));
	renderSprite[getSpriteIdx]->setFlippedX(false);
	renderSprite[getSpriteIdx]->setFlippedY(false);
	renderSprite[getSpriteIdx]->setRotation(0);
	renderSprite[getSpriteIdx]->setAnchorPoint(Vec2(0, 1.0f));

	if (grayScale)
		//renderSprite[getSpriteIdx]->setGLProgram(shader_gray);
		renderSprite[getSpriteIdx]->setGLProgram(GLProgramCache::getInstance()->getGLProgram("grayscale"));
	else
		renderSprite[getSpriteIdx]->setGLProgram(GLProgramCache::getInstance()->getGLProgram(GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP));
}

//��ο���?������ �ܰ�. ���� ���� Ÿ�ٿ� ���� ���?�����?������.
//gRenderTarget �� ���� ������(BeginScreenBuffer/PushRenderTarget) �̹� begin() �� Ÿ�ٿ�
//���?visit() ���� �׸���. Ÿ���� ������/���� ������ �� ���� begin/end �ϹǷ�
//드로우 콜마다 렌더타겟을 바인딩하거나 renderer->render() 로 플러시하지 않는다.
//gRenderTarget �� nullptr �̸� ��������Ʈ�� ���� ���̴� ���Ž� ��θ�?����.
float titleLobbyClock=-1.f,uiSceneMotionY=0.f,uiSceneMotionX=0.f,titleEntranceClock=0.f;
float lobbyUiExitClock=-1.f,lobbyUiEntryClock=-1.f;
LobbyUiMotion::Pose GetLobbyUiMotion(LobbyUiMotion::Group group,int row){return LobbyUiMotion::pose(group,lobbyUiEntryClock,lobbyUiExitClock,(float)DX,(float)DY,row);}
void BeginLobbyUiMotion(){
 lobbyUiEntryClock=0.f;lobbyUiExitClock=-1.f;
#ifdef GAMEDEBUG
 if(getenv("CS_FREEZE_LOBBY_UI_MOTION")&&getenv("CS_QA_ACCOUNT_PATH"))lobbyUiEntryClock=-1.f;
#endif
}
void AdvanceLobbyUiMotion(float dt){if(lobbyUiEntryClock>=0){
 const float before=lobbyUiEntryClock;lobbyUiEntryClock+=std::max(0.f,std::min(.1f,dt));
 if(before<.36f&&lobbyUiEntryClock>=.36f)PlayMusic(M_DOWN);
 if(before<.78f&&lobbyUiEntryClock>=.78f)PlayMusic(M_BUTTON);
 if(lobbyUiEntryClock>=1.55f)lobbyUiEntryClock=-1.f;
}}
void BeginTitleLobbyMotion(){titleLobbyClock=0.f;BeginLobbyUiMotion();}
void AdvanceTitleLobbyMotion(float dt){if(titleLobbyClock>=0){
 titleLobbyClock+=std::max(0.f,std::min(.1f,dt));
 if(titleLobbyClock>=2.10f)titleLobbyClock=-1.f;
}}
float TitleLobbyEase(float begin,float end){if(titleLobbyClock<0)return 1.f;float t=std::max(0.f,std::min(1.f,(titleLobbyClock-begin)/(end-begin)));return 1.f-(1.f-t)*(1.f-t)*(1.f-t);}
float TitleEntranceEase(float begin,float end){float t=std::max(0.f,std::min(1.f,(titleEntranceClock-begin)/(end-begin)));return t*t*(3.f-2.f*t);}
float LobbyTopbarDrop(){return GetLobbyUiMotion(LobbyUiMotion::Upper).y;}
float battleSceneZoom=1.f,battleSceneFocusX=0.f,battleSceneFocusY=0.f;
static bool distantCastleHaze=false;
void SetDistantCastleHaze(bool enabled){distantCastleHaze=enabled;}
static void ApplyDistantCastleHaze(cocos2d::Sprite* target){
 if(!distantCastleHaze)return;
 static cocos2d::GLProgram* program=nullptr;
 if(!program){program=cocos2d::GLProgram::createWithByteArrays(cocos2d::ccPositionTextureColor_noMVP_vert,R"(
#ifdef GL_ES
precision mediump float;
#endif
varying vec4 v_fragmentColor;
varying vec2 v_texCoord;
void main(){
 vec4 tex=texture2D(CC_Texture0,v_texCoord);
 float grey=dot(tex.rgb,vec3(.299,.587,.114));
 vec3 muted=mix(tex.rgb,vec3(grey),.8);
 vec3 fogged=mix(muted,vec3(.43,.48,.57),.64);
 gl_FragColor=vec4(fogged*tex.a*v_fragmentColor.a,tex.a*v_fragmentColor.a);
})");if(program)program->retain();}
 if(program)target->setGLProgram(program);
}
#include "ConversationSceneTransform.inc"
static cocos2d::GLProgram* UiCoverageProgram(){
 static cocos2d::GLProgram* coverage=nullptr;
 if(!coverage){coverage=cocos2d::GLProgram::createWithByteArrays(cocos2d::ccPositionTextureColor_noMVP_vert,"varying vec4 v_fragmentColor; varying vec2 v_texCoord; void main(){gl_FragColor=vec4(1.0,1.0,1.0,texture2D(CC_Texture0,v_texCoord).a*v_fragmentColor.a);}");if(coverage)coverage->retain();}
 return coverage;
}
void AfterSpriting(cocos2d::Sprite* src) {
 ApplyDistantCastleHaze(src);
 const auto scenePosition=src->getPosition();if(uiSceneMotionY!=0||uiSceneMotionX!=0)src->setPosition(scenePosition+cocos2d::Vec2(uiSceneMotionX,uiSceneMotionY));
 ApplyLobbyCampLight(src);
 ApplyCastleRevealMask(src);
 ApplyCastleAmbientEffect(src);
	AuditDrawnTexture(src->getTexture());
 if(uiStaticCapture){
  src->setBlendFunc(BLEND_ORIGIN);
  if(uiCoverageCapture){
   if(auto* coverage=UiCoverageProgram())src->setGLProgram(coverage);
  }
 }

	if (gRenderTarget)
		VisitConversationSceneSprite(src);
	//화면버퍼를 쓰는 동안에는 Core::Run의 정리 루프가 removeChild를 하지 않는다.
	//그래서 여기서 addChild하면 씬에 영구히 남아 매 프레임 화면버퍼를 덮는다.
	//렌더타겟 밖에서 들어온 드로우는 그릴 곳이 없으므로 버린다.
	else if (!screenBuffer)
		curScene->addChild(src);

	//���?��ε�?�̹� �����ӿ� �� Ǯ ��������Ʈ�� �����?�д�.
	//Core::Run �� ������ �������� ��������Ʈ ���¸� �ǵ����� �� ���δ�.
	if(uiSceneMotionY!=0||uiSceneMotionX!=0)src->setPosition(scenePosition);
	curRenderSpriteArr[curRenderCnt] = getSpriteIdx;
	curRenderCnt++;

	glBlendEquation(GL_FUNC_ADD);
}


//���� ��ε��Ǿ�?�ִ°� �����ؼ� ���?�ε����� ���?�Ǵ��� 
int GetSpriteIndex(int index)
{
	int i;
	int sameCnt = 0;
	getSpriteTexture = index;
	// Pool slots are append-only. Keep the texture-to-slot map across frames;
	// only its cursor is reset. The old linear search made dense popups quadratic.
	static const bool compareSlow=getenv("CS_UI_SLOW_POOL_REVIEW")!=NULL;
	if(!compareSlow && sameRenderSpriteCur[index]<sameRenderSpriteMax[index] && sameRenderSpriteCur[index]<3000){
		getSpriteIdx=sameRenderSpriteArr[index][sameRenderSpriteCur[index]++];
		return getSpriteIdx;
	}

	if (sameRenderSpriteCur[index] < sameRenderSpriteMax[index]) {
		for (i = 0; i < totalRenderCnt; i++) {
			if (renderSpriteIndex[i] == index) {
				if (sameRenderSpriteCur[index] == sameCnt) {
					if(sameRenderSpriteCur[index]<3000)sameRenderSpriteArr[index][sameRenderSpriteCur[index]] = i;
					sameRenderSpriteCur[index]++;
					getSpriteIdx = i;
					return i;
				}
				sameCnt++;
			}
		}
	}
	else {
		getSpriteIdx = totalRenderCnt;
		return totalRenderCnt;
	}

	return false;
}



//Ÿ�԰� �ε����� ���� ���ϸ� ���� �� ���ϸ��� �� ���ۿ� ��Ƽ�?�����ϱ�
std::string  GetResourceName(int type, int idx)
{
	std::string fileName;

	//파일명 정하기
	fileName.clear();

	switch (type) {
	case RES_MAP:
		fileName = "m" + std::to_string(idx) + ".dat";
		break;
	case RES_CMF:
		fileName = "cmf" + std::to_string(idx) + ".dat";
		break;
	case RES_IMG:
	{
        if(idx==COMBAT_TEXT_NATIVE_IMG)return "res/combat-text-native.png";
        if(idx==LOGIN_APPLE_WEB_IMG)return "res/login-apple-web-en.png";
        if(idx==LOGIN_GOOGLE_WEB_IMG)return "res/login-google-web-en.png";
        if(idx==LOGIN_APPLE_IOS_IMG)return "res/login-apple-ios-en.png";
        if(idx==LOGIN_GOOGLE_IOS_IMG)return "res/login-google-ios-en.png";
        if(WeaponArtworkView::Id(idx)>=0)return "res/grid_items-grid"+std::to_string(WeaponArtworkView::Id(idx))+".png";
		if(idx>=CASTLE_INTERIOR_PART_FIRST_IMG&&idx<=CASTLE_INTERIOR_PART_LAST_IMG){const auto& p=CastleInteriorParts::Parts[CastleInteriorParts::PartIndex(idx-CASTLE_INTERIOR_PART_FIRST_IMG)];char n[80];snprintf(n,sizeof(n),"res/castle-interior-part-%02d-%02d.png",p.castle+1,p.local);return n;}
		if(idx>=CASTLE_ROOM_LEVEL_FIRST_IMG&&idx<=CASTLE_ROOM_LEVEL_LAST_IMG){char n[64];snprintf(n,sizeof(n),"res/castle-room-levels-%02d.png",idx-CASTLE_ROOM_LEVEL_FIRST_IMG+1);return n;}
		if(idx>=PORTRAIT_UI_FIRST_IMG&&idx<=PORTRAIT_UI_LAST_IMG){char n[64];snprintf(n,sizeof(n),"res/portrait-ui-%02d.png",idx-PORTRAIT_UI_FIRST_IMG);return n;}
		if(idx>=PORTRAIT_CASTLE_FIRST_IMG&&idx<=PORTRAIT_CASTLE_LAST_IMG){char n[64];snprintf(n,sizeof(n),"res/portrait-castle-%02d.png",idx-PORTRAIT_CASTLE_FIRST_IMG+1);return n;}
		if(idx>=PORTRAIT_WHEEL_FIRST_IMG&&idx<=PORTRAIT_WHEEL_LAST_IMG){char n[64];snprintf(n,sizeof(n),"res/portrait-wheel-%02d.png",idx-PORTRAIT_WHEEL_FIRST_IMG+1);return n;}
		if(idx>=PORTRAIT_TURRET_FIRST_IMG&&idx<=PORTRAIT_TURRET_LAST_IMG){char n[64];snprintf(n,sizeof(n),"res/portrait-turret-%02d.png",idx-PORTRAIT_TURRET_FIRST_IMG+1);return n;}
		if(idx==PORTRAIT_CAMPFIRE_IMG)return "res/portrait-campfire.png";
		if(idx==PORTRAIT_INTERIOR_FIRST_IMG)return "res/portrait-starter-interior.png";
		if(idx>PORTRAIT_INTERIOR_FIRST_IMG&&idx<=PORTRAIT_INTERIOR_LAST_IMG){char n[64];snprintf(n,sizeof(n),"res/portrait-castle-interior-%02d.png",idx-PORTRAIT_INTERIOR_FIRST_IMG+1);return n;}
		if(idx==PORTRAIT_NIGHT_IMG)return "res/portrait-night.png";
		if(idx==PORTRAIT_RAIL_IMG)return "res/portrait-rail-stone.png";
		if(idx==PORTRAIT_ICONS_IMG)return "res/portrait-icons.png";
		if(idx==PORTRAIT_ROULETTE_GEAR_IMG)return "res/portrait-roulette-gear.png";
		if(idx==ROULETTE_DISCARD_BIN_IMG)return "res/roulette-discard-bin.png";
		if(idx==LEGACY_LOBBY_ICONS_IMG)return "res/lobby-nav-classic.png";
		if(idx>=MONSTER_PARTS_FIRST_IMG&&idx<=MONSTER_PARTS_LAST_IMG)return "res/monster_parts-atlas-"+std::to_string(idx-MONSTER_PARTS_FIRST_IMG)+".png";
		if(idx>=GRID_ITEM_FIRST_IMG && idx<=GRID_ITEM_LAST_IMG) return "res/grid_items-grid"+std::to_string(idx-GRID_ITEM_FIRST_IMG)+".png";
		if(idx>=ITEM_SERIES_FIRST_IMG && idx<=ITEM_SERIES_LAST_IMG) return "res/i"+std::to_string((idx-ITEM_SERIES_FIRST_IMG)/64)+".png";
		if(idx==TITLE_IMG) return "res/title-mobile-castle-v2.png";
		if (idx == CASTLE_ARTILLERY_IMG) {
			fileName = "res/castle_artillery-attacks.png";
			break;
		}
		if (idx >= INVENTORY_HELM_ROBIN_FIRST_IMG && idx <= INVENTORY_HELM_LAST_IMG) {
			const int hero = (idx - INVENTORY_HELM_ROBIN_FIRST_IMG) / 8;
			const int item = (idx - INVENTORY_HELM_ROBIN_FIRST_IMG) % 8 + 1;
			const char* names[] = { "robin", "diana", "maxx" };
			fileName = "res/inventory_helm-" + std::string(names[hero]) + "_" + std::to_string(item) + ".png";
			break;
		}
		if (idx >= INVENTORY_GUN_FIRST_IMG && idx <= INVENTORY_GUN_LAST_IMG) {
			fileName = "res/inventory_gun-" + std::to_string(idx - INVENTORY_GUN_FIRST_IMG + 1) + ".png";
			break;
		}
		if (idx >= INVENTORY_BOOMERANG_FIRST_IMG && idx <= INVENTORY_BOOMERANG_LAST_IMG) {
			fileName = "res/inventory_boomerang-" + std::to_string(idx - INVENTORY_BOOMERANG_FIRST_IMG + 1) + ".png";
			break;
		}
		temp = TEXT_IMGNAME_START + idx;

		if (idx < MAP_TILE_IMG && idx >= ROBIN_PART_IMG) {
			if (idx >= ROBIN_PART_IMG && idx < DIANA_PART_IMG && costumeImg[ROBIN] != ROBIN)
				temp = TEXT_IMGNAME_START + idx + ROBIN_IMG_CNT * costumeImg[ROBIN];
			else if (idx >= DIANA_PART_IMG && idx < MAXX_PART_IMG && costumeImg[DIANA] != DIANA)
				temp = TEXT_IMGNAME_START + idx - DIANA_PART_IMG + ROBIN_PART_IMG + ROBIN_IMG_CNT * costumeImg[DIANA];
			else if (idx >= MAXX_PART_IMG && idx < RANK_PART_IMG && costumeImg[MAXX] != MAXX)
				temp = TEXT_IMGNAME_START + idx - MAXX_PART_IMG + ROBIN_PART_IMG + ROBIN_IMG_CNT * costumeImg[MAXX];
			// Rank artwork has no fourth-player costume slot; retain its authored name.
		}

		//if (idx >= MONSTER_IMG)
		//	fileName = "res/" + textId[temp] + std::to_string(cmfLoaded[idx - MONSTER_IMG]) + ".png";
		//else if (idx >= MAP_BG_IMG)
		//	fileName = "res/" + textId[temp] + std::to_string(mapData[7]) + ".png";
		//else if (idx >= MAP_TILE_IMG)
		//	fileName = "res/" + textId[temp] + std::to_string(Min(MAPTYPE_DEVILCASTLE, mapData[7])) + ".png";
		//else if (idx >= FACE_IMG && idx <= CHAR_IMG)
		//	fileName = "res/" + textId[temp] + std::to_string(idx - FACE_IMG) + ".png";
		//else if (idx >= ITEM_IMG && idx <= FACE_IMG)
		//	fileName = "res/" + textId[temp] + std::to_string(idx - ITEM_IMG) + ".png";
		//else

		fileName = "res/" + std::string(textId[temp]) + ".png";

	}
	break;
	case RES_SOUND:
		fileName = idx>=M_ROULETTEUP?GameSfxPath(idx):std::string(GameBgm::path(GameBgm::Stage)); // Retired numeric BGM paths resolve to the new score.
		break;
	}

	return fileName;
}

void DrawBuffer(int x, int y, int w, int h, cocos2d::RenderTexture* cvtDest)
{
	if (doubleBuffer) {
		//타격 줌. 렌더텍스처는 매 프레임 재사용되므로 줌이 없을 때도 배율을 되돌려 놔야 한다.
		bool hitZoomed = HitZoomOn();

		if (hitZoomed)
			HitZoomPoint(&x, &y);

		cvtDest->setPosition(Vec2(x, y));
		cvtDest->getSprite()->setAnchorPoint(Vec2(0.0f, 1.0f));
		cvtDest->getSprite()->setScale(hitZoomed ? hitZoom : 1.0f);

		//�̸� �׷� �� ������ũ�� ���۸� ���� Ÿ��(ȭ�����?�� �ռ��Ѵ�.
		if (gRenderTarget) {
			//RenderTexture �� 3���� visit �����ε尡 0���� Node::visit() �� �����Ƿ�
			//Node* �� �޾Ƽ� ȣ���Ѵ�. ���ο��� RenderTexture �� �������̵��?���� ����ġ�ȴ�.
		AuditDrawnTexture(cvtDest->getSprite()->getTexture());
		cocos2d::Node* node = cvtDest;
			AdaptiveUi::visit(node);
		}
		else
			curScene->addChild(cvtDest);
	}
}

void DrawArray(int index, int x, int y, float zoom)
{
	int res = Abs(index);
	int xs, ys, w, h;

	if (res < IMG_STAR)
		res = LOGO_IMG;
	else
		res = COMMON_IMG;

	if (!sprite[res])
		LoadImg(res);

	if (index < 0) {
		DrawImage(imgArray[-index * 4 + 2], imgArray[-index * 4 + 3], imgArray[-index * 4], imgArray[-index * 4 + 1], x, y, true, false, false, false, false, zoom, sprite[res], res);
		return;
	}

	xs = imgArray[index * 4];
	ys = imgArray[index * 4 + 1];
	w = imgArray[index * 4 + 2];
	h = imgArray[index * 4 + 3];

	x += offX;
	y += offY;
	//x -= imgArray[index * 4 + 4];
	//y -= imgArray[index * 4 + 5];

	DrawImage(w, h, xs, ys, x, y, false, false, false, false, false, zoom, sprite[res], res);
}

static void RotateImageAxes(int w, int h, int xs, int ys, int x, int y, bool flipX, float rotation, int effect, int alpha, float zoom, Vec2 anchorPoint, cocos2d::Sprite* src, int srcIdx, float axisX, float axisY)
{
    const int series=ItemSeries::FromAtlas(srcIdx-ITEM_IMG,w,h,xs,ys);
    if(series>=0 && ItemSeries::Artwork[series].active){
        const int image=ITEM_SERIES_FIRST_IMG+series;
        if(!sprite[image])LoadImg(image);
        if(sprite[image]){src=sprite[image];srcIdx=image;w=h=ItemSeries::Size;xs=ys=0;zoom=ItemSeries::Zoom(zoom);}
    }

    if(src&&WeaponArtworkView::Id(srcIdx)>=0){
        const int id=WeaponArtworkView::Id(srcIdx),type=id/35,detail=id%35;
        const auto& old=WeaponArtworkView::Legacy[id];const auto tex=src->getTexture()->getContentSizeInPixels();
        xs=(int)std::round(xs*tex.width/old.w);ys=(int)std::round(ys*tex.height/old.h);
        w=(int)std::round(w*tex.width/old.w);h=(int)std::round(h*tex.height/old.h);
        const float nativeScale=NativeArtworkScale::gearFor(id)*.5f;
        axisX*=nativeScale;axisY*=nativeScale;
    }

    if(srcIdx>=ITEM_SERIES_FIRST_IMG&&srcIdx<=ITEM_SERIES_LAST_IMG){
        const int id=srcIdx-ITEM_SERIES_FIRST_IMG;
        xs+=ItemSeries::AtlasX(id);ys+=ItemSeries::AtlasY(id);
    }else if(srcIdx>=ITEM_IMG+3&&srcIdx<ITEM_IMG+8){
        w*=8;h*=8;xs*=8;ys*=8;zoom/=8.f;
    }

	if (!src || w <= 0 || h <= 0 || zoom <= 0) return;
	int tempAlpha = m_lgrpAlpha;

	if (alpha > 0) {
		SetAlpha(alpha);
	}

	//타격 줌
	if (HitZoomOn()) {
		HitZoomPoint(&x, &y);
		zoom *= hitZoom;
	}

	GetSpriteIndex(srcIdx);

	if (getSpriteIdx == totalRenderCnt) {
		renderSprite[getSpriteIdx] = Sprite::createWithSpriteFrame(src->getSpriteFrame());
		renderSprite[getSpriteIdx]->retain();
		renderSpriteIndex[getSpriteIdx] = getSpriteTexture;

		if(sameRenderSpriteCur[srcIdx]<3000)sameRenderSpriteArr[srcIdx][sameRenderSpriteCur[srcIdx]] = totalRenderCnt;
		sameRenderSpriteMax[srcIdx]++;
		sameRenderSpriteCur[srcIdx]++;
		totalRenderCnt++;
	}

	ApplyRasterFilter(renderSprite[getSpriteIdx],getSpriteTexture);

	//�׷��� ������
	if (grayScale) {
		if (grayScale != 32) {

		}
		renderSprite[getSpriteIdx]->setGLProgram(GLProgramCache::getInstance()->getGLProgram("grayscale"));
	}
	else
		renderSprite[getSpriteIdx]->setGLProgram(GLProgramCache::getInstance()->getGLProgram(GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP));
	//�����嵪��
	if (blendDepth) {
		renderSprite[getSpriteIdx]->setBlendFunc(BLEND_BLENDMODE);
	}
	//라이튼효과
	if (effect) {
		renderSprite[getSpriteIdx]->setBlendFunc(BLEND_LIGHTEN);
		glBlendEquation(GL_MAX_EXT);
		SetAlpha(m_lgrpAlpha - LIGHTENALPHA);
	}
	renderSprite[getSpriteIdx]->setOpacity((int)(m_lgrpAlpha * EMPTY / 32));
	const bool nativeHalfTurn=WeaponArtworkView::Id(srcIdx)>=70;
	renderSprite[getSpriteIdx]->setFlippedX(flipX!=nativeHalfTurn);
	renderSprite[getSpriteIdx]->setFlippedY(nativeHalfTurn);
	renderSprite[getSpriteIdx]->setScaleX(zoom*axisX);
	renderSprite[getSpriteIdx]->setScaleY(zoom*axisY);
	renderSprite[getSpriteIdx]->setAnchorPoint(anchorPoint);
	renderSprite[getSpriteIdx]->setRotation(rotation);

	renderSprite[getSpriteIdx]->setTextureRect(Rect(xs, ys, w, h));
	renderSprite[getSpriteIdx]->setPosition(Vec2(x, y));
    ReviewRangedArtworkAxes(renderSprite[getSpriteIdx],srcIdx,"rotate");
    renderSprite[getSpriteIdx]->setColor(Color3B::WHITE);

	if (baseColor)//if (baseColor != 0x000000 && !baseColor)
	{
		if (baseColor == 0xFFFFFF && !grayScale)
			renderSprite[getSpriteIdx]->setGLProgram(GLProgramCache::getInstance()->getGLProgram("whitescale"));
		else
			renderSprite[getSpriteIdx]->setColor(Color3B((baseColor >> 16) & 0xFF, (baseColor >> 8) & 0xFF, baseColor & 0xFF));
	}
	else if (!grayScale)
		renderSprite[getSpriteIdx]->setGLProgram(GLProgramCache::getInstance()->getGLProgram(GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP));

	if(!effect){ApplyAuthoredCastleTone(renderSprite[getSpriteIdx],srcIdx,ys,xs);ApplyStageBackgroundSeam(renderSprite[getSpriteIdx],srcIdx);ApplyCastleRoomUpgradeBlend(renderSprite[getSpriteIdx],srcIdx);ApplyCastleFacilityTone(renderSprite[getSpriteIdx],srcIdx);}
	AfterSpriting(renderSprite[getSpriteIdx]);

	SetAlpha(tempAlpha);
}

void RotateImage(int w, int h, int xs, int ys, int x, int y, bool flipX, float rotation, int effect, int alpha, float zoom, Vec2 anchorPoint, cocos2d::Sprite* src, int srcIdx){
    RotateImageAxes(w,h,xs,ys,x,y,flipX,rotation,effect,alpha,zoom,anchorPoint,src,srcIdx,1.f,1.f);
}

void DrawSwordAtHand(int detail, float x, float y, float rotation, bool flipX, float zoom, int alpha, int effect)
{
	const SwordSpriteInfo* info = GetSwordSpriteInfo(detail);
	if (!info || zoom <= 0 || alpha <= 0) return;
    // Share native artwork with uniform scale, retaining the normalized grip pivot.
    const int img=GRID_ITEM_FIRST_IMG+GridItems::FromItem(ITEM_SWORD,detail);
    if(!sprite[img])LoadImg(img);
    if(!sprite[img])return;
    const auto size=sprite[img]->getContentSize();
    if(size.width<=0||size.height<=0)return;
    const float nativeScale=NativeArtworkScale::gearFor(GridItems::FromItem(ITEM_SWORD,detail))*.5f;
    const float anchorX=info->pivotX/info->width,anchorY=info->pivotY/info->height;
    RotateImageAxes((int)size.width,(int)size.height,0,0,(int)x,(int)y,
        flipX,rotation,effect,alpha,zoom,
        Vec2(flipX?1.f-anchorX:anchorX,1.f-anchorY),sprite[img],img,
        nativeScale,nativeScale);
}

//---- 눕힌 검을 칸에 맞춰 그린다 ----
//
//가방 안에서 90도 돌려 놓은 검이다. 칼끝이 오른쪽을 본다. 돌리면 가로와
//세로가 바뀌므로 그 모양으로 칸에 맞춘다. 칸 한가운데를 중심으로 돌린다.
// 256px art retains the old logical 32px icon size at existing call sites.
bool DrawItemSeriesInBox(int icon,int x,int y,int w,int h,int alpha,bool rotate) {
    const int id=ItemSeries::FromIcon(icon);
    if(id<0 || !ItemSeries::Artwork[id].active || w<=0 || h<=0)return false;
    const int img=ITEM_SERIES_FIRST_IMG+id;
    if(!sprite[img])LoadImg(img);
    if(!sprite[img])return false;
    if(alpha<=0)return true;
    const float z=Min(w,h)/(float)ItemSeries::Size;
    if(rotate)RotateImage(ItemSeries::Size,ItemSeries::Size,0,0,x+w/2,y-h/2,false,90,0,alpha,z,Vec2(.5f,.5f),sprite[img],img);
    else DrawImage(ItemSeries::Size,ItemSeries::Size,0,0,x+(int)((w-ItemSeries::Size*z)*.5f),y-(int)((h-ItemSeries::Size*z)*.5f),false,0,0,0,alpha,z,sprite[img],img);
    return true;
}

bool DrawGridItemInBox(int type,int detail,int x,int y,int w,int h,int alpha,int rotate,int contentBottomInset) {
    rotate+=EquipmentFootprint::artworkTurns(type);
    const int id=GridItems::FromItem(type,detail);
    if(id<0 || w<=0 || h<=0)return false;
    // Grid and icon textures are separate assets with matching item designs.
    const int img=GRID_ITEM_FIRST_IMG+id;
    if(!sprite[img])LoadImg(img);
    if(!sprite[img])return false;
    if(alpha<=0)return true;
    const auto size=sprite[img]->getContentSize();
    if(size.width<=0 || size.height<=0)return false;
    // Preserve every original artwork aspect ratio; the board footprint is independent.
    float z=NativeArtworkScale::gearFor(id,DX/640.f);
    const bool glove=type>=ITEM_GUNTLET&&type<=ITEM_GLOVE;
    if(glove){const auto& bounds=WeaponCardBounds::Artwork[id];const bool sideways=((rotate%4+4)%4)%2!=0;
        z=NativeGearIcons::DisplayZoom(z,w,h,sideways?bounds.bottom-bounds.top:bounds.right-bounds.left,sideways?bounds.right-bounds.left:bounds.bottom-bounds.top);}
    // One centre anchor and raster route for every orientation. Corner snapping
    // must not change texture sampling when the same artwork rotates.
    const int cx=x+w/2;
    float cy=y-h/2,sourceX=size.width*.5f,sourceY=size.height*.5f;
    if(glove){const auto& bounds=WeaponCardBounds::Artwork[id];sourceX=(bounds.left+bounds.right)*.5f;sourceY=(bounds.top+bounds.bottom)*.5f;}
    if(contentBottomInset>=0){
        const auto& bounds=WeaponCardBounds::Artwork[id];
        const bool sideways=((rotate%4+4)%4)%2!=0;
        const float paintedH=(sideways?bounds.right-bounds.left:bounds.bottom-bounds.top)*z;
        // All equipment shares opaque-bounds centering, without family, size
        // or shape exceptions. Reserve available badge room without shrinking
        // or pushing a tall silhouette outside the existing card.
        sourceX=(bounds.left+bounds.right)*.5f;
        sourceY=(bounds.top+bounds.bottom)*.5f;
        const auto footprint=EquipmentFootprint::of(type,detail);
        const bool sparseBoomerang=type==ITEM_BOOMERANG&&EquipmentFootprint::count(footprint)<footprint.w*footprint.h;
        // Sparse boomerangs are registered as close to centre as their usable
        // holes permit. Keep that authored registration in all four rotations.
        if(sparseBoomerang){sourceX=size.width*.5f;sourceY=size.height*.5f;}
        else cy+=std::max(0.f,std::min((float)contentBottomInset,h-paintedH))*.5f;
    }
    const auto sourcePoint=[&](float px,float py){const float dx=(px-cx)/z,dy=(py-cy)/z;switch((rotate%4+4)%4){
     case 1:return Vec2(sourceX-dy,sourceY-dx);
     case 2:return Vec2(sourceX-dx,sourceY+dy);
     case 3:return Vec2(sourceX+dy,sourceY+dx);
     default:return Vec2(sourceX+dx,sourceY-dy);
    }};
    // Each card owns its image bounds, including while selected, dragged or rotated.
    const float cardLeft=std::max((float)clipX,(float)x),cardRight=std::min((float)clipX2,(float)(x+w));
    const float cardBottom=std::max((float)clipY2,(float)(y-h)),cardTop=std::min((float)clipY,(float)y);
    if(cardRight<=cardLeft||cardTop<=cardBottom)return true;
    float left=size.width,right=0,top=size.height,bottom=0;
    for(int corner=0;corner<4;++corner){const auto uv=sourcePoint(corner&1?cardRight:cardLeft,corner&2?cardTop:cardBottom);left=std::min(left,uv.x);right=std::max(right,uv.x);top=std::min(top,uv.y);bottom=std::max(bottom,uv.y);}
    const int sx=std::max(0,(int)std::ceil(left-.0001f)),sy=std::max(0,(int)std::ceil(top-.0001f));
    const int sw=std::min((int)size.width,(int)std::floor(right+.0001f))-sx,sh=std::min((int)size.height,(int)std::floor(bottom+.0001f))-sy;
    if(sw<=0||sh<=0)return true;
    // Crop UVs against the existing clip, retaining the original full-image centre
    // and exact uniform zoom. A scrolling menu must not leak rotated art.
    RotateImage(sw,sh,sx,sy,cx,cy,false,90.f*rotate,0,alpha,z,Vec2((sourceX-sx)/sw,1.f-(sourceY-sy)/sh),sprite[img],img);
    return true;
}

bool DrawBootsInBox(int type, int detail, int x, int y, int w, int h, int alpha)
{
	if(type<ITEM_GREAVES || type>ITEM_BOOTS)return false;
	if(DrawGridItemInBox(type,Max(0,Min(detail,7)),x,y,w,h,alpha,false))return true;
	int img = -1;
	const int d = Max(0, Min(detail, 7));
	if (type == ITEM_GREAVES) {
		img = ITEM_BOOTS_ROBIN0_IMG + d;
	}
	else if (type == ITEM_SHOES) {
		img = ITEM_BOOTS_DIANA0_IMG + d;
	}
	else if (type == ITEM_BOOTS) {
		img = ITEM_BOOTS_MAXX0_IMG + d;
	}
	else {
		return false;
	}

	if (!sprite[img]) LoadImg(img);
	if (!sprite[img]) return false;
	if (alpha <= 0) return true;

	const float imgW = sprite[img]->getContentSize().width;
	const float imgH = sprite[img]->getContentSize().height;
	if (imgW <= 0 || imgH <= 0) return false;
	const float zoom = Min((float)w / imgW, (float)h / imgH);
	DrawImage((int)imgW, (int)imgH, 0, 0,
		x + (int)((w - imgW * zoom) / 2.0f), y - (int)((h - imgH * zoom) / 2.0f),
		false, 0, 0, 0, alpha, zoom, sprite[img], img);
	return true;
}

bool DrawBootsInBoxRot(int type, int detail, int x, int y, int w, int h, int alpha)
{
	if(type<ITEM_GREAVES || type>ITEM_BOOTS)return false;
	if(DrawGridItemInBox(type,Max(0,Min(detail,7)),x,y,w,h,alpha,true))return true;
	int img = -1;
	const int d = Max(0, Min(detail, 7));
	if (type == ITEM_GREAVES) {
		img = ITEM_BOOTS_ROBIN0_IMG + d;
	}
	else if (type == ITEM_SHOES) {
		img = ITEM_BOOTS_DIANA0_IMG + d;
	}
	else if (type == ITEM_BOOTS) {
		img = ITEM_BOOTS_MAXX0_IMG + d;
	}
	else {
		return false;
	}

	if (!sprite[img]) LoadImg(img);
	if (!sprite[img]) return false;
	if (alpha <= 0) return true;

	const float imgW = sprite[img]->getContentSize().width;
	const float imgH = sprite[img]->getContentSize().height;
	if (imgW <= 0 || imgH <= 0) return false;
	const float zoom = Min((float)w / imgH, (float)h / imgW);
	RotateImage((int)imgW, (int)imgH, 0, 0, x + w / 2, y - h / 2,
		false, 90.0f, 0, alpha, zoom, Vec2(0.5f, 0.5f), sprite[img], img);
	return true;
}

bool DrawPantsInBox(int type, int detail, int x, int y, int w, int h, int alpha)
{
	if(type<ITEM_KILT || type>ITEM_PANTS)return false;
	if(DrawGridItemInBox(type,Max(0,Min(detail,7)),x,y,w,h,alpha,false))return true;
	int img = -1;
	const int d = Max(0, Min(detail, 7));
	if (type == ITEM_KILT) {
		img = ITEM_PANTS_ROBIN0_IMG + d;
	}
	else if (type == ITEM_SKIRT) {
		img = ITEM_PANTS_DIANA0_IMG + d;
	}
	else if (type == ITEM_PANTS) {
		img = ITEM_PANTS_MAXX0_IMG + d;
	}
	else {
		return false;
	}

	if (!sprite[img]) LoadImg(img);
	if (!sprite[img]) return false;
	if (alpha <= 0) return true;

	const float imgW = 64.0f;
	const float imgH = 64.0f;
	const float zoom = Min((float)w / imgW, (float)h / imgH);
	DrawImage((int)imgW, (int)imgH, 0, 0,
		x + (int)((w - imgW * zoom) / 2.0f), y - (int)((h - imgH * zoom) / 2.0f),
		false, 0, 0, 0, alpha, zoom, sprite[img], img);
	return true;
}

bool DrawGloveInBox(int type, int detail, int x, int y, int w, int h, int alpha)
{
	if(type<ITEM_GUNTLET || type>ITEM_GLOVE)return false;
	if(DrawGridItemInBox(type,Max(0,Min(detail,7)),x,y,w,h,alpha,false))return true;
	int img = -1;
	const int d = Max(0, Min(detail, 7));
	if (type == ITEM_GUNTLET) {
		img = ITEM_GLOVE_ROBIN0_IMG + d;
	}
	else if (type == ITEM_ARMLET) {
		img = ITEM_GLOVE_DIANA0_IMG + d;
	}
	else if (type == ITEM_GLOVE) {
		img = ITEM_GLOVE_MAXX0_IMG + d;
	}
	else {
		return false;
	}

	if (!sprite[img]) LoadImg(img);
	if (!sprite[img]) return false;
	if (alpha <= 0) return true;

	const float imgW = 64.0f;
	const float imgH = 64.0f;
	// Native gloves have a narrower silhouette than the neighboring atlas equipment.
	// Apply the same centered optical correction in reels, grids, and inventory icons.
	const float zoom = Min((float)w / imgW, (float)h / imgH) * 1.12f;
	DrawImage((int)imgW, (int)imgH, 0, 0,
		x + (int)((w - imgW * zoom) / 2.0f), y - (int)((h - imgH * zoom) / 2.0f),
		false, 0, 0, 0, alpha, zoom, sprite[img], img);
	return true;
}

bool DrawArmorInBox(int type, int detail, int x, int y, int w, int h, int alpha)
{
	if(type<ITEM_ARMOR || type>ITEM_COAT)return false;
	if(DrawGridItemInBox(type,Max(0,Min(detail,7)),x,y,w,h,alpha,false))return true;
	int img = -1;
	const int d = Max(0, Min(detail, 7));
	const float imgW = 64.0f;
	const float imgH = (d < 6) ? 64.0f : 96.0f;

	if (type == ITEM_ARMOR) {
		img = ITEM_ARMOR_ROBIN0_IMG + d;
	}
	else if (type == ITEM_VEST) {
		img = ITEM_VEST_DIANA0_IMG + d;
	}
	else if (type == ITEM_COAT) {
		img = ITEM_COAT_MAXX0_IMG + d;
	}
	else {
		return false;
	}

	if (!sprite[img]) LoadImg(img);
	if (!sprite[img]) return false;
	if (alpha <= 0) return true;

	const float zoom = Min((float)w / imgW, (float)h / imgH);
	DrawImage((int)imgW, (int)imgH, 0, 0,
		x + (int)((w - imgW * zoom) / 2.0f), y - (int)((h - imgH * zoom) / 2.0f),
		false, 0, 0, 0, alpha, zoom, sprite[img], img);
	return true;
}

void DrawImage(int w, int h, int xs, int ys, int x, int y, bool flipX, int cmfRotation, float rotation, int effect, int alpha, float zoom, cocos2d::Sprite* src, int srcIdx)
{
	DrawImageScale(
		w, h,
		xs, ys,
		x, y,
		flipX,
		cmfRotation,
		rotation,
		effect,
		alpha,
		zoom, zoom,   // ���� zoom�� X/Y ���� ������ ����
		src,
		srcIdx);
}

void DrawImageScale(int w, int h, int xs, int ys, int x, int y, bool flipX, int cmfRotation, float rotation, int effect, int alpha, float zoomX, float zoomY, cocos2d::Sprite* src, int srcIdx)
{
    const int series=ItemSeries::FromAtlas(srcIdx-ITEM_IMG,w,h,xs,ys);
    if(series>=0 && ItemSeries::Artwork[series].active){
        const int image=ITEM_SERIES_FIRST_IMG+series;
        if(!sprite[image])LoadImg(image);
        if(sprite[image]){src=sprite[image];srcIdx=image;w=h=ItemSeries::Size;xs=ys=0;zoomX=ItemSeries::Zoom(zoomX);zoomY=ItemSeries::Zoom(zoomY);}
    }

    if(src&&WeaponArtworkView::Id(srcIdx)>=0){
        const int id=WeaponArtworkView::Id(srcIdx),type=id/35,detail=id%35;
        const auto& old=WeaponArtworkView::Legacy[id];const auto tex=src->getTexture()->getContentSizeInPixels();
        xs=(int)std::round(xs*tex.width/old.w);ys=(int)std::round(ys*tex.height/old.h);
        w=(int)std::round(w*tex.width/old.w);h=(int)std::round(h*tex.height/old.h);
        const float nativeScale=NativeArtworkScale::gearFor(id)*.5f;
        zoomX*=nativeScale;zoomY*=nativeScale;
    }

    if(srcIdx>=ITEM_SERIES_FIRST_IMG&&srcIdx<=ITEM_SERIES_LAST_IMG){
        const int id=srcIdx-ITEM_SERIES_FIRST_IMG;
        xs+=ItemSeries::AtlasX(id);ys+=ItemSeries::AtlasY(id);
    }else if(srcIdx>=ITEM_IMG+3&&srcIdx<ITEM_IMG+8){
        w*=8;h*=8;xs*=8;ys*=8;zoomX/=8.f;zoomY/=8.f;
    }

	if (!src)
		return;
	if (zoomX <= 0.0f || zoomY <= 0.0f)
		return;

	int tempAlpha = m_lgrpAlpha;

	//그릴 자리를 실수로도 들고 간다.
	//
	//x, y 는 정수인데 그려질 크기는 w * zoom 이라 소수다. 그래서 옆으로
	//이어 붙이는 그림(개구리 혀, 위성 레이저 기둥, 성보스 팔)은 한 장마다
	//끝이 조금씩 모자라 실틈이 보였다. 맨 아래에서 양쪽 끝을 같은 규칙으로
	//격자에 맞춰 그 틈을 없앤다.
	float fx = (float)x;
	float fy = (float)y;
	int preClipX;
	int preClipY;

	//타격 줌. 클리핑보다 먼저 옮겨야 한다. clipX/clipY는 화면상의 플레이영역이라
	//줌과 무관하게 그대로 두는 것이 맞고, 옮긴 뒤 그 영역으로 잘라야 한다.
	if (HitZoomOn()) {
		//HitZoomPoint 와 같은 식이되 소수를 버리지 않는다. 여기서 깎으면
		//이어 붙인 두 장의 맞닿는 끝이 서로 다른 값으로 떨어진다.
		fx = hitZoomCX + (fx - hitZoomCX) * hitZoom;
		fy = hitZoomCY + (fy - hitZoomCY) * hitZoom;
		x = (int)fx;
		y = (int)fy;
		zoomX *= hitZoom;
		zoomY *= hitZoom;
	}

	preClipX = x;
	preClipY = y;

#ifdef CLIPPING

	if (flipX == false) {
		switch (cmfRotation) {
		case 0:
			if (x < clipX) {
				xs += (float)(clipX - x) / zoomX;
				w -= (float)(clipX - x) / zoomX;
				x = clipX;
			}
			if (x + (float)w * zoomX > clipX2) {
				w = (float)(clipX2 - x) / zoomX;
			}
			if (y > clipY) {
				ys += (float)(y - clipY) / zoomY;
				h -= (float)(y - clipY) / zoomY;
				y = clipY;
			}
			if (y - (float)h * zoomY < clipY2) {
				h = (float)(y - clipY2) / zoomY;
			}
			if (w <= 0 || h <= 0)
				return;
			break;

		case 90:
			// ȸ�� 90�������� ȭ�� X�� ���̰� ���� h * zoomY
			// ȭ�� Y�� ���̰� ���� w * zoomX
			if (x < clipX) {
				h += (float)(x - clipX) / zoomY;
				x = clipX;
			}
			if (x + (float)h * zoomY > clipX2) {
				ys += (float)(x + (float)h * zoomY - clipX2) / zoomY;
				h = (float)(clipX2 - x) / zoomY;
			}
			if (y > clipY) {
				xs += (float)(y - clipY) / zoomX;
				w -= (float)(y - clipY) / zoomX;
				y = clipY;
			}
			if (y - (float)w * zoomX < clipY2) {
				w = (float)(y - clipY2) / zoomX;
			}
			if (w <= 0 || h <= 0)
				return;
			break;

		case 180:
			if (x < clipX) {
				w += (float)(x - clipX) / zoomX;
				x = clipX;
			}
			if (x + (float)w * zoomX > clipX2) {
				xs += (float)(x + (float)w * zoomX - clipX2) / zoomX;
				w = (float)(clipX2 - x) / zoomX;
			}
			if (y > clipY) {
				h -= (float)(y - clipY) / zoomY;
				y = clipY;
			}
			if (y - (float)h * zoomY < clipY2) {
				ys += (float)(clipY2 - ((float)y - (float)h * zoomY)) / zoomY;
				h -= (float)(clipY2 - ((float)y - (float)h * zoomY)) / zoomY;
			}
			if (w <= 0 || h <= 0)
				return;
			break;

		case 270:
			if (x < clipX) {
				ys += (float)(clipX - x) / zoomY;
				h -= (float)(clipX - x) / zoomY;
				x = clipX;
			}
			if (x + (float)h * zoomY > clipX2) {
				h -= (float)(x + (float)h * zoomY - clipX2) / zoomY;
			}
			if (y > clipY) {
				w -= (float)(y - clipY) / zoomX;
				y = clipY;
			}
			if (y - (float)w * zoomX < clipY2) {
				xs += (float)(clipY2 - ((float)y - (float)w * zoomX)) / zoomX;
				w = (float)(y - clipY2) / zoomX;
			}
			if (w <= 0 || h <= 0)
				return;
			break;
		}
	}
	else {
		switch (cmfRotation) {
		case 0:
			if (x < clipX) {
				w -= (float)(clipX - x) / zoomX;
				x = clipX;
			}
			if (x + (float)w * zoomX > clipX2) {
				xs += (float)(x + (float)w * zoomX - clipX2) / zoomX;
				w -= (float)(x + (float)w * zoomX - clipX2) / zoomX;
			}
			if (y > clipY) {
				ys += (float)(y - clipY) / zoomY;
				h -= (float)(y - clipY) / zoomY;
				y = clipY;
			}
			if (y - (float)h * zoomY < clipY2) {
				h = (float)(y - clipY2) / zoomY;
			}
			if (w <= 0 || h <= 0)
				return;
			break;

		case 90:
			if (x < clipX) {
				ys -= (float)(x - clipX) / zoomY;
				h += (float)(x - clipX) / zoomY;
				x = clipX;
			}
			if (x + (float)h * zoomY > clipX2) {
				h = (float)(clipX2 - x) / zoomY;
			}
			if (y > clipY) {
				xs += (float)(y - clipY) / zoomX;
				w -= (float)(y - clipY) / zoomX;
				y = clipY;
			}
			if (y - (float)w * zoomX < clipY2) {
				w -= (float)(clipY2 - (y - (float)w * zoomX)) / zoomX;
			}
			if (w <= 0 || h <= 0)
				return;
			break;

		case 180:
			if (x < clipX) {
				xs -= (float)(x - clipX) / zoomX;
				w += (float)(x - clipX) / zoomX;
				x = clipX;
			}
			if (x + (float)w * zoomX > clipX2) {
				w = (float)(clipX2 - x) / zoomX;
			}
			if (y > clipY) {
				h -= (float)(y - clipY) / zoomY;
				y = clipY;
			}
			if (y - (float)h * zoomY < clipY2) {
				ys += (float)(clipY2 - (y - (float)h * zoomY)) / zoomY;
				h -= (float)(clipY2 - (y - (float)h * zoomY)) / zoomY;
			}
			if (w <= 0 || h <= 0)
				return;
			break;

		case 270:
			if (x < clipX) {
				h += (float)(x - clipX) / zoomY;
				x = clipX;
			}
			if (x + (float)h * zoomY > clipX2) {
				ys += (float)(x + (float)h * zoomY - clipX2) / zoomY;
				h = (float)(clipX2 - x) / zoomY;
			}
			if (y > clipY) {
				w -= (float)(y - clipY) / zoomX;
				y = clipY;
			}
			if (y - (float)w * zoomX < clipY2) {
				xs += (float)(clipY2 - (y - (float)w * zoomX)) / zoomX;
				w = (float)(y - clipY2) / zoomX;
			}
			if (w <= 0 || h <= 0)
				return;
			break;
		}
	}

#endif

	//클리핑이 자리를 옮겼으면 그 값이 곧 정답이다(clipX/clipY 는 정수다).
	if (x != preClipX)
		fx = (float)x;
	if (y != preClipY)
		fy = (float)y;

	//양쪽 끝을 픽셀 격자에 맞춘다.
	//
	//크기를 반올림하는 게 아니라 "끝나는 자리"를 반올림하고 그 차이를 크기로
	//삼는 것이 요점이다. 이어 붙인 두 장은 앞 장의 끝과 뒷 장의 시작이
	//실수로는 같은 값이므로, 같은 규칙으로 반올림하면 정수로도 같은 값이
	//되어 틈도 겹침도 안 생긴다.
	//
	//돌려 그리는 그림은 축이 어긋나 이 셈이 성립하지 않으므로 건드리지
	//않는다. 앵커가 (0,1)이라 x 는 왼쪽, y 는 위쪽 끝이다.
	if (cmfRotation == 0 && rotation == 0.0f && w > 0 && h > 0) {
		float left = floorf(fx + 0.5f);
		float top = floorf(fy + 0.5f);
		float right = floorf(fx + (float)w * zoomX + 0.5f);
		float bottom = floorf(fy - (float)h * zoomY + 0.5f);

		if (right - left >= 1.0f && top - bottom >= 1.0f) {
			// Uniform artwork keeps its authored aspect and shared source-pixel scale.
			// Explicitly stretched UI tiles still snap both edges to close seams.
			if (fabsf(zoomX - zoomY) > 0.000001f) {
				zoomX = (right - left) / (float)w;
				zoomY = (top - bottom) / (float)h;
			}
			fx = left;
			fy = top;
		}
	}

	if (alpha > 0) {
		SetAlpha(alpha);
	}

	GetSpriteIndex(srcIdx);

	if (getSpriteIdx == totalRenderCnt) {
		renderSprite[getSpriteIdx] = Sprite::createWithSpriteFrame(src->getSpriteFrame());
		renderSprite[getSpriteIdx]->retain();
		renderSpriteIndex[getSpriteIdx] = getSpriteTexture;

		if(sameRenderSpriteCur[srcIdx]<3000)sameRenderSpriteArr[srcIdx][sameRenderSpriteCur[srcIdx]] = totalRenderCnt;
		sameRenderSpriteMax[srcIdx]++;
		sameRenderSpriteCur[srcIdx]++;
		totalRenderCnt++;
	}

	ApplyRasterFilter(renderSprite[getSpriteIdx],getSpriteTexture);

	if (grayScale) {
		renderSprite[getSpriteIdx]->setGLProgram(
			GLProgramCache::getInstance()->getGLProgram("grayscale")
		);
	}
	else {
		renderSprite[getSpriteIdx]->setGLProgram(
			GLProgramCache::getInstance()->getGLProgram(
				GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP
			)
		);
	}

	if (blendDepth) {
		renderSprite[getSpriteIdx]->setBlendFunc(BLEND_BLENDMODE);
	}

	if (effect) {
		renderSprite[getSpriteIdx]->setBlendFunc(BLEND_LIGHTEN);
		glBlendEquation(GL_MAX_EXT);
		SetAlpha(m_lgrpAlpha - LIGHTENALPHA);
	}

	renderSprite[getSpriteIdx]->setOpacity((int)(m_lgrpAlpha * EMPTY / 32));
	const bool nativeHalfTurn=WeaponArtworkView::Id(srcIdx)>=70;
	renderSprite[getSpriteIdx]->setFlippedX(flipX!=nativeHalfTurn);
	renderSprite[getSpriteIdx]->setFlippedY(nativeHalfTurn);

	renderSprite[getSpriteIdx]->setScaleX(zoomX);
	renderSprite[getSpriteIdx]->setScaleY(zoomY);

	switch (cmfRotation) {
	case 0:
		renderSprite[getSpriteIdx]->setRotation(rotation);
		renderSprite[getSpriteIdx]->setAnchorPoint(Vec2(0.0f, 1.0f));
		break;

	case 90:
		if (flipX == true) {
			renderSprite[getSpriteIdx]->setRotation(rotation + 270);
			renderSprite[getSpriteIdx]->setAnchorPoint(Vec2(1.0f, 1.0f));
		}
		else {
			renderSprite[getSpriteIdx]->setRotation(rotation + 90);
			renderSprite[getSpriteIdx]->setAnchorPoint(Vec2(0.0f, 0.0f));
		}
		break;

	case 180:
		renderSprite[getSpriteIdx]->setRotation(rotation + 180);
		renderSprite[getSpriteIdx]->setAnchorPoint(Vec2(1.0f, 0.0f));
		break;

	case 270:
		if (flipX == true) {
			renderSprite[getSpriteIdx]->setRotation(rotation + 90);
			renderSprite[getSpriteIdx]->setAnchorPoint(Vec2(0.0f, 0.0f));
		}
		else {
			renderSprite[getSpriteIdx]->setRotation(rotation + 270);
			renderSprite[getSpriteIdx]->setAnchorPoint(Vec2(1.0f, 1.0f));
		}
		break;
	}

	renderSprite[getSpriteIdx]->setTextureRect(Rect(xs, ys, w, h));
	renderSprite[getSpriteIdx]->setPosition(Vec2(fx, fy));
    ReviewRangedArtworkAxes(renderSprite[getSpriteIdx],srcIdx,"axis-draw");
    renderSprite[getSpriteIdx]->setColor(Color3B::WHITE);

	if (baseColor) {
		if (baseColor == 0xFFFFFF && !grayScale) {
			renderSprite[getSpriteIdx]->setGLProgram(
				GLProgramCache::getInstance()->getGLProgram("whitescale")
			);
		}
		else {
			renderSprite[getSpriteIdx]->setColor(Color3B(
				(baseColor >> 16) & 0xFF,
				(baseColor >> 8) & 0xFF,
				baseColor & 0xFF
			));
		}
	}
	else if (!grayScale) {
		renderSprite[getSpriteIdx]->setGLProgram(
			GLProgramCache::getInstance()->getGLProgram(
				GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP
			)
		);
	}

	if(!effect){ApplyAuthoredCastleTone(renderSprite[getSpriteIdx],srcIdx,ys,xs);ApplyStageBackgroundSeam(renderSprite[getSpriteIdx],srcIdx);ApplyCastleRoomUpgradeBlend(renderSprite[getSpriteIdx],srcIdx);ApplyCastleFacilityTone(renderSprite[getSpriteIdx],srcIdx);}
	AfterSpriting(renderSprite[getSpriteIdx]);

	SetAlpha(tempAlpha);
}

void ShadowImageAxes(int w, int h, int xs, int ys, int x, int y, int res, float magnifyX, float magnifyY)
{
	cocos2d::Sprite* src;

	if (m_lgrpAlpha == 0 || magnifyX <= 0 || magnifyY <= 0 || w <= 0 || h <= 0)
		return;

	//x += offX;
	//y += offY;

	//타격 줌
	if (HitZoomOn()) {
		HitZoomPoint(&x, &y);
		magnifyX *= hitZoom; magnifyY *= hitZoom;
	}
	float drawX=(float)x,drawY=(float)y;
	float sourceX=(float)xs,sourceY=(float)ys,sourceW=(float)w,sourceH=(float)h;
#ifdef CLIPPING
	// Intersect in screen pixels, then convert the clipped edges to source pixels.
	// Comparing unscaled w/h sampled beyond the shadow cell on small reel symbols.
	const float left=Max(drawX,(float)clipX),right=Min(drawX+w*magnifyX,(float)clipX2);
	const float top=Min(drawY,(float)clipY),bottom=Max(drawY-h*magnifyY,(float)clipY2);
	if(right<=left || top<=bottom)return;
	sourceX+=(left-drawX)/magnifyX;sourceY+=(drawY-top)/magnifyY;
	sourceW=(right-left)/magnifyX;sourceH=(top-bottom)/magnifyY;
	drawX=left;drawY=top;
#endif

	if (!sprite[res])
		LoadImg(res);
	if (!sprite[res])return;

	LoadSpriteFromTexture(res);
	src = renderSprite[getSpriteIdx];

	src->setBlendFunc(BLEND_SHADOW);
	src->setScaleX(magnifyX);
	src->setScaleY(magnifyY);
	src->setTextureRect(Rect(sourceX, sourceY, sourceW, sourceH));
	src->setPosition(Vec2(drawX, drawY));
	src->setColor(Color3B::WHITE);
	if (baseColor)//if (baseColor != 0x000000 && !baseColor)
	{
		if (baseColor == 0xFFFFFF)
			src->setGLProgram(GLProgramCache::getInstance()->getGLProgram("whitescale"));
		else
			src->setColor(Color3B((baseColor >> 16) & 0xFF, (baseColor >> 8) & 0xFF, baseColor & 0xFF));
	}
	else
		src->setGLProgram(GLProgramCache::getInstance()->getGLProgram(GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP));


	AfterSpriting(src);
}

void ShadowImage(int w,int h,int xs,int ys,int x,int y,int res,float magnify)
{
 ShadowImageAxes(w,h,xs,ys,x,y,res,magnify,magnify);
}


void ProcessWave(void)
{
	int i, j;

	waveFrame++;

	if (waveFrame > 1000) {
		InitGraphics();
		waveFrame = 0;
	}

	for (i = 1; i < WAVE_DIAMETER - 1; i++) {
		for (j = 0; j < WAVE_DIAMETER; j++) {
			a.waves[i * WAVE_DIAMETER + j] = (signed short)(
				((a.waves[(i - 1) * WAVE_DIAMETER + j - 1] +
					a.waves[(i - 1) * WAVE_DIAMETER + j] +
					a.waves[(i - 1) * WAVE_DIAMETER + j + 1] +
					a.waves[i * WAVE_DIAMETER + j - 1] +
					a.waves[i * WAVE_DIAMETER + j + 1] +
					a.waves[(i + 1) * WAVE_DIAMETER + j - 1] +
					a.waves[(i + 1) * WAVE_DIAMETER + j] +
					a.waves[(i + 1) * WAVE_DIAMETER + j + 1]) >> 2) -
				a.waves[i * WAVE_DIAMETER + j]);
		}
	}
}

void Waterize(int x, int y, int w, int h)
{
	//int i, j;
	//unsigned short *xx, *yy;
	//int xOffset, yOffset, tPxl = 0;

#ifdef CLIPPING
	if (x < clipX) { w += (x - clipX); x = clipX; }
	if (x + w > clipX2) { w = clipX2 - x; }
	if (y < clipY) { h += (y - clipY); y = clipY; }
	if (y > clipY2) { h = Min(h, h - (clipY2 - y)); }
	if (w <= 0 || h <= 0)
		return;
#endif
}

void ZoomImage(int cx, int cy, int zoom)
{
	if (zoom == 256)
		return;

	cx = Max(0, Min(DX - 1, cx));
	cy = Max(0, Min(DY - 1, cy));

	//화면버퍼를 직접 스케일하지 않는다.
	//Stage 3에서 인자로 받던 렌더텍스처(buff)를 gRenderTarget으로 바꿨는데, 그건 프레임 중
	//gScreenBuffer라서 화면 전체가 대상이 되어버렸다. 게다가 zoom / 256이 정수 나눗셈이라
	//zoom이 256 미만이면 setScale(0)이 되고, 되돌리는 코드가 없어 화면이 영영 사라진다
	//(메뉴를 열면 단색만 보이던 원인). cx, cy는 계산만 하고 쓰지도 않아 중심 기준 확대도
	//구현돼 있지 않았다. 확대 연출이 필요하면 화면버퍼가 아닌 별도 대상에 다시 만들어야 한다.
	//gRenderTarget->setScale(float(zoom) / 256.0f);
}
//
void GammaImage(int gamma, int type, float zoom)
{
}

void InitContext(void)
{
	//int offset[2];
	m_lgrpAlpha = 32;
}

/*----------------------------------------------------------------------------
**			SCREEN BUFFER / RENDER TARGET
**--------------------------------------------------------------------------*/

//ȭ����۸�?������ �����Ѵ�. DX/DY �� Ȯ���� ��(Core::init)�� �� ���� ȣ���ؾ� �Ѵ�.
void InitScreenBuffer(void)
{
	if (gScreenBuffer)
		return;

	gScreenLayer = cocos2d::Layer::create();
	gScreenLayer->retain();

	gScreenBuffer = cocos2d::RenderTexture::create((int)AdaptiveUi::state().layout.width, DY);
	gScreenBuffer->retain();
	//DrawBuffer() �� ���� ��ǥ �Ծ�: �»��?����(anchor 0,1)�� ��ġ�� (0, DY)
	gScreenBuffer->getSprite()->setAnchorPoint(Vec2(0.0f, 1.0f));
	gScreenBuffer->setPosition(Vec2(0, DY));
}

//������ ����. ������ ���?��ο�� ȭ����ۿ�?���δ�.
void BeginScreenBuffer(void)
{
	if (!screenBuffer || !gScreenBuffer)
		return;

	gScreenBuffer->beginWithClear(0, 0, 0, 0);

	gRenderTarget = gScreenBuffer;
	gRenderLayer = gScreenLayer;
}

//������ ����. ȭ����۸�?�ݰ�, ���� �� ���� �ٿ� ȭ�鿡 ǥ���Ѵ�.
//스팟라이트를 이번 프레임에 켠다. EndScreenBuffer()가 소비한 뒤 자동으로 꺼지므로
//강조하고 싶은 프레임마다 그리는 자리에서 불러주면 된다.
//x, y는 게임 좌표(y가 위로 증가, 화면 위쪽이 DY)의 스팟 중심이다.
//inner까지는 원본 밝기 그대로, radius 바깥은 전부 darkness로 덮인다.
//
//한 프레임에 여러 번 부르면 그만큼 밝은 지점이 늘어난다(최대 MAXSPOTLIGHT개).
//한 번만 부르던 기존 호출부는 그대로 하나짜리로 동작한다.
//darkness는 스팟마다 따로 둘 수 없어(암전은 화면 전체에 한 번 깔린다) 마지막 값이 이긴다.
void SetSpotlight(float x, float y, float inner, float radius, float darkness)
{
    AdaptiveUi::point(x,y);inner*=AdaptiveUi::scale();radius*=AdaptiveUi::scale();
	gSpotlightDarkness = darkness;

	if (gSpotlightCnt >= MAXSPOTLIGHT)
		return;

	gSpotlightX[gSpotlightCnt] = x;
	gSpotlightY[gSpotlightCnt] = y;
	gSpotlightInner[gSpotlightCnt] = inner;
	gSpotlightRadius[gSpotlightCnt] = radius;
	gSpotlightCnt++;

	gSpotlightOn = true;
}

//암전에서 뺄 사각형을 지정한다. 대화창처럼 스팟과 별개로 밝게 남겨야 하는 UI에 쓴다.
//x, y는 사각형의 왼쪽/윗변이고 h는 아래로 뻗는다. DrawCmfPopUp() 등과 인자가 같다.
//SetSpotlight()과 마찬가지로 EndScreenBuffer()가 소비한 뒤 꺼진다.
//한 프레임에 여러 번 부르면 그만큼 늘어난다(최대 MAXKEEPRECT개).
void SetSpotlightKeepRect(float x, float y, float w, float h, float soft)
{
    AdaptiveUi::point(x,y);const float z=AdaptiveUi::scale();w*=z;h*=z;soft*=z;
	if (gSpotlightKeepCnt >= MAXKEEPRECT)
		return;

	gSpotlightKeepX[gSpotlightKeepCnt] = x;
	gSpotlightKeepY[gSpotlightKeepCnt] = y;
	gSpotlightKeepW[gSpotlightKeepCnt] = w;
	gSpotlightKeepH[gSpotlightKeepCnt] = h;
	gSpotlightKeepSoft[gSpotlightKeepCnt] = soft;
	gSpotlightKeepCnt++;
}

//화면버퍼 스프라이트에 스팟라이트 쉐이더를 걸거나 원래 쉐이더로 되돌린다.
static void ApplySpotlight(void)
{
	static cocos2d::GLProgram* savedScreenProgram = nullptr;
	static bool spotlightApplied = false;

	cocos2d::Sprite* sp = gScreenBuffer->getSprite();

	if (sp == nullptr)
		return;

	if (gSpotlightOn == false) {
		//셰이더를 매 프레임 갈아끼우지 않도록, 걸어둔 상태일 때만 되돌린다.
		if (spotlightApplied) {
			sp->setGLProgram(savedScreenProgram ? savedScreenProgram
				: GLProgramCache::getInstance()->getGLProgram(GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR));
			spotlightApplied = false;
		}
		return;
	}

	if (spotlightApplied == false) {
		//원래 쉐이더는 처음 한 번만 기억해 둔다. 되돌릴 때 쓴다.
		if (savedScreenProgram == nullptr)
			savedScreenProgram = sp->getGLProgram();

		sp->setGLProgram(shader_spotlight);
		spotlightApplied = true;
	}

	cocos2d::GLProgramState* st = sp->getGLProgramState();

	if (st) {
		//NPOT을 못 쓰는 기기에서는 텍스처가 2의 거듭제곱으로 패딩되어
		//v_texCoord가 0~1을 다 쓰지 않는다. 그 비율을 넘겨 셰이더에서 되돌린다.
		Vec2 texScale(1.0f, 1.0f);
		cocos2d::Texture2D* tex = sp->getTexture();

		if (tex && tex->getPixelsWide() > 0 && tex->getPixelsHigh() > 0) {
			texScale.x = tex->getContentSize().width / (float)tex->getPixelsWide();
			texScale.y = tex->getContentSize().height / (float)tex->getPixelsHigh();
		}

		//셰이더는 항상 MAXSPOTLIGHT개를 다 훑는다(GLSL ES 1.00에서 uniform으로 루프를
		//끊기가 까다롭다). 안 쓰는 칸은 화면 밖 멀리에 반경 1로 두면 밝기 기여가 0이 된다.
		//inner == radius면 smoothstep이 정의되지 않으므로 반드시 벌려 둔다.
		//static이어야 한다. setUniformVec2v()/setUniformFloatv()는 값을 복사하지 않고
		//넘긴 포인터를 그대로 들고 있다가 실제로 그릴 때 읽는다(CCGLProgramState.cpp의
		//UniformValue::setVec2v). 지역배열로 두면 이 함수를 빠져나온 뒤 사라진 스택을
		//읽어서 스팟라이트가 통째로 엉뚱하게 계산된다.
		static Vec2 spotCenter[MAXSPOTLIGHT];
		static float spotInner[MAXSPOTLIGHT];
		static float spotRadius[MAXSPOTLIGHT];
		static Vec4 keepRect[MAXKEEPRECT];
		static float keepSoft[MAXKEEPRECT];

		for (int k = 0; k < MAXKEEPRECT; k++) {
			if (k < gSpotlightKeepCnt) {
				keepRect[k] = Vec4(gSpotlightKeepX[k], gSpotlightKeepY[k], gSpotlightKeepW[k], gSpotlightKeepH[k]);
				keepSoft[k] = gSpotlightKeepSoft[k] > 0.0f ? gSpotlightKeepSoft[k] : 1.0f;
			}
			else {
				//폭이 0이면 셰이더가 건너뛴다.
				keepRect[k] = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
				keepSoft[k] = 1.0f;
			}
		}

		for (int s = 0; s < MAXSPOTLIGHT; s++) {
			if (s < gSpotlightCnt) {
				spotCenter[s] = Vec2(gSpotlightX[s], gSpotlightY[s]);
				spotInner[s] = gSpotlightInner[s];
				spotRadius[s] = Max(gSpotlightRadius[s], gSpotlightInner[s] + 1.0f);
			}
			else {
				spotCenter[s] = Vec2(-100000.0f, -100000.0f);
				spotInner[s] = 0.0f;
				spotRadius[s] = 1.0f;
			}
		}

		st->setUniformVec2("u_texScale", texScale);
		st->setUniformVec2("u_resolution", Vec2(AdaptiveUi::state().layout.width, (float)DY));
		st->setUniformVec2v("u_center", MAXSPOTLIGHT, spotCenter);
		st->setUniformFloatv("u_inner", MAXSPOTLIGHT, spotInner);
		st->setUniformFloatv("u_radius", MAXSPOTLIGHT, spotRadius);
		st->setUniformFloat("u_darkness", gSpotlightDarkness);
		st->setUniformVec4v("u_keepRect", MAXKEEPRECT, keepRect);
		st->setUniformFloatv("u_keepSoft", MAXKEEPRECT, keepSoft);
	}

	//즉시모드. 다음 프레임에 다시 켜지 않으면 꺼진다.
	gSpotlightOn = false;
	gSpotlightCnt = 0;
	gSpotlightKeepCnt = 0;
}

void EndScreenBuffer(void)
{
	if (!screenBuffer || !gScreenBuffer)
		return;

	gScreenBuffer->end();

	gRenderTarget = nullptr;
	gRenderLayer = nullptr;

	ApplySpotlight();
	AuditDrawnTexture(gScreenBuffer->getSprite()->getTexture());

	//���� ���� ȭ����۴�?�� ������ ���ŵǹǷ� ������ ���� �ʿ䰡 ����.
	if (gScreenBuffer->getParent() == nullptr)
		curScene->addChild(gScreenBuffer);
}

//������ũ�� ����(bufferTexture[BUFFER_*])�� ���� Ÿ���� ��ȯ�Ѵ�.
//�����ؽ�ó�� ��ø begin �� �� �ǹǷ� ���� �ִ� ���� Ÿ���� �ݾ� �ΰ� Pop ���� �ǻ츰��.
static cocos2d::RenderTexture* savedRenderTarget = nullptr;
static cocos2d::Layer* savedRenderLayer = nullptr;

void PushRenderTarget(cocos2d::RenderTexture* dest, cocos2d::Layer* layer, bool clear)
{
	if (!dest)
		return;

	savedRenderTarget = gRenderTarget;
	savedRenderLayer = gRenderLayer;

	if (savedRenderTarget)
		savedRenderTarget->end();

	if (clear)
		dest->beginWithClear(0, 0, 0, 0);
	else
		dest->begin();

	gRenderTarget = dest;
	gRenderLayer = layer;
}

void PopRenderTarget(void)
{
	if (gRenderTarget)
		gRenderTarget->end();

	//�ݾ� �ξ��� ���� Ÿ���� �ٽ� ����. beginWithClear �� �ƴ϶� begin �̾��?
	//�̹� �׷� �� ������ �������� �ʴ´�.
	if (savedRenderTarget)
		savedRenderTarget->begin();

	gRenderTarget = savedRenderTarget;
	gRenderLayer = savedRenderLayer;

	savedRenderTarget = nullptr;
	savedRenderLayer = nullptr;
}

//?�면보다 ???�프?�크�?버퍼(bufferTexture[BUFFER_*])??그리??중인지.
//?�면버퍼???�면�?같�? ?�기?��?�??�외?�다.
bool IsOffscreenTarget(void)
{
	return gRenderTarget != nullptr && gRenderTarget != gScreenBuffer;
}

void SetSectionClip(int x, int y, int w, int h, bool outScreen)
{
	if (outScreen) {
		clipX = x;
		clipY = y;
		clipX2 = x + w;
		clipY2 = y - h;
	}
	else {
		clipX = Max(AdaptiveUi::sceneLeft(), x);
		clipY = Min(AdaptiveUi::sceneTop(DY), y);
		clipX2 = Min(AdaptiveUi::inWorld()||AdaptiveUi::centeredMenu()?AdaptiveUi::sceneLeft()+AdaptiveUi::sceneWidth():DX, x + w);
		clipY2 = Max(AdaptiveUi::sceneBottom(0), y - h);
	}
}


void UnSectionClip(bool outScreen)
{
	if (outScreen) {
		clipX = -DX * 10;
		clipY = DY * 10 - 1;
		clipX2 = DX * 10;
		clipY2 = -DY * 10 + 1;
	}
	else {
		clipX = AdaptiveUi::sceneLeft();
		clipY = AdaptiveUi::sceneTop(DY);
		clipX2 = AdaptiveUi::inWorld()||AdaptiveUi::centeredMenu()?AdaptiveUi::sceneLeft()+AdaptiveUi::sceneWidth():AdaptiveUi::wideLobby()?(int)AdaptiveUi::state().layout.width:DX;
		clipY2 = AdaptiveUi::sceneBottom(0);
	}
}

void SetColor(int color)
{
	baseColor = color;
}

void SetFontColor(int color)
{
	fontColor = color;
}

void ScreenDarken(int alpha)
{
	//return;
	if (alpha > 0) {
		if (screenDarken == false)
			screenDarken = true;
		else
			screenDarken++;

		if (screenDarken > alpha)
			screenDarken = alpha;
	}
	else if (alpha == 0) {
		if (screenDarken > 0)
			screenDarken--;
	}

	if (screenDarken > 0) {
		SetAlpha(screenDarken);
		MemRect(0, DY, DX, DY, COLOR_BLACK);
		SetAlpha(32);
	}
}

void MemRectFrameThick(int x, int y, int w, int h, int fillCol, int thick)
{
	int i;
	for (i = 0; i < thick; i++) {
		MemRectFrame(x + i, y - i, w - i * 2, h - 2 * i, fillCol);
	}
}

void MemRect(int x, int y, int w, int h, int fillCol)
{
 if(AdaptiveUi::centeredMenu()&&!AdaptiveUi::inWorld()&&!AdaptiveUi::state().bypass&&gRenderTarget==gScreenBuffer&&x==0&&y==DY&&w==DX&&h==DY){x=AdaptiveUi::sceneLeft();w=AdaptiveUi::sceneWidth();}
	cocos2d::Sprite* src;
	int color = fillCol;

	//x += offX;
	//y += offY;

	//타격 줌. 배율 인자가 없는 함수라 폭과 높이를 직접 늘린다.
	if (HitZoomOn()) {
		HitZoomPoint(&x, &y);
		w = (int)((float)w * hitZoom);
		h = (int)((float)h * hitZoom);
	}
#ifdef CLIPPING
	if (x < clipX) { w += (x - clipX); x = clipX; }
	if (x + w > clipX2) { w = clipX2 - x; }
	if (y > clipY) { h -= (y - clipY); y = clipY; }
	if (y - h < clipY2) { h = y - clipY2; }
	if (w <= 0 || h <= 0)
		return;
#endif


	if(CollectUiSolidRect(x,y,w,h,color))return;
	LoadSpriteFromTexture(MEMRECT_IMG);
	src = renderSprite[getSpriteIdx];

	src->setPosition(Vec2(x, y));
	src->setTextureRect(Rect(0, 0, w, h));
	renderSprite[getSpriteIdx]->setColor(Color3B((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF));
	AfterSpriting(src);
}

void MemRectFrame(int x, int y, int w, int h, int frameCol)
{

	//x += offX;
	//y += offY;

#ifdef CLIPPING
	if (x < clipX) { w += (x - clipX); x = clipX; }
	if (x + w > clipX2) { w = clipX2 - x; }
	if (y > clipY) { h -= (y - clipY); y = clipY; }
	if (y - h < clipY2) { h = y - clipY2; }
	if (w <= 0 || h <= 0)
		return;
#endif

	//Left
	MemRect(x, y, 1 * _2X, h, frameCol);

	//Up
	MemRect(x, y, w, 1 * _2X, frameCol);

	//Right
	MemRect(x + w - 1 * _2X, y, 1 * _2X, h, frameCol);

	//Down
	MemRect(x, y - h + 1 * _2X, w, 1 * _2X, frameCol);
}

void MemRectBoth(int x, int y, int w, int h, int frameCol, int fillCol)
{
	MemRectFrame(x, y, w, h, frameCol);
	MemRect(x + 1 * _2X, y - 1 * _2X, w - 2 * _2X, h - 2 * _2X, fillCol);
}

//�ձ� �簢��ä���?
void MemRectRound(int x, int y, int w, int h, int fillCol, int empty)
{
	int j = 0;
	float dx, dy, r = 0;
	int dx2, dy2;

	dx2 = 0;
	dy2 = empty;

	//���⼭ empty�� �����̿� ���?���簢���� ũ��
	for (r = 0; r <= 90; r++) {
		dx = ((float)empty) * sin(CC_DEGREES_TO_RADIANS(r));
		dy = ((float)empty) * cos(CC_DEGREES_TO_RADIANS(r));

		if ((dx2 != (int)dx || dy2 != (int)dy) && ((int)dx < empty || (int)dy < empty)) {
			dx2 = (int)dx;
			dy2 = (int)dy;

			MemRect(x + empty - (int)dx, y - empty + (int)dy, w - (empty - (int)dx) * 2, (int)dy, fillCol);
			MemRect(x + empty - (int)dx, y + empty - h, w - (empty - (int)dx) * 2, (int)dy, fillCol);
			j++;
		}
	}

	MemRect(x, y - empty, w, h - 2 * empty, fillCol);
}

void DrawFrame(int x, int y, int w, int h, int type)
{
 // Legacy frame IDs are adapters too; never keep a second button skin here.
 if(type==FRAME_BUTTON||type==FRAME_CHOICEBUTTON||type==FRAME_CHOICEBUTTON2||type==FRAME_CHOICEBUTTON_BEIGE){
  UiAction::Button b;b.selected=type==FRAME_CHOICEBUTTON_BEIGE;b.fill=b.selected?RaisedButton::Yellow:RaisedButton::Blue;
  DrawUiActionButton(x,y,w,h,b);return;
 }
 if((type==FRAME_NORMAL||type==FRAME_MENUWIN||type==FRAME_MENUWIN_QUICK||type==FRAME_MENUWIN_INFO||type==FRAME_MENUDAILY||type==FRAME_GAMEOVER||type==FRAME_SHOPBALLOON||type==FRAME_TALKWIN||type==FRAME_ANIINFO||type==FRAME_INFO||type==FRAME_NOFRAME)&&w>200&&h>120){DrawUiPopupFrame(x,y,w,h);return;}

	// All shared menu windows/buttons use the same dimensional skin.
	int hybridStyle=-1;
	switch(type){
	case FRAME_NORMAL:case FRAME_MENUWIN:case FRAME_MENUWIN_QUICK:case FRAME_MENUWIN_INFO:
	case FRAME_MENUDAILY:case FRAME_GAMEOVER:case FRAME_GNB:case FRAME_NOFRAME:hybridStyle=1;break;
	case FRAME_GREEN:case FRAME_GREEN_OPTION:case FRAME_GREEN_STAGE:hybridStyle=2;break;
	case FRAME_RED:case FRAME_RED_OPTION:hybridStyle=4;break;
	case FRAME_BLUE:case FRAME_BLUE_OPTION:case FRAME_GREY:case FRAME_GREY_OPTION:case FRAME_GREY_STAGE:
	case FRAME_BUTTON:case FRAME_CHOICEBUTTON:case FRAME_CHOICEBUTTON2:hybridStyle=1;break;
	case FRAME_CHOICEBUTTON_BEIGE:hybridStyle=0;break;
	}
	if(hybridStyle>=0 && DrawSd3dPanel(x,y,w,h,hybridStyle)) return;
	int i, j, t;
	int curAlpha = m_lgrpAlpha;
	int color;

	//if (type == FRAME_SHOPBALLOON)
	//	return;

	if (w == 0 || h == 0)
		return;

	switch (type) {
	case FRAME_GNB:
		MemRectRound(x, y, w, h, 0xCCCCCC, 1 * _2X);
		MemRectRound(x + 1 * _2X, y - 1 * _2X, w - 2 * _2X, h - 2 * _2X, COLOR_NAVY, 1 * _2X);

		break;
	case FRAME_NOFRAME:
		SetAlpha(32 + curAlpha - 32);
		MemRectRound(x + 2 * _2X, y - 2 * _2X, w, h, COLOR_BLACK, 2 * _2X);

		SetAlpha(28 + curAlpha - 32);
		MemRectRound(x, y, w, h, 0x1B2843, 2 * _2X);
		SetAlpha(32 + curAlpha - 32);
		break;
	case FRAME_NORMAL:
	case FRAME_MENUWIN:
	case FRAME_MENUWIN_QUICK:
	case FRAME_MENUWIN_INFO:
	case FRAME_MENUDAILY:
	case FRAME_GAMEOVER:
		if (type != FRAME_NORMAL) {
			j = 0;

			for (i = 0; i < 16; i++) {
				if (i * (h / 16 + 1) < h - 12)
					j++;
				else
					break;
			}

			i = j;

			for (i = 0; i < j; i++) {
				SetAlpha(16 + i);
				MemRect(x, y - (float)i * (h / 16 * _2X + 1) * _2X, w, (h / 16 + 1) * _2X, 0x2A395C);
			}
		}
		else {
			SetAlpha(16);
			MemRect(x + 2 * _2X, y - 2 * _2X, w - 4 * _2X, h - 4 * _2X, 0x1B2843);
		}

		SetAlpha(32);

		MemRect(x + 1 * _2X, y - 0, w - 2 * _2X, 1 * _2X, COLOR_WIN_DARK);
		MemRect(x + 0, y - 1 * _2X, 1 * _2X, h - 2 * _2X, COLOR_WIN_DARK);
		MemRect(x + w - 1 * _2X, y - 1 * _2X, 1 * _2X, h - 2 * _2X, COLOR_WIN_DARK);
		MemRect(x + 1 * _2X, y - (h - 1 * _2X), w - 2 * _2X, 1 * _2X, COLOR_WIN_DARK);

		MemRectFrame(x + 1 * _2X, y - 1 * _2X, w - 2 * _2X, h - 2 * _2X, COLOR_WIN_MID);

		MemRect(x + 1 * _2X, y - 1 * _2X, 1 * _2X, 1 * _2X, COLOR_WIN_DARK);
		MemRect(x + w - 2 * _2X, y - 1 * _2X, 1 * _2X, 1 * _2X, COLOR_WIN_DARK);
		MemRect(x + 1 * _2X, y - (h - 2 * _2X), 1 * _2X, 1 * _2X, COLOR_WIN_DARK);
		MemRect(x + w - 2 * _2X, y - (h - 2 * _2X), 1 * _2X, 1 * _2X, COLOR_WIN_DARK);

		MemRectFrame(x + 2 * _2X, y - 2 * _2X, w - 4 * _2X, h - 4 * _2X, COLOR_WIN_LIGHT);

		if (type != FRAME_NORMAL) {
			switch (type) {
			case FRAME_MENUDAILY:
				MemRectFrame(x + 3 * _2X, y - 3 * _2X, w - 6 * _2X, h - 6 * _2X, COLOR_WIN_MID);
				MemRectFrame(x + 4 * _2X, y - 4 * _2X, w - 8 * _2X, h - 8 * _2X, COLOR_WIN_DARK);
				break;
			case FRAME_MENUWIN:
			case FRAME_GAMEOVER:
				MemRectFrame(x + 3 * _2X, y - 3 * _2X, w - 6, h - 16, COLOR_WIN_MID);
				MemRectFrame(x + 4, y - 4, w - 8, h - 18, COLOR_WIN_DARK);
				break;
			default:
				//case FRAME_MENUWIN_QUICK:
				MemRectFrame(x + 3, y - 3, w - 6, h - 27, COLOR_WIN_MID);
				MemRectFrame(x + 4, y - 4, w - 8, h - 29, COLOR_WIN_DARK);
				break;
			}

			MemRect(x + 3, y - 3, 1, 1, COLOR_WIN_LIGHT);
			MemRect(x + w - 4, y - 3, 1, 1, COLOR_WIN_LIGHT);

			if (type == FRAME_GAMEOVER) {
				MemRectBoth(x + (w - 64) / 2, y - 3, 64, 11, COLOR_WIN_MID, COLOR_WIN_LIGHT);
				MemRect(x + (w - 64) / 2, y - 3, 64, 1, COLOR_WIN_LIGHT);
				MemRect(x + (w - 64) / 2 - 1, y - 5, 1, 9, COLOR_WIN_DARK);
				MemRect(x + (w - 64) / 2 + 64, y - 5, 1, 9, COLOR_WIN_DARK);
				MemRect(x + (w - 64) / 2, y - 14, 64, 1, COLOR_WIN_DARK);

				for (i = 0; i < 4; i++)
					MemRect(x + (w - 64) / 2 + 2 + 59 * (i % 2), y - (3 + 8 * (i / 2)), 1, 1, COLOR_WIN_DOT);
			}
			else {
				MemRectBoth(x + (w - 86) / 2, y - 3, 86, 15, COLOR_WIN_MID, COLOR_WIN_LIGHT);
				MemRect(x + (w - 86) / 2, y - 3, 86, 1, COLOR_WIN_LIGHT);
				MemRect(x + (w - 86) / 2 - 1, y - 5, 1, 13, COLOR_WIN_DARK);
				MemRect(x + (w - 86) / 2 + 86, y - 5, 1, 13, COLOR_WIN_DARK);
				MemRect(x + (w - 86) / 2, y - 18, 86, 1, COLOR_WIN_DARK);

				for (i = 0; i < 4; i++)
					MemRect(x + (w - 86) / 2 + 2 + 81 * (i % 2), y - (5 + 10 * (i / 2)), 1, 1, COLOR_WIN_DOT);
			}

			switch (type) {
			case FRAME_MENUDAILY:
				break;
			case FRAME_MENUWIN:
			case FRAME_GAMEOVER:
				MemRect(x + 3, y - (h - 14), 1, 1, COLOR_WIN_LIGHT);
				MemRect(x + w - 4, y - (h - 14), 1, 1, COLOR_WIN_LIGHT);
				MemRect(x + 3, y - (h - 13), w - 6, 11, COLOR_WIN_LIGHT);
				break;
			default:
				//case FRAME_MENUWIN_QUICK:
				MemRect(x + 3, y - (h - 25), 1, 1, COLOR_WIN_LIGHT);
				MemRect(x + w - 4, y - (h - 25), 1, 1, COLOR_WIN_LIGHT);
				MemRect(x + 3, y - (h - 24), w - 6, 22, COLOR_WIN_LIGHT);
				break;
			}
		}
		break;
	case FRAME_BUTTON:
		MemRect(x + 1 * _2X, y - 0 * _2X, w - 3 * _2X, 1 * _2X, COLOR_WIN_DARK_GREEN1);
		MemRect(x, y - 1 * _2X, 1 * _2X, h - 2 * _2X, COLOR_WIN_LIGHT_GREEN1);
		MemRect(x + w - 2 * _2X, y - 1 * _2X, 1 * _2X, h - 2 * _2X, COLOR_WIN_LIGHT_GREEN1);
		MemRect(x + 1 * _2X, y - 1 * _2X, w - 3 * _2X, h - 2 * _2X, COLOR_WIN_MID_GREEN1);
		MemRect(x + w - 2 * _2X, y, 1 * _2X, 1 * _2X, COLOR_WIN_MID_GREEN1);
		MemRect(x + w - 1 * _2X, y - 1 * _2X, 1 * _2X, h - 2 * _2X, COLOR_WIN_MIDDARK_GREEN1);
		MemRect(x + 1 * _2X, y - (h - 1 * _2X), w - 2 * _2X, 1 * _2X, COLOR_WIN_MIDDARK_GREEN1);

		for (i = 0; i < 4; i++)
			MemRect(x + 2 * _2X + (w - 5 * _2X) * (i % 2), y - (2 * _2X + (h - 5 * _2X) * (i / 2)), 1 * _2X, 1 * _2X, COLOR_WIN_DOT_GREEN1);
		break;
	case FRAME_CHOICEBUTTON:
		MemRectBoth(x, y, w, h, COLOR_WIN_DARK, COLOR_WIN_MID);

		MemRect(x + 1 * _2X, y - 1 * _2X, w - 3 * _2X, 1 * _2X, 0x1286C3);
		MemRect(x + 1 * _2X, y - 2 * _2X, 1 * _2X, h - 4 * _2X, 0x1286C3);
		MemRect(x + w - 2 * _2X, y - 1 * _2X, 1 * _2X, 1 * _2X, 0x0A63A4);
		MemRect(x + 1 * _2X, y - (h - 2 * _2X), 1 * _2X, 1 * _2X, 0x0A63A4);
		MemRect(x + w - 2 * _2X, y - 2 * _2X, 1 * _2X, h - 4 * _2X, 0x034185);
		MemRect(x + 2 * _2X, y - (h - 2 * _2X), w - 3 * _2X, 1 * _2X, 0x034185);

		break;
	case FRAME_CHOICEBUTTON2:
		MemRectBoth(x, y, w, h, COLOR_WIN_DARK, 0x0196AC);
		MemRect(x + 1 * _2X, y - 1 * _2X, w - 3 * _2X, 1 * _2X, 0x14B8D5);
		MemRect(x + 1 * _2X, y - 2 * _2X, 1 * _2X, h - 4 * _2X, 0x14B8D5);
		MemRect(x + w - 2 * _2X, y - 1 * _2X, 1 * _2X, 1 * _2X, 0x00718E);
		MemRect(x + 1 * _2X, y - (h - 2 * _2X), 1 * _2X, 1 * _2X, 0x00718E);
		MemRect(x + w - 2 * _2X, y - 2 * _2X, 1 * _2X, h - 4 * _2X, 0x00506E);
		MemRect(x + 2 * _2X, y - (h - 2 * _2X), w - 3 * _2X, 1 * _2X, 0x00506E);

		break;
	case FRAME_CHOICEBUTTON_BEIGE:
		MemRectBoth(x, y, w, h, COLOR_WIN_DARK_BROWN1, COLOR_BEIGE);
		MemRect(x + 1 * _2X, y - 1 * _2X, w - 3 * _2X, 1 * _2X, COLOR_BEIGE);
		MemRect(x + 1 * _2X, y - 2 * _2X, 1 * _2X, h - 4 * _2X, COLOR_BEIGE);
		MemRect(x + w - 2 * _2X, y - 1 * _2X, 1 * _2X, 1 * _2X, COLOR_WIN_MID_BROWN1);
		MemRect(x + 1 * _2X, y - (h - 2 * _2X), 1 * _2X, 1 * _2X, COLOR_WIN_MID_BROWN1);
		MemRect(x + w - 2 * _2X, y - 2 * _2X, 1 * _2X, h - 4 * _2X, COLOR_WIN_MIDDARK_BROWN1);
		MemRect(x + 2 * _2X, y - (h - 2 * _2X), w - 3 * _2X, 1 * _2X, COLOR_WIN_MIDDARK_BROWN1);
		break;
	case FRAME_TALKWIN:
		MemRect(x + 1 * _2X, y - 0 * _2X, w - 2 * _2X, 1 * _2X, 0x3A3A49);
		MemRect(x + 1 * _2X, y - 1 * _2X, 1 * _2X, h - 2 * _2X, 0x3A3A49);
		MemRect(x + w - 1 * _2X, y - 1 * _2X, 1 * _2X, h - 2 * _2X, 0x3A3A49);
		MemRect(x + 1 * _2X, y - (h - 1 * _2X), w - 2 * _2X, 1 * _2X, 0x3A3A49);
		MemRectFrame(x + 1 * _2X, y - 1 * _2X, w - 2 * _2X, h - 2 * _2X, 0x797982);
		MemRectFrame(x + 2 * _2X, y - 2 * _2X, w - 4 * _2X, h - 4 * _2X, 0x3A3A49);
		for (i = 0; i < 4; i++)
			MemRect(x + 2 * _2X + (w - 5 * _2X) * (i % 2), y - (2 * _2X + (h - 5 * _2X) * (i / 2)), 1 * _2X, 1 * _2X, 0xB4AC9C);
		SetAlpha(24);
		MemRect(x + 3, y - 3, w - 6, h - 6, 0x414771);
		SetAlpha(32);
		break;
	case FRAME_SHOPBALLOON:
		//color = 0xFFFFF0;
		color = 0x818CDA;
		MemRect(x + 2 * _2X, y - 0 * _2X, w - 4 * _2X, 1 * _2X, color);
		MemRect(x, y - 2 * _2X, 1 * _2X, h - 4 * _2X, color);
		MemRect(x + w - 1 * _2X, y - 2 * _2X, 1 * _2X, h - 4 * _2X, color);
		MemRect(x + 2 * _2X, y - (h - 1 * _2X), w - 4 * _2X, 1 * _2X, color);
		MemRectBoth(x + 1 * _2X, y - 1 * _2X, w - 2 * _2X, h - 2 * _2X, 0xCCFFFF, 0xFFFFF0/*COLOR_WHITE*/);
		for (i = 0; i < 4; i++) {
			MemRect(x + 1 * _2X + (w - 3 * _2X) * (i % 2), y - (1 * _2X + (h - 3 * _2X) * (i / 2)), 1 * _2X, 1 * _2X, 0x818CDA);
			MemRect(x + 2 * _2X + (w - 5 * _2X) * (i % 2), y - (1 * _2X + (h - 3 * _2X) * (i / 2)), 1 * _2X, 1 * _2X, 0xB9D7FC);
			MemRect(x + 1 * _2X + (w - 3 * _2X) * (i % 2), y - (2 * _2X + (h - 5 * _2X) * (i / 2)), 1 * _2X, 1 * _2X, 0xB9D7FC);
		}
		break;
	case FRAME_ANIINFO:
		if (winAniFrame < 7) {
			for (t = 0, i = 0; i <= winAniFrame; i++) {
				if (t + (7 - i) * _2X * (7 - i) * _2X > w && t + (7 - i) * _2X * (7 - i) * _2X > h)
					break;

				t += (7 - i) * _2X * (7 - i) * _2X;
			}

			if (w > h) {
				h = h * t / w;
				w = t;
			}
			else {
				w = w * t / h;
				h = t;
			}
		}

		DrawFrame(x - w / 2, y + h / 2, w, h, FRAME_SHOPBALLOON);
		winAniFrame++;
		break;
	case FRAME_GREEN:
		GradiationFrame(x, y, w, h, 4);
		break;
	case FRAME_RED:
		GradiationFrame(x, y, w, h, 5);
		break;
	case FRAME_BLUE:
		GradiationFrame(x, y, w, h, 6);
		break;
	case FRAME_GREY:
		GradiationFrame(x, y, w, h, 7);
		break;
	case FRAME_WHITEROUND:
		SetAlpha(24);
		MemRect(x, y, w, h, COLOR_NAVY);
		SetAlpha(32);
		MemRectFrameThick(x, y, w, h, COLOR_WHITE, 4 * _2X);

		break;
	}
}

void DrawRoundBar(int x, int y, float percent, int type, int color, int alpha, float zoom)
{
	int tempAlpha;
	//tempAlpha = m_lgrpAlpha;
	switch (type) {
	case ROUNDBAR_BIG:
		DrawImage(444, 129, 302, 1, x, y, false, false, false, false, alpha == false ? false : alpha, zoom, sprite[UI_NEW_IMG], UI_NEW_IMG);
		//if (alpha)
		//	SetAlpha(alpha);
		DrawImage((float)411 * percent, 94, 318, 132 + 95 * color, x + (float)16 * zoom, y - (float)16 * zoom, false, false, false, false, alpha == false ? false : alpha, zoom, sprite[UI_NEW_IMG], UI_NEW_IMG);
		break;
	case ROUNDBAR_SMALL:
		DrawImage(272, 129, 747, 1, x, y, false, false, false, false, alpha == false ? false : alpha, zoom, sprite[UI_NEW_IMG], UI_NEW_IMG);
		//if (alpha)
		//	SetAlpha(alpha);
		DrawImage((float)239 * percent, 94, 763, 132 + 95 * color, x + (float)16 * zoom, y - (float)16 * zoom, false, false, false, false, alpha == false ? false : alpha, zoom, sprite[UI_NEW_IMG], UI_NEW_IMG);
		break;
	}
	//switch (type) {
	//case BARCOLOR_RED:
	//	break;

	//case BARCOLOR_YELLOW:
	//	break;
	//}
	//SetAlpha(tempAlpha);
}

void DrawGuage(int x, int y, int w, int h, long cur, long max, int bgCol, int fullCol, float zoom)
{
	int realWidth = (w - (float)8 * _2X * zoom) * cur / max;
	int realHeight = h - (float)8 * _2X * zoom;

	DrawFrame(x, y, (float)w, (float)h, FRAME_SHOPBALLOON);
	MemRectRound(x + (float)(4 * _2X) * zoom, y - (float)(4 * _2X) * zoom, realWidth, realHeight, fullCol, (float)4 * _2X * zoom);


	memset(&tempStr, 0, sizeof(tempStr));
	sprintf(tempStr, "%ld / %ld", cur, max);
	CenterTextStr(tempStr, x + w / 2, y - (float)(h / 2 - FONT_HEIGHT / 2 * zoom), zoom);
}

float DrawRouletteNumIcon(long long num, int icon, int x, int y, bool ani, int align, float zoom)
{
	if(icon>=ICON_GOLD && icon<ICON_GOLD+GOLDICONFRAME)return DrawGoldAmount(num,x,y,0,align);
	//float zoom = 2;
	float width = GetNumDx(num, false, NUM_FONT_LARGE, false, true, 1.0f * zoom, false) + (float)ITEMICONSIZE * zoom + (float)(4 * _2X) * zoom;

	switch (align) {
	case CENTER:
		x -= width / 2;
		break;
	case RIGHT:
		x -= width;
		break;
	}
	//일반숫자 2배수
	DrawIcon(icon, x, y - (float)(1 * _2X) * zoom, zoom, COLOR_BROWN, ani, false, true);
	DrawImageNum(num, x + (float)ITEMICONSIZE * zoom + (float)(4 * _2X) * zoom, y, NUM_FONT_LARGE, LEFT, 0, false, true, zoom, false);


	return width;
}

void DrawLabelStr(int x, int y, char* str, float zoom)
{
	float LABELZOOM = 1.1f;
	SetColor(false);
	//SetFontColor(COLOR_WHITE);
	DrawImage(objOff[IMG_OBJ_53 * 4 + 2], objOff[IMG_OBJ_53 * 4 + 3], objOff[IMG_OBJ_53 * 4 + 0], objOff[IMG_OBJ_53 * 4 + 1], x, y, false, false, false, false, false, 2.0f * zoom, sprite[COMMON_IMG], COMMON_IMG);
	DrawImage(objOff[IMG_OBJ_54 * 4 + 2], objOff[IMG_OBJ_54 * 4 + 3], objOff[IMG_OBJ_54 * 4 + 0], objOff[IMG_OBJ_54 * 4 + 1], x + (float)(13 * _2X * _2X) * zoom, y - (float)(1 * _2X * _2X) * zoom, false, false, false, false, false, 2.0f * zoom, sprite[COMMON_IMG], COMMON_IMG);
	DrawImage(objOff[IMG_OBJ_55 * 4 + 2], objOff[IMG_OBJ_55 * 4 + 3], objOff[IMG_OBJ_55 * 4 + 0], objOff[IMG_OBJ_55 * 4 + 1], x + (float)(27 * _2X * _2X) * zoom, y - (float)(3 * _2X * _2X) * zoom, false, false, false, false, false, 2.0f * zoom, sprite[COMMON_IMG], COMMON_IMG);
	DrawImage(objOff[IMG_OBJ_56 * 4 + 2], objOff[IMG_OBJ_56 * 4 + 3], objOff[IMG_OBJ_56 * 4 + 0], objOff[IMG_OBJ_56 * 4 + 1], x + (float)(35 * _2X * _2X) * zoom, y - (float)(2 * _2X * _2X) * zoom, false, false, false, false, false, 2.0f * zoom, sprite[COMMON_IMG], COMMON_IMG);
	if (str[0])
		CenterTextStr(str, x + (float)(21 * _2X * _2X) * zoom, y - (float)(16 * _2X) * zoom + (float)11 * _2X / 2 * LABELZOOM * zoom, LABELZOOM * zoom);

}

void DrawLabel(int x, int y, int textIdx, float zoom)
{
	float LABELZOOM = 1.1f;
	float IMGZOOM = 0.5f;

	x += (float)(16 * _2X * _2X) * zoom;
	SetColor(false);
	//SetFontColor(COLOR_WHITE);
	DrawLabelPanel(x - (int)(256 * IMGZOOM * zoom), y - 4 * _2X,
		(int)(512 * IMGZOOM * zoom), (int)(18 * _2X + 19 * IMGZOOM * zoom));

	if (textIdx)
		CenterText(textIdx, x, y - (float)(16 * _2X) * zoom + (float)11 * _2X / 2 * LABELZOOM * zoom, LABELZOOM * zoom);
}

void DrawLabelPanel(int x, int y, int w, int h)
{
	const float zoom = w / 512.0f;
	const int inset = (int)(16 * zoom);
	const int ornamentH = (int)(19 * zoom);
	const int savedAlpha = m_lgrpAlpha;
	SetAlpha(savedAlpha / 2);
	MemRect(x + inset, y - ornamentH / 2, w - inset * 2,
		Max(1, h - ornamentH), COLOR_NAVY);
	SetAlpha(savedAlpha);
	DrawImage(512, 19, 2, 612, x, y, false, false, false, false, false,
		zoom, sprite[UI_NEW_IMG], UI_NEW_IMG);
	DrawImage(512, 19, 2, 612, x, y - h + ornamentH,
		false, false, false, false, false, zoom, sprite[UI_NEW_IMG], UI_NEW_IMG);
}

void DrawStageLabel(int x, int y, int textIdx, int stage, int room, bool label, float zoom)
{
	//float width = StringWidth(textId[textIdx], zoom) + (float)(4 * _2X) * zoom + GetNumDx(stage * TOTALROOM + room + 1, false, NUM_FONT_NORMAL, false, false, zoom, false);// + GetNumDx(room, MINUS, NUM_FONT_NORMAL, false, false, zoom);// +(float)(4 * _2X) * zoom + StringWidth(textId[TEXT_FLOOR], zoom);
	float width;

	memset(tempStr, 0, sizeof(tempStr));
	//sprintf(tempStr, "%s %d-%d", textId[textIdx], stage + 1, room + 1);
	sprintf(tempStr, "%s %d", textId[textIdx], room + 1);

	//width = StringWidth(tempStr) + StringWidth(textId[textIdx], zoom);// + GetNumDx(room, MINUS, NUM_FONT_NORMAL, false, false, zoom);// +(float)(4 * _2X) * zoom + StringWidth(textId[TEXT_FLOOR], zoom);

	SetColor(false);
	//SetFontColor(COLOR_WHITE);

	if (label == true) {
		DrawImage(512, 19, 2, 612, x + (float)(-512 / 2) * zoom, y + (float)8 * _2X * zoom, false, false, false, false, false, zoom, sprite[UI_NEW_IMG], UI_NEW_IMG);

	}

	CenterTextStr(tempStr, x, y, 1.2f * zoom);
	//몇

	//��������

}


int GetStageGroundY(void)
{
	//성과 적 몬스터가 나오는 위치는 하단 인벤토리 바로 위
	const int top = GetStageInventoryTop();

	return top + 4 * _2X;
}

void DrawDiorama(int x, int y, int type, float zoom)
{
	int i = 0, j = 0;
	int sortedCrewIdx[CAP_CREW + TOTALCHAR];
	int sortedCrewY[CAP_CREW + TOTALCHAR];
	float zoomBefore = 1.0f;
	int objStartY = STATUSWIN_Y + (rh - 4) * TSIZE;
	float worldXBack[TOTALOBJECT];
	float worldYBack[TOTALOBJECT];
	float worldNyBack[TOTALOBJECT];
	bool worldScaled = false;

	memset(&sortedCrewIdx, -1, sizeof(sortedCrewIdx));
	memset(&sortedCrewY, -1, sizeof(sortedCrewY));

	if (drawHandle == MD_PLAY) {
		// The castle renderer also animates opponents entering from screen right.
		BattleMobileCastle::Draw(GetStageGroundY(), GetStageInventoryTop());
		return;
	}
	else {
		MergeRouletteHousePreview(type,x,y,DIORAMASIZE_X*zoom,DIORAMASIZE_Y*zoom);
	}

	// PVP는 상대 성 디오라마 자체가 전장 배경이다. 아래의 일반 방 타일/버퍼를
	// 다시 얹으면 초기화된 버퍼의 검은 판이 성을 덮으므로 환경 레이어만 건너뛴다.
	if (drawHandle != MD_PVP && drawHandle != MD_PLAY) {
#ifdef MAPTEST
	SetAlpha(8);
	SetSectionClip(xOffset, DY, DX - 2 * xOffset, DY - STATUSWIN_Y, false);

	if (effect.color == 0x9900FF) {
		DrawBackMap(xOffset, STATUSWIN_Y, robinmap, 1.0f);

		//��Ʈ���� ���� �Ȱ� �Ѹ���
		if (frame / MOTIONDIV % 4 == 0)
			demoFrame++;

		//SetAlpha(Min(demoFrame, 8));
		//화면 전체 색판이라 월드 변환에서 뺀다.
		HitZoomPause();
		MemRect(xOffset, STATUSWIN_Y, DX - 2 * xOffset, REALDY, 0x7B48AE);
		HitZoomResume();

		for (i = -64 * _2X; i < rw * TSIZE + 64 * _2X; i += 64 * _2X) {
			//큰안개
			SetAlpha(Min(demoFrame, 16));
			//c51.bmp
			DrawImage(64 * _2X, 48 * _2X, 194 * _2X, 0 * _2X, xOffset + i - rx - (demoFrame % 64), STATUSWIN_Y + 128 * _2X - ry, false, false, false, false, false, 1.0f, sprite[MONSTER_IMG + CMF_CASTLE_BOSS4], MONSTER_IMG + CMF_CASTLE_BOSS4);
			DrawImage(64 * _2X, 48 * _2X, 194 * _2X, 0 * _2X, xOffset + i - rx + (demoFrame % 64), STATUSWIN_Y + 88 * _2X - ry, false, false, false, false, false, 1.0f, sprite[MONSTER_IMG + CMF_CASTLE_BOSS4], MONSTER_IMG + CMF_CASTLE_BOSS4);

			//작은안개
			//c51.bmp
			//작은 - 큰안개
			DrawImage(80 * _2X, 16 * _2X, 76 * _2X, 140 * _2X, xOffset + i - 28 * _2X - rx - (demoFrame % 64) * _2X, STATUSWIN_Y + (96 * _2X - (21 * _2X * (i % 2))) - ry, false, false, false, false, false, 1.0f, sprite[MONSTER_IMG + CMF_CASTLE_BOSS4], MONSTER_IMG + CMF_CASTLE_BOSS4);
			//작은 - 중간안개
			DrawImage(32 * _2X, 6 * _2X, 156 * _2X, 147 * _2X, xOffset + i - 22 * _2X - rx + (demoFrame % 32) * _2X, STATUSWIN_Y + (78 * _2X - (19 * _2X * (i % 2))) - ry, false, false, false, false, false, 1.0f, sprite[MONSTER_IMG + CMF_CASTLE_BOSS4], MONSTER_IMG + CMF_CASTLE_BOSS4);
			//작은 - 작은안개
			DrawImage(26 * _2X, 4 * _2X, 61 * _2X, 78 * _2X, xOffset + i + 23 * _2X - rx - (demoFrame % 26) * _2X, STATUSWIN_Y + (69 * _2X - (20 * _2X * (i % 2))) - ry, false, false, false, false, false, 1.0f, sprite[MONSTER_IMG + CMF_CASTLE_BOSS4], MONSTER_IMG + CMF_CASTLE_BOSS4);

		}

		SetAlpha(32);
	}
	else {
		if (doubleBuffer) {
			switch (drawHandle) {
			default:
				switch (drawHandle) {
				case MD_PLAY:
				case MD_DEMO:
				case MD_BATTLE:
				case MD_RAID:
				case MD_BOSSRAID:
					DrawBuffer(xOffset, DY, DX, DY, bufferTexture[BUFFER_PLAY]);

					SetSectionClip(xOffset, STATUSWIN_Y + (rh - 4) * TSIZE, DX - 2 * xOffset, (rh - 4) * TSIZE, false);

					DrawBackMapFar(xOffset - rx / TSIZE, STATUSWIN_Y, robinmap, rw * TSIZE, 1.0f);

					//���⿡ 
					UnSectionClip(false);
					break;
				}


				DrawBuffer(xOffset - rx + offX, -ry + offY + STATUSWIN_Y + TILEDY, (rw - 4) * TSIZE, (rh - 4) * TSIZE, bufferTexture[BUFFER_TILE]);

				//근경 파트1
				DrawBackMapFront(xOffset - rx + offX, -ry + offY + STATUSWIN_Y, robinmap, 1.0f);

				//if (attackDelay) {
				//	SetAlpha(24);
				//	MemRect(xOffset, STATUSWIN_Y + TILEDY, DX - 2 * xOffset, TILEDY, effect.color, gScreenBuffer, gScreenLayer, false);
				//	SetAlpha(32);
				//}
#ifdef CURTAIN
				tempCurtainFrame = curtainFrame;
				curtainFrame = 0;
				TheaterDraw();
				curtainFrame = tempCurtainFrame;
#endif
				break;
			}
		}
		else {
			DrawBackMap(xOffset, STATUSWIN_Y, robinmap, 1.0f);
		}
	}

	if (effect.color) {
		//화면 전체를 덮는 색판이다. 월드 변환을 걸면 밀리고 늘어나 화면이 반만 덮인다.
		HitZoomPause();
		SetAlpha(24);
		MemRect(xOffset, STATUSWIN_Y + TILEDY, DX - 2 * xOffset, TILEDY, effect.color);
		SetAlpha(32);
		HitZoomResume();
	}

	UnSectionClip(false);

	//#ifdef CENTERDISPLAY
	//	SetSectionClip(xOffset, DY, DX - 2 * xOffset, DY - STATUSWIN_Y, false);
	//#endif
	SetAlpha(32);
#endif
	}

	// 디오라마 이미지만 축소하면 캐릭터와 상자가 원래 화면 좌표에 남는다.
	// 보스전에서는 진입 직전 배치를 기준으로 위치도 같은 비율로 변환하고,
	// 그리는 동안만 값을 바꾼 뒤 물리 좌표는 즉시 복원한다.
	const float bossWorldScale = GetBossRaidWorldScale();
	if (bossRaidMode && Abs(bossWorldScale - 1.0f) > 0.001f) {
		const float centerX = (float)(rw - 4) * TSIZE / 2.0f;
		const float floorY = (float)(rh - 4) * TSIZE;
		for (i = 0; i < TOTALOBJECT; ++i) {
			worldXBack[i] = ao[i].x;
			worldYBack[i] = ao[i].y;
			worldNyBack[i] = ao[i].ny;
			ao[i].x = centerX + (ao[i].x - centerX) * bossWorldScale;
			ao[i].y = floorY - (floorY - ao[i].y) * bossWorldScale;
			ao[i].ny = floorY - (floorY - ao[i].ny) * bossWorldScale;
		}
		worldScaled = true;
	}
	else if (drawHandle == MD_PVP) {
		//PVP 진입에서는 디오라마만 작아지는 것이 아니라 그 위에 선 히어로,
		//동료, 상자도 같은 로컬 좌표계에서 함께 작아져야 한다. 일반 오브젝트
		//렌더러는 크기에는 dioramaZoom을 곱하지만 위치는 화면 좌표 그대로 쓰므로,
		//그리는 동안만 현재 전투 줌에 대한 비율로 위치를 변환한다.
		const float targetZoom = DIORAMAZOOM_BATTLE + dioramaZoomGap;
		const float pvpWorldScale = targetZoom > 0.001f
			? dioramaZoom / targetZoom : 1.0f;

		if (Abs(pvpWorldScale - 1.0f) > 0.001f) {
			const float centerX = (float)DX / 2.0f;
			for (i = 0; i < TOTALOBJECT; ++i) {
				worldXBack[i] = ao[i].x;
				worldYBack[i] = ao[i].y;
				worldNyBack[i] = ao[i].ny;
				ao[i].x = centerX + (ao[i].x - centerX) * pvpWorldScale;
				//y는 화면 위에서 잰 좌표가 아니라 전장 바닥에서 올라간 높이다.
				ao[i].y *= pvpWorldScale;
				ao[i].ny *= pvpWorldScale;
			}
			worldScaled = true;
		}
	}

	//if (drawHandle == MD_PLAY)
	switch (drawHandle) {
	case MD_DEMO:
	case MD_PLAY:
	case MD_BATTLE:
	case MD_GACHA:
	case MD_PVP:
	case MD_BOSSRAID:
	case MD_LOBBY:
		
		if (!effect.color)
			for (i = NEUTRAL; i < ITEMOBJ; i++) {
				if (ao[i].active && ao[i].attr) {
					zoomBefore = ao[i].zoom;
					ao[i].zoom = dioramaZoom * DIORAMAZOOM_REMAINDER;
					if (ao[i].type == OBJ_BOX)
						ShadowImage(40 * _2X, 16 * _2X, 25 * _2X, 1 * _2X, ao[i].x - (float)20 * _2X * ao[i].zoom, objStartY - (ao[i].y - OBJIMGGAP) - ry + (float)8 * _2X * ao[i].zoom, SHADOW_IMG, ao[i].zoom);
					else
						ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, ao[i].x - (float)12 * _2X * ao[i].zoom, objStartY - (ao[i].y - OBJIMGGAP) - ry + (float)8 * _2X * ao[i].zoom, SHADOW_IMG, ao[i].zoom);
					ao[i].zoom = zoomBefore;
				}
			}

		//�׸��ں��� ���� �׷����� �ϴ� ������Ʈ
		if (!effect.color)
			for (i = NEUTRAL; i < ITEMOBJ; i++) {
				if (ao[i].active) {
					switch (ao[i].type) {
					case OBJ_BRIDGE:
						ao[i].str = 0;
					case OBJ_MOVE:
					case OBJ_DROP:
					case OBJ_SEWAGESTONE:
					case OBJ_MARK:
					case OBJ_CLOAKING:
					case OBJ_PUSH:
					case OBJ_CARPET:
					case OBJ_DIANATRAP:
					case OBJ_DIANASTONE:
					case OBJ_MAXXTRAP:
					case OBJ_GATE:
					case OBJ_SUNBLOCK:
					case OBJ_BREAKSTONE:
					case OBJ_MAGMA:
					case OBJ_MAGMABLOCK:
					case OBJ_SLED:
					case OBJ_ICEBREAK:
					case OBJ_INVISIBLE:
					case OBJ_DIMENSION:
					case OBJ_GOLEMBLOCK:
					case OBJ_BALLBLOCK:
						ao[i].zoom *= dioramaZoom;
						ao[i].y -= floatOffsetY;
						DrawObj(&ao[i]);
						ao[i].y += floatOffsetY;
						ao[i].zoom /= dioramaZoom;
						break;
					}
				}
			}

		//배 그려주기
		for (i = ENEMY; i < NEUTRAL; i++) {
			if (ao[i].type == NPC_SHIP && ao[i].active == true) {
				ao[i].zoom *= dioramaZoom;
				DrawObj(&ao[i]);
				//dioramaZoom으로 곱했으니 dioramaZoom으로 나눠야 한다.
				//zoomBefore는 초기화도 안 된 지역변수라, 여기 걸리면 zoom이
				//매 프레임 엉뚱한 값으로 부풀어 배가 거대해지거나 NaN이 된다.
				ao[i].zoom /= dioramaZoom;
			}
		}

		//상자 그림자
		if (ao[ITEMBOX].active == true) {
			zoomBefore = ao[ITEMBOX].zoom;
			ao[ITEMBOX].zoom = dioramaZoom * DIORAMAZOOM_REMAINDER;
			ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, ao[ITEMBOX].x - (float)12 * _2X * ao[ITEMBOX].zoom, objStartY - BOXPOSITION_Y - ry + (float)14 * _2X * ao[ITEMBOX].zoom, SHADOW_IMG, ao[ITEMBOX].zoom);
			ao[ITEMBOX].zoom = zoomBefore;
		}

	//주인공 그림자
		for (i = 0; i < CASTLEALL; i++) {
			//CASTLEALL은 CREW + TOTAL_CREW(동료 "종류" 수)로 잡힌 값이라, 실제 오브젝트 배열에서는
			//ENEMY 구간까지 넘어간다(지금 값으로 CASTLEALL=67, ENEMY=47). 그대로 두면 적에게도
			//여기서 그림자가 한 번 더 그려지고, 아래 "적 그림자"와 합쳐 이중으로 찍힌다.
			//예전에는 둘 다 몬스터 자기 y에 그려져 정확히 겹쳐서 안 보였는데, 적 그림자를
			//주인공 바닥선으로 옮기면서 두 개가 떨어져 드러났다.
			if (i >= ENEMY)
				break;

			if (ao[i].active) {
				if (drawHandle == MD_LOBBY && i < CREW && i != ROBIN)
					continue;
				if (ao[i].moveHandler == PLAYERMOVE) {
					//��Ƴ�?�ڴ� ����϶�?�׸��� �׸��� ����
					if ((ao[i].type == DIANA && ao[i].motion == PO_C1_SLEEP) || ao[i].motion == PO_C0_WARP5)
						continue;
					else {
						zoomBefore = ao[i].zoom;
						ao[i].zoom = dioramaZoom * DIORAMAZOOM_REMAINDER;
						ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, ao[i].x - (float)12 * _2X * ao[i].zoom, objStartY - (ao[i].y - OBJIMGGAP) - ry + (float)8 * _2X * ao[i].zoom, SHADOW_IMG, ao[i].zoom);
						ao[i].zoom = zoomBefore;
					}
				}
				else {
					if (ao[i].etc != 17) {
						zoomBefore = ao[i].zoom;
						ao[i].zoom = dioramaZoom * DIORAMAZOOM_REMAINDER;
						ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, ao[i].x - (float)12 * _2X * ao[i].zoom, objStartY - (ao[i].y - OBJIMGGAP) - ry + (float)8 * _2X * ao[i].zoom, SHADOW_IMG, ao[i].zoom);
						ao[i].zoom = zoomBefore;
					}
				}
			}
		}

		//적 그림자
		for (i = ENEMY; i < TOTALOBJECT; i++) {
			if (drawHandle == MD_PLAY && i < NEUTRAL)
				continue;
			if (ao[i].active && ao[i].moveHandler < BULLET3WAYMOVE) {
				//몬스터 그림자는 자기 발밑이 아니라 주인공과 같은 바닥선에 그린다.
				//ENEMY_ONEEYE처럼 공중에 뜬 적은 자기 y에 붙이면 그림자까지 같이 떠버리고,
				//그렇다고 충돌검사용 타일 바닥에 맞추면 성벽처럼 지형 높이가 제멋대로인 곳에서
				//엉뚱한 데 찍힌다. 전투는 주인공과 몬스터가 같은 바닥선에 서는 구도라 이게 맞다.
				//
				//아래 case들이 전부 ao[i].y로 그림자 위치를 잡으므로, 그리는 동안만 값을
				//바꿔치기하고 되돌린다(BAHAMUT case가 floatOffsetY로 하던 것과 같은 방식).
				//되돌리기 전에 빠져나가는 continue/return이 없어야 하는데, 이 루프에는 없다.
				//NEUTRAL 이후(상자/아이템 등)는 원래 자리에 그려야 해서 건드리지 않는다.
				int shadowYBack = ao[i].y;

				if (i < NEUTRAL)
					ao[i].y = ao[ROBIN].ny;

				switch (ao[i].type) {
				case NPC_KING:
					if (ao[i].etc != 3 && ao[i].etc != 2) {
						zoomBefore = ao[i].zoom;
						ao[i].zoom = dioramaZoom * DIORAMAZOOM_REMAINDER;
						ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, ao[i].x - (float)12 * _2X * ao[i].zoom, objStartY - (ao[i].y - OBJIMGGAP) - ry + (float)8 * _2X * ao[i].zoom, SHADOW_IMG, ao[i].zoom);
						ao[i].zoom = zoomBefore;

					}
					break;
				case NPC_DOBEL:
				case NPC_GAGEL:
					if (ao[i].etc != 7 && ao[i].etc != 8) {
						zoomBefore = ao[i].zoom;
						ao[i].zoom = dioramaZoom * DIORAMAZOOM_REMAINDER;
						ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, ao[i].x - (float)12 * _2X * ao[i].zoom, objStartY - (ao[i].y - OBJIMGGAP) - ry + (float)8 * _2X * ao[i].zoom, SHADOW_IMG, ao[i].zoom);
						ao[i].zoom = zoomBefore;
					}
					break;
				case ENEMY_ANGEL:
				case ENEMY_ANGEL_RED:
				case ENEMY_ANGEL_BLUE:
				case ENEMY_ANGEL_PURPLE:
				case ENEMY_ANGEL_GREEN:
				case ENEMY_ANGEL_GOLD:
				case ENEMY_ANGEL_BLACK:
					if (ao[i].etc < ANGEL_DASHUP) {
						zoomBefore = ao[i].zoom;
						ao[i].zoom = dioramaZoom * DIORAMAZOOM_REMAINDER;
						ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, ao[i].x - (float)12 * _2X * ao[i].zoom, objStartY - (ao[i].y - OBJIMGGAP) - ry + (float)8 * _2X * ao[i].zoom, SHADOW_IMG, ao[i].zoom);
						ao[i].zoom = zoomBefore;
					}
					break;
				case ENEMY_CASTLE_BOSS1:
				case ENEMY_CASTLE_BOSS1_RED:
				case ENEMY_CASTLE_BOSS1_BLUE:
				case ENEMY_CASTLE_BOSS1_PURPLE:
				case ENEMY_CASTLE_BOSS1_GREEN:
				case ENEMY_CASTLE_BOSS1_GOLD:
				case ENEMY_CASTLE_BOSS1_BLACK:
				case ENEMY_CIRCLE:
				case ENEMY_CIRCLE_RED:
				case ENEMY_CIRCLE_BLUE:
				case ENEMY_CIRCLE_PURPLE:
				case ENEMY_CIRCLE_GREEN:
				case ENEMY_CIRCLE_GOLD:
				case ENEMY_CIRCLE_BLACK:
				case ENEMY_FOGRA:
				case ENEMY_FOGRA_RED:
				case ENEMY_FOGRA_BLUE:
				case ENEMY_FOGRA_PURPLE:
				case ENEMY_FOGRA_GREEN:
				case ENEMY_FOGRA_GOLD:
				case ENEMY_FOGRA_BLACK:
				case NPC_FOUNTAIN:
				case ENEMY_DARKDRAGON:
				case ENEMY_DARKDRAGON_RED:
				case ENEMY_DARKDRAGON_BLUE:
				case ENEMY_DARKDRAGON_PURPLE:
				case ENEMY_DARKDRAGON_GREEN:
				case ENEMY_DARKDRAGON_GOLD:
				case ENEMY_DARKDRAGON_BLACK:
				case ENEMY_GHOST:
				case ENEMY_GHOST_RED:
				case ENEMY_GHOST_BLUE:
				case ENEMY_GHOST_PURPLE:
				case ENEMY_GHOST_GREEN:
				case ENEMY_GHOST_GOLD:
				case ENEMY_GHOST_BLACK:
				case ENEMY_SHIP:
				case ENEMY_SHIP_RED:
				case ENEMY_SHIP_BLUE:
				case ENEMY_SHIP_PURPLE:
				case ENEMY_SHIP_GREEN:
				case ENEMY_SHIP_GOLD:
				case ENEMY_SHIP_BLACK:
				case ENEMY_BULLET_NOSHADOW:
				case NPC_SHIP:
				case ENEMY_DEATH:
				case ENEMY_DEATH_RED:
				case ENEMY_DEATH_BLUE:
				case ENEMY_DEATH_PURPLE:
				case ENEMY_DEATH_GREEN:
				case ENEMY_DEATH_GOLD:
				case ENEMY_DEATH_BLACK:
				case ENEMY_LIGHTNING:
				case ENEMY_LIGHTNING_RED:
				case ENEMY_LIGHTNING_BLUE:
				case ENEMY_LIGHTNING_PURPLE:
				case ENEMY_LIGHTNING_GREEN:
				case ENEMY_LIGHTNING_GOLD:
				case ENEMY_LIGHTNING_BLACK:
				case ENEMY_SLIME:
				case ENEMY_SLIME_RED:
				case ENEMY_SLIME_BLUE:
				case ENEMY_SLIME_PURPLE:
				case ENEMY_SLIME_GREEN:
				case ENEMY_SLIME_GOLD:
				case ENEMY_SLIME_BLACK:
					break;
				case NPC_LABETH:
				case ENEMY_LABETH:
				case ENEMY_LABETH_RED:
				case ENEMY_LABETH_BLUE:
				case ENEMY_LABETH_PURPLE:
				case ENEMY_LABETH_GREEN:
				case ENEMY_LABETH_GOLD:
				case ENEMY_LABETH_BLACK:
					if (ao[i].moveHandler != STRAIGHTMOVE) {
						zoomBefore = ao[i].zoom;
						ao[i].zoom = dioramaZoom * DIORAMAZOOM_REMAINDER;
						ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, ao[i].x - (float)12 * _2X * ao[i].zoom, objStartY - (ao[i].y - OBJIMGGAP) - ry + (float)8 * _2X * ao[i].zoom, SHADOW_IMG, ao[i].zoom);
						ao[i].zoom = zoomBefore;
					}
					break;
				case ENEMY_LARVA:
				case ENEMY_LARVA_RED:
				case ENEMY_LARVA_BLUE:
				case ENEMY_LARVA_PURPLE:
				case ENEMY_LARVA_GREEN:
				case ENEMY_LARVA_GOLD:
				case ENEMY_LARVA_BLACK:
					if (ao[i].etc != LARVA_HIDED) {
						zoomBefore = ao[i].zoom;
						ao[i].zoom = dioramaZoom * DIORAMAZOOM_REMAINDER;
						ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, ao[i].x - (float)12 * _2X * ao[i].zoom, objStartY - (ao[i].y - OBJIMGGAP) - ry + (float)8 * _2X * ao[i].zoom, SHADOW_IMG, ao[i].zoom);
						ao[i].zoom = zoomBefore;
					}
					break;
				case ENEMY_SLING:
				case ENEMY_SLING_RED:
				case ENEMY_SLING_BLUE:
				case ENEMY_SLING_PURPLE:
				case ENEMY_SLING_GREEN:
				case ENEMY_SLING_GOLD:
				case ENEMY_SLING_BLACK:
					if (ao[i].moveHandler != SLINGMOVE) {
						zoomBefore = ao[i].zoom;
						ao[i].zoom = dioramaZoom * DIORAMAZOOM_REMAINDER;
						ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, ao[i].x - (float)12 * _2X * ao[i].zoom, objStartY - (ao[i].y - OBJIMGGAP) - ry + (float)8 * _2X * ao[i].zoom, SHADOW_IMG, ao[i].zoom);
						ao[i].zoom = zoomBefore;
					}
					break;
				case ENEMY_SPACE2:
				case ENEMY_SPACE2_RED:
				case ENEMY_SPACE2_BLUE:
				case ENEMY_SPACE2_PURPLE:
				case ENEMY_SPACE2_GREEN:
				case ENEMY_SPACE2_GOLD:
				case ENEMY_SPACE2_BLACK:
					if (ao[i].moveHandler != STRAIGHTMOVE) {
						zoomBefore = ao[i].zoom;
						ao[i].zoom = dioramaZoom * DIORAMAZOOM_REMAINDER;
						ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, ao[i].x - (float)12 * _2X * ao[i].zoom, objStartY - (ao[i].y - OBJIMGGAP) - ry + (float)8 * _2X * ao[i].zoom, SHADOW_IMG, ao[i].zoom);
						ao[i].zoom = zoomBefore;
					}
					break;
				case ENEMY_BAHAMUT:
				case ENEMY_BAHAMUT_RED:
				case ENEMY_BAHAMUT_BLUE:
				case ENEMY_BAHAMUT_PURPLE:
				case ENEMY_BAHAMUT_GREEN:
				case ENEMY_BAHAMUT_GOLD:
				case ENEMY_BAHAMUT_BLACK:
					//if (ao[i].moveHandler == BAHAMUTBODYMOVE)
					zoomBefore = ao[i].zoom;
					ao[i].zoom = dioramaZoom * DIORAMAZOOM_REMAINDER;
					ao[i].y -= floatOffsetY;
					ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, ao[i].x - (float)12 * _2X * ao[i].zoom, objStartY - (ao[i].y - OBJIMGGAP) - ry + (float)8 * _2X * ao[i].zoom, SHADOW_IMG, ao[i].zoom);
					ao[i].y += floatOffsetY;
					ao[i].zoom = zoomBefore;
					break;
				default:
					if (ao[i].moveHandler != MERCHANTMOVE) {
						zoomBefore = ao[i].zoom;
						ao[i].zoom = dioramaZoom * DIORAMAZOOM_REMAINDER;
						ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, ao[i].x - (float)12 * _2X * ao[i].zoom, objStartY - (ao[i].y - OBJIMGGAP) - ry + (float)8 * _2X * ao[i].zoom, SHADOW_IMG, ao[i].zoom);
						ao[i].zoom = zoomBefore;
					}
					break;
				}

				//그림자용으로 바꿔놨던 y를 되돌린다. 이게 빠지면 몬스터가 주인공 높이로 순간이동한다.
				ao[i].y = shadowYBack;
			}
		}

		if (skillUsed == false && buffItemUsed == false)
			//아이템 그림자
			for (i = ITEMOBJ; i < TOTALOBJECT; i++) {
				if (ao[i].active/* && ao[i].status == WALK*/) {
					int pxl;

					switch (ao[i].mainFrame % 9) {
					default:
						pxl = 2;
						break;
					case 1:
					case 2:
					case 3:
						pxl = 1;
						break;
					case 5:
					case 6:
					case 7:
						pxl = 3;
						break;
					}

					//c.bmp
					zoomBefore = ao[i].zoom;
					ao[i].zoom = dioramaZoom * DIORAMAZOOM_REMAINDER;
					
					float jumpHeight = ao[i].ny - ao[i].y;

					if (jumpHeight < 0.0f)
						jumpHeight = 0.0f;

					float maxJumpHeight = 40.0f * _2X;

					// 0.0 ~ 1.0
					float jumpRatio = jumpHeight / maxJumpHeight;

					if (jumpRatio > 1.0f)
						jumpRatio = 1.0f;

					// �ְ������� ���� ũ���� 55%���� ���?
					float shadowJumpScale = 1.0f - jumpRatio * 0.45f;

					ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, ao[i].x - (float)12 * _2X * ao[i].zoom * shadowJumpScale, objStartY - (ao[i].ny - OBJIMGGAP) - ry + (float)8 * _2X * ao[i].zoom * shadowJumpScale, SHADOW_IMG, ao[i].zoom * shadowJumpScale);
					ao[i].zoom = zoomBefore;
				}
			}

		InitContext();
		if (!effect.color)
			if (skillUsed == false && buffItemUsed == false)
				//�÷��̾�� ���� �׷��� �ϴ� ������Ʈ(�⺻)
				for (i = NEUTRAL; i < TOTALOBJECT; i++) {
					if (ao[i].active) {
						switch (ao[i].type) {
						case OBJ_MOVE:
						case OBJ_DROP:
						case OBJ_SEWAGESTONE:
						case OBJ_REPULSION:
						case OBJ_MARK:
						case OBJ_CLOAKING:
						case OBJ_PUSH:
						case OBJ_CARPET:
						case OBJ_DIANATRAP:
						case OBJ_DIANASTONE:
						case OBJ_MAXXTRAP:
						case OBJ_GATE:
						case OBJ_SUNBLOCK:
						case OBJ_BREAKSTONE:
						case OBJ_BUBBLE:
						case OBJ_MAGMA:
						case OBJ_MAGMABLOCK:
						case OBJ_BRIDGE:
						case OBJ_STALACTITE:
						case OBJ_SPIKE:
						case OBJ_MAGNET:
						case OBJ_SLED:
						case OBJ_ICEBREAK:
						case OBJ_INVISIBLE:
						case OBJ_DIMENSION:
						case OBJ_GOLEMBLOCK:
						case OBJ_BALLBLOCK:
						case OBJ_CYCLON:
						case OBJ_ITEM:
							break;
						default:
							ao[i].zoom *= dioramaZoom;
							DrawObj(&ao[i]);
							ao[i].zoom /= dioramaZoom;
							break;
						}
					}
				}


		//EnemyUserProfileDraw(&enemyHouse, xOffset + ao[ENEMYUSEROBJ].x - ry - RAIDGOLDBARWIDTH / 2, STATUSWIN_Y + (rh - 4) * TSIZE - ao[ENEMYUSEROBJ].y - ry - ao[ENEMYUSEROBJ].cpy + RAIDGOLDBARHEIGHT, ao[ENEMYUSEROBJ].zoom, gScreenBuffer, gScreenLayer, false);

		//적 그리기
		for (i = TOTALOBJECT - 1; i >= NEUTRAL; i--) {
			if (ao[i].active) {
#ifdef HITMARKWHITE
				if (ao[i].attacked)
					SetColor(COLOR_WHITE);
				else if (ao[i].dead == true) {
					SetColor(COLOR_GREY);
				}
#endif
				ao[i].zoom *= dioramaZoom;
				DrawObj(&ao[i]);
				ao[i].zoom /= dioramaZoom;
#ifdef HITMARKWHITE
				SetColor(false);
#endif
			}
		}

		//����׸���?
		//동료 그리기
		//
		//이 루프가 담당하는 칸은 동료(CREW..CREW+MAXCREW), 상자(ITEMBOX), NPC까지다.
		//예전에는 위끝을 BULLET으로 잡고 SOLDIER 한 칸만 건너뛰었는데, 그 사이의
		//SOLDIER 부속칸(SOLDIER+1..SOLDIER+MAXENEMYOBJ-1)과 BULLET 칸은 아래
		//"소환수 그리기"/"탄환 그리기"가 다시 그린다. 즉 같은 그림이 한 프레임에
		//두 장 그려지고 있었다.
		//
		//히어로 때와 같은 증상이다. 두 장이 정확히 포개져 있을 때는 안 보이지만,
		//타격 줌이나 알파가 한쪽에만 걸리면 큰 것과 작은 것이 따로 보인다.
		//동료가 히어로 스킬을 발동시키면 이 구간이 전부 살아나므로 그때 드러난다.
		//
		//빠지는 것은 앞서 그리던 한 장뿐이고 뒤쪽 루프가 그대로 그리므로,
		//겹치지 않던 화면에서는 보이는 결과가 달라지지 않는다.
		//
		//최전면 대상은 여기서 정한다. 보스전에서는 동료 칸이 그 대상이 되므로
		//이 루프보다 앞에서 알고 있어야 걸러낼 수 있다.
		const int frontHeroObj = HitZoomAttacker();

		for (i = NPC; i >= CREW; i--) {
			//소환수 칸과 그 부속은 아래 전용 루프가 그린다.
			if (i >= SOLDIER && i < SOLDIER + MAXENEMYOBJ)
				continue;

			//최전면에 그릴 것은 여기서 빼둔다. 아래에서 마지막에 한 번 그린다.
			if (i == frontHeroObj)
				continue;

			if (ao[i].active && ao[i].type != NPC_SHIP) {

				if (playerHeadZoom) {
					ao[i].head = true;
				}

				ao[i].zoom *= dioramaZoom;
				DrawObj(&ao[i]);
				ao[i].zoom /= dioramaZoom;

				ao[i].head = false;

				//if (ao[i].attack == ATTACK_NORMAL && ao[i].attackFrame <= attackDelayFrame[ao[i].type]) {
				//	MemRect(ao[i].x - 12 * _2X - rx, STATUSWIN_Y + (rh - 4) * TSIZE - ry - ao[i].y - 1 * _2X, 24 * _2X * ao[i].attackFrame / attackDelayFrame[ao[i].type], 2 * _2X, COLOR_REALRED, gScreenBuffer, gScreenLayer, false);
				//}

				grayScale = 0;
				SetColor(false);


			}
		}

		//몸집을 꺼낸다. 아직 안 재둔 것이면 지금 재서 채운다.
		//
		//안 재둔 경우가 둘 있다. 이어하기로 들어와 CopyEnemyObj 가 적을
		//되살렸을 때(세이브에 안 들어가는 값이다), 그리고 SetEnemy 를 안
		//거치고 세워지는 자리가 있을 때다. 어느 쪽이든 처음 그리는 그
		//순간의 몸집으로 굳으므로 그 뒤로는 흔들리지 않는다.
		#define DrawSizeOf(o) \
			(gDrawSizeAtSpawn[o] ? gDrawSizeAtSpawn[o] \
				: (gDrawSizeAtSpawn[o] = GetDrawSize(&ao[o])))

		//적 그리기: 번호가 아니라 몸집으로 정렬한다.
		//먼저 그린 것이 뒤에 놓이므로 큰 적부터 그리고 작은 적을 나중에 그린다.
		//
		//몸집은 소환될 때 한 번 재둔 값을 쓴다(gDrawSizeAtSpawn). 매 프레임
		//지금 모션으로 재면 순서가 흔들린다 - 때리는 동안에는 팔을 뻗어
		//커지고 웅크리면 작아지므로 그때마다 앞뒤가 뒤집힌다..
		//부모가 묶어서 그리는 칸만 목록에서 뺀다.
		//
		//배와 흑룡은 뒤따르는 칸들을 부모가 제 몸으로 한꺼번에 그린다. 정렬
		//전에는 그리고 나서 i 를 그 칸수만큼 건너뛰어 넘겼는데, 정렬한 뒤로는
		//순서가 섞여 건너뛸 수가 없다. 그래서 목록에 넣을 때 빼둔다.
		//
		//전에는 "부모가 적 범위에 있으면 뺀다"로 잡았다. 그러면 개구리 혀처럼
		//스스로 그려져야 하는 자식까지 같이 빠져서 아예 안 보였다. 부모가
		//실제로 묶어 그리는 두 종류만 짚는다.
		bool groupPart[NEUTRAL - ENEMY] = { false };

		for (i = ENEMY; i < NEUTRAL; i++) {
			int parts = 0;
			int j;

			if (!ao[i].active)
				continue;

			if (ao[i].type == ENEMY_SHIP
				|| ao[i].type == ENEMY_SHIP_RED
				|| ao[i].type == ENEMY_SHIP_BLUE
				|| ao[i].type == ENEMY_SHIP_PURPLE
				|| ao[i].type == ENEMY_SHIP_GREEN
				|| ao[i].type == ENEMY_SHIP_GOLD
				|| ao[i].type == ENEMY_SHIP_BLACK)
				parts = 4;
			else if (ao[i].type == ENEMY_DARKDRAGON
				|| ao[i].type == ENEMY_DARKDRAGON_RED
				|| ao[i].type == ENEMY_DARKDRAGON_BLUE
				|| ao[i].type == ENEMY_DARKDRAGON_PURPLE
				|| ao[i].type == ENEMY_DARKDRAGON_GREEN
				|| ao[i].type == ENEMY_DARKDRAGON_GOLD
				|| ao[i].type == ENEMY_DARKDRAGON_BLACK)
				parts = ao[i].status;

			for (j = i + 1; j <= i + parts && j < NEUTRAL; j++)
				groupPart[j - ENEMY] = true;
		}

		int enemyDrawOrder[NEUTRAL - ENEMY];
		int enemyDrawCount = 0;
		for (i = ENEMY; i < NEUTRAL; i++) {
			if (ao[i].active && ao[i].type != NPC_SHIP
				&& !groupPart[i - ENEMY])
				enemyDrawOrder[enemyDrawCount++] = i;
		}

		for (int a = 1; a < enemyDrawCount; a++) {
			int key = enemyDrawOrder[a];
			int keySize = DrawSizeOf(key);
			int b = a - 1;

			while (b >= 0) {
				int cur = enemyDrawOrder[b];

				if (DrawSizeOf(cur) >= keySize)
					break;

				enemyDrawOrder[b + 1] = cur;
				b--;
			}

			enemyDrawOrder[b + 1] = key;
		}

		#undef DrawSizeOf

		//---- 스킬 대상은 맨 앞으로 ----
		//
		//판을 멈추고 한 명만 치는 동안, 맞는 쪽이 다른 적 뒤에 가리면 무엇을
		//때렸는지 안 보인다. 크기 순서를 무시하고 맨 나중에 그린다.
		//
		//치는 쪽(frontHeroObj)을 맨 앞으로 빼는 것과 같은 이유다. 둘이 같이
		//앞으로 나와야 한 장면이 된다.
		{
			const int skillOwner = GetBossRaidSkillFreezeOwner();
			const int hitTarget = skillOwner >= 0
				? ao[CREW + skillOwner].target : 0;

			if (hitTarget >= ENEMY && hitTarget < NEUTRAL) {
				for (int a = 0; a < enemyDrawCount; a++) {
					if (enemyDrawOrder[a] != hitTarget)
						continue;

					for (int b = a; b + 1 < enemyDrawCount; b++)
						enemyDrawOrder[b] = enemyDrawOrder[b + 1];

					enemyDrawOrder[enemyDrawCount - 1] = hitTarget;
					break;
				}
			}
		}

		for (int enemyDrawIdx = 0; enemyDrawIdx < enemyDrawCount; enemyDrawIdx++) {
			i = enemyDrawOrder[enemyDrawIdx];
			if (drawHandle == MD_PLAY && i >= ENEMY && i < NEUTRAL)
				continue;
			if (ao[i].active && ao[i].type != NPC_SHIP) {
#ifdef HITMARKWHITE
				if (ao[i].attacked)
					SetColor(COLOR_WHITE);
				else if (ao[i].dead == true) {
					SetColor(COLOR_GREY);
				}
#endif
				if (ao[i].type == ENEMY_SHIP
					|| ao[i].type == ENEMY_SHIP_RED
					|| ao[i].type == ENEMY_SHIP_BLUE
					|| ao[i].type == ENEMY_SHIP_PURPLE
					|| ao[i].type == ENEMY_SHIP_GREEN
					|| ao[i].type == ENEMY_SHIP_GOLD
					|| ao[i].type == ENEMY_SHIP_BLACK) {
					int j;

					for (j = i + 4; j >= i; j--)
						if (ao[j].active) {
							ao[i].zoom *= dioramaZoom;
							DrawObj(&ao[i]);
							ao[i].zoom /= dioramaZoom;
						}

				}
				else if (ao[i].type == ENEMY_DARKDRAGON
					|| ao[i].type == ENEMY_DARKDRAGON_RED
					|| ao[i].type == ENEMY_DARKDRAGON_BLUE
					|| ao[i].type == ENEMY_DARKDRAGON_PURPLE
					|| ao[i].type == ENEMY_DARKDRAGON_GREEN
					|| ao[i].type == ENEMY_DARKDRAGON_GOLD
					|| ao[i].type == ENEMY_DARKDRAGON_BLACK) {
					int j;

					for (j = i + ao[i].status; j >= i; j--) {
						if (ao[j].active) {
							ao[i].zoom *= dioramaZoom;
							DrawObj(&ao[i]);
							ao[i].zoom /= dioramaZoom;

						}
					}

				}
				else {
					ao[i].zoom *= dioramaZoom;
					DrawObj(&ao[i]);
					ao[i].zoom /= dioramaZoom;
				}
#ifdef HITMARKWHITE
				SetColor(false);
#endif
			}
		}

		
		//고정 히어로와 SOLDIER 칸의 소환 히어로를 통틀어 현재 공격자를
		//마지막에 한 번 더 그릴 수 있도록 일반 순서에서는 제외한다.
		//frontHeroObj 는 동료 루프 앞에서 이미 정해뒀다.

		//히어로 그리기
		for (i = CREW - 1; i >= 0; i--) {
			if (ao[i].active && ao[i].type != NPC_SHIP) {
				if (drawHandle == MD_LOBBY && i != ROBIN)
					continue;
				if (drawHandle == MD_PLAY && i == ROBIN)
					continue;
				if (i == frontHeroObj)
					continue;

				if (playerHeadZoom) {
					ao[i].head = true;
				}

				ao[i].zoom *= dioramaZoom;
				DrawObj(&ao[i]);
				ao[i].zoom /= dioramaZoom;

				ao[i].head = false;

				//if (ao[i].attack == ATTACK_NORMAL && ao[i].attackFrame <= attackDelayFrame[ao[i].type]) {
				//	MemRect(ao[i].x - 12 * _2X - rx, STATUSWIN_Y + (rh - 4) * TSIZE - ry - ao[i].y - 1 * _2X, 24 * _2X * ao[i].attackFrame / attackDelayFrame[ao[i].type], 2 * _2X, COLOR_REALRED, gScreenBuffer, gScreenLayer, false);
				//}

				grayScale = 0;
				SetColor(false);


			}
		}

		//소환수 그리기(SOLDIER 칸과 그 부속. 위 "동료 그리기"는 이 구간을 건너뛴다)
		for (i = SOLDIER + MAXENEMYOBJ - 1; i >= SOLDIER; i--) {
			if (ao[i].active) {
				if (i == frontHeroObj)
					continue;

				if (playerHeadZoom) {
					ao[i].head = true;
				}

				ao[i].zoom *= dioramaZoom;
				DrawObj(&ao[i]);
				ao[i].zoom /= dioramaZoom;

				ao[i].head = false;

				//if (ao[i].attack == ATTACK_NORMAL && ao[i].attackFrame <= attackDelayFrame[ao[i].type]) {
				//	MemRect(ao[i].x - 12 * _2X - rx, STATUSWIN_Y + (rh - 4) * TSIZE - ry - ao[i].y - 1 * _2X, 24 * _2X * ao[i].attackFrame / attackDelayFrame[ao[i].type], 2 * _2X, COLOR_REALRED, gScreenBuffer, gScreenLayer, false);
				//}

				grayScale = 0;
				SetColor(false);


			}
		}

		//현재 공격 중인 히어로/소환 히어로는 모든 아군 뒤에 마지막으로
		//그려서 객체 번호와 관계없이 항상 최전면에 둔다.
		if (frontHeroObj >= 0 && ao[frontHeroObj].active) {
			if (drawHandle == MD_LOBBY && frontHeroObj < CREW && frontHeroObj != ROBIN) {
				// 로비에서는 로빈 외의 영웅은 최전면 렌더링 제외
			}
			else {
				if (playerHeadZoom)
					ao[frontHeroObj].head = true;

				ao[frontHeroObj].zoom *= dioramaZoom;
				DrawObj(&ao[frontHeroObj]);
				ao[frontHeroObj].zoom /= dioramaZoom;
				ao[frontHeroObj].head = false;

				grayScale = 0;
				SetColor(false);
			}
		}

		//탄환 그리기
		for (i = ENEMYUSEROBJ - 1; i >= BULLET; i--) {
			if (ao[i].active && ao[i].type != NPC_SHIP) {

				if (playerHeadZoom) {
					ao[i].head = true;
				}

				ao[i].zoom *= dioramaZoom;
				DrawObj(&ao[i]);
				ao[i].zoom /= dioramaZoom;

				ao[i].head = false;

				//if (ao[i].attack == ATTACK_NORMAL && ao[i].attackFrame <= attackDelayFrame[ao[i].type]) {
				//	MemRect(ao[i].x - 12 * _2X - rx, STATUSWIN_Y + (rh - 4) * TSIZE - ry - ao[i].y - 1 * _2X, 24 * _2X * ao[i].attackFrame / attackDelayFrame[ao[i].type], 2 * _2X, COLOR_REALRED, gScreenBuffer, gScreenLayer, false);
				//}

				grayScale = 0;
				SetColor(false);


			}
		}

		//체력바
		for (i = ITEMOBJ - 1; drawHandle != MD_PVP && i >= 0; i--) {
			if (ao[i].active && ao[i].type != NPC_SHIP && ((i < TOTALCHAR && ao[i].ps[PS_HP] > 0) || (i >= ENEMY && i < NEUTRAL && ao[i].maxhp > 0)) && ao[i].moveHandler != REGENMOVE) {

				zoomBefore = ao[i].zoom;
				ao[i].zoom = dioramaZoom * DIORAMAZOOM_REMAINDER;

				//몬스터 체력바는 몬스터 바로 밑이 아니라 주인공 체력바와 같은 높이에 둔다.
				//그림자를 주인공 바닥선에 그리므로(위 "적 그림자" 참고) 체력바도 같은 기준을 써야
				//공중에 뜬 적이나 크기가 큰 보스에서 바가 몸통에 파묻히거나 혼자 내려가지 않는다.
				//아래 SimpleHpBarDraw()들이 전부 ao[i].y로 위치를 잡으므로 그 동안만 값을 바꾼다.
				//몬스터 zoom으로 오프셋을 주면 보스처럼 큰 놈만 바가 따로 놀아서, 보정 없이
				//주인공 바닥선을 그대로 쓴다. 주인공 바는 자기 y로 그려지고 서 있을 땐 y == ny다.
				int hpYBack = ao[i].y;

				if (i >= ENEMY && i < NEUTRAL)
					ao[i].y = ao[ROBIN].ny;

				switch (ao[i].moveHandler) {
				case BAHAMUTHEADMOVE:
					SimpleHpBarDraw(ao[i].hp, i < TOTALCHAR ? ao[i].ps[PS_HP] : ao[i].maxhp, xOffset + ao[i].x - rx - (float)(SIMPLEHPBARWIDTH + 2 * _2X) / 2, STATUSWIN_Y + (rh - 4) * TSIZE - ao[i].y - ry - OBJIMGGAP - 16 * _2X, ao[i].zoom, i >= ENEMY ? ENEMYHPBARCOLOR : PLAYERHPBARCOLOR);
					break;
				case DEBRIONARMMOVE:
				case DEBRIONBODYMOVE:
					SimpleHpBarDraw(ao[i].hp, i < TOTALCHAR ? ao[i].ps[PS_HP] : ao[i].maxhp, xOffset + ao[i].x - rx - (float)(SIMPLEHPBARWIDTH + 2 * _2X) / 2, STATUSWIN_Y + (rh - 4) * TSIZE - ao[i].y - ry - OBJIMGGAP - 0 * _2X, ao[i].zoom, i >= ENEMY ? ENEMYHPBARCOLOR : PLAYERHPBARCOLOR);
					break;
				default:
					SimpleHpBarDraw(ao[i].hp, i < TOTALCHAR ? ao[i].ps[PS_HP] : ao[i].maxhp, xOffset + ao[i].x - rx - (float)(SIMPLEHPBARWIDTH + 2 * _2X) / 2, STATUSWIN_Y + (rh - 4) * TSIZE - ao[i].y - ry - OBJIMGGAP - 0 * _2X, ao[i].zoom, i >= ENEMY ? ENEMYHPBARCOLOR : PLAYERHPBARCOLOR);
					break;
				}
				/*
				switch (i) {
				case ROBIN:
				case DIANA:
				case MAXX:
					if (bar[BAR_PLAYERHP + i].addView)
						DrawNum2AutoSpaceing(bar[BAR_PLAYERHP + i].add, xOffset + ao[i].x - rx - (float)(SIMPLEHPBARWIDTH + 2 * _2X) / 2 + (float)(SIMPLEHPBARWIDTH), STATUSWIN_Y + (rh - 4) * TSIZE - ao[i].y - ry - OBJIMGGAP - 0 * _2X + (float)8 * _2X, RIGHT, false, bar[BAR_PLAYERHP + i].add >= 0 ? PLUS : MINUS, GOLDBARWIDTH, true, 0.3f * ao[i].zoom, false, true);
					break;
				default:
					if (i >= ENEMY && i < NEUTRAL) {
						if (ao[i].mom == i && bar[BAR_ENEMYHP + GetEnemyBarIdx(i)].addView) {
							DrawNum2AutoSpaceing(bar[BAR_PLAYERHP + i].add, xOffset + ao[i].x - rx - (float)(SIMPLEHPBARWIDTH + 2 * _2X) / 2 + (float)(SIMPLEHPBARWIDTH), STATUSWIN_Y + (rh - 4) * TSIZE - ao[i].y - ry - OBJIMGGAP - 0 * _2X + (float)8 * _2X, RIGHT, false, bar[BAR_ENEMYHP + i].add >= 0 ? PLUS : MINUS, GOLDBARWIDTH, true, 0.3f * ao[i].zoom, false, true);
						}
					}
					break;
				}
				*/
				//체력바용으로 바꿔놨던 y를 되돌린다.
				ao[i].y = hpYBack;
				ao[i].zoom = zoomBefore;
			}
		}

		if (skillUsed == false && buffItemUsed == false)
			//���ΰ� ���� �׷����� �ϴ� �߸�������Ʈ
			for (i = NEUTRAL; i < TOTALOBJECT; i++) {
				if (ao[i].active) {
					switch (ao[i].type) {
					case OBJ_BRIDGE:
						ao[i].str = 1;
					case OBJ_REPULSION:
					case OBJ_BUBBLE:
					case OBJ_STALACTITE:
					case OBJ_SPIKE:
					case OBJ_MAGNET:
					case OBJ_CYCLON:
					case OBJ_ITEM:
						ao[i].zoom *= dioramaZoom;
						DrawObj(&ao[i]);
						ao[i].zoom /= dioramaZoom;
						break;
					}
				}
			}

		//��Ƴ�?���� �۵��� ȿ��
		if (skillUsed == false || buffItemUsed == false)
			if (dianaTrapFrame)
				DrawNeutral(OBJ_STAMPEFFECT0 + (dianaTrapFrame % 10), xOffset + ao[dianaTrapFrame / 10 + NEUTRAL].x - rx, objStartY - ao[dianaTrapFrame / 10 + NEUTRAL].y - ry + OBJIMGGAP, 0, ao[dianaTrapFrame / 10 + NEUTRAL].zoom);

#ifdef DEBUG
		g_nTestCnt4++;
		g_nTestAvg4 += (int)GetTimeGap();
#endif

		UnSectionClip(false);


		if (buffItemUsed > 0 && attackDelay == 0) {
			for (i = 0; i < TOTALBUFF; i++) {
				if (ao[raidPlayer].buff[i] > 0) {
					if (i < TOTALPLAYERBUFF) {
						//��ų ����
						const unsigned short* ptrBuff = &buffData[i * 4];
						int buffFrame = (GetBuffDurationMode(i) == BUFF_DURATION_FRAME)
							? ao[raidPlayer].buff[i] : Max(1, robin.playtime / MOTIONDIV);

						if (i == INC_IGNORE && (buffFrame - 1) % 2 == 1)
							ao[raidPlayer].motion = PO_C1_DENY1;
						else
							ao[raidPlayer].motion = *(ptrBuff + 3) + (buffFrame == 1 ? *(ptrBuff + 2) : ((buffFrame - 1) % *(ptrBuff + 2)));

						InitMotion(&ao[raidPlayer]);
						SetAlpha(24);
						if (playerHeadZoom)
							ao[raidPlayer].head = true;
						ao[raidPlayer].zoom *= dioramaZoom;
						DrawPlayer(&ao[raidPlayer], ao[raidPlayer].motion, -rx + (rw - 4) * TSIZE / 2 - 2 * TSIZE, -ry + objStartY, ao[raidPlayer].dirF, 3, false, false, false);
						ao[raidPlayer].zoom /= dioramaZoom;
						ao[raidPlayer].head = false;
						SetAlpha(32);
					}
					else {
						int bFrame;

						if (buffBlend[i - INC_DAMAGE_RING])
							SetBlend(12, buffBlend[i - INC_DAMAGE_RING]);

						if (i >= INC_DAMAGE_ARENA)
							bFrame = robin.playtime;
						else
							bFrame = (GetBuffDurationMode(i) == BUFF_DURATION_FRAME)
								? ao[raidPlayer].buff[i] : robin.playtime;

						//반지버프
						switch (i) {
						default:
							if (ao[raidPlayer].buff[i] % 6 != 5)
								DrawEffect(BUFF_DMG0 + bFrame % 6, -rx + (rw - 4) * TSIZE / 2 - 2 * TSIZE, -ry + objStartY, ao[raidPlayer].dirF, false, 3);
							break;
						case INC_DEFENSE_RING:
						case INC_EVASION_RING:
						case INC_STUN_RING:
						case INC_EXP_RING:
						case INC_DEFENSE_ARENA:
						case INC_MAGIC_ARENA:
							DrawEffect(BUFF_ARMOR0 + bFrame % 12, -rx + (rw - 4) * TSIZE / 2 - 2 * TSIZE, -ry + objStartY, ao[raidPlayer].dirF, false, 3);
							break;
						}

						UnSetBlend();
					}
				}
			}
		}

		for (i = 0; i < NEUTRAL; i++) {
			if (ao[i].active) {
				//퀘스트 관련 아이콘
				if (ao[i].str == -1 && ao[i].def > 0 && !robin.bossRoom)
					DrawEffect(EFFECT_QUEST0_0 + (ao[i].def - QUESTREADY) * 5 + Abs(4 - ao[i].frame % 9), ao[i].x - rx, objStartY - (ao[i].y - OBJIMGGAP) - ry, 0, false, ao[i].zoom);

				//이모티콘

				if (ao[i].moveHandler < BULLET3WAYMOVE && ao[i].icon && areaFrame == 0 && arenaFrame == 0) {

					int bFrame = Min(2, ao[i].icon / TOTALEMOTICON);

					if (ao[i].icon % TOTALEMOTICON > 1) {

						DrawArray(IMG_BALLOON0 + bFrame, ao[i].x - rx + balloonPos[bFrame * 2] + ao[i].dirF * 4 * _2X, objStartY - (ao[i].y + ao[i].cpy + 24 * _2X - OBJIMGGAP) - ry - balloonPos[bFrame * 2 + 1], zoom);
					}

					SetAlpha(32);

					DrawEmoticon(ao[i].icon % TOTALEMOTICON, ao[i].iconFrame, ao[i].icon / TOTALEMOTICON, ao[i].x + 2 * _2X * DIR(ao[i].dirF) - rx, objStartY - (ao[i].y + ao[i].cpy - 19 * _2X - OBJIMGGAP) - ry, 1.0f);
				}
			}
		}

		//적의 스킬 시전 말풍선은 지웠다.
		//
		//DrawFrame 으로 빈 틀만 그리고 안에 아무것도 안 넣는 코드였다.
		//이름은 "스킬 시간"인데 시간을 그리는 줄이 없었다 - 만들다 만 자리다.
		//
		//일반 플레이에서는 동료가 앞쪽 칸에 있어 이 범위(ENEMY..NEUTRAL)를
		//안 타서 드러나지 않았다. PVP 는 수비측 동료를 적 칸에 세우므로,
		//일반 플레이에서 켜져 있던 skillIdx 가 그대로 넘어와 빈 말풍선이
		//머리마다 떴다.

		//생성 그리기
		//
		//99e5b44 에서 이 블록이 통째로 지워졌다. SUMMONHEARTZOOM 은 정의만
		//남아 아무 데서도 안 쓰이고 있었고, 그래서 몬스터가 소환될 때 심장이
		//안 그려졌다.
		for (i = SOLDIER; i < NEUTRAL; i++) {
			if (ao[i].active && ao[i].drawHandler == REGENDRAW && ao[i].type != NPC_SHIP && !(ao[i].type>=ENEMY_SNAIL&&ao[i].type<NPC_CREW)) {
				//소환 연출로 덧그리는 마왕의 심장. 몬스터 배율을 그대로 쓰면
				//몬스터를 덮을 만큼 커서 소환 대상이 안 보인다.
				float heartZoom = ao[i].zoom * dioramaZoom * SUMMONHEARTZOOM;

				DrawCmfDetail(CMF_NPC_HEART, summonMotion[Min(19, ao[i].frame)], ao[i].x - rx, objStartY + (float)64 * _2X * heartZoom - (PxlUp(&ao[i]) + ao[i].cy / 2 - OBJIMGGAP) - ry, LEFT, heartZoom, false, false);
			}
		}

		for (i = 0; i < TOTALHITMARK; i++) {
			if (dmgInfo[i].frame > 0) {
				SetColor(dmgInfo[i].color);
				DrawNum2(dmgInfo[i].dmg, dmgInfo[i].x, dmgInfo[i].y, CENTER, false,
					dmgInfo[i].type == 3 ? PLUS : MINUS, true, dmgInfo[i].zoom, false);
				SetColor(false);

				dmgInfo[i].frame++;

				//한 칸만 지워야 한다. sizeof(dmgInfo)는 배열 전체 크기라
				//i번째부터 배열 전체 길이만큼 밀어버려서, i가 0이 아니면
				//바로 뒤에 있는 imgText[]와 hitMark[]까지 덮어썼다.
				//hitMark가 망가지면 EffectDraw()가 프레임/배율을 엉뚱한 값으로 읽어
				//멀쩡한 이펙트 이미지가 거대한 크기로 화면에 흩뿌려진다.
				if (dmgInfo[i].frame == FPS)
					memset(&dmgInfo[i], 0, sizeof(DMGINFO));
			}
		}

		if (!effect.color2)
			EffectDraw(x + (float)STATUSWIN_Y, zoom);

		break;
	}

	if (worldScaled) {
		for (i = 0; i < TOTALOBJECT; ++i) {
			ao[i].x = worldXBack[i];
			ao[i].y = worldYBack[i];
			ao[i].ny = worldNyBack[i];
		}
	}
}

//type 0이 가로타입, 1가 세로타입
void GradiationFrame(int x, int y, int w, int h, int type)
{
	switch (type) {
	case 0:
		MemRect(x, y, 1 * _2X, h, 0x3D5996);//1
		MemRect(x + w - 1 * _2X, y, 1 * _2X, h, 0x3D5996);
		MemRect(x + 1 * _2X, y, 2 * _2X, h, 0x324A7D);//2
		MemRect(x + w - 1 * _2X - 2 * _2X, y, 2 * _2X, h, 0x324A7D);
		MemRect(x + 1 * _2X + 2 * _2X, y, 3 * _2X, h, 0x2D426F);//3
		MemRect(x + w - 1 * _2X - 2 * _2X - 3 * _2X, y, 3 * _2X, h, 0x2D426F);
		MemRect(x + 1 * _2X + 2 * _2X + 3 * _2X, y, 4 * _2X, h, 0x283A62);//4
		MemRect(x + w - 1 * _2X - 2 * _2X - 3 * _2X - 4 * _2X, y, 4 * _2X, h, 0x283A62);
		MemRect(x + 1 * _2X + 2 * _2X + 3 * _2X + 4 * _2X, y, 5 * _2X, h, 0x223254);//5
		MemRect(x + w - 1 * _2X - 2 * _2X - 3 * _2X - 4 * _2X - 5 * _2X, y, 5 * _2X, h, 0x223254);

		MemRect(x + 15 * _2X, y, w - 15 * _2X * 2, h, 0x1D2B47);//6
		break;
	case 1:
		MemRect(x, y, w, h / 3, 0x44475B);
		MemRect(x, y - h / 3, w, h / 3, 0x4D5170);
		MemRect(x, y - h / 3 * 2, w, h / 3, 0x565F83);
		break;
	case 2:
		MemRect(x, y, w, h / 5, 0x664445);
		MemRect(x, y - h / 5 * 1, w, h / 5, 0x886645);
		MemRect(x, y - h / 5 * 2, w, h / 5, 0xB8965A);
		MemRect(x, y - h / 5 * 3, w, h / 5, 0xE6D699);
		MemRect(x, y - h / 5 * 4, w, h / 5, 0xFFFFCC);
		break;
	case 3:
		MemRect(x, y, w, h / 5, 0x005D65);
		MemRect(x, y - h / 5, w, h / 5, 0x007E8A);
		MemRect(x, y - h / 5 * 2, w, h / 5, 0x0095A2);
		MemRect(x, y - h / 5 * 3, w, h / 5, 0x00C2D3);
		MemRect(x, y - h / 5 * 4, w, h - (h / 5 * 4), 0xA7F7FF);
		break;
	case 4://녹색
		MemRectRound(x + 0 * _2X, y - 0 * _2X, w - 0 * _2X, h - 0 * 2 * _2X, 0x154F03, 4 * _2X);
		MemRectRound(x + 1 * _2X, y - 1 * _2X, w - 2 * _2X, h - 2 * 2 * _2X, 0x73F32C, 4 * _2X);
		MemRectRound(x + 2 * _2X, y - 2 * _2X, w - 4 * _2X, h - 3 * 2 * _2X, 0x2FBA09, 4 * _2X);
		MemRectRound(x + 3 * _2X, y - 3 * _2X, w - 6 * _2X, h / 2, 0x6BEB24, 4 * _2X);
		break;
	case 5://빨간
		MemRectRound(x + 0 * _2X, y - 0 * _2X, w - 0 * _2X, h - 0 * 2 * _2X, 0x663300, 4 * _2X);
		MemRectRound(x + 1 * _2X, y - 1 * _2X, w - 2 * _2X, h - 2 * 2 * _2X, 0xE79EA5, 4 * _2X);
		MemRectRound(x + 2 * _2X, y - 2 * _2X, w - 4 * _2X, h - 3 * 2 * _2X, 0x8E251F, 4 * _2X);
		MemRectRound(x + 3 * _2X, y - 3 * _2X, w - 6 * _2X, h / 2, 0xE8534D, 4 * _2X);
		break;
	case 6://�Ķ���(������ ���ø޴��� ���� ��)
		MemRectRound(x + 0 * _2X, y - 0 * _2X, w - 0 * _2X, h - 0 * 2 * _2X, 0x003399, 4 * _2X);
		MemRectRound(x + 1 * _2X, y - 1 * _2X, w - 2 * _2X, h - 2 * 2 * _2X, 0xA9D8F2, 4 * _2X);
		MemRectRound(x + 2 * _2X, y - 2 * _2X, w - 4 * _2X, h - 3 * 2 * _2X, 0x2D66BD, 4 * _2X);
		MemRectRound(x + 3 * _2X, y - 3 * _2X, w - 6 * _2X, h / 2, 0x68ADF8, 4 * _2X);
		break;
	case 7://회색
		MemRectRound(x + 0 * _2X, y - 0 * _2X, w - 0 * _2X, h - 0 * 2 * _2X, 0x666666, 4 * _2X);
		MemRectRound(x + 1 * _2X, y - 1 * _2X, w - 2 * _2X, h - 2 * 2 * _2X, 0xF1F2F6, 4 * _2X);
		MemRectRound(x + 2 * _2X, y - 2 * _2X, w - 4 * _2X, h - 3 * 2 * _2X, 0xBAC3D2, 4 * _2X);
		MemRectRound(x + 3 * _2X, y - 3 * _2X, w - 6 * _2X, h / 2, 0xDAE1EB, 4 * _2X);
		break;

	}
}

void SetBlend(int depth, int color)
{
	int dTemp;
	int originCol = color;

	color = ((color >> 8) & 0xF800) | ((color >> 5) & 0x07E0) | ((color >> 3) & 0x001F);

	if (blendColor && blendDepth) {
		dTemp = (depth << 5) / Max(1, (blendDepth + depth));
		blendColor = (((((blendColor & 0xF81F) * (32 - dTemp)) >> 5) & 0xF81F) | ((((blendColor & 0x07E0) * (32 - dTemp)) >> 5) & 0x07E0)) + (((((color & 0xF81F) * dTemp) >> 5) & 0xF81F) | ((((color & 0x07E0) * dTemp) >> 5) & 0x07E0));
		blendDepth = (depth + blendDepth) >> 1;
	}
	else {
		blendColor = color;
		blendDepth = depth;
	}

	/*
	if (originCol == 0xFFFFFF)
		SetColor(0xFFFFFF);
	else
		SetColor(blendColor);
	*/

	SetColor(originCol);
	//SetColor(blendColor);
}

void UnSetBlend(void)
{
	blendColor = 0;
	blendDepth = 0;
	//grayScale = 0;//Abs(32 - frame % 64);

	SetColor(false);
}

void SetAlpha(int alpha)
{
	if (alpha > 32)
		alpha = 32;
	else if (alpha < 4)
		alpha = 4;

	m_lgrpAlpha = alpha;
}

static int GetAlphaGlyph(char value)
{
	if (value >= 'A' && value <= 'Z') return value - 'A';
	if (value >= 'a' && value <= 'z') return value - 'a';
	switch (value) {
	case ':': return COLON;
	case '/': return SLA;
	case '+': return PLUS;
	case '-': return MINUS;
	case '*': return STAR;
	case '#': return POUND;
	case '%': return PER;
	case '(': return PAR_L;
	case ')': return PAR_R;
	case '.': return DOT;
	case ',': return COMMA;
	case ';': return SEMICOLON;
	case '@': return AT;
	case '!': return EXCLAMATIONMARK;
	case '?': return QUESTIONMARK;
	default: return SPC;
	}
}

static const char* GetAlphaText(int idx)
{
	return idx >= 0 && idx < alphaText_COUNT ? alphaText[idx] : "";
}

//goldFont.png의 느낌표는 기존 PER(%) 별칭 좌표와 전혀 다른 위치에 있다.
//문자열 파서에서 느낌표만 실제 아틀라스 영역을 직접 사용한다.

// Shared smooth face for legacy numeric/English sprite-font adapters.
static float ReadableNumberZoom(float inkHeight){
 static float nativeInk=0;
 if(!nativeInk){auto* sample=Label::createWithTTF("8","fonts/MaplestoryBold.ttf",FONT_HEIGHT+_2X);
  auto* glyph=sample->getLetter(0);nativeInk=glyph?glyph->getBoundingBox().size.height:18.f;}
 return inkHeight/Max(1.f,nativeInk);
}
static std::string ReadableNumber(long long value,int sign,int digit,bool comma){
 std::string text=std::to_string(value);bool negative=!text.empty()&&text[0]=='-';
 if(negative)text.erase(0,1);
 if((int)text.size()<digit)text.insert(0,digit-text.size(),'0');
 if(comma)for(int i=(int)text.size()-3;i>0;i-=3)text.insert(i,",");
 if(sign==MINUS||negative)text.insert(0,"-");else if(sign==PLUS)text.insert(0,"+");return text;
}
static void DrawReadableLegacy(const char* text,int x,int y,int align,float height){
 const float z=ReadableNumberZoom(height);
 static float line=0;if(!line){auto* l=Label::createWithTTF("8","fonts/MaplestoryBold.ttf",FONT_HEIGHT+_2X);line=l->getContentSize().height;}
 FittedTextStrSolid(text,x,y,100000,Max(1,(int)ceilf(line*z)),z,align,false);
}

float GetAlphaWidth(int idx, int type, float zoom)
{
	return StringWidth(GetAlphaText(idx),ReadableNumberZoom(alphaY[4+type]*zoom));
}
//일단 대문자만 하자. 소문자는 나중에 필요하면
float GetAlphaWidth2(int idx, float zoom)
{
	return StringWidth(GetAlphaText(idx),ReadableNumberZoom(80.f*zoom));
}

float GetGoldAlphaWidth(int idx, int type, float zoom)
{
	return GetGoldAlphaTextWidth(GetAlphaText(idx), type, zoom);
}

float GetGoldAlphaTextWidth(const char* text, int type, float zoom)
{
	return StringWidth(text,ReadableNumberZoom((type==FONT_GOLD_LARGE?40.f:24.f)*zoom));
}

void DrawGoldAlpha(int x, int y, int idx, int type, float zoom, int align, bool ani, float rotation)
{
	DrawGoldAlphaText(x, y, GetAlphaText(idx), type, zoom, align, ani, rotation);
}

//완성된 영문 문자열을 문자 이미지로 파싱해 그린다.
void DrawGoldAlphaText(int x, int y, const char* text, int type, float zoom, int align, bool ani, float rotation)
{
	if(text)DrawReadableLegacy(text,x,y,align,(type==FONT_GOLD_LARGE?40.f:24.f)*zoom);
}

void DrawAlpha(int x, int y, int idx, int type, float zoom, float rotation)
{
	DrawReadableLegacy(GetAlphaText(idx),x,y,LEFT,alphaY[4+type]*zoom);
}

void DrawAlpha2(int x, int y, int idx, float zoom, float rotation)
{
	DrawReadableLegacy(GetAlphaText(idx),x,y,LEFT,80.f*zoom);
}


void CenterAlpha(int x, int y, int idx, int type, float rotation, float zoom)
{
	DrawAlpha(x - GetAlphaWidth(idx, type, zoom) / 2, y, idx, type, zoom, rotation);
}

//������ �����ӿ� ���� ��µ�?ù���ڴ� �빮��, �ڿ� ���ڴ� �ҹ��ڷ� ���?�Լ�
void DrawAlphaFrame(int x, int y, int idx, int frame, int font, float rotaion, float zoom)
{
	std::string text=GetAlphaText(idx);if(frame<(int)text.size())text.resize(Max(0,frame));
	DrawReadableLegacy(text.c_str(),x,y,LEFT,alphaY[4+font]*zoom);
}

void addCommasToNumber(int number, bool showSign, char* result, size_t bufferSize)
{
	std::stringstream ss;
	ss.imbue(std::locale(""));
	ss << (showSign ? std::showpos : std::noshowpos) << number;
	std::string formattedNumber = ss.str();

	// 결과 문자열을 char 배열로 복사
	strncpy(result, formattedNumber.c_str(), bufferSize - 1);
	// �������� NULL ���ڿ� �߰�
	result[bufferSize - 1] = '\0';
}

int GetNumFigure(long long int num)
{
	//자리수 구하는 함수
	int i = 0;

	num = Abs(num);

	do {
		i++;
		num = num / 10;
	} while (num);

	return i;
}

float GetNumDx2(long long int num, int sign, int digit, bool comma, float zoom, bool fixed)
{
	const auto text=ReadableNumber(num,sign,digit,comma);
	return StringWidth(text.c_str(),ReadableNumberZoom(80.f*zoom));
}

// 옛 num.png 글꼴(소 14 / 중 24 / 대 36px)을 res/num2.png 글꼴(높이 80px, num2Off)로 바꿔 그릴 때의 배율.
static float ImageNumberScale(int font, float zoom)
{
    const float height = font == NUM_FONT_SMALL ? 14.f : font == NUM_FONT_NORMAL ? 24.f : 36.f;
    return zoom * height / 80.f;
}

float GetNumDx(long long int num, int sign, int font, int digit, bool comma, float zoom, bool fixed)
{
    return GetNumDx2(Abs(num), sign, digit, comma, ImageNumberScale(font, zoom), fixed);
}

float GetGoldNumDx(long long int num, int sign, int digit, bool comma, float zoom)
{
	const auto text=ReadableNumber(num,sign,digit,comma);
	return StringWidth(text.c_str(),ReadableNumberZoom(40.f*zoom));
}

float GetBigNumGoldDx(long long int num, int sign, int font, int digit, bool comma, float width, float zoom)
{
	int alphaArray[] = { ALPHA_NUM_K, ALPHA_NUM_M, ALPHA_NUM_B, ALPHA_NUM_T, ALPHA_NUM_Q, ALPHA_NUM_Z, ALPHA_NUM_Y };

	int gap = 0;//줄여야 되는 자리수
	float gapWidth;
	long long gapNum = num;
	int alphaIdx;
	float dotWidth = (float)(17) * zoom;//소수점 도트의 넓이
	int figureNum = GetNumFigure(num);
	int num2;

	if (GetGoldNumDx(num, sign, digit, comma, zoom) <= width || width == false) {
		return GetGoldNumDx(num, sign, digit, comma, zoom);
	}

	do {
		gapNum /= 10;
		gap++;//줄여야 되는 자리수
		gapWidth = GetGoldNumDx(gapNum, sign, digit, comma, zoom);
	} while (gapWidth > width && gapNum > 0);


	//3������ �ڸ��� ���� ���?���ڸ��� �ٿ��� �Ǵ� �� �����Ѵ�.
	if (gap % 3) {
		do {
			gap++;
			if (gapNum >= 10)
				gapNum /= 10;
			gapWidth = GetGoldNumDx(gapNum, sign, digit, comma, zoom);
		} while (gap % 3);
	}

	figureNum -= gap;

	alphaIdx = alphaArray[(gap - 3) / 3];
	gapWidth += GetGoldAlphaWidth(alphaIdx, font, zoom);

	if (figureNum == 0) {
		num2 = gapNum;
		gapNum = 0;

		gapWidth = GetGoldNumDx(num2, sign, digit, comma, zoom) + dotWidth + GetGoldNumDx(gapNum, false, digit, false, zoom) + GetGoldAlphaWidth(alphaIdx, font, zoom);
	}
	else if (figureNum == 1) {

		temp = num - gapNum * pow(10, GetNumFigure(num) - 1);//소수위 자리수들을 제거한 나머지 숫자를 구한다.
		num2 = temp / pow(10, GetNumFigure(num) - 2);

		gapWidth += dotWidth + GetGoldNumDx(num2, sign, digit, comma, zoom);
	}
	else
		num2 = 0;

	return gapWidth;
}

float GetNumDxTTF(long long int num, int sign, int font, int digit, bool comma, float zoom, bool fixed)
{
	Size textSize;
	float width;
	return GetNumDx(num, sign, font, digit, comma, zoom, fixed);
	memset(&tempStr, 0, sizeof(tempStr));
	addCommasToNumber(num, sign, tempStr, sizeof(tempStr));
	fontLabelWidth = Label::createWithTTF(tempStr, "fonts/MaplestoryBold.ttf", FONT_HEIGHT + 1 * _2X);
	textSize = fontLabelWidth->getContentSize();
	width = textSize.width;
	//fontLabelWidth->release();
	return width;
}

float GetBigNumDx(long long int num, int sign, int font, int digit, bool comma, float width, float zoom, bool fixed)
{
	int i;
	int alphaArray[] = { ALPHA_NUM_K, ALPHA_NUM_M, ALPHA_NUM_B, ALPHA_NUM_T, ALPHA_NUM_Q, ALPHA_NUM_Z, ALPHA_NUM_Y };

	int gap = 0;//줄여야 되는 자리수
	float gapWidth;
	long long gapNum = num;
	int alphaIdx;
	float dotWidth = (float)(3 * _2X) * zoom;//소수점 도트의 넓이
	int figureNum = GetNumFigure(num);
	int num2;
	int widthNum = 0;
	int widestNum = 5;//이미지 숫자중에 가장 넓이가 넓은 것은 5

	if (fixed) {
		for (i = 0; i < figureNum; i++)
			widthNum += widestNum * pow(10, i);
	}

	if (GetNumDx(num, sign, font, digit, comma, zoom, fixed) <= width || width == false || num == 0) {
		return GetNumDx(num, sign, font, digit, comma, zoom, fixed);
	}

	if (fixed) {
		do {
			gapNum /= 10;
			widthNum /= 10;
			gap++;//줄여야 되는 자리수
			gapWidth = GetNumDx(widthNum, sign, font, digit, comma, zoom, fixed);
		} while (gapWidth > width);


		//3������ �ڸ��� ���� ���?���ڸ��� �ٿ��� �Ǵ� �� �����Ѵ�.
		if (gap % 3) {
			do {
				gap++;
				if (gapNum >= 10) {
					gapNum /= 10;
					widthNum /= 10;
				}
				gapWidth = GetNumDx(widthNum, sign, font, digit, comma, zoom, fixed);
			} while (gap % 3);
		}
	}
	else {
		do {
			gapNum /= 10;
			gap++;//줄여야 되는 자리수
			gapWidth = GetNumDx(gapNum, sign, font, digit, comma, zoom, fixed);
		} while (gapWidth > width);


		//3������ �ڸ��� ���� ���?���ڸ��� �ٿ��� �Ǵ� �� �����Ѵ�.
		if (gap % 3) {
			do {
				gap++;
				if (gapNum >= 10) {
					gapNum /= 10;
				}
				gapWidth = GetNumDx(gapNum, sign, font, digit, comma, zoom, fixed);
			} while (gap % 3);
		}
	}

	figureNum -= gap;

	alphaIdx = alphaArray[(gap - 3) / 3];
	gapWidth += GetAlphaWidth(alphaIdx, font, zoom);

	if (figureNum == 0) {
		num2 = gapNum;
		gapNum = 0;

		gapWidth = GetNumDx(num2, sign, font, digit, comma, zoom, fixed) + dotWidth + GetNumDx(gapNum, false, font, digit, false, zoom, fixed) + GetAlphaWidth(alphaIdx, font, zoom);
	}
	else if (figureNum == 1) {

		temp = num - gapNum * pow(10, GetNumFigure(num) - 1);//소수위 자리수들을 제거한 나머지 숫자를 구한다.
		num2 = temp / pow(10, GetNumFigure(num) - 2);

		gapWidth += dotWidth + GetNumDx(num2, sign, font, digit, comma, zoom, fixed);
	}
	else
		num2 = 0;

	return gapWidth;
}


void DrawXNumGold(long long int num, int x, int y, bool ani, float zoom, int align, int digit)
{
	//if (ani)
	//num = 100;
	float width = GetGoldNumDx(num, false, digit, false, zoom * 1.3f) + GetGoldAlphaWidth(ALPHA_X, FONT_GOLD_LARGE, zoom * 0.8f) + (float)(2 * _2X * zoom);

	switch (align) {
	case LEFT:
		break;
	case RIGHT:
		x -= width;
		break;
	case CENTER:
		x -= width / 2;
		break;
	}

	DrawGoldAlpha(x, y - (float)(4 * _2X) * zoom, ALPHA_X, FONT_GOLD_LARGE, zoom * 0.8f, LEFT, false, false);
	DrawGoldNum(num, x + GetGoldAlphaWidth(ALPHA_X, FONT_GOLD_LARGE, zoom * 0.8f) + (float)(2 * _2X * zoom), y + (float)4 * _2X * zoom, LEFT, digit, false, false, zoom * 1.3f);

}

void DrawSlashNum(int min, int max, int x, int y, float width, float zoom)
{
	float w = GetNumDx2(min, false, false, true, 1.1f * NUM2ZOOM * zoom, false) + GetNumDx2(max, false, false, true, 1.1f * NUM2ZOOM * zoom, false) + (float)9 * _2X * zoom;
	x -= w / 2;
	DrawNum2AutoSpaceing(min, x, y, LEFT, 0, false, width, true, 1.1f * NUM2ZOOM * zoom, false, true);
	DrawText(TEXT_SLASH, x + GetNumDx2(min, false, false, true, 1.1f * NUM2ZOOM * zoom, false) + (float)(2 * _2X) * zoom, y + (float)(0 * _2X) * zoom, zoom);
	DrawNum2AutoSpaceing(max, x + GetNumDx2(min, false, false, true, 1.1f * NUM2ZOOM * zoom, false) + (float)(9 * _2X) * zoom, y, LEFT, 0, false, width, true, 1.1f * NUM2ZOOM * zoom, true, true);

}


float DrawNumTTF(long long int num, int x, int y, int font, int align, int digit, bool sign, bool comma, float zoom, bool fixed)
{
	float numWidth = GetNumDx(num, sign, font, digit, comma, zoom, fixed);
	memset(&tempStr, 0, sizeof(tempStr));
	addCommasToNumber(num, sign, tempStr, sizeof(tempStr));
	numWidth = DrawTextStrSystem(tempStr, x, y, 1.0f * zoom, align, true);
	return numWidth;
}

void DrawNum2(long long int num, int x, int y, int align, int digit, int sign, bool comma, float zoom, bool fixed)
{
	const auto text=ReadableNumber(num,sign,digit,comma);
	DrawReadableLegacy(text.c_str(),x,y,align,80.f*zoom);
}

void DrawImageNum(long long int num, int x, int y, int font, int align, int digit, int sign, bool comma, float zoom, bool fixed)
{
    // 옛 DrawNum 자리는 전부 res/num2.png 글꼴(DrawNum2)로 그린다.
    DrawNum2(num, x, y, align, digit, sign, comma, ImageNumberScale(font, zoom), fixed);
}

void DrawGoldNum(long long int num, int x, int y, int align, int digit, int sign, bool comma, float zoom)
{
	const auto text=ReadableNumber(num,sign,digit,comma);
	DrawReadableLegacy(text.c_str(),x,y,align,40.f*zoom);
}

void DrawBigNumGold(long long int num, int x, int y, int font, int align, int digit, int sign, float width, bool comma, float zoom)
{
	int alphaArray[] = { ALPHA_NUM_K, ALPHA_NUM_M, ALPHA_NUM_B, ALPHA_NUM_T, ALPHA_NUM_Q, ALPHA_NUM_Z, ALPHA_NUM_Y };
	int num1;//소수점 위 숫자(최대 3자리)
	int dot;//소수점 도트의 유무
	int num2;//소수점 아래 숫자(최대 2자리)
	int alpha;//알파자리수
	float num1Width;//num1의 숫자
	float dotWidth = (float)(3 * _2X) * zoom;//소수점 도트의 넓이
	float num2Width;//num2의 숫자
	//int alphaIdx = ALPHA_NUM_A + ((GetNumFigure(num) - 1) / 3) - 1;
	int alphaIdx = GetNumFigure(num) < 6 ? 0 : alphaArray[Min(2, (GetNumFigure(num) - 2) / 3 - 1)];
	int alphaFont = FONT_GOLD_LARGE;//숫자에 따른 알파 폰트

	float alphaGapY;
	float dotGapY;
	int figureNum = GetNumFigure(num);

	long long int temp;

	int gap = 0;//줄여야 되는 자리수
	float gapWidth;
	long long gapNum = num;

	if (width == 0)
		return;

	switch (font) {
	default:
		alphaGapY = (float)(0 * _2X) * zoom;
		dotGapY = (float)(0 * _2X) * zoom;
		break;
	}

	if (GetGoldNumDx(num, sign, digit, comma, zoom) <= width || width == false) {
		DrawGoldNum(num, x, y, align, digit, sign, comma, zoom);
		return;
	}

	do {
		gapNum /= 10;
		gap++;//줄여야 되는 자리수
		gapWidth = GetGoldNumDx(gapNum, sign, digit, comma, zoom);
	} while (gapWidth > width);

	//3������ �ڸ��� ���� ���?���ڸ��� �ٿ��� �Ǵ� �� �����Ѵ�.

	if (gap % 3) {
		do {
			gap++;
			if (gapNum >= 10)
				gapNum /= 10;
			gapWidth = GetGoldNumDx(gapNum, sign, digit, comma, zoom);
		} while (gap % 3);
	}

	figureNum -= gap;

	alphaIdx = alphaArray[(gap - 3) / 3];
	gapWidth += GetGoldAlphaWidth(alphaIdx, font, zoom);

	if (figureNum == 0) {
		num2 = gapNum;
		gapNum = 0;

		gapWidth = GetGoldNumDx(num2, sign, digit, comma, zoom) + dotWidth + GetGoldNumDx(gapNum, false, digit, false, zoom) + GetGoldAlphaWidth(alphaIdx, font, zoom);
	}
	else if (figureNum == 1) {

		temp = num - gapNum * pow(10, GetNumFigure(num) - 1);//소수위 자리수들을 제거한 나머지 숫자를 구한다.
		num2 = temp / pow(10, GetNumFigure(num) - 2);

		gapWidth += dotWidth + GetGoldNumDx(num2, sign, digit, comma, zoom);
	}
	else
		num2 = 0;

	switch (align) {
	case LEFT:
		DrawGoldNum(gapNum, x, y, LEFT, digit, sign, comma, zoom);
		if (figureNum <= 1) {
			DrawGoldAlpha(x + GetGoldNumDx(gapNum, sign, 0, comma, zoom), y + alphaGapY, ALPHA_DOT, alphaFont, zoom, LEFT, false, false);
			DrawGoldNum(num2, x + GetGoldNumDx(gapNum, sign, 0, comma, zoom) + dotWidth, y, LEFT, digit, false, comma, zoom);
			DrawGoldAlpha(x + GetGoldNumDx(gapNum, sign, digit, comma, zoom) + dotWidth + GetGoldNumDx(num2, false, 0, comma, zoom), y + alphaGapY, alphaIdx, alphaFont, zoom, LEFT, false, false);
		}
		else
			DrawGoldAlpha(x + GetGoldNumDx(gapNum, sign, digit, comma, zoom), y + alphaGapY, alphaIdx, alphaFont, zoom, LEFT, false, false);
		break;
	case CENTER:
		DrawGoldNum(gapNum, x - gapWidth / 2, y, LEFT, digit, sign, comma, zoom);
		if (figureNum <= 1) {
			DrawGoldAlpha(x - gapWidth / 2 + GetGoldNumDx(gapNum, sign, 0, comma, zoom), y + alphaGapY, ALPHA_DOT, alphaFont, zoom, LEFT, false, false);
			DrawGoldNum(num2, x - gapWidth / 2 + GetGoldNumDx(gapNum, sign, 0, comma, zoom) + dotWidth, y, LEFT, digit, false, comma, zoom);
			DrawGoldAlpha(x - gapWidth / 2 + GetGoldNumDx(gapNum, sign, digit, comma, zoom) + dotWidth + GetGoldNumDx(num2, false, 0, comma, zoom), y + alphaGapY, alphaIdx, alphaFont, zoom, LEFT, false, false);
		}
		else
			DrawGoldAlpha(x - gapWidth / 2 + GetGoldNumDx(gapNum, sign, digit, comma, zoom), y + alphaGapY, alphaIdx, alphaFont, zoom, LEFT, false, false);
		break;
	case RIGHT:
		DrawGoldNum(gapNum, x - gapWidth, y, LEFT, digit, sign, comma, zoom);
		if (figureNum <= 1) {
			DrawGoldAlpha(x - gapWidth + GetGoldNumDx(gapNum, sign, 0, comma, zoom), y + alphaGapY, ALPHA_DOT, alphaFont, zoom, LEFT, false, false);
			DrawGoldNum(num2, x - gapWidth + GetGoldNumDx(gapNum, sign, 0, comma, zoom) + dotWidth, y, LEFT, digit, false, comma, zoom);
			DrawGoldAlpha(x - gapWidth + GetGoldNumDx(gapNum, sign, digit, comma, zoom) + dotWidth + GetGoldNumDx(num2, false, 0, comma, zoom), y + alphaGapY, alphaIdx, alphaFont, zoom, LEFT, false, false);
		}
		else
			DrawGoldAlpha(x - gapWidth + GetGoldNumDx(gapNum, sign, 0, comma, zoom), y + alphaGapY, alphaIdx, alphaFont, zoom, LEFT, false, false);
		break;
	}
}

float DrawBigNumTTF(long long int num, int x, int y, int font, int align, int digit, int sign, float width, bool comma, float zoom, bool fixed)
{

	int alphaArray[] = { TEXT_ALPHA_K, TEXT_ALPHA_M, TEXT_ALPHA_B, TEXT_ALPHA_T, TEXT_ALPHA_Q, TEXT_ALPHA_Z, TEXT_ALPHA_Y };
	int num1;//소수점 위 숫자(최대 3자리)
	int dot;//소수점 도트의 유무
	int num2;//소수점 아래 숫자(최대 2자리)
	int alpha;//알파자리수
	float num1Width;//num1의 숫자
	float dotWidth = (float)3 * _2X * zoom;// StringWidthTTF(".", zoom);//소수점 도트의 넓이
	float num2Width;//num2의 숫자
	//int alphaIdx = ALPHA_NUM_A + ((GetNumFigure(num) - 1) / 3) - 1;
	int alphaIdx = GetNumFigure(num) < 6 ? 0 : alphaArray[Min(2, (GetNumFigure(num) - 2) / 3 - 1)];
	int alphaFont = (font == NUM_FONT_SMALL ? FONT_SMALL : FONT_LARGE);//숫자에 따른 알파 폰트

	float alphaGapY;
	float dotGapY;
	int figureNum = GetNumFigure(num);

	long long int temp;

	int gap = 0;//줄여야 되는 자리수
	float gapWidth;
	long long gapNum = num;

	if (width == 0)
		return false;

	memset(tempStr, 0, sizeof(tempStr));
	memset(tempStr2, 0, sizeof(tempStr2));

	alphaGapY = (float)(0 * _2X) * zoom;
	dotGapY = (float)(0 * _2X) * zoom;

	if ((int)GetNumDx(num, sign, font, digit, comma, zoom, fixed) <= (int)width || width == false) {
		DrawNumTTF(num, x, y, font, align, digit, sign, comma, zoom, fixed);
		return true;
	}

	do {
		gapNum /= 10;
		gap++;//줄여야 되는 자리수
		gapWidth = GetNumDxTTF(gapNum, sign, font, digit, comma, zoom, fixed);
	} while (gapWidth > width);

	//3������ �ڸ��� ���� ���?���ڸ��� �ٿ��� �Ǵ� �� �����Ѵ�.

	if (gap % 3) {
		do {
			gap++;
			if (gapNum >= 10)
				gapNum /= 10;
			gapWidth = GetNumDxTTF(gapNum, sign, font, digit, comma, zoom, fixed);
		} while (gap % 3);
	}

	figureNum -= gap;

	alphaIdx = alphaArray[(gap - 3) / 3];
	gapWidth += StringWidthTTF(textId[alphaIdx], zoom);

	if (figureNum == 0) {
		num2 = gapNum;
		gapNum = 0;

		gapWidth = GetNumDxTTF(num2, sign, font, digit, comma, zoom, fixed) + dotWidth + GetNumDx(gapNum, false, font, digit, false, zoom, fixed) + GetAlphaWidth(alphaIdx, font, zoom);
	}
	else if (figureNum == 1) {

		temp = num - gapNum * pow(10, GetNumFigure(num) - 1);//소수위 자리수들을 제거한 나머지 숫자를 구한다.
		num2 = temp / pow(10, GetNumFigure(num) - 2);

		gapWidth += dotWidth + GetNumDxTTF(num2, sign, font, digit, comma, zoom, fixed);
	}
	else
		num2 = 0;

	switch (align) {
	case LEFT:
		if (figureNum <= 1) {
			//sprintf(tempStr, "%ld.%ld%s", gapNum, num2, textId[alphaIdx]);

			addCommasToNumber(gapNum, sign, tempStr2, sizeof(tempStr2));
			sprintf(tempStr, "%s.%d%s", tempStr2, num2, textId[alphaIdx]);

			gapWidth = DrawTextStrSystem(tempStr, x, y, zoom, LEFT, true);

		}
		else {
			//sprintf(tempStr, "%ld%s", gapNum, textId[alphaIdx]);
			addCommasToNumber(gapNum, sign, tempStr2, sizeof(tempStr2));
			sprintf(tempStr, "%s%s", tempStr2, textId[alphaIdx]);

			gapWidth = DrawTextStrSystem(tempStr, x, y, zoom, LEFT, true);
		}
		break;
	case CENTER:
		if (figureNum <= 1) {
			//sprintf(tempStr, "%ld.%ld%s", gapNum, num2, textId[alphaIdx]);
			addCommasToNumber(gapNum, sign, tempStr2, sizeof(tempStr2));
			sprintf(tempStr, "%s.%d%s", tempStr2, num2, textId[alphaIdx]);

			gapWidth = DrawTextStrSystem(tempStr, x, y, zoom, CENTER, true);
		}
		else {
			//sprintf(tempStr, "%ld%s", gapNum, textId[alphaIdx]);
			addCommasToNumber(gapNum, sign, tempStr2, sizeof(tempStr2));
			sprintf(tempStr, "%s%s", tempStr2, textId[alphaIdx]);

			gapWidth = DrawTextStrSystem(tempStr, x, y, zoom, CENTER, true);
		}
		break;
	case RIGHT:
		if (figureNum <= 1) {
			//sprintf(tempStr, "%ld.%ld%s", gapNum, num2, textId[alphaIdx]);
			addCommasToNumber(gapNum, sign, tempStr2, sizeof(tempStr2));
			sprintf(tempStr, "%s.%d%s", tempStr2, num2, textId[alphaIdx]);

			gapWidth = DrawTextStrSystem(tempStr, x, y, zoom, RIGHT, true);
		}
		else {
			//sprintf(tempStr, "%ld%s", gapNum, textId[alphaIdx]);
			addCommasToNumber(gapNum, sign, tempStr2, sizeof(tempStr2));
			sprintf(tempStr, "%s%s", tempStr2, textId[alphaIdx]);

			gapWidth = DrawTextStrSystem(tempStr, x, y, zoom, RIGHT, true);
		}
		break;
	}

	return gapWidth;
}

void DrawBigNum(long long int num, int x, int y, int font, int align, int digit, int sign, float width, bool comma, float zoom, bool fixed)
{
	int alphaArray[] = { ALPHA_NUM_K, ALPHA_NUM_M, ALPHA_NUM_B, ALPHA_NUM_T, ALPHA_NUM_Q, ALPHA_NUM_Z, ALPHA_NUM_Y };
	int num1;//소수점 위 숫자(최대 3자리)
	int dot;//소수점 도트의 유무
	int num2;//소수점 아래 숫자(최대 2자리)
	int alpha;//알파자리수
	float num1Width;//num1의 숫자
	float dotWidth = (float)(3 * _2X) * zoom;//소수점 도트의 넓이
	float num2Width;//num2의 숫자
	//int alphaIdx = ALPHA_NUM_A + ((GetNumFigure(num) - 1) / 3) - 1;
	int alphaIdx = GetNumFigure(num) < 6 ? 0 : alphaArray[Min(2, (GetNumFigure(num) - 2) / 3 - 1)];
	int alphaFont = (font == NUM_FONT_SMALL ? FONT_SMALL : FONT_LARGE);//숫자에 따른 알파 폰트

	float alphaGapY;
	float dotGapY;
	int figureNum = GetNumFigure(num);

	long long int temp;

	int gap = 0;//줄여야 되는 자리수
	float gapWidth;
	long long gapNum = num;

	if (width == 0)
		return;

	switch (font) {
	case NUM_FONT_SMALL:
		alphaGapY = (float)(0 * _2X) * zoom;
		dotGapY = (float)(0 * _2X) * zoom;
		break;
	case NUM_FONT_NORMAL:
		alphaGapY = (float)(-1 * _2X) * zoom;
		dotGapY = (float)(0 * _2X) * zoom;
		//dotGapY = -5 * _2X;
		break;
	default://NUM_FONT_LARGE
		alphaGapY = (float)(-6 * _2X) * zoom;
		dotGapY = (float)(0 * _2X) * zoom;
		//dotGapY = -11 * _2X;
		break;
	}

	if ((int)GetNumDx(num, sign, font, digit, comma, zoom, fixed) <= (int)width || width == false) {
		DrawImageNum(num, x, y, font, align, digit, sign, comma, zoom, fixed);
		return;
	}

	do {
		gapNum /= 10;
		gap++;//줄여야 되는 자리수
		gapWidth = GetNumDx(gapNum, sign, font, digit, comma, zoom, fixed);
	} while (gapWidth > width);

	//3������ �ڸ��� ���� ���?���ڸ��� �ٿ��� �Ǵ� �� �����Ѵ�.

	if (gap % 3) {
		do {
			gap++;
			if (gapNum >= 10)
				gapNum /= 10;
			gapWidth = GetNumDx(gapNum, sign, font, digit, comma, zoom, fixed);
		} while (gap % 3);
	}

	figureNum -= gap;

	alphaIdx = alphaArray[(gap - 3) / 3];
	gapWidth += GetAlphaWidth(alphaIdx, font, zoom);

	if (figureNum == 0) {
		num2 = gapNum;
		gapNum = 0;

		gapWidth = GetNumDx(num2, sign, font, digit, comma, zoom, fixed) + dotWidth + GetNumDx(gapNum, false, font, digit, false, zoom, fixed) + GetAlphaWidth(alphaIdx, font, zoom);
	}
	else if (figureNum == 1) {

		temp = num - gapNum * pow(10, GetNumFigure(num) - 1);//소수위 자리수들을 제거한 나머지 숫자를 구한다.
		num2 = temp / pow(10, GetNumFigure(num) - 2);

		gapWidth += dotWidth + GetNumDx(num2, sign, font, digit, comma, zoom, fixed);
	}
	else
		num2 = 0;

	switch (align) {
	case LEFT:
		DrawImageNum(gapNum, x, y, font, LEFT, digit, sign, comma, zoom, fixed);
		if (figureNum <= 1) {
			DrawAlpha(x + GetNumDx(gapNum, sign, font, 0, comma, zoom, fixed), y + alphaGapY, ALPHA_DOT, alphaFont, zoom, false);
			DrawImageNum(num2, x + GetNumDx(gapNum, sign, font, 0, comma, zoom, fixed) + dotWidth, y, font, LEFT, digit, false, comma, zoom, fixed);
			DrawAlpha(x + GetNumDx(gapNum, sign, font, digit, comma, zoom, fixed) + dotWidth + GetNumDx(num2, false, font, 0, comma, zoom, fixed), y + alphaGapY, alphaIdx, alphaFont, zoom, false);
		}
		else
			DrawAlpha(x + GetNumDx(gapNum, sign, font, digit, comma, zoom, fixed), y + alphaGapY, alphaIdx, alphaFont, zoom, false);
		break;
	case CENTER:
		DrawImageNum(gapNum, x - gapWidth / 2, y, font, LEFT, digit, sign, comma, zoom, fixed);
		if (figureNum <= 1) {
			DrawAlpha(x - gapWidth / 2 + GetNumDx(gapNum, sign, font, 0, comma, zoom, fixed), y + alphaGapY, ALPHA_DOT, alphaFont, zoom, false);
			DrawImageNum(num2, x - gapWidth / 2 + GetNumDx(gapNum, sign, font, 0, comma, zoom, fixed) + dotWidth, y, font, LEFT, digit, false, comma, zoom, fixed);
			DrawAlpha(x - gapWidth / 2 + GetNumDx(gapNum, sign, font, digit, comma, zoom, fixed) + dotWidth + GetNumDx(num2, false, font, 0, comma, zoom, fixed), y + alphaGapY, alphaIdx, alphaFont, zoom, false);
		}
		else
			DrawAlpha(x - gapWidth / 2 + GetNumDx(gapNum, sign, font, digit, comma, zoom, fixed), y + alphaGapY, alphaIdx, alphaFont, zoom, false);
		break;
	case RIGHT:
		DrawImageNum(gapNum, x - gapWidth, y, font, LEFT, digit, sign, comma, zoom, fixed);
		if (figureNum <= 1) {
			DrawAlpha(x - gapWidth + GetNumDx(gapNum, sign, font, 0, comma, zoom, fixed), y + alphaGapY, ALPHA_DOT, alphaFont, zoom, false);
			DrawImageNum(num2, x - gapWidth + GetNumDx(gapNum, sign, font, 0, comma, zoom, fixed) + dotWidth, y, font, LEFT, digit, false, comma, zoom, fixed);
			DrawAlpha(x - gapWidth + GetNumDx(gapNum, sign, font, digit, comma, zoom, fixed) + dotWidth + GetNumDx(num2, false, font, 0, comma, zoom, fixed), y + alphaGapY, alphaIdx, alphaFont, zoom, false);
		}
		else
			DrawAlpha(x - gapWidth + GetNumDx(gapNum, sign, font, 0, comma, zoom, fixed), y + alphaGapY, alphaIdx, alphaFont, zoom, false);
		break;
	}
}

void DrawNum2AutoSpaceing(long long int num, int x, int y, int align, int digit, int sign, float width, bool comma, float zoom, bool fixed, bool bold)
{
	float originZoom = zoom;
	if ((int)GetNumDx2(num, sign, digit, comma, zoom, fixed) > (int)width) {
		do {
			zoom -= originZoom * 0.1f;
		} while ((int)GetNumDx2(num, sign, digit, comma, zoom, fixed) > (int)width);
	}

	if (bold == true)
		DrawBigNum2Bold(num, x, y - (float)80 * (originZoom - zoom) / 2, align, digit, sign, width, comma, zoom, fixed);
	else
		DrawBigNum2(num, x, y - (float)80 * (originZoom - zoom) / 2, align, digit, sign, width, comma, zoom, fixed);


}

void DrawBigNum2Bold(long long int num, int x, int y, int align, int digit, int sign, float width, bool comma, float zoom, bool fixed)
{
	int i;

	SetColor(COLOR_BROWN);
	for (i = 0; i < 4; i++) {
		DrawBigNum2(num, x + (float)solidPosition[2 * i + 0] * 2 * _2X * zoom, y + (float)solidPosition[2 * i + 1] * 2 * _2X * zoom, align, digit, sign, width, comma, zoom, fixed);
	}

	SetColor(COLOR_WHITE);
	DrawBigNum2(num, x, y, align, digit, sign, width, comma, zoom, fixed);
	SetColor(false);
}

void DrawBigNum2(long long int num, int x, int y, int align, int digit, int sign, float width, bool comma, float zoom, bool fixed)
{
	int alphaArray[] = { ALPHA_NUM_K, ALPHA_NUM_M, ALPHA_NUM_B, ALPHA_NUM_T, ALPHA_NUM_Q, ALPHA_NUM_Z, ALPHA_NUM_Y };
	int num1;//소수점 위 숫자(최대 3자리)
	int dot;//소수점 도트의 유무
	int num2;//소수점 아래 숫자(최대 2자리)
	int alpha;//알파자리수
	float num1Width;//num1의 숫자
	float dotWidth = (float)(22) * zoom;//소수점 도트의 넓이
	float num2Width;//num2의 숫자
	//int alphaIdx = ALPHA_NUM_A + ((GetNumFigure(num) - 1) / 3) - 1;
	int alphaIdx = GetNumFigure(num) < 6 ? 0 : alphaArray[Min(2, (GetNumFigure(num) - 2) / 3 - 1)];

	float alphaGapY;
	float dotGapY;
	int figureNum = GetNumFigure(num);

	long long int temp;

	int gap = 0;//줄여야 되는 자리수
	float gapWidth;
	long long gapNum = num;

	if (width == 0)
		return;

	alphaGapY = (float)(0 * _2X) * zoom;
	dotGapY = (float)(-60 * _2X) * zoom;

	if ((int)GetNumDx2(num, sign, digit, comma, zoom, fixed) <= (int)width || width == false) {
		DrawNum2(num, x, y, align, digit, sign, comma, zoom, fixed);
		return;
	}

	do {
		gapNum /= 10;
		gap++;//줄여야 되는 자리수
		gapWidth = GetNumDx2(gapNum, sign, digit, comma, zoom, fixed);
	} while (gapWidth > width);

	//3������ �ڸ��� ���� ���?���ڸ��� �ٿ��� �Ǵ� �� �����Ѵ�.

	if (gap % 3) {
		do {
			gap++;
			if (gapNum >= 10)
				gapNum /= 10;
			gapWidth = GetNumDx2(gapNum, sign, digit, comma, zoom, fixed);
		} while (gap % 3);
	}

	figureNum -= gap;

	alphaIdx = alphaArray[(gap - 3) / 3];
	gapWidth += GetAlphaWidth2(alphaIdx, zoom);

	if (figureNum == 0) {
		num2 = gapNum;
		gapNum = 0;

		gapWidth = GetNumDx2(num2, sign, digit, comma, zoom, fixed) + dotWidth + GetNumDx2(gapNum, false, digit, false, zoom, fixed) + GetAlphaWidth2(alphaIdx, zoom);
	}
	else if (figureNum == 1) {

		temp = num - gapNum * pow(10, GetNumFigure(num) - 1);//소수위 자리수들을 제거한 나머지 숫자를 구한다.
		num2 = temp / pow(10, GetNumFigure(num) - 2);

		gapWidth += dotWidth + GetNumDx2(num2, sign, digit, comma, zoom, fixed);
	}
	else
		num2 = 0;

	switch (align) {
	case LEFT:
		DrawNum2(gapNum, x, y, LEFT, digit, sign, comma, zoom, fixed);
		if (figureNum <= 1) {
			DrawAlpha2(x + GetNumDx2(gapNum, sign, 0, comma, zoom, fixed) + (float)3 * _2X * zoom, y, ALPHA_DOT, zoom, false);
			DrawNum2(num2, x + GetNumDx2(gapNum, sign, 0, comma, zoom, fixed) + (float)3 * _2X * zoom + dotWidth, y, LEFT, digit, false, comma, zoom, fixed);
			DrawAlpha2(x + GetNumDx2(gapNum, sign, digit, comma, zoom, fixed) + (float)3 * _2X * zoom + dotWidth + GetNumDx2(num2, false, 0, comma, zoom, fixed), y + alphaGapY, alphaIdx, zoom, false);
		}
		else
			DrawAlpha2(x + GetNumDx2(gapNum, sign, digit, comma, zoom, fixed), y + alphaGapY, alphaIdx, zoom, false);
		break;
	case CENTER:
		DrawNum2(gapNum, x - gapWidth / 2, y, LEFT, digit, sign, comma, zoom, fixed);
		if (figureNum <= 1) {
			DrawAlpha2(x - gapWidth / 2 + GetNumDx2(gapNum, sign, 0, comma, zoom, fixed) + (float)3 * _2X * zoom, y, ALPHA_DOT, zoom, false);
			DrawNum2(num2, x - gapWidth / 2 + GetNumDx2(gapNum, sign, 0, comma, zoom, fixed) + (float)3 * _2X * zoom + dotWidth, y, LEFT, digit, false, comma, zoom, fixed);
			DrawAlpha2(x - gapWidth / 2 + GetNumDx2(gapNum, sign, digit, comma, zoom, fixed) + (float)3 * _2X * zoom + dotWidth + GetNumDx2(num2, false, 0, comma, zoom, fixed), y + alphaGapY, alphaIdx, zoom, false);
		}
		else
			DrawAlpha2(x - gapWidth / 2 + GetNumDx2(gapNum, sign, digit, comma, zoom, fixed), y + alphaGapY, alphaIdx, zoom, false);
		break;
	case RIGHT:
		DrawNum2(gapNum, x - gapWidth, y, LEFT, digit, sign, comma, zoom, fixed);
		if (figureNum <= 1) {
			DrawAlpha2(x - gapWidth + GetNumDx2(gapNum, sign, 0, comma, zoom, fixed) + (float)3 * _2X * zoom, y, ALPHA_DOT, zoom, false);
			DrawNum2(num2, x - gapWidth + GetNumDx2(gapNum, sign, 0, comma, zoom, fixed) + (float)3 * _2X * zoom + dotWidth, y, LEFT, digit, false, comma, zoom, fixed);
			DrawAlpha2(x - gapWidth + GetNumDx2(gapNum, sign, digit, comma, zoom, fixed) + (float)3 * _2X * zoom + dotWidth + GetNumDx2(num2, false, 0, comma, zoom, fixed), y + alphaGapY, alphaIdx, zoom, false);
		}
		else
			DrawAlpha2(x - gapWidth + GetNumDx2(gapNum, sign, 0, comma, zoom, fixed), y + alphaGapY, alphaIdx, zoom, false);
		break;
	}
}

void DrawScroll(int x, int y, int h, int type)
{
	MemRect(x, y, 4 * _2X, h, 0x999999);

	if (scT[type] <= 1)
		return;

	int barH = h / scT[type];

	if (barH < 16 * _2X)
		barH = 16 * _2X;

	if (barH > h)
		barH = h;

	int moveRange = h - barH;

	int barY = y - moveRange * scY[type] / (scT[type] - 1);

	MemRect(x, barY, 4 * _2X, barH, 0xFF9900);
}

void DrawStarNum(int icon, int star, int x, int y, float zoom)
{
    if(zoom<=0)return;
    if(icon!=ICON_STAR){
        DrawIcon(icon,x,y,zoom,COLOR_BROWN,false,false,true);
        DrawNum2AutoSpaceing(star,x+ITEMICONSIZE*.5f*zoom,y-16*_2X*NUM2ZOOM*zoom,CENTER,false,false,ITEMICONSIZE*zoom,false,zoom*NUM2ZOOM,false,true);
        return;
    }
    const float original=ITEMICONSIZE*zoom;
    const float size=original*(icon==ICON_STAR?1.6f:1.f);
    // Retain the caller's badge centre while enlarging the star around it.
    const float cx=x+original*.5f,cy=y-original*.5f;
    DrawIcon(icon,(int)(cx-size*.5f),(int)(cy+size*.5f),size/ITEMICONSIZE,COLOR_BROWN,false,false,true);
    if(!sprite[NUM2_IMG])LoadImg(NUM2_IMG);
    long long digits=star<0?-(long long)star:star;
    float glyphHeight=1;
    do{glyphHeight=Max(glyphHeight,(float)num2Off[(digits%10)*6+1]);digits/=10;}while(digits);
    // Measure the actual number glyphs instead of using the old fixed baseline.
    // Fit inside the star's central body, leaving its points and border visible.
    const float numberZoom=Min(size*.40f/glyphHeight,size*.43f/Max(1.f,GetNumDx2(star,false,0,false,1.f,false)));
    const float numberCy=cy-(icon==ICON_STAR?size*.025f:0.f);
    DrawNum2(star,(int)cx,(int)(numberCy+glyphHeight*numberZoom*.5f),CENTER,0,false,false,numberZoom,false);
}

//size�� ����, �̵��? ����
//cnt�� ������ ������ �׸��°� ���� 0�̸� �׸��� �ϵ� ���� �κ��� ����.
//max�� cnt�� ������ �� ���?�׸��°Ű� max�� ũ�� �������� �����Ѵ�.

void DrawStar(int icon, int x, int y, int cnt, int curMax, int max, int align, bool bigStar, float zoom)
{
	int i;
	float width;
	int drawCnt = max;
	int baseColorBack = baseColor;
	int STARGAP = 12 * _2X;

	if (drawCnt <= 5 || bigStar == false) {
		width = (float)(STARGAP * (drawCnt - 1) + ITEMICONSIZE) * zoom;
		y += (float)(4 * _2X) * zoom;
	}
	//��պ�?
	else {
		zoom = zoom * 1.8f;
		width = (float)(16 * _2X * 1) * zoom;
		y += (float)(4 * _2X) * zoom;
	}

	switch (align) {
	case LEFT:
		break;
	case RIGHT:
		x -= width;
		break;
	case CENTER:
		x -= width / 2;
		break;
	}

	if (drawCnt <= 5 || bigStar == false) {
		for (i = 0; i < drawCnt; i++) {

			if (i >= curMax) {
				SetColor(COLOR_BLACK);
				DrawIcon(icon, x + (float)(i * STARGAP) * zoom, y, 1.1f * zoom, false, false, false, true);
				SetColor(false);
				grayScale = 32;
				DrawIcon(icon, x + (float)(i * STARGAP + 2) * zoom, y - (float)(1) * zoom, zoom * 1.0f, false, false, false, true);
				grayScale = false;

				//SetColor(COLOR_BLACK);
				//SetColor(false);

			}
			else if (i >= cnt) {
				SetColor(COLOR_BLACK);
				DrawIcon(icon, x + (float)(i * STARGAP) * zoom, y, 1.1f * zoom, false, false, false, true);

				SetColor(false);
				DrawIcon(icon, x + (float)(i * STARGAP + 2) * zoom, y - (float)(1) * zoom, zoom * 1.0f, false, false, false, true);
				SetColor(false);
			}
			//else

		}

		for (i = 0; i < drawCnt; i++) {

			if (i >= curMax) {
			}
			else if (i >= cnt) {
				/*
				SetColor(COLOR_BLACK);
				DrawIcon(icon, x + (float)(i * STARGAP) * zoom, y, 1.1f * zoom, false, false, false);

				SetColor(COLOR_RED);
				DrawIcon(icon, x + (float)(i * STARGAP + 2) * zoom, y - (float)(1) * zoom, zoom * 1.0f, false, false, false);
				SetColor(false);
				*/
			}
			else {
				//SetColor(itemColor[cnt]);
				DrawIcon(icon, x + (float)(i * STARGAP - 1 * _2X) * zoom, y + (float)1 * _2X * zoom, 1.1f * zoom, COLOR_BROWN, false, false, true);
				//SetColor(false);
			}
		}
	}
	else {
		DrawStarNum(icon, drawCnt, x, y, zoom);
	}

	SetColor(baseColorBack);
}


void DrawHeartButton(int cnt,int x,int y,float zoom,bool ani,bool betFrame){
 char number[32];std::snprintf(number,sizeof(number),"%d",cnt);
 UiAction::Button ui;ui.content=UiAction::IconText;ui.primary.image=ICON_HEART;ui.text=number;
 DrawUiActionButton(xOffset+x,y,(int)(104*zoom),(int)(52*zoom),ui);
}

void JoyStickDraw(int cnt, int x, int y, float joyDx, float joyDy, float joyPower, float zoom, bool ani, bool betFrame, int downFrame)
{
	int baseW = 108;
	int baseH = 93;

	int knobW = 65;
	int knobH = 66;

	int ringW = 82;
	int ringH = 48;

	float knobX = x + joyDx;
	float knobY = y + joyDy + (float)16 * zoom;

	// 1. 노란 베이스
	DrawImageScale(
		baseW, baseH,
		0, 140,
		x - baseW * zoom / 2,
		y + baseH * zoom / 2,
		false, false, false, false, false,
		zoom, zoom,
		sprite[PLAYBUTTON_IMG],
		PLAYBUTTON_IMG);

	// 2. 회색 가이드 링
	DrawImageScale(
		ringW, ringH,
		109, 208,
		x - ringW * zoom / 2,
		y + ringH * zoom / 2,
		false, false, false, false, false,
		zoom, zoom,
		sprite[PLAYBUTTON_IMG],
		PLAYBUTTON_IMG);
	// 4. 노란 손잡이
	DrawImageScale(
		knobW, knobH,
		109, 141,
		knobX - knobW * zoom / 2,
		knobY + knobH * zoom / 2,
		false, false, false, false, false,
		zoom, zoom,
		sprite[PLAYBUTTON_IMG],
		PLAYBUTTON_IMG);
}

void DrawJumpButton(int cnt,int x,int y,float zoom,bool ani,bool betFrame,int downFrame){
 UiAction::Button ui;ui.text=u8"\uC810\uD504";ui.fill=RaisedButton::Blue;ui.pressed=downFrame>0;
 DrawUiActionButton(x,y,(int)(77*zoom),(int)(55*zoom),ui);
}
void DrawAttackButton(int cnt,int x,int y,float zoom,bool ani,bool betFrame,int downFrame){
 UiAction::Button ui;ui.content=UiAction::IconText;ui.primary.image=GetItemIcon(ao[PLAYER].equip[EQUIP_WEAPON].type,ao[PLAYER].equip[EQUIP_WEAPON].detail,ao[PLAYER].equip[EQUIP_WEAPON].grade);
 ui.fill=RaisedButton::Green;ui.pressed=downFrame>0;
 DrawUiActionButton(x,y,(int)(77*zoom),(int)(55*zoom),ui);
}

int GetMaxShield(void)
{
	return MAXSHIELD;
	//return Min(MAXSHIELD, MINSHIELD + (robin.stage * TOTALROOM + robin.room) / 10);
}

//하트 상한. 레벨 하나에 HEART_MAX_PER_LEVEL 씩 는다.
//
//열 레벨마다 한 계단씩 밟았었다.
//
//    50 + ((robin.lv + 1) / 10) * 10
//
//레벨이 오르는 길이 아예 없던 동안에는 어느 쪽이든 같았다. 이제 적을 잡으면
//오르므로, 계단이면 아홉 번은 올려도 아무 일이 없고 열 번째만 뛴다. 올린
//보람이 열 번에 한 번만 오는 셈이다.
//
//하트 패스가 켜져 있으면 더 준다. 상한이 늘면 자리를 비우러 자주 들어올
//필요가 줄고 한 번에 오래 놀 수 있다. 그것이 그 상품이 파는 것이다.
//에너지 상한. 기본 35에 성 단계(0~9)마다 5씩 는다.
int GetInitHeart(void)
{
	int init = HEART_MAX_BASE + Max(0, Min((int)robin.castle, 9)) * HEART_MAX_PER_CASTLE + AccountLevel::energyBonus(robin.lv)
        + CastleRoomGrowth::CapacityBonus(CastleEffectiveRoomBonus(robin.castleProgress,robin.castle,CastleRoomGrowth::EnergyCapacity));

	if (IapHeartPass())
		init += HEARTPASS_MAXBONUS;

#ifdef GAMEDEBUG
	//시험용. 상한만 올린다 - 회복 시계는 상한 밑에서만 도므로, 양을
	//직접 꽂으면 차는 것을 못 본다(BalanceConfig 의 HEART_TEST_MAX).
	init = Max(init, HEART_TEST_MAX);
#endif

	return Min(199,init);
}

//시간이 지날 때 차오르는 양. 10분마다 1개(HEART_REGEN_BASE)씩 회복된다.
int GetHeartAmount(void)
{
	int amount = HEART_REGEN_BASE;

	if (IapHeartPass())
		amount *= HEARTPASS_REGENMUL;

	return amount;
}

float DrawGoldAmount(long long amount,int x,int top,int maxWidth,int align,float scale){
 amount=Max(0LL,amount);scale=Min(1.0f,Max(.05f,scale));
 const bool compact=maxWidth>0 && GetGoldNumDx(amount,0,0,true,.6f*scale)+ITEMICONSIZE*.55f*scale+4*_2X*scale>maxWidth;
 const auto parts=GoldAmountFormat::Split(amount,compact);
 static const int units[]={ALPHA_NUM_K,ALPHA_NUM_M,ALPHA_NUM_B,ALPHA_NUM_T,ALPHA_NUM_Q,ALPHA_NUM_Z};
 float icon=0,num=0,gap=0,digits=0,total=0;
 for(int fit=0;fit<24;++fit){
  icon=ITEMICONSIZE*.55f*scale;num=.6f*scale;gap=4*_2X*scale;
  digits=GetGoldNumDx(parts.whole,0,0,parts.unit<0,num);
  if(parts.unit>=0){
   if(parts.tenth)digits+=Max(4.0f,8*num)+GetGoldNumDx(parts.tenth,0,0,false,num);
   digits+=GetGoldAlphaWidth(units[parts.unit],FONT_GOLD_LARGE,num);
  }
  total=icon+gap+digits;
  if(maxWidth<=0||total<=maxWidth)break;
  scale*=.9f;
 }
 const int left=(int)(x-(align==CENTER?total/2:align==RIGHT?total:0));
 const int savedColor=baseColor,savedGray=grayScale;
 SetColor(0);grayScale=0;
 DrawIcon(ICON_GOLD,left,top,.55f*scale,false,true,true,true);
 float nx=left+icon+gap;
 DrawGoldNum(parts.whole,(int)nx,top,LEFT,0,0,parts.unit<0,num);
 nx+=GetGoldNumDx(parts.whole,0,0,parts.unit<0,num);
 if(parts.unit>=0){
  if(parts.tenth){
   const int dot=Max(2,(int)(6*num)),dy=top-(int)(goldNumData[10]*num)+dot;
   MemRect((int)nx,dy+1,dot+2,dot+2,0x60351C);MemRect((int)nx+1,dy,dot,dot,0xFFD965);
   nx+=Max(4.0f,8*num);
   DrawGoldNum(parts.tenth,(int)nx,top,LEFT,0,0,false,num);nx+=GetGoldNumDx(parts.tenth,0,0,false,num);
  }
  DrawGoldAlpha((int)nx,top,units[parts.unit],FONT_GOLD_LARGE,num,LEFT,false,false);
 }
 grayScale=savedGray;SetColor(savedColor);
 return total;
}
void DrawBuyButton(int x, int y, int w, int h, int fra, int frameColor, long long amount, int currency, float zoom, bool ani, int sign, float discount)
{
 char caption[96];const long long finalAmount=amount-(long long)(amount*discount/100);
 if(amount==0)DrawUiButton(x,y,w,h,TEXTPTR(TEXT_FREE),0);
 else{
  if(discount>0)snprintf(caption,sizeof(caption),"%lld\n%lld (-%.0f%%)",amount,finalAmount,discount);
  else snprintf(caption,sizeof(caption),"%lld",finalAmount);
  DrawUiButtonIcon(x,y,w,h,currencyIcon[currency],caption,0);
 }
}

void DrawTextButton(int x, int y, int w, int h, int fra, int gray, float zoom, bool ani, int textIdx)
{
 DrawUiButton(x,y,w,h,textIdx>0?TEXTPTR(textIdx):"",0,false,gray<32);
}

void DrawMaxButton(int x, int y, int w, int h, int alphaIdx, float zoom)
{
 DrawUiButton(x,y,w,h,"MAX",0,false,false);
}


//버튼 안쪽 여백. 글자가 테두리에 닿으면 눌린 것처럼 보인다.
void DrawTouchLargeButton(int x, int y, int w, int h, const char* text, int func, int color, float zoom)
{
 UiButtonStyle style;style.fill=color==FRAME_GREEN?0x14633F:0x17444A;
 DrawUiButton(x,y,(int)(w*zoom),(int)(h*zoom),text,func,false,true,style);
}

//======================================================================
// 글자가 꽉 차는 네모 버튼
//
//버튼과 글자를 따로 그리면 가운데가 안 맞고 크기도 제각각이 된다. 실제로
//소스 곳곳에서 MemRect + MemRectFrame + CenterTextStrSolid 를 손으로 맞춰
//두었는데, 자리마다 배율을 눈대중으로 박아 글자가 작거나 치우쳐 있었다.
//
//하나로 모은다. 글자 크기는 버튼 안에 맞춰 스스로 정한다 - 길면 줄이고
//짧으면 키워, 어느 버튼이든 같은 비율로 찬다. 터치영역도 여기서 잡는다.
//
//DrawTouchLargeButton 과 역할이 갈린다. 그쪽은 192x62 짜리 그림 버튼이고
//이것은 아무 크기나 되는 네모 칩이다 - 탭, 토글, 디버그 버튼이 여기 든다.
//======================================================================

#include "RetroUiSkin.inc"
#include "MenuRenewalSkin.inc" // Warm teal and brass menu primitives, with clipped mobile-safe pooled panels.
void DrawPixelPanel(int x,int y,int w,int h,int fill,int edge)
{
 if(AdaptiveUi::centeredMenu()&&!AdaptiveUi::inWorld()&&x==0&&w==DX){x=AdaptiveUi::menuLeft();w=AdaptiveUi::menuWidth();}
 (void)fill;(void)edge;DrawUiRetroSurface(x,y,w,h,false,true);
}

bool DrawSd3dPanel(int x,int y,int w,int h,int style)
{
 DrawUiRetroSurface(x,y,w,h,style==2,true);return true;
}

#include "CurrencyArtwork.inc"
#include "UiButtonControls.inc"
#include "RailDayRuntime.inc"

void DrawAlarmMark(int x, int y, int count, float zoom)
{
	DrawFrame(x, y, (float)(16 * _2X) * zoom, (float)(20 * _2X) * zoom, FRAME_RED);
	if (count > 99)
		DrawImageNum(99, x, y - (float)(6 * _2X) * zoom, NUM_FONT_SMALL, LEFT, 2, PLUS, false, zoom, true);
	else
		DrawImageNum(count, x + (float)(4 * _2X) * zoom, y - (float)(6 * _2X) * zoom, NUM_FONT_SMALL, LEFT, 2, false, false, zoom, true);

}

//화폐같은것을 더할 때는 이 마크고
void DrawPlusMark(int x, int y, float zoom)
{
	DrawImage(64, 64, 521, 640, x, y, false, false, false, false, false, zoom, sprite[UI_NEW_IMG], UI_NEW_IMG);
}

void DrawXMark(int x, int y, float zoom)
{
	DrawImage(64, 62, 389, 639, x, y, false, false, false, false, false, zoom, sprite[UI_NEW_IMG], UI_NEW_IMG);
}

// Item Showing
void DrawIcon(int idx, int x, int y, float zoom, int solid, bool ani, bool shadow, float thickness)
{
	if(idx==ICON_GOLD||idx==ITEM_PREMIUM_DIAMOND_ICON){
		const auto resource=idx==ICON_GOLD?UiAction::GoldResource:UiAction::GemResource;
		const int old=baseColor,n=(int)(ITEMICONSIZE*zoom);
		if(shadow){ShadowImage(24*_2X,16*_2X,1*_2X,1*_2X,x+(ITEMICONSIZE/2-12*_2X)*zoom,y+(-ITEMICONSIZE+10*_2X)*zoom,SHADOW_IMG,zoom);SetColor(old);}
		if(solid){SetColor(ani?itemColor[frame/2%6]:solid);for(int i=0;i<4;++i)
			DrawUiCurrencyArtwork(resource,x+(int)(solidPosition[i*2]*thickness*zoom),y+(int)(solidPosition[i*2+1]*thickness*zoom),n);SetColor(old);}
		DrawUiCurrencyArtwork(resource,x,y,n);return;
	}
	if(NativeGearIcons::IsGlove(idx)){
		const int type=ITEM_GUNTLET+NativeGearIcons::Hero(idx),detail=NativeGearIcons::Tier(idx);
		if(shadow)ShadowImage(24*_2X,16*_2X,1*_2X,1*_2X,x+(ITEMICONSIZE/2-12*_2X)*zoom,y+(-ITEMICONSIZE+10*_2X)*zoom,SHADOW_IMG,zoom);
		const int color=baseColor;
		if(solid){
			SetColor(ani?itemColor[frame/2%6]:solid);
			for(int i=0;i<4;++i)DrawItemSeriesInBox(idx,x+solidPosition[i*2]*thickness*zoom,y+solidPosition[i*2+1]*thickness*zoom,ITEMICONSIZE*zoom,ITEMICONSIZE*zoom,m_lgrpAlpha);
			SetColor(color);
		}
		DrawItemSeriesInBox(idx,x,y,ITEMICONSIZE*zoom,ITEMICONSIZE*zoom,m_lgrpAlpha);
		return;
	}
	int i;
	int beforeColor = baseColor;
	int enemyIdx = idx - ICON_SUMMON;
	int dMotion;
	OBJECT* pObj;

	// Extended i7 weapon atlas. The legacy icon encoding can address only
	// 64 cells per texture, while Diana and Maxx now need 70 distinct cells.
	if ((idx & 0xFF80) == 0x8000) {
		int local = idx & 0x7F;
		int sx = 1 + (local & 0x07) * 33;
		int sy = 398 + (local >> 3) * 33;
		if (shadow)
			ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X,
				x + (float)(ITEMICONSIZE / 2 - 12 * _2X) * zoom,
				y + (float)(-ITEMICONSIZE + 10 * _2X) * zoom, SHADOW_IMG, zoom);
		if (solid) {
			SetColor(ani ? itemColor[frame / 2 % 6] : solid);
			for (i = 0; i < 4; i++)
				DrawImage(32, 32, sx, sy,
					x + (float)solidPosition[2 * i + 0] * thickness * zoom,
					y + (float)solidPosition[2 * i + 1] * thickness * zoom,
					false, false, false, false, false, zoom,
					sprite[ITEM_IMG + 7], ITEM_IMG + 7);
			SetColor(beforeColor);
		}
		DrawImage(32, 32, sx, sy, x, y, false, false, false, false, false,
			zoom, sprite[ITEM_IMG + 7], ITEM_IMG + 7);
		return;
	}

	if (idx >= ICON_BOX) {
		DrawBox(idx - ICON_BOX, x + (float)ITEMICONSIZE * zoom / 2, y - (float)ITEMICONSIZE * zoom / 2, LEFT, false, solid, false, false, true, zoom);
	}
	else if (idx >= ICON_SUMMON && idx < ICON_WEAPON) {
		enemyIdx = idx - ICON_SUMMON;

		SetSectionClip(x + (float)ITEMICONSIZE * zoom / 2 - (float)(ITEMICONSIZE + 6 * _2X) * zoom / 2, y + (float)8 * _2X * zoom, (float)(ITEMICONSIZE + 6 * _2X) * zoom, (float)(REWARDCARDSIZE_Y - 2 * _2X) * zoom, false);

		DrawCmfDetail(enemyData[enemyIdx * ENEMYDATASIZE + ENEMYDATA_CMF],
			enemyBigIconPos[3 * enemyIdx + 0],
			x + (float)ITEMICONSIZE * zoom / 2
				+ (float)enemyBigIconPos[3 * enemyIdx + 1] * zoom,
			y + (float)(-ITEMICONSIZE + enemyBigIconPos[3 * enemyIdx + 2]
				+ 4 * _2X) * zoom,
			RIGHT, zoom * ENEMYICONZOOM * enemyIconZoom[enemyIdx], false, false);

		UnSectionClip(false);
	}
	else if (idx >= ICON_DEBUF && idx < ICON_DEBUF + 1000) {
		pObj = &ao[ao[PLAYER].target];
		enemyIdx = pObj->type;

		SetSectionClip(x + (float)ITEMICONSIZE * zoom / 2 - (float)(ITEMICONSIZE + 6 * _2X) * zoom / 2, y + (float)1 * _2X * zoom, (float)(ITEMICONSIZE + 6 * _2X) * zoom, (float)(ITEMICONSIZE + 4 * _2X) * zoom, false);
		MemRect(x + (float)ITEMICONSIZE * zoom / 2 - (float)(ITEMICONSIZE + 6 * _2X) * zoom / 2, y + (float)1 * _2X * zoom, (float)(ITEMICONSIZE + 6 * _2X) * zoom, (float)(ITEMICONSIZE + 6 * _2X) * zoom, COLOR_GREY);
		DrawCmfDetail(enemyData[enemyIdx * ENEMYDATASIZE + ENEMYDATA_CMF], enemyBigIconPos[3 * enemyIdx + 0], x + (float)ITEMICONSIZE * zoom / 2/* + (float)(enemyBigIconPos[3 * enemyIdx + 1]) * zoom*/, y + (float)(-ITEMICONSIZE /*+ enemyBigIconPos[3 * enemyIdx + 2] + 4 * _2X*/) * zoom, LEFT, zoom * ENEMYICONZOOM * enemyIconZoom[enemyIdx], false, false);

		dMotion = debufEffect[(idx - ICON_DEBUF) * 12 + (frame / MOTIONDIV % 12)];

		DrawEffect(dMotion, x + (float)ITEMICONSIZE * zoom / 2/* + (float)(enemyBigIconPos[3 * enemyIdx + 1]) * zoom*/, y + (float)(-ITEMICONSIZE - 6 * _2X + ((idx - ICON_DEBUF == BLIND || idx - ICON_DEBUF == POISON || idx - ICON_DEBUF == CURSE) ? 4 * _2X : 0)) * zoom, LEFT, false, zoom * ENEMYICONZOOM);

		UnSectionClip(false);
	}
	else {
		if (idx >= ICON_SKILL && idx < ICON_SUMMON) {
		}
		//장비류이면
		else if (idx >= ICON_WEAPON && idx < ICON_DEBUF) {

			idx = GetItemIcon(ITEM_SWORD, idx - ICON_WEAPON, GRADE_NORMAL);
		}
		else {
			switch (idx) {
			case ICON_BATTLE:
				idx = ITEM_BATTLE_ICON;
				break;
			case ICON_QUEST:
				idx = GetItemIcon(questRequestItem[robin.quest * 3 + 0], questRequestItem[robin.quest * 3 + 1], questRequestItem[robin.quest * 3 + 2]);
				break;
			}
		}

		if (shadow)
			ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, x + (float)(ITEMICONSIZE / 2 - 12 * _2X) * zoom, y + (float)(-ITEMICONSIZE + 10 * _2X) * zoom, SHADOW_IMG, zoom);

		if (solid) {
			if (ani)
				SetColor(itemColor[frame / 2 % 6]);
			else
				SetColor(solid);

			for (i = 0; i < 4; i++) {
				DrawImage(16 * _2X, 16 * _2X, 1 + (idx & 0x07) * (16 * _2X + 1), 1 + ((idx & 0x3F) >> 3) * (16 * _2X + 1), x + (float)solidPosition[2 * i + 0] * thickness * zoom, y + (float)solidPosition[2 * i + 1] * thickness * zoom, false, false, false, false, false, zoom, sprite[ITEM_IMG + (idx >> 6)], ITEM_IMG + (idx >> 6));
			}
			SetColor(beforeColor);
		}

		if (idx == ICON_RAID)
			DrawNeutral(OBJ_BOX0 + boxNeutralAnimation[((frame / (MOTIONDIV * 2 * 2)) % 4)], x + (float)(ITEMICONSIZE + 2 * _2X) * zoom / 2, y - (float)(ITEMICONSIZE + 2 * _2X) * zoom, LEFT, 0.8f * zoom);
		else
			DrawImage(16 * _2X, 16 * _2X, 1 + (idx & 0x07) * (16 * _2X + 1), 1 + ((idx & 0x3F) >> 3) * (16 * _2X + 1), x, y, false, false, false, false, false, zoom, sprite[ITEM_IMG + (idx >> 6)], ITEM_IMG + (idx >> 6));
	}
}

//히어로 스킬 한 줄에서 아이콘 번호를 꺼낸다.
//
// [칸의 뜻이 두 가지다]
// skillData 는 한 배열에 두 종류의 줄이 섞여 있다.
//
//     히어로 스킬 줄(ACTIVE/PASSIVE, 0~1160)
//         ACTIVE, 30, FPS*15, SKILL_ROBIN8, 5, 1, ...
//                                              ^ 5번 칸이 아이콘
//
//     동료 스킬 줄(CREWBULLET/SUMMON/HEROSKILL, 1161~)
//         CREWBULLET, ENEMY, ..., 51, GRADE_NORMAL
//                                 ^ 27번 칸(SKILLDATA_ICON)이 아이콘
//
// 이름은 SKILLDATA_RESERVED2 라 "예약"처럼 보이지만 히어로 줄에서는 아이콘이다.
// Func_Battle 의 전투 중 스킬 표시와 Func_Item 의 단축키 아이콘이 예전부터
// 5번 칸을 읽고 있었다. 그쪽이 맞다.
//
// 이걸 모르고 히어로 줄에 SKILLDATA_ICON(27)을 쓰면 엉뚱한 숫자가 나온다.
// 마구찌르기는 27번 칸이 50이라 sIcon.png 의 빈 칸을 그려서 아무것도 안 보였다.
int GetHeroSkillIcon(int heroSkillIdx)
{
	if (heroSkillIdx < 0 || heroSkillIdx >= gTotalSkill)
		return 0;

	return SkillIcon(heroSkillIdx);
}

void DrawSkillIcon(int idx, int x, int y, float zoom)
{
	DrawImage(SKILLICONSIZE, SKILLICONSIZE, (idx % 16) * SKILLICONSIZE, (idx / 16) * SKILLICONSIZE, x, y, false, false, false, false, m_lgrpAlpha, zoom, sprite[SICON_IMG], SICON_IMG);
}

void DrawCrewBulletIcon(int idx, int x, int y, float zoom)
{
	DrawImage(CREWBULLETICONSIZE, CREWBULLETICONSIZE, (idx % CREWBULLETICONPERLINE) * CREWBULLETICONSIZE, (idx / CREWBULLETICONPERLINE) * CREWBULLETICONSIZE, x, y, false, false, false, false, m_lgrpAlpha, zoom, sprite[CREWBULLET_IMG], CREWBULLET_IMG);
}

void DrawUiClockIcon(int x,int top,int size){
 // Existing first pocket-watch artwork: companion 42, first projectile cell.
 if(!sprite[CREWBULLET_IMG])LoadImg(CREWBULLET_IMG);
 if(sprite[CREWBULLET_IMG])DrawCrewBulletIcon(84,x,top,size/(float)CREWBULLETICONSIZE);
}

//총탄 아이콘이 날아가는 모양. 표에 없는 번호는 그냥 날아가는 것으로 둔다.
int GetCrewBulletAni(int idx)
{
	if (idx < 0 || idx >= crewBulletAni_COUNT)
		return CREWBULLETANI_NONE;

	return crewBulletAni[idx];
}

//총탄 한 개를 자기 패턴에 맞춰 그린다.
//DrawCrewBulletIcon()과 달리 x, y는 아이콘의 한가운데다 - 회전/확대가 중심 기준이라야
//총탄이 제자리에서 돌고 커진다(좌상단 기준으로 돌리면 궤도를 그리며 흔들린다).
//aniFrame은 계속 늘어나는 값이면 된다. 회전각과 맥동 위상의 기준으로만 쓴다.
void DrawCrewBulletAni(int idx, int x, int y, float zoom, int ani, int aniFrame, int dirX)
{
	//한 칸에서 테두리 한 겹을 빼고 쓴다.
	//
	//돌리거나 키우면서 그리면 칸의 가장자리 바로 바깥까지 같이 읽는다.
	//원본 이미지가 칸끼리 붙어 있어서 옆 칸이 잔상으로 딸려 나온다.
	//
	//한 픽셀을 안으로 들이면 읽는 자리가 칸 안에 머문다.
	const int inset = 1;
	const int cut = CREWBULLETICONSIZE - inset * 2;
	int xs = (idx % CREWBULLETICONPERLINE) * CREWBULLETICONSIZE + inset;
	int ys = (idx / CREWBULLETICONPERLINE) * CREWBULLETICONSIZE + inset;

	if (aniFrame < 0)
		aniFrame = -aniFrame;

	switch (ani) {
	case CREWBULLETANI_SPIN:
		RotateImage(cut, cut, xs, ys, x, y, false,
			(float)(aniFrame % CREWBULLET_SPINFRAME) * 360.0f / (float)CREWBULLET_SPINFRAME,
			false, false, zoom, Vec2(0.5f, 0.5f), sprite[CREWBULLET_IMG], CREWBULLET_IMG);
		break;
	case CREWBULLETANI_PULSE:
	{
		//0 -> +최대 -> 0 -> -최대 -> 0. 커졌다 원래대로 돌아오는 것이 반복된다.
		float pulse = 1.0f + CREWBULLET_PULSEAMP
			* sinf(3.141592f * 2.0f * (float)(aniFrame % CREWBULLET_PULSEFRAME) / (float)CREWBULLET_PULSEFRAME);

		RotateImage(cut, cut, xs, ys, x, y, false, 0.0f,
			false, false, zoom * pulse, Vec2(0.5f, 0.5f), sprite[CREWBULLET_IMG], CREWBULLET_IMG);
		break;
	}
	default:
		//그냥 날아간다. 기존 그리기를 그대로 쓰되 중심좌표를 좌상단으로 되돌려 넘긴다.
		//엘케인의 검광탄/일섬은 원본이 오른쪽을 향한다. 진행 방향이 왼쪽이면 뒤집는다.
		DrawImage(cut, cut, xs, ys,
			x - (float)(cut / 2) * zoom,
			y + (float)(cut / 2) * zoom,
			(idx == 128 || idx == 129) && dirX == LEFT,
			false, false, false, m_lgrpAlpha, zoom,
			sprite[CREWBULLET_IMG], CREWBULLET_IMG);
		break;
	}
}

//�ϴ� ��Ƽ�� ��ų�� ��쿡��?����Ѵ�?
static void DrawSkillCardWinFrame(int x, int y, float w, float h, float z)
{
 DrawQuietCardFrame(x,y,(int)w,(int)h,1);(void)z;
}

//상태이상 전용 64x64 카드. centerX/centerY는 화면상의 카드 중심이다.
//줌이 변할 때 좌상단을 반 크기만큼 같이 보정해 화면에서 밀리지 않는다.
void DrawBuffCard(int debuffIdx, int centerX, int centerY, float zoom, float rotation)
{
	if (debuffIdx < 0 || debuffIdx >= TOTALDEBUF)
		return;

	const float w = (float)SKILLCARDSIZE_X * zoom;
	const float h = (float)SKILLCARDSIZE_Y * zoom;
	const float iconZoom = zoom * 2.0f;
	const float x = (float)centerX - w / 2.0f;
	const float y = (float)centerY + h / 2.0f;

	MemRect(x, y, w, h, COLOR_WHITE);
	RotateImage(64, 64, (debuffIdx % 3) * 64, (debuffIdx / 3) * 64,
		centerX, centerY, false, rotation, false, false, iconZoom,
		Vec2(0.5f, 0.5f), sprite[STATUSICON_IMG], STATUSICON_IMG);
	DrawSkillCardWinFrame((int)x, (int)y, w, h, zoom);
}

static int GetSkillCardBackground(int ownerObj)
{
	if (ownerObj < CREW || ownerObj >= CREW + MAXCREW)
		return -1;

	int crewIdx = GetCrewIdxFromType(ao[ownerObj].type);
	if (crewIdx < 0)
		return -1;

	return crewData[crewIdx * CREWDATASIZE + CREWDATA_CARDBG];
}

// 모든 스킬 카드는 여기서 바닥을 먼저 만든다. 동료가 소유한 카드라면
// 동료 카드와 같은 CARDBG의 중앙을 잘라 쓰고, 소유자가 없는 카드만 기존
// 흰 바닥을 사용한다.
static void DrawSkillCardPlate(int x, int y, float w, float h, float zoom,
	int backgroundIndex)
{
 DrawIllustratedCardFrame(x,y,(int)w,(int)h,1,false,ITEM_CREW,Max(0,backgroundIndex),-1);(void)zoom;
}

static bool IsBahamutSkillCardEnemy(int enemyIdx)
{
	switch (enemyIdx) {
	case ENEMY_BAHAMUT:
	case ENEMY_BAHAMUT_RED:
	case ENEMY_BAHAMUT_BLUE:
	case ENEMY_BAHAMUT_PURPLE:
	case ENEMY_BAHAMUT_GREEN:
	case ENEMY_BAHAMUT_GOLD:
	case ENEMY_BAHAMUT_BLACK:
		return true;
	default:
		return false;
	}
}

static void DrawSkillCardSummonMonster(int enemyIdx, int x, int y,
	float w, float h, float zoom)
{
	if (enemyIdx < 0 || enemyIdx >= gTotalEnemy)
		return;

	const float inset = (float)(2 * _2X) * zoom;
	const float innerW = w - inset * 2.0f;
	const float innerH = h - inset * 2.0f;

	// DrawIcon의 SUMMON 배치식은 그대로 재사용하되 CMF만 카드 안쪽에서
	// 잘라 낸다. 배경은 DrawSkillCard 진입부에서 이미 그렸고 호출부가
	// 이 뒤에 금색 테두리를 그린다.
	const float iconZoom = zoom * 4.0f;
	const float footY = y - h + (float)(12 * _2X) * zoom;
	float monsterZoom = iconZoom * ENEMYICONZOOM * enemyIconZoom[enemyIdx];
	float monsterX = x + w / 2.0f
		+ (float)enemyBigIconPos[3 * enemyIdx + 1] * monsterZoom;

	// 티어맷은 몸 전체보다 얼굴이 카드에 크게 보이도록 별도 보정한다.
	if (IsBahamutSkillCardEnemy(enemyIdx)) {
		monsterZoom *= 2.0f;
		monsterX = x + w / 2.0f
			+ (float)enemyBigIconPos[3 * enemyIdx + 1] * monsterZoom
			- (float)(64 * _2X) * zoom;
	}

	SetSectionClip((int)(x + inset), (int)(y - inset),
		(int)innerW, (int)innerH, false);

	DrawCmfDetail(enemyData[enemyIdx * ENEMYDATASIZE + ENEMYDATA_CMF],
		enemyBigIconPos[3 * enemyIdx + 0],
		monsterX,
		footY + (float)(enemyBigIconPos[3 * enemyIdx + 2] + 4 * _2X) * monsterZoom,
		RIGHT, monsterZoom, false, false);

	UnSectionClip(false);
}

void DrawSkillCard(int skillIdx, int lv, int x, int y, float zoom,
	int iconOverride, int ownerObj)
{
	float w = (float)SKILLCARDSIZE_X * zoom;
	float h = (float)SKILLCARDSIZE_Y * zoom;
	float numWidth = (float)(SKILLCARDSIZE_X - 12 * _2X) * zoom;
	int curStar, maxStar;
	float itemValueZoom = 0.8f;
	float bigNumWidth = (float)(SKILLCARDSIZE_X - ITEMICONSIZE - 1 * _2X) * itemValueZoom * zoom;
	int enemyIdx;
	const int backgroundIndex = GetSkillCardBackground(ownerObj);
	// 기본 규칙: 배경을 무조건 가장 먼저 그린다.
	DrawSkillCardPlate(x, y, w, h, zoom, backgroundIndex);


	//curStar = maxStar = GetItemStar(type, detail, grade);
	curStar = 0;
	maxStar = ITEMMAXLEVEL;

	//배경 다음에는 투명 스킬 아이콘을 원래 크기로 그린다.
	float iconZoom = zoom * 2.0f;
	float iconSize = (float)SKILLICONSIZE * iconZoom;
	float iconX = x + w / 2 - iconSize / 2;
	float iconY = y - h / 2 + iconSize / 2;

	if (iconOverride >= ICON_SUMMON && iconOverride < ICON_WEAPON) {
		DrawSkillCardSummonMonster(iconOverride - ICON_SUMMON,
			x, y, w, h, zoom);
	}
	else switch (SkillKind(skillIdx)) {
	case SUMMON:
		//몬스터 소환 : 소환될 몬스터를 그대로 보여준다.
		enemyIdx = SkillSummonEnemy(skillIdx);

		DrawSkillCardSummonMonster(enemyIdx, x, y, w, h, zoom);
		break;

	case CREWBULLET:
	case CREWSUMMON:
		//동료 총탄 : 실제로 날아가는 그 총탄을 보여준다.
		//동료 난입도 같은 아틀라스의 전용 스킬 아이콘을 사용한다.
		//AddObject()가 총탄 오브젝트의 icon을 SKILLDATA_TARGET에서 가져오므로
		//여기서도 같은 자리를 봐야 카드와 날아가는 그림이 일치한다.
		//
		{
			int bulletIcon = SkillBulletIcon(skillIdx);
			float bulletIconX = iconX;

			//crewBullet.png의 흰 날개(120번)는 64x64 셀 안의 시각 중심이
			//왼쪽으로 약 8픽셀 치우쳐 있다. 원본 아틀라스는 건드리지 않고
			//스킬 카드에서만 그만큼 오른쪽으로 보정한다.
			if (bulletIcon == 120)
				bulletIconX += (float)(4 * _2X) * iconZoom;

			DrawCrewBulletIcon(bulletIcon,
				(int)bulletIconX, iconY, iconZoom);
		}
		break;

	case HEROSKILL:
		//히어로 스킬 : 발동되는 히어로 스킬의 아이콘을 보여준다.
		//이 칸에는 스킬 자신의 아이콘이 아니라 SKILLDATA_OBJECTINFO가 가리키는
		//히어로 스킬 번호가 들어 있다.
		{
			int heroSkill = SkillHeroSkill(skillIdx);

			if (heroSkill < 0 || heroSkill >= gTotalSkill)
				heroSkill = skillIdx;

			//히어로 줄의 아이콘은 27번이 아니라 5번 칸이다.
			DrawSkillIcon(GetHeroSkillIcon(heroSkill), iconX, iconY, iconZoom);
		}
		break;

	case SUMMONHERO:
		//히어로를 불러 세워서 쓰게 하는 카드. 무엇이 나오느냐보다 무슨
		//스킬이 터지느냐가 먼저 보여야 하므로 그 스킬의 아이콘을 쓴다.
		//히어로 스킬 번호는 OBJECTDETAILINFO 칸에 있다(SUMMONHERO 는
		//OBJECTINFO 를 "어느 히어로"에 쓰기 때문이다).
		DrawSkillIcon(GetHeroSkillIcon(
			SkillHeroSkill(skillIdx)),
			iconX, iconY, iconZoom);
		break;

	default:
		DrawSkillIcon(SkillIcon(skillIdx),
			iconX, iconY, iconZoom);
		break;
	}

	//하얀 DrawFrame이 아니라 상세보기에서 쓰는 win.png 금테 조각만
	//마지막에 올린다. 가운데는 투명하므로 아이콘을 가리지 않는다.
	DrawSkillCardWinFrame(x, y, w, h, zoom);

}

void DrawLock(int lv, int x, int y, float zoom)
{
	DrawIcon(ICON_EVENT_LOCK, x, y, zoom, COLOR_BROWN, false, false, true);
	DrawStarNum(ICON_CROWN, lv, x + (float)(2 * _2X) * zoom, y - (float)(4 * _2X) * zoom, 0.7f * zoom);
}

void DrawPercent(float num, int x, int y, float zoom, int align)
{
	float width;

	memset(&tempStr, 0, sizeof(tempStr));
	sprintf(tempStr, "%.2f %s", num, "%");

	width = StringWidth(tempStr, zoom);

	switch (align) {
	case RIGHT:
		x -= width;
		break;
	case CENTER:
		x -= width / 2;
		break;
	}

	DrawTextStr(tempStr, x, y, zoom);

}

void DrawLv(int lv, int x, int y, float zoom, int align)
{
	float width;

	memset(&tempStr, 0, sizeof(tempStr));
	sprintf(tempStr, "%s %d", TEXTPTR(TEXT_ALPHA_LV), lv);

	width = StringWidth(tempStr, zoom);

	switch (align) {
	case RIGHT:
		x -= width;
		break;
	case CENTER:
		x -= width / 2;
		break;
	}

	DrawTextStr(tempStr, x, y, zoom);
}

void DrawItemIcon(ITEM* it, OBJECT* pObj, int x, int y, float zoom)
{

	if (it->type == EMPTY)
		return;

	if (!EquipCheck(pObj, it) && it->type != ITEM_GEM)
		grayScale = 20;

	if (it->type == ITEM_RECIPE) {
		int type = GetItemIcon(it->detail >> 3, it->detail & 0x07, it->grade);

		DrawImage(16 * _2X, 16 * _2X, 1 + (1 + 16 * _2X) * (it->icon & 0x07), 1 + (16 * _2X + 1) * ((it->icon & 0x3F) >> 3), x, y, false, false, false, false, false, zoom, sprite[ITEM_IMG + (it->icon >> 6)], ITEM_IMG + (it->icon >> 6));
		SetAlpha(16);
		MemRect(x, y, (float)16 * _2X * zoom, (float)16 * _2X * zoom, 0x000000);
		SetAlpha(32);
        DrawIcon(type,x+4*_2X*zoom,y+4*_2X*zoom,zoom*20.f/ITEMICONSIZE,false,false,false,true);
	}
	else if (it->type == ITEM_SKILL) {
		DrawSkillIcon(it->detail, x, y, zoom);
	}
	else if(it->type>=ITEM_GUNTLET&&it->type<=ITEM_GLOVE){
		// Saved items may still carry their old ring/bracelet atlas identity.
		DrawIcon(GetItemIcon(it->type,it->detail,it->grade),x,y,zoom,false,false,false,true);
	}
	else if ((it->icon & 0xFF80) == 0x8000) {
		int local = it->icon & 0x7F;
		DrawImage(32, 32, 1 + (local & 0x07) * 33, 398 + (local >> 3) * 33,
			x, y, false, false, false, false, false, zoom,
			sprite[ITEM_IMG + 7], ITEM_IMG + 7);
	}
	else
		DrawImage(16 * _2X, 16 * _2X, 1 + (16 * _2X + 1) * (it->icon & 0x07), 1 + (16 * _2X + 1) * ((it->icon & 0x3F) >> 3), x, y, false, false, false, false, false, zoom, sprite[ITEM_IMG + (it->icon >> 6)], ITEM_IMG + (it->icon >> 6));

	if (grayScale == 32) {
		grayScale = 0;
		SetAlpha(8);
		MemRect(x, y, (float)16 * _2X * zoom, (float)16 * _2X * zoom, 0x000000);
	}
	else if (grayScale == 20) {
		grayScale = 0;
		SetAlpha(8);
		MemRect(x, y, (float)16 * _2X * zoom, (float)16 * _2X * zoom, 0xFF0000);
	}

	SetAlpha(32);

	if (it->type > ITEM_GEM && it->type != ITEM_RECIPE && (it->type != ITEM_NETITEM || it->detail < ITEM_NET_BOX_WEAPON_HIGH))
		DrawImageNum(it->count, x + (float)16 * _2X * zoom, y + (float)9 * _2X * zoom, NUM_FONT_SMALL, RIGHT, 0, 0, false, zoom, true);

	if (it->type == ITEM_WASTE && it->cooldown)
		DrawCycle(x, y, (float)16 * _2X * zoom, (float)16 * _2X * zoom, it->cooldown, itemCooltime[it->detail] * 12, zoom);
	else if (it->type == ITEM_RING && it->cooldown)
		DrawCycle(x, y, (float)16 * _2X * zoom, (float)16 * _2X * zoom, it->cooldown, ringOption[it->detail * RINGOPTIONDATASIZE + 3 + Min(3, it->grade)] * 120, zoom);

	MemRectFrameThick(x - (float)1 * _2X * zoom, y + (float)1 * _2X * zoom, (float)(ITEMICONSIZE + 2 * _2X) * zoom, (float)(ITEMICONSIZE + 2 * _2X) * zoom, itemColor[it->grade], 1 * _2X);
	DrawStar(ICON_STAR, x + (float)ITEMICONSIZE * zoom / 2, y + (float)(5 * _2X) * zoom, GetItemStar(it->type, it->detail, it->grade), GetItemStar(it->type, it->detail, it->grade), GetItemStar(it->type, it->detail, it->grade), CENTER, true, 0.3f * zoom);

}

void DrawMedalReward(int attackTypeIdx, int x, int y, int w, int h, int step, int str, bool ani, float zoom)
{
	int icon = pvpQuestInfo[robin.pvpQuest * PVPQUESTINFODATASIZE + 0];
	int value = 0;	//아래 두 분기 밖에서도 읽힌다
	ITEM* it = &ao[PLAYER].equip[EQUIP_WEAPON];
	int crewIdx = GetCrewIdxFromType(ao[ENEMY].type);

	if (attackTypeIdx == ROULETTE_BATTLE)
		value = battleRewardMedal[str] * GetBetHeart(it->detail, it->grade, bet);
	else if (attackTypeIdx == ROULETTE_RAID)
		value = raidRewardMedal[str] * GetBetHeart(it->detail, it->grade, bet);

	DrawGoldAlpha(x + (float)(12 * _2X) * zoom, y - (float)(12 * _2X) * zoom, attackTypeIdx == ROULETTE_BATTLE ? hitAlpha[str] : raidAlpha[str], FONT_GOLD_LARGE, zoom, LEFT, false, false);

	DrawIcon(icon, x + (float)(160 * _2X) * zoom, y + (float)(-10 * _2X) * zoom, 1.5f * zoom, false, false, false, true);

	if (attackTypeIdx == ROULETTE_BATTLE) {
		DrawBigNum(value, x + (float)(160 * _2X + ITEMICONSIZE * 1.5f + 2 * _2X) * zoom, y - (float)(14 * _2X) * zoom, NUM_FONT_LARGE, LEFT, false, false, (float)(32 * _2X) * zoom, true, zoom, true);
		value = (float)enemyHouse.gold / BATTLEREWARDGOLDDIV * (str + 1);
		DrawGoldAmount(value,x+228*_2X*zoom,y-10*_2X*zoom,128*zoom,LEFT);
	}
	else {
		DrawBigNum(value, x + (float)(160 * _2X + ITEMICONSIZE * 1.5f + 2 * _2X) * zoom, y - (float)(14 * _2X) * zoom, NUM_FONT_LARGE, LEFT, false, false, (float)(128 * _2X) * zoom, true, zoom, true);
		switch (str) {
		case MISS:
			value = (float)enemyHouse.gold * 0.3f;
			break;
		case GOOD:
			value = (float)enemyHouse.gold * 0.85f;
			break;
		case PERFECT:
			value = enemyHouse.gold;
			break;
		}

		DrawGoldAmount(value,x+228*_2X*zoom,y-10*_2X*zoom,128*zoom,LEFT);
	}
}

void DrawRedDot(int x, int y, int color, int num, float zoom)
{
	int i;
	//칼라가 있으면 테두리를 쳐준다.
	if (color) {
		SetColor(color);
		for (i = 0; i < 4; i++) {
			DrawImage(9 * _2X, 9 * _2X, 42 * _2X, 45 * _2X, x + solidPosition[2 * i + 0] * zoom, y + solidPosition[2 * i + 1] * zoom, false, false, false, false, false, zoom, sprite[COMMON_IMG], COMMON_IMG);
		}
		SetColor(false);
	}

	DrawImage(9 * _2X, 9 * _2X, 42 * _2X, 45 * _2X, x, y, false, false, false, false, false, zoom, sprite[COMMON_IMG], COMMON_IMG);

	if (num) {
		DrawImageNum(num, x + (float)9 * _2X * zoom / 2, y - (float)9 * _2X * zoom / 2 + (float)7 * _2X * zoom / 2, NUM_FONT_SMALL, CENTER, false, false, false, zoom, false);
	}
}

//type
//LVUPREWARD_MENUOPEN_AUTOROLL..
//grade
//0~xx
void DrawLevelUpCard(int type, int lv, bool locked, int x, int y, float zoom)
{
	DrawImage(22 * _2X, 28 * _2X, 63 * _2X, 56 * _2X, x, y - (float)(0 * _2X) * zoom, false, false, false, false, false, 3.0f * zoom, sprite[COMMON_IMG], COMMON_IMG);

	ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, x + (float)(10 * _2X) * zoom, y - (float)(44 * _2X) * zoom, SHADOW_IMG, 2.0f * zoom);

	CenterText(TEXT_LVUPREWARD_AUTOROLL + type, x + (float)(33 * _2X) * zoom, y - (float)(8 * _2X) * zoom, zoom);

	if (locked == true)
		grayScale = 32;

	switch (type) {
	case LVUPREWARD_AUTOROLL:
		DrawNeutral(OBJ_BOX0 + (locked == false ? ((frame / (MOTIONDIV * 2 * 2)) % 6) : 0), x + (float)(34 * _2X) * zoom, y - (float)(80 * _2X) * zoom, LEFT, 2.0f * zoom);
		break;
	case LVUPREWARD_COLLECTIONS:
		break;
	case LVUPREWARD_DAILYREWARDS:
		DrawIcon(ICON_EVENT_GREENBOOK, x + (float)(18 * _2X) * zoom, y - (float)(36 * _2X) * zoom, 2.0f * zoom, COLOR_WHITE, locked == false ? true : false, false, true);
		break;
	case LVUPREWARD_DAILYQUEST:
		break;
	case LVUPREWARD_HEARTMAX:
		DrawIcon(ICON_HEART, x + (float)(18 * _2X) * zoom, y - (float)(36 * _2X) * zoom, 2.0f * zoom, COLOR_WHITE, locked == false ? true : false, false, true);

		break;
	case LVUPREWARD_HEARTPERHOUR:
		DrawIcon(ICON_HEART, x + (float)(18 * _2X) * zoom, y - (float)(36 * _2X) * zoom, 2.0f * zoom, COLOR_WHITE, locked == false ? true : false, false, true);
		break;
	case LVUPREWARD_SHILED:
		DrawIcon(ICON_SHIELD, x + (float)(18 * _2X) * zoom, y - (float)(36 * _2X) * zoom, 2.0f * zoom, COLOR_WHITE, locked == false ? true : false, false, true);
		break;
	case LVUPREWARD_GETHERO:
		if (IsGetHero(DIANA) == false)
			grayScale = 32;
		DrawPlayerCostume(
			DIANA,
			0, false,
			-1, false,
			-1, false,
			-1, false,
			-1, false,
			-1, false,

			x + (float)(16 * _2X) * zoom, y - (float)(68 * _2X) * zoom, RIGHT, false, zoom * HOUSEZOOM);
		grayScale = 0;
		if (IsGetHero(MAXX) == false)
			grayScale = 32;
		DrawPlayerCostume(
			MAXX,
			0, false,
			-1, false,
			-1, false,
			-1, false,
			-1, false,
			-1, false,

			x + (float)(48 * _2X) * zoom, y - (float)(68 * _2X) * zoom, LEFT, false, zoom * HOUSEZOOM);
		grayScale = 0;
		break;
	case LVUPREWARD_GETSKILL:
		DrawSkillIcon(0, x + (float)(18 * _2X) * zoom, y - (float)(36 * _2X) * zoom, 2.0f * zoom);
		break;
	case LVUPREWARD_STARBOX:
		DrawBox(BOX_REWARD0, x + (float)(32 * _2X) * zoom, y - (float)(72 * _2X) * zoom, LEFT, false, COLOR_WHITE, locked == false ? true : false, false, false, 2.0f * zoom);
		DrawIcon(ICON_STAR, x + (float)(32 * _2X) * zoom, y - (float)(36 * _2X) * zoom, 1.0f * zoom, COLOR_WHITE, locked == false ? true : false, false, true);
		break;
	case LVUPREWARD_HEART:
		DrawIcon(ICON_HEART, x + (float)(18 * _2X) * zoom, y - (float)(36 * _2X) * zoom, 2.0f * zoom, COLOR_WHITE, locked == false ? true : false, false, true);
		break;
	}

	grayScale = 0;

	if (GetLevelUpRewardLv(type, lv) == MAXLV)
		CenterText(TEXT_ALPHA_MAX, x + (float)(34 * _2X) * zoom, y - (float)(76 * _2X) * zoom, zoom);
	else if (GetLevelUpRewardLv(type, lv) > 0)
		DrawLv(GetLevelUpRewardLv(type, lv), x + (float)(34 * _2X) * zoom, y - (float)(76 * _2X) * zoom, zoom, CENTER);

}

void DrawRewardCardRange(int type, int detail, int grade, long long startCnt, long long endCnt, int x, int y, float zoom, bool cardFrame)
{
	if(type==ITEM_GOLD||type==ITEM_HEART){
		const auto amount=UiAction::Sizing::amount(startCnt)+(startCnt==endCnt?std::string():"~"+UiAction::Sizing::amount(endCnt));
		DrawRewardIconCard(type,detail,grade,endCnt,x,y,(int)(REWARDCARDSIZE_X*zoom),(int)(REWARDCARDSIZE_Y*zoom),cardFrame,UiAction::NoResource,amount.c_str());return;
	}
	int icon;
	float w = (float)REWARDCARDSIZE_X * zoom;
	float h = (float)REWARDCARDSIZE_Y * zoom;
	float width;

	if (type == BOX_RANDOM || type == BOX_CREW)
		icon = ITEM_CARDBACK_ICON;
	else
		icon = GetItemIcon(type, detail, grade);

	if (cardFrame) {

	}

	ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, x + w / 2 - (float)24 * _2X * zoom, y + (float)(-ITEMCARDSIZE_Y + ITEMICONSIZE * 4 + 8 * _2X) * zoom, SHADOW_IMG, zoom * 2);

	switch (type) {
	case BOX_EQUIP:
		//장비가 들어있는 박스
		if (detail <= BOX_REWARD0) {
			icon = GetItemIcon(boxEquipType[frame % 8], frame % itemTypeCnt[boxEquipType[frame % 8]], GRADE_NORMAL);
		}
		//몬스터가 들어있는 박스
		else if (detail <= BOX_REWARD1) {
			icon = ICON_SUMMON + crewData[(frame % gTotalCrew) * CREWDATASIZE];
		}
		//기타 박스
		else {
		}

		DrawIcon(icon, x + w / 2 - (float)ITEMICONSIZE * zoom, y + (float)(-ITEMCARDSIZE_Y + ITEMICONSIZE * 5) * zoom, zoom * 2, false, false, false, true);
		DrawStarNum(ICON_STAR, startCnt, x + (float)0 * _2X * zoom, y + (float)(-ITEMCARDSIZE_Y + ITEMICONSIZE * 3 - 4 * _2X) * zoom, zoom);
		DrawTextStr("-", x + (float)(1 * ITEMICONSIZE / 2 + 10 * _2X) * zoom, y + (float)(-ITEMCARDSIZE_Y + ITEMICONSIZE * 3 - 8 * _2X) * zoom, zoom);
		DrawStarNum(ICON_STAR, endCnt, x + (float)(1 * ITEMICONSIZE / 2 + 18 * _2X) * zoom, y + (float)(-ITEMCARDSIZE_Y + ITEMICONSIZE * 3 - 4 * _2X) * zoom, zoom);

		break;
	default:
		DrawIcon(icon, x + w / 2 - (float)ITEMICONSIZE * zoom, y + (float)(-ITEMCARDSIZE_Y + ITEMICONSIZE * 5) * zoom, zoom * 2, false, false, false, true);
		//���� ��ŸƮ�� ���尡 ������ �׳� ���� �ϳ��� ������
		if (startCnt == endCnt) {
#ifdef NUMTTF
			DrawBigNumTTF(endCnt, x + w / 2, y - (float)ITEMCARDSIZE_Y * zoom + (float)(ITEMICONSIZE * 2 + 8 * _2X) * zoom, NUM_FONT_NORMAL, CENTER, false, false, (float)(ITEMCARDSIZE_X - 8 * _2X) * zoom, true, 0.7f * zoom, true);
#else
			DrawBigNum(endCnt, x + w / 2, y - (float)ITEMCARDSIZE_Y * zoom + (float)(ITEMICONSIZE * 1 + 8 * _2X) * zoom, NUM_FONT_LARGE, CENTER, false, false, (float)(ITEMCARDSIZE_X - 8 * _2X) * zoom, false, zoom * 2 / 3, true);
#endif
		}
		//�׷��� ������ �����̱� ������ A-B���·� �־�����.
		else {
#ifdef NUMTTF
			width = GetBigNumDx(startCnt, false, NUM_FONT_NORMAL, false, false, (float)((REWARDCARDSIZE_X - 8 * _2X) / 2) * zoom, zoom / 2, true) + GetBigNumDx(endCnt, MINUS, NUM_FONT_NORMAL, false, false, ((REWARDCARDSIZE_X - 8 * _2X) / 2 + 12 * _2X) * zoom, 0.7f * zoom, true);
			DrawBigNumTTF(startCnt, x + w / 2 - width / 2, y - (float)REWARDCARDSIZE_Y * zoom + (float)(16 * _2X) * zoom, NUM_FONT_NORMAL, LEFT, false, false, (float)((REWARDCARDSIZE_X - 8 * _2X) / 2) * zoom, false, 0.7f * zoom, true);
			DrawBigNumTTF(-endCnt, x + w / 2 - width / 2 + GetBigNumDx(startCnt, false, NUM_FONT_NORMAL, false, false, (float)((REWARDCARDSIZE_X - 8 * _2X) / 2), (zoom / 2), true), y - (float)REWARDCARDSIZE_Y * zoom + (float)(16 * _2X) * zoom, NUM_FONT_NORMAL, LEFT, false, MINUS, (float)((REWARDCARDSIZE_X - 8 * _2X) / 2 + 12 * _2X) * zoom, false, 0.7f * zoom, true);
#else
			width = GetBigNumDx(startCnt, false, NUM_FONT_LARGE, false, false, (float)((ITEMCARDSIZE_X - 8 * _2X) / 2) * zoom, zoom * 2 / 3, true) + GetBigNumDx(endCnt, MINUS, NUM_FONT_LARGE, false, false, ((ITEMCARDSIZE_X - 8 * _2X) / 2 + 12 * _2X) * zoom, zoom * 2 / 3, true) + (float)(4 * _2X) * zoom;
			DrawBigNum(startCnt, x + w / 2 - width / 2, y - (float)ITEMCARDSIZE_Y * zoom + (float)(ITEMICONSIZE * 1 + 8 * _2X) * zoom, NUM_FONT_LARGE, LEFT, false, false, (float)((ITEMCARDSIZE_X - 8 * _2X) / 2) * zoom, false, zoom * 2 / 3, true);
			DrawBigNum(endCnt, x + w / 2 - width / 2 + GetBigNumDx(startCnt, false, NUM_FONT_LARGE, false, false, (float)((ITEMCARDSIZE_X - 8 * _2X) / 2), (zoom * 2 / 3), true) + (float)(4 * _2X) * zoom, y - (float)ITEMCARDSIZE_Y * zoom + (float)(ITEMICONSIZE * 1 + 8 * _2X) * zoom, NUM_FONT_LARGE, LEFT, false, MINUS, (float)((ITEMCARDSIZE_X - 8 * _2X) / 2 + 12 * _2X) * zoom, false, (zoom * 2 / 3), true);

#endif
		}
		break;
	}

}

//보상을 표현하기 
void DrawRewardCard(int type, int detail, int grade, int lv, long long count, int x, int y, bool ani, float zoom, int cardFrame, bool newItem, bool showValue, int curStar, int maxStar, bool shadow, int openFrame)
{
	int i;
	float width;
	int icon = GetItemIcon(type, detail, grade);
	long long realValue;
	int itemName = GetItemName(type, detail, grade);
	float w = (float)REWARDCARDSIZE_X * zoom;
	float h = (float)REWARDCARDSIZE_Y * zoom;
	int itemIdx = GetInvenIdx(type, detail, grade);
	float numWidth = (float)(REWARDCARDSIZE_X - 12 * _2X) * zoom;

	ITEM* it;

	// Chest flight always carries a complete front; hold/rarity timing is independent.
	DrawItemCard(type, detail, grade, lv, count, false, x, y, false, zoom, false, false, false, true, drawHandle==MD_GACHA?0:openFrame);
	return;
	//type = ITEM_BOX;
	//detail = 2;
	//grade = 0;

	if (type < ITEM_GEM) {
		realValue = GetItemUpgradeValue(type, detail, grade, lv);
	}
	else if (type == ITEM_CREW)
		realValue = crewReward[detail * CREWREWARDDATASIZE + 3];
	else
		realValue = count;

	if (itemIdx != -1)
		it = GetItemPtr(ITEMPTR_INVEN + GetInvenIdx(type, detail, grade));

	if (cardFrame == true) {
		//if (newItem == true)
		//	MemRect(x - (float)2 * _2X * zoom, y + (float)2 * _2X * zoom, w + (float)(4 * _2X) * zoom, h + (float)(4 * _2X) * zoom, cardFrameColorData[frame % 60], gScreenBuffer, gScreenLayer, false);


		//SetAlpha(28);
		//SetAlpha(32);
		//���� ȹ���� ���� ���� ī������ �ű�ȹ�涧 �����ټ��� �ֱ� ������
		//if (lv == -1) {
		//}
		//else {
		switch (type) {
		default:
			DrawTextStrSystem(type == ITEM_CREW ? TEXTPTR(TEXT_MONSTERNAME_START + crewData[detail * CREWDATASIZE + 0]) : TEXTPTR(TEXT_ITEMNAME_START + GetItemName(type, detail, grade)), x + (float)REWARDCARDSIZE_X / 2 * zoom, y + (float)(-REWARDCARDSIZE_Y + 15 * _2X / 2) * zoom, zoom / 2, CENTER, true);
			break;
		case ITEM_SKILL:
			DrawTextStrSystem(TEXTPTR(TEXT_SKILLNAME_COMMON_ROBIN1 + detail), x + (float)REWARDCARDSIZE_X / 2 * zoom, y + (float)(-REWARDCARDSIZE_Y + 15 * _2X / 2) * zoom, zoom / 2, CENTER, true);
			break;
		}
		//}
	}

	if (lv == -1) {
		SetColor(COLOR_BLACK);

		//grayScale = 32;
	}

	switch (type) {
	default:
		if (shadow == true)
			ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, x + w / 2 - (float)24 * _2X / 2 * zoom, y + (float)(-REWARDCARDSIZE_Y + ITEMICONSIZE + 22 * _2X) * zoom, SHADOW_IMG, zoom);

		DrawIcon(icon, x + w / 2 - (float)ITEMICONSIZE * 1.4f * zoom / 2, y + (float)(-REWARDCARDSIZE_Y + ITEMICONSIZE + ITEMICONSIZE + 18 * _2X) * zoom, 1.4f * zoom, false, false, false, true);
		break;
	case ITEM_NETITEM:
		switch (detail) {
		default:
			if (shadow == true)
				ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, x + w / 2 - (float)24 * _2X / 2 * zoom, y + (float)(-REWARDCARDSIZE_Y + ITEMICONSIZE + 60 * _2X + 2 * _2X) * zoom, SHADOW_IMG, zoom);

			DrawIcon(icon, x + w / 2 - (float)ITEMICONSIZE * zoom / 2, y + (float)(-REWARDCARDSIZE_Y + ITEMICONSIZE + 4 * ITEMICONSIZE + 60 * _2X) * zoom, zoom, false, false, false, true);
			break;
		case ITEM_NET_BOX_WEAPON_HIGH:
		case ITEM_NET_BOX_WEAPON_MID:
		case ITEM_NET_BOX_WEAPON_LOW:
		case ITEM_NET_BOX_DEFENSE_HIGH:
		case ITEM_NET_BOX_DEFENSE_MID:
		case ITEM_NET_BOX_DEFENSE_LOW:
		case ITEM_NET_BOX_ACCESSORY_HIGH:
		case ITEM_NET_BOX_ACCESSORY_MID:
		case ITEM_NET_BOX_ACCESSORY_LOW:
		case ITEM_NET_BOX_RANDOM:
		case ITEM_NET_BOX_GEM:
		case ITEM_NET_PACKAGE_NEWBIE:
		case ITEM_NET_PACKAGE_ENCHANT:
		case ITEM_NET_PACKAGE_STONE:
		case ITEM_NET_PACKAGE_ARENA:
		case ITEM_NET_PACKAGE_LUCK:
			DrawBox(detail, x + w / 2, y + (float)(-BOXSIZE_Y / 2 - 4 * _2X) * zoom, LEFT, boxNeutralAnimation[((frame / (MOTIONDIV * 2 * 2)) % 4)], false, false, false, true, 1.2f * zoom);
			break;
		}
		break;
	case ITEM_BOX:
		DrawBox(detail, x + w / 2, y + (float)(-BOXSIZE_Y / 2 - 4 * _2X) * zoom, LEFT, boxNeutralAnimation[((frame / (MOTIONDIV * 2 * 2)) % 4)], false, false, false, true, 1.2f * zoom);
		break;
	case ITEM_CREW:
		if (shadow == true)
			ShadowImage(24 * _2X, 16 * _2X, 1 * _2X, 1 * _2X, x + w / 2 - (float)24 * _2X / 2 * zoom, y + (float)(-REWARDCARDSIZE_Y + ITEMICONSIZE + 24 * _2X + 2 * _2X) * zoom, SHADOW_IMG, zoom);

		EnemyProfileDraw(x + w / 2 - (float)(36 * _2X / 2) * zoom, y + (float)(-REWARDCARDSIZE_Y + ITEMICONSIZE + 38 * _2X) * zoom + (float)(cardFrame == false ? -4 * _2X : 0) * zoom, crewData[detail * CREWDATASIZE + 0], false, false, zoom);
		break;
	case ITEM_SKILL:
		DrawSkillIcon(SkillIcon(detail), x + w / 2 - (float)(32 * _2X / 2) * zoom, y + (float)(-REWARDCARDSIZE_Y + ITEMICONSIZE + 36 * _2X) * zoom + (float)(cardFrame == false ? -4 * _2X : 0) * zoom, 2 * zoom);
		break;
	}

	SetColor(false);

	if (showValue == true)
		switch (type) {
		default:

			if (lv != -1 && type < ITEM_GEM) {
				if (cardFrame == true) {
					////개수마크
					////i마크
					//개수마크
					if (count)
						DrawAlarmMark(x + w - (float)(18 * _2X) * zoom / 2, y - (float)(4 * _2X) * zoom / 2, count, zoom / 2);

				}


				if (type < ITEM_GEM) {
					//if (lv) {
						//����ǥ��
					DrawLv(lv + 1, x + w / 2, y + (float)(-REWARDCARDSIZE_Y + 48 * _2X / 2) * zoom, zoom / 2, CENTER);
					//sprintf(tempStr, "%s %d", TEXTPTR(TEXT_ALPHA_LV), lv + 1);
				//}
				//else
				}
			}

			else if (count > 1 || type==ITEM_GOLD) {
				numWidth = (float)(REWARDCARDSIZE_X - 24 * _2X) * zoom;
				if(type==ITEM_GOLD)DrawGoldAmount(count,x+w/2,y+(-REWARDCARDSIZE_Y+27*_2X)*zoom,(int)numWidth);
				else {
#ifdef NUMTTF
				DrawBigNumTTF(count, x + w / 2, y + (float)(-REWARDCARDSIZE_Y + 27 * _2X) * zoom, NUM_FONT_LARGE, CENTER, false, false, numWidth, false, zoom * 0.71f, true);
#else
				DrawBigNum(count, x + w / 2, y + (float)(-REWARDCARDSIZE_Y + 27 * _2X) * zoom, NUM_FONT_LARGE, CENTER, false, false, numWidth, false, zoom / 2, true);
#endif
				}
			}

			//별 그려주기
			if (cardFrame == true) {

				DrawStar(ICON_STAR, x + w / 2, y + (float)(-REWARDCARDSIZE_Y + 16 * _2X) * zoom, curStar, maxStar, maxStar, CENTER, true, zoom * 0.40f);

			}
#ifdef NEWITEMMARKSHOW
			//new mark
			if (newItem == true) {
				DrawImage(27 * _2X, 27 * _2X, 31 * _2X, 1 * _2X, x - (float)(frame / MOTIONDIV % 10) * 0.01f * zoom * 27 * _2X / 2, y + (float)(frame / MOTIONDIV % 10) * 0.01f * zoom * 27 * _2X / 2, false, false, false, false, false, zoom / 2 + (float)(frame / MOTIONDIV % 10) * 0.01f * zoom, sprite[TOUCH_IMG], TOUCH_IMG);
			}
#endif
			break;
		case ITEM_CREW:
			//if (lv != -1) {
			if (cardFrame == true) {
				////개수마크
				////i마크
				//개수마크
				DrawAlarmMark(x + w - (float)(18 * _2X) * zoom / 2, y - (float)(2 * _2X) * zoom / 2, count, zoom / 2);

			}

			if (crewReward[detail * CREWREWARDDATASIZE + 0] == ITEM_BOX) {
				DrawBox(crewReward[detail * CREWREWARDDATASIZE + 1], x + w / 2, y + (float)(-REWARDCARDSIZE_Y + 16 * _2X) * zoom, LEFT, false, false, true, false, false, zoom / 5);
			}
			else {
				width = (float)(ITEMICONSIZE)*zoom / 2 + GetBigNumDx(realValue, false, NUM_FONT_LARGE, false, true, numWidth / 2, zoom / 2, true);

				DrawIcon(GetItemIcon(crewReward[detail * CREWREWARDDATASIZE + 0], crewReward[detail * CREWREWARDDATASIZE + 1], crewReward[detail * CREWREWARDDATASIZE + 2]), x + w / 2 - width / 2, y + (float)(-REWARDCARDSIZE_Y + 26 * _2X + (cardFrame == false ? -12 * _2X : 0)) * zoom, zoom / 2, COLOR_BROWN, false, false, true);
#ifdef NUMTTF
				DrawBigNumTTF(realValue, x + w / 2 - width / 2 + (float)(ITEMICONSIZE + 2 * _2X) * zoom / 2, y + (float)(-REWARDCARDSIZE_Y + 27 * _2X + (cardFrame == false ? -12 * _2X : 0)) * zoom, NUM_FONT_LARGE, LEFT, false, false, numWidth / 2, false, zoom / 2, true);
#else
				DrawBigNum(realValue, x + w / 2 - width / 2 + (float)(ITEMICONSIZE + 2 * _2X) * zoom / 2, y + (float)(-REWARDCARDSIZE_Y + 27 * _2X + (cardFrame == false ? -12 * _2X : 0)) * zoom, NUM_FONT_LARGE, LEFT, false, false, numWidth / 2, false, zoom / 2, true);
#endif
			}
			if (cardFrame == true) {
				//����ǥ��
				sprintf(tempStr, TEXTPTR(TEXT_ALPHA_LV), lv + 1);
				CenterTextStr(tempStr, x + w / 2 + (float)2 * _2X * zoom, y + (float)(-REWARDCARDSIZE_Y + 32 * _2X / 2) * zoom, zoom / 2);
			}
			//}
			//else
#ifdef NEWITEMMARKSHOW
			//new mark
			if (newItem == true) {
				DrawImage(27 * _2X, 27 * _2X, 31 * _2X, 1 * _2X, x, y, false, false, false, false, false, zoom / 2, sprite[TOUCH_IMG], TOUCH_IMG);
			}
#endif
			break;
		case ITEM_STATUE:
			switch (detail) {
			case ITEM_STATUE_WIND:
			case ITEM_STATUE_DIMENSION:
			case ITEM_STATUE_SUN:
			case ITEM_STATUE_FLAME:
			case ITEM_STATUE_THUNDER:
			case ITEM_STATUE_DRAGON:
				for (i = 0; i < 6; i++) {
					if (skillInitData[i * 3 + 2] == detail) {
						realValue = SkillValue(skillInitData[i * 3 + 0]);

					}
				}
				break;
			}
			width = (float)ITEMICONSIZE * zoom + GetNumDx(realValue, false, NUM_FONT_LARGE, false, false, zoom, true) + (float)(16 * _2X) * zoom;

			DrawIcon(ICON_GOLD + frame % GOLDICONFRAME, x + w / 2 - width / 2, y - (float)REWARDCARDSIZE_Y * zoom + (float)30 * _2X * zoom, zoom, false, false, false, true);
			DrawTextStr("x", x + w / 2 - width / 2 + (float)ITEMICONSIZE * zoom, y - (float)REWARDCARDSIZE_Y * zoom + (float)(30 * _2X) * zoom - (float)(4 * _2X) * zoom, zoom);
#ifdef NUMTTF
			DrawNumTTF(realValue, x + w / 2 - width / 2 + (float)ITEMICONSIZE * zoom + (float)8 * _2X * zoom, y - (float)REWARDCARDSIZE_Y * zoom + (float)30 * _2X * zoom, NUM_FONT_LARGE, LEFT, false, false, true, zoom, false);
#else
			DrawImageNum(realValue, x + w / 2 - width / 2 + (float)ITEMICONSIZE * zoom + (float)8 * _2X * zoom, y - (float)REWARDCARDSIZE_Y * zoom + (float)30 * _2X * zoom, NUM_FONT_LARGE, LEFT, false, false, true, zoom, false);
#endif
			break;
		case ITEM_NETITEM:
			switch (detail) {
			case ITEM_NET_BOX_WEAPON_HIGH: //고급무기상자(168)	//BOX_H2
			case ITEM_NET_BOX_WEAPON_MID: //중급무기상자(169)	//BOX_H1
			case ITEM_NET_BOX_WEAPON_LOW: //하급무기상자(170)	//BOX_H1
			case ITEM_NET_BOX_DEFENSE_HIGH: //고급방어구상자(171)	//BOX_H2
			case ITEM_NET_BOX_DEFENSE_MID: //중급방어구상자(172)	//BOX_H1
			case ITEM_NET_BOX_DEFENSE_LOW: //하급방어구상자(173)	//BOX_H1
			case ITEM_NET_BOX_ACCESSORY_HIGH: //고급악세사리상자(174)	//BOX_H2
			case ITEM_NET_BOX_ACCESSORY_MID: //중급악세사리상자(175)	//BOX_H1
			case ITEM_NET_BOX_ACCESSORY_LOW: //하급악세사리상자(176)	//BOX_H1
			case ITEM_NET_BOX_RANDOM:	//랜덤아이템상자(177)	//BOX_EQUIP_SILVER
			case ITEM_NET_BOX_GEM:	//고급보석(178)	//BOX_S5
				break;
			default:
				width = GetNumDx(count, false, NUM_FONT_LARGE, false, false, zoom / 2, false);
#ifdef NUMTTF
				DrawBigNumTTF(count, x + w / 2, y - (float)REWARDCARDSIZE_Y * zoom + (float)(30 * _2X) * zoom, NUM_FONT_LARGE, CENTER, false, false, width, false, zoom / 2, false);
#else
				DrawBigNum(count, x + w / 2, y - (float)REWARDCARDSIZE_Y * zoom + (float)(30 * _2X) * zoom, NUM_FONT_LARGE, CENTER, false, false, width, false, zoom / 2, false);
#endif
				break;
			}
			break;
		case ITEM_SKILL:
			DrawStar(ICON_STAR, x + w / 2, y + (float)(-REWARDCARDSIZE_Y + REWARDCARDSIZE_Y + 2 * _2X) * zoom, SkillStar(detail), SkillStar(detail), SkillStar(detail), CENTER, true, zoom * 0.45f);

			DrawXNumGold(10, x + w / 2, y + (float)(-REWARDCARDSIZE_Y + 34 * _2X / 2) * zoom, false, 0.35f * zoom, CENTER, false);
			break;
			//case ITEM_BOX:

			//	break;
			//default:
			//	//width = GetBigNumDx(count, false, NUM_FONT_LARGE, false, false, REWARDCARDSIZE_X - 32 * _2X, zoom / 2);
			//	numWidth = (float)(REWARDCARDSIZE_X - 24 * _2X) * zoom;

			//	break;
		}

	switch (type) {
	default:
		//��ǥ��
	//starCnt = GetItemStar(type, detail, grade);

		break;
	case ITEM_CREW:
		//��ǥ��
		//starCnt = crewData[detail * CREWDATASIZE + CREWDATASIZE - 1] + 1;

		break;

	}

	//새로운 아이템이면 별을 
	if (newItem == true && (type < ITEM_GEM || type == ITEM_CREW)) {
		DrawEffect(1000 + newCardEffect[(frame / MOTIONDIV % 28) * 3 + 0], x + (float)(newCardEffect[(frame / MOTIONDIV % 28) * 3 + 1]) * zoom, y - (float)(newCardEffect[(frame / MOTIONDIV % 28) * 3 + 2]) * zoom, ao[PLAYER].dirF, false, 0.5f * zoom);
	}
}

float GetEquipIconWidth(int itemType, int itemDetail, int itemGrade, float zoom)
{
	float width = 0;
	int collectionIdx = GetCollectionIdx(itemType, itemDetail, itemGrade);

	width = (float)(ITEMICONSIZE + 2 * _2X) * zoom;

	return width;
}

//type = DATATYPE_ABSOLUTE / DATATYPE_MULTIPLE / DATATYPE_PERCENT
//x
//y
//align
//return 값은 넓이이다.
void DrawEquipIcon(int itemType, int itemDetail, int itemGrade, int x, int y, float zoom, bool iconAni)
{
	int collectionIdx = GetCollectionIdx(itemType, itemDetail, itemGrade);

	signed short icon;// = statIcon[itemEquipSlot[itemType]];


	icon = ICON_GOLD;
	DrawIcon(icon, x, y, zoom, false, false, false, true);
}

void DrawEquipmentEnhancementBadge(int enhancement,int x,int top,float scale){
 if(enhancement<0||scale<=0)return;
 char label[32];snprintf(label,sizeof(label),"+%d",enhancement);
 const float z=UiTextSizeZoom(PixelTextStyle::Small)*scale;
 const int pad=Max(1,(int)(2*scale)),height=Max(1,(int)(24*scale));
 const int width=(int)std::ceil(StringWidth(label,z))+pad*2;
 const int alpha=m_lgrpAlpha,color=fontColor;
 SetAlpha(alpha*18/32);MemRect(x,top,width,height,0x09131E);SetAlpha(alpha);
 SetFontColor(0xFFFFFF);DrawTextStrSystem(label,x+pad,top-Max(1,(int)scale),z,LEFT,false);SetFontColor(color);
}

void DrawItemValue(int itemType, int itemDetail, int itemGrade, int itemLv, int x, int y, int align, int plusLv, float zoom, float numWidth)
{
	float width;
	long long realValue;
	int collectionIdx = GetCollectionIdx(itemType, itemDetail, itemGrade);


	switch (itemEquipSlot[itemType]) {
	default:
		realValue = GetItemUpgradeValue(itemType, itemDetail, itemGrade, itemLv);
		break;
	}


	itemLv += plusLv;

	switch (equipDataType[itemEquipSlot[itemType]]) {
	case DATATYPE_ABSOLUTE:

		width = GetBigNumDx(realValue, false, NUM_FONT_LARGE, false, false, numWidth, zoom, true) + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom);
		switch (align) {
		case LEFT:
			DrawEquipIcon(itemType, itemDetail, itemGrade, x, y, zoom, true);
			DrawBigNum(realValue, x + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom), y + (float)(1 * _2X) * zoom, NUM_FONT_LARGE, LEFT, false, false, numWidth, false, zoom, true);
			break;
		case RIGHT:
			DrawEquipIcon(itemType, itemDetail, itemGrade, x - width, y, zoom, true);
			DrawBigNum(realValue, x - width + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom), y + (float)(1 * _2X) * zoom, NUM_FONT_LARGE, LEFT, false, false, numWidth, false, zoom, true);
			break;
		case CENTER:
			DrawEquipIcon(itemType, itemDetail, itemGrade, x - width / 2, y, zoom, true);
			DrawBigNum(realValue, x - width / 2 + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom), y + (float)(1 * _2X) * zoom, NUM_FONT_LARGE, LEFT, false, false, numWidth, false, zoom, true);
			break;
		}
		break;
	case DATATYPE_MULTIPLE:
		width = GetBigNumDx(realValue, false, NUM_FONT_LARGE, false, false, numWidth, zoom, true) + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom) + (float)(10 * _2X) * zoom;

		switch (align) {
		case LEFT:
			DrawEquipIcon(itemType, itemDetail, itemGrade, x, y, zoom, true);
			DrawAlpha(x + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom), y - (float)(4 * _2X) * zoom, ALPHA_X, FONT_LARGE, zoom, false);
			DrawBigNum(realValue, x + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom) + (float)(8 * _2X + 2 * _2X) * zoom, y + (float)(1 * _2X) * zoom, NUM_FONT_LARGE, LEFT, false, false, numWidth, false, zoom, true);
			break;
		case RIGHT:
			DrawEquipIcon(itemType, itemDetail, itemGrade, x - width, y, zoom, true);
			DrawAlpha(x - width + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom), y - (float)(4 * _2X) * zoom, ALPHA_X, FONT_LARGE, zoom, false);
			DrawBigNum(realValue, x - width + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom) + (float)(8 * _2X + 2 * _2X) * zoom, y + (float)(1 * _2X) * zoom, NUM_FONT_LARGE, LEFT, false, false, numWidth, false, zoom, true);
			break;
		case CENTER:
			DrawEquipIcon(itemType, itemDetail, itemGrade, x - width / 2, y, zoom, true);
			DrawAlpha(x - width / 2 + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom), y - (float)(4 * _2X) * zoom, ALPHA_X, FONT_LARGE, zoom, false);
			DrawBigNum(realValue, x - width / 2 + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom) + (float)(8 * _2X + 2 * _2X) * zoom, y + (float)(DY / 2 - 12 * _2X - ITEMICONSIZE + 1 * _2X) * zoom, NUM_FONT_LARGE, LEFT, false, false, numWidth, false, zoom, true);
			break;
		}
		break;
	case DATATYPE_PERCENT:
		width = GetBigNumDx(realValue, false, NUM_FONT_LARGE, false, false, numWidth, zoom, true) + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom) + (float)(8 * _2X + 2 * _2X) * zoom;

		switch (align) {
		case LEFT:
			DrawEquipIcon(itemType, itemDetail, itemGrade, x, y, zoom, true);
			DrawBigNum(realValue, x + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom), y + (float)(1 * _2X) * zoom, NUM_FONT_LARGE, LEFT, false, false, numWidth, false, zoom, true);
			DrawImage(8 * _2X, 11 * _2X, 216 * _2X, 141 * _2X, x + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom) + GetNumDx(realValue, false, NUM_FONT_LARGE, false, false, zoom, true) + (float)(2 * _2X) * zoom, y - (float)(3 * _2X) * zoom, false, false, false, false, false, zoom, sprite[EFFECT_IMG], EFFECT_IMG);
			break;
		case RIGHT:
			DrawEquipIcon(itemType, itemDetail, itemGrade, x - width, y, zoom, true);
			DrawBigNum(realValue, x - width + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom), y + 1 * _2X, NUM_FONT_LARGE, LEFT, false, false, numWidth, false, zoom, true);
			DrawImage(8 * _2X, 11 * _2X, 216 * _2X, 141 * _2X, x - width + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom) + GetNumDx(realValue, false, NUM_FONT_LARGE, false, false, zoom, true) + (float)(2 * _2X) * zoom, y - (float)(3 * _2X) * zoom, false, false, false, false, false, zoom, sprite[EFFECT_IMG], EFFECT_IMG);
			break;
		case CENTER:
			DrawEquipIcon(itemType, itemDetail, itemGrade, x - width / 2, y, zoom, true);
			DrawBigNum(realValue, x - width / 2 + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom), y + 1 * _2X, NUM_FONT_LARGE, LEFT, false, false, numWidth, false, zoom, true);
			DrawImage(8 * _2X, 11 * _2X, 216 * _2X, 141 * _2X, x - width / 2 + GetEquipIconWidth(itemType, itemDetail, itemGrade, zoom) + GetNumDx(realValue, false, NUM_FONT_LARGE, false, false, zoom, true) + (float)(2 * _2X) * zoom, y - (float)(3 * _2X) * zoom, false, false, false, false, false, zoom, sprite[EFFECT_IMG], EFFECT_IMG);
			break;
		}
		break;
	}
}

void HitCountCheck(OBJECT* pObj)
{
	int realAttacker = GetObjFromPtr(pObj);

	if (realAttacker >= BULLET && ao[realAttacker].target < TOTALCHAR)
		realAttacker = ao[realAttacker].target;

	if (ao[realAttacker].attack >= ATTACK_SKILL) {
		ao[realAttacker].hitCount = ao[realAttacker].hitCountFrame = 0;
	}
}

// Combat-only atlas path. Ordinary readable UI adapters above remain unchanged.
namespace NativeHitCombo {
constexpr int HitX=430,HitY=358,HitW=48,HitH=22;
constexpr float HitZoom=32.f/HitH; // Keep the current caption height and native aspect.
void goldNumber(int count,int x,int y,float zoom){
 float right=(float)x;int digit=0;
 const auto glyph=[&](int w,int h,int sx,int sy,float gx,float gy){
  for(int pass=0;pass<5;++pass){
   SetColor(pass<4?COLOR_BROWN:0);
   const float dx=pass<4?solidPosition[2*pass]*zoom:0,dy=pass<4?solidPosition[2*pass+1]*zoom:0;
   DrawImage(w,h,sx,sy,gx+dx,gy+dy,false,0,0,0,m_lgrpAlpha,zoom,sprite[GOLDFONT_IMG],GOLDFONT_IMG);
  }
 };
 do{
  if(digit&&digit%3==0){right-=16*zoom;glyph(17,21,191,381,right,y-30*zoom);}
  const int n=count%10;right-=(goldNumData[n]-_2X)*zoom;
  glyph(goldNumData[n],goldNumData[10+n],goldNumData[20+n],goldNumData[30+n],right,(float)y);
  count/=10;++digit;
 }while(count>0);
}
}
float GetHitComboNumberWidth(int count,float zoom){
 if(count<=0)return 0;float width=0;int digits=0;
 do{width+=goldNumData[count%10]-_2X;count/=10;++digits;}while(count>0);
 return (width+(digits-1)/3*16)*1.2f*zoom;
}
float GetHitComboCaptionWidth(float zoom){return (4*_2X+NativeHitCombo::HitW*NativeHitCombo::HitZoom)*zoom;}
// x is the number's right edge, as in the original combat renderer.
void DrawHitCombo(int count, int x, int y, float zoom)
{
    if(count<=0)return;
    if(!sprite[GOLDFONT_IMG])LoadImg(GOLDFONT_IMG);if(!sprite[EFFECT_IMG])LoadImg(EFFECT_IMG);
    if(!sprite[GOLDFONT_IMG]||!sprite[EFFECT_IMG])return;
    const int color=baseColor,gray=grayScale;grayScale=0;
    NativeHitCombo::goldNumber(count,x,y,1.2f*zoom);SetColor(0);
    DrawImage(NativeHitCombo::HitW,NativeHitCombo::HitH,NativeHitCombo::HitX,NativeHitCombo::HitY,
     x+4*_2X*zoom,y-4*_2X*zoom,false,0,0,0,m_lgrpAlpha,NativeHitCombo::HitZoom*zoom,sprite[EFFECT_IMG],EFFECT_IMG);
    grayScale=gray;SetColor(color);
}

void DrawHitCount(OBJECT* pObj, int x, int y, float zoom)
{
	if (pObj->hitCount > 1) {
		DrawXNumGold(pObj->hitCount, x, y, false, zoom, CENTER, false);
		//PlayMusic(M_SWORDHIT);
	}
}

void DrawCycle(int x, int y, int w, int h, int cycle, int full, float zoom)
{
	int tRect[4];
	w = float(w) * zoom;
	h = float(h) * zoom;

//if (rect[0])
//	return;
//cycle = frame % FPS;
//full = FPS;

if (cycle < FPS) {
	SetAlpha(cycle);
	MemRect(x, y, w, h, COLOR_WHITE);
}
else {
	SetAlpha(16);

	if (cycle == full)
		MemRect(x, y, w, h, 0x000000);
	else {
		MemRect(x, y, w, (float)h * cycle / full, 0x000000);
		//tRect[0] = Max(clipX, x + offX);
		//tRect[1] = Max(clipY, y + offY);
		//tRect[2] = Min(clipX2, tRect[0] + w);
		//tRect[3] = Min(clipY2, tRect[1] + h);

		//if (tRect[0] < tRect[2] && tRect[1] < tRect[3]) {
		//	t = ((full - cycle) * 360 / (full - 4)) / 9 * 9;

		//}
	}
}

SetAlpha(32);
}


void DrawTime(int x, int y, int atime, int type, int align, float zoom)
{
	//atime은 초다.
	//atime * 60 = 1m
	//atime * 3600 = 1h
	//atime * 144000 = 1d
	//1일 이상이면 xx d:yy h:zz m
	float width;

	switch (type) {
	case TIME_HOUR_MINUTE:
		//1�ð��� ������ XX�ð� YY��
		memset(&tempStr, 0, sizeof(tempStr));
		sprintf(tempStr, "%02d:%02d", atime / 3600, ((atime - (atime / 3600) * 3600) / 60));

		break;
	case TIME_MINUTE_SECONDS:
		memset(&tempStr, 0, sizeof(tempStr));
		sprintf(tempStr, "%02d:%02d", atime / 60, atime % 60);

		break;
	}

	width = StringWidth(tempStr, zoom);
	switch (align) {
	case CENTER:
		x -= width / 2;
		break;
	case RIGHT:
		x -= width;
		break;
	}

	DrawTextStr(tempStr, x, y, zoom);
}

void PushButtonDraw(int betType, int x, int y, int motion, float zoom, bool autoPlayText)
{

	if (autoPlayText == true)
		if (autoPlay == false) {
			SetAlpha(32);
			CenterTextSolid(TEXT_ALPHA_HOLD, x + (float)0 * zoom, y - (float)16 * _2X * zoom, 0.8f * zoom);
			SetAlpha(32);
		}
		else {
			SetAlpha(32);
			CenterTextSolid(TEXT_STOP, x + (float)0 * zoom, y - (float)16 * _2X * zoom, 0.8f * zoom);
			SetAlpha(32);
		}
}

void DrawHand(int x, int y, int hFrame, float zoom)
{
 if(!TutorialPointer::allowed(RailStoryActive()||CastleTutorialLive()))return;
 ++TutorialPointer::paints();
	int imgIdx = IMG_HAND1 + (hFrame % 7 < 5 ? 0 : (hFrame % 7 - 4));

	DrawImage(imgArray[imgIdx * 4 + 2], imgArray[imgIdx * 4 + 3], imgArray[imgIdx * 4 + 0], imgArray[imgIdx * 4 + 1], x + (float)(hFrame % 7 < 5 ? 0 : (hFrame % 7 == 5 ? 1 : 0)) * _2X * zoom, y - (float)(hFrame % 7 < 5 ? 0 : (hFrame % 7 == 5 ? -4 : -3)) * _2X * zoom, false, false, false, false, false, zoom, sprite[COMMON_IMG], COMMON_IMG);
}
// Target coordinates describe the fingertip, independent of the atlas frame.
// Do not apply DrawHand's legacy bounce: the tip must stay on the target.
void DrawHandAtTarget(int x, int y, int frame, float zoom)
{
 if(!TutorialPointer::allowed(RailStoryActive()||CastleTutorialLive()))return;
 ++TutorialPointer::paints();
	const int phase = frame % 7;
	const int hand = phase < 5 ? 0 : phase - 4;
	static const int tip[3][2] = {{17,3},{12,1},{16,13}};
	const int img = IMG_HAND1 + hand;
	DrawImage(imgArray[img*4+2], imgArray[img*4+3],
		imgArray[img*4], imgArray[img*4+1],
		(int)roundf(x-tip[hand][0]*_2X*zoom),
		(int)roundf(y+tip[hand][1]*_2X*zoom),
		false,false,false,false,false,zoom,sprite[COMMON_IMG],COMMON_IMG);
}

void DrawEmptyBox(int x, int y, int w, int h)
{
	int i;
	MemRectBoth(x, y, w, h, 0x00295E, 0x000F34);
	for (i = 0; i < 4; i++)
		MemRect(x + (i % 2) * (w - 1 * _2X), y - (i / 2) * (h - 1 * _2X), 1 * _2X, 1 * _2X, 0x043B74);
}

void BoxInfoDraw(int boxType, int x, int y, float zoom)
{
	int i;
	int plusY = 32 * _2X;
	float width;


	DrawBox(boxType, x + (float)POPUPWINDOWSIZE_X / 2 * zoom, y + plusY - (float)64 * _2X * zoom, boxNeutralAnimation[((frame / (MOTIONDIV * 2 * 2)) % 4)], LEFT, false, true, false, true, 2.0f * zoom);
	CenterText(TEXT_ITEMNAME_BOX + boxType, x + (float)POPUPWINDOWSIZE_X / 2 * zoom, y + plusY - (float)72 * _2X * zoom, zoom);

	//골드
	MemRect(x + (float)12 * _2X * zoom, y + plusY - (float)140 * _2X * zoom + (float)24 * _2X * 2 * zoom, (float)(POPUPWINDOWSIZE_X - 32 * _2X) * zoom, (float)(24 * _2X) * zoom, 0xFFFFFF);
	DrawRouletteNumIcon(GetBoxGold(boxType), ICON_GOLD, x + (float)16 * _2X * zoom, y + plusY - (float)(142 * _2X - 24 * _2X * 2) * zoom, false, LEFT, zoom);
	DrawPercent(boxDropPercent[boxType][BOXDROP_COIN], x + (float)292 * _2X * zoom, y + plusY - (float)(142 * _2X - 24 * _2X * 2 + 6 * _2X) * zoom, zoom, RIGHT);

	//골드백
	MemRect(x + (float)12 * _2X * zoom, y + plusY - (float)140 * _2X * zoom + (float)24 * _2X * 1 * zoom, (float)(POPUPWINDOWSIZE_X - 32 * _2X) * zoom, (float)(24 * _2X) * zoom, 0xEEEEEE);
	width = DrawRouletteNumIcon(GetBoxGold(boxType), ICON_GOLD, x + (float)16 * _2X * zoom, y + plusY - (float)(142 * _2X - 24 * _2X * 1) * zoom, false, LEFT, zoom);
	DrawXNumGold(COINPER, x + (float)(12 + 8) * _2X * zoom + width, y + plusY - (float)144 * _2X * zoom + (float)24 * _2X * 1 * zoom, false, 0.6f * zoom, LEFT, false);
	DrawPercent(boxDropPercent[boxType][BOXDROP_COINBAG], x + (float)292 * _2X * zoom, y + plusY - (float)(142 * _2X - 24 * _2X * 1 + 6 * _2X) * zoom, zoom, RIGHT);

	//퀘스트 아이템
	MemRect(x + (float)12 * _2X * zoom, y + plusY - (float)140 * _2X * zoom + (float)24 * _2X * 0 * zoom, (float)(POPUPWINDOWSIZE_X - 32 * _2X) * zoom, (float)(24 * _2X) * zoom, 0xFFFFFF);
	DrawRouletteNumIcon(GetBoxQuestItem(boxType), GetItemIcon(questRequestItem[robin.quest * 3 + 0], questRequestItem[robin.quest * 3 + 1], questRequestItem[robin.quest * 3 + 2]), x + (float)16 * _2X * zoom, y + plusY - (float)(142 * _2X - 24 * _2X * 0) * zoom, false, LEFT, zoom);
	DrawPercent(boxDropPercent[boxType][BOXDROP_QUESTITEM], x + (float)292 * _2X * zoom, y + plusY - (float)(142 * _2X - 24 * _2X * 0 + 6 * _2X) * zoom, zoom, RIGHT);

	//퀘스트 아이템 백
	MemRect(x + (float)12 * _2X * zoom, y + plusY - (float)140 * _2X * zoom + (float)24 * _2X * -1 * zoom, (float)(POPUPWINDOWSIZE_X - 32 * _2X) * zoom, (float)(24 * _2X) * zoom, 0xEEEEEE);
	width = DrawRouletteNumIcon(GetBoxQuestItem(boxType), GetItemIcon(questRequestItem[robin.quest * 3 + 0], questRequestItem[robin.quest * 3 + 1], questRequestItem[robin.quest * 3 + 2]), x + (float)16 * _2X * zoom, y + plusY - (float)(142 * _2X - 24 * _2X * -1) * zoom, false, LEFT, zoom);
	DrawXNumGold(QUESTPER, x + (float)(12 + 8) * _2X * zoom + width, y + plusY - (float)144 * _2X * zoom + (float)24 * _2X * -1 * zoom, false, 0.6f * zoom, LEFT, false);
	DrawPercent(boxDropPercent[boxType][BOXDROP_QUESTITEMBAG], x + (float)292 * _2X * zoom, y + plusY - (float)(142 * _2X - 24 * _2X * -1 + 6 * _2X) * zoom, zoom, RIGHT);

	//하트 아이템
	MemRect(x + (float)12 * _2X * zoom, y + plusY - (float)140 * _2X * zoom + (float)24 * _2X * -2 * zoom, (float)(POPUPWINDOWSIZE_X - 32 * _2X) * zoom, (float)(24 * _2X) * zoom, 0xFFFFFF);
	DrawRouletteNumIcon(GetBoxHeartItem(boxType), ICON_HEART, x + (float)16 * _2X * zoom, y + plusY - (float)(142 * _2X - 24 * _2X * -2) * zoom, false, LEFT, zoom);
	DrawPercent(boxDropPercent[boxType][BOXDROP_HEART], x + (float)292 * _2X * zoom, y + plusY - (float)(142 * _2X - 24 * _2X * -2 + 6 * _2X) * zoom, zoom, RIGHT);

	//
	//for (i = 0; i < STAR10 + 1; i++) {
	//	if (boxDropPercent[boxType][BOXDROP_STAR1 + i] == 0)
	//		grayScale = 32;
	//	grayScale = 0;

	//}
}

void DrawBox(int boxType, int x, int y, int dirX, int motion, int solid, bool ani, bool opened, bool shadow, float zoom)
{
	if (shadow) {
		switch (boxType) {
		default:
			ShadowImage(40 * _2X, 16 * _2X, 26 * _2X, 1 * _2X, x - (float)40 * _2X / 2 * zoom, y + (float)12 * _2X * zoom, SHADOW_IMG, zoom);
			break;
		case BOX_CASTLE0:
		case BOX_CASTLE1:
		case BOX_CASTLE2:
		case BOX_CASTLE3:
		case BOX_CASTLE4:
		case BOX_CASTLE5:
		case BOX_CASTLE6:
		case BOX_CASTLE7:
		case BOX_CASTLE8:
		case BOX_CASTLE9:
		case BOX_CASTLE10:
		case BOX_CASTLE11:
		case BOX_CASTLE12:
		case BOX_CASTLE13:
		case BOX_CASTLE14:
		case BOX_CASTLE15:
		case BOX_CASTLE16:
		case BOX_CASTLE17:
		case BOX_CASTLE18:

		case BOX_REWARD0:
		case BOX_REWARD1:
		case BOX_REWARD2:
		case BOX_REWARD3:
		case BOX_REWARD4:
		case BOX_REWARD5:
		case BOX_REWARD6:
		case BOX_REWARD7:
			//성/보상 상자의 그림자는 2 배로 그린다. 그런데 가운데로 미는
			//값은 1 배 zoom 을 쓰고 있었다.
			//
			//크기와 자리가 다른 배율을 보면 그림자가 상자 밑이 아니라 한쪽으로
			//비켜 앉는다. 상자를 크게 그릴수록 더 벌어진다.
			{
				const float sz = 2.0f * zoom;

				ShadowImage(40 * _2X, 16 * _2X, 26 * _2X, 1 * _2X,
					x - (float)40 * _2X / 2 * sz, y + (float)12 * _2X * sz,
					SHADOW_IMG, sz);
			}
			break;
		}
	}

	switch (boxType) {
	case BOX_INGAME:
		DrawNeutral(OBJ_BOX0 + motion, x, y, dirX, zoom);
		break;
	default:
		/*
	case BOX_CASTLE0:
	case BOX_CASTLE1:
	case BOX_CASTLE2:
	case BOX_CASTLE3:
	case BOX_CASTLE4:
	case BOX_CASTLE5:
	case BOX_CASTLE6:
	case BOX_CASTLE7:
	case BOX_CASTLE8:
	case BOX_CASTLE9:
	case BOX_CASTLE10:
	case BOX_CASTLE11:
	case BOX_CASTLE12:
	case BOX_CASTLE13:
	case BOX_CASTLE14:
	case BOX_CASTLE15:
	case BOX_CASTLE16:
	case BOX_CASTLE17:
	case BOX_CASTLE18:

	case BOX_REWARD0:
	case BOX_REWARD1:
	case BOX_REWARD2:
	case BOX_REWARD3:
	case BOX_REWARD4:
	case BOX_REWARD5:
	case BOX_REWARD6:
	case BOX_REWARD7:
	*/
		DrawCastleBoxXY(boxType, motion == BOXSTATUS_OPENED ? true : false, dirX, x - (float)512 * zoom / 2, y + (float)512 * zoom, itemColor[frame % 6], zoom);
		break;
	}
}

#include "Data/ChestAtlasFrames.h"
void DrawChestAtlasFrame(int image,bool opened,int x,int top,bool mirrored,float zoom){
 if(image<BOX0_IMG||image>BOX32_IMG||zoom<=0)return;
 if(!sprite[image])LoadImg(image);if(!sprite[image])return;
 const int seam=ChestAtlasFrames::Seam(image-BOX0_IMG),sx=opened?seam:0,w=opened?1024-seam:seam;
 // Preserve the virtual 512px cell anchor in either drawing direction.
 const float shift=opened?(mirrored?0.f:(seam-512)*zoom):(mirrored?(512-seam)*zoom:0.f);
 DrawImageScale(w,512,sx,0,x+(int)std::round(shift),top,mirrored,0,0,0,0,zoom,zoom,sprite[image],image);
}
int ChestImageId(int detail){const int index=ChestCatalog::ImageIndex(detail);return index>=0?BOX0_IMG+index:-1;}
void DrawCastleBoxXY(int index,bool opened,int dirX,int x,int y,int color,float zoom){
 const int img=ChestImageId(index);if(img<0)return;
 SetAlpha(32-Abs(frame/2%32-16));SetColor(color);
 for(int i=0;i<4;++i)DrawChestAtlasFrame(img,opened,x+solidPosition[i*2]*3,y+solidPosition[i*2+1]*3,1-dirX,zoom);
 SetAlpha(32);SetColor(false);DrawChestAtlasFrame(img,opened,x,y,1-dirX,zoom);
}

void DrawCastleBox(OBJECT* pObj)
{

	bool openedImage = false;

	float drawZoom = pObj->zoom;
	float shakeX = 0;
	float shakeY = 0;
	int color;

	switch (pObj->motion)
	{
	case BOXSTATUS_OPENED:
		openedImage = true;
		break;

	case BOXSTATUS_OPENING:
		if (pObj->frame < 3)
		{
			openedImage = false;
			shakeX = ((pObj->frame & 1) ? 3 : -3) * _2X;
		}
		else if (pObj->frame < BOX_OPEN_CHANGE_FRAME)
		{
			openedImage = false;

			float t = (float)(pObj->frame - 3) / (float)(BOX_OPEN_CHANGE_FRAME - 3);
			drawZoom = pObj->zoom * (1.0f + 0.08f * t);
		}
		else
		{
			openedImage = true;

			float t = (float)(pObj->frame - BOX_OPEN_CHANGE_FRAME) / (float)(BOX_OPEN_FRAME - BOX_OPEN_CHANGE_FRAME);
			drawZoom = pObj->zoom * (1.08f - 0.08f * t);
		}
		break;

	case BOXSTATUS_CLOSING:
		if (pObj->frame < BOX_CLOSE_FRAME / 2)
		{
			openedImage = true;

			float t = (float)pObj->frame / (float)(BOX_CLOSE_FRAME / 2);
			drawZoom = pObj->zoom * (1.0f + 0.04f * t);
		}
		else
		{
			openedImage = false;

			float t = (float)(pObj->frame - BOX_CLOSE_FRAME / 2) / (float)(BOX_CLOSE_FRAME / 2);
			drawZoom = pObj->zoom * (1.04f - 0.04f * t);
		}
		break;

	case BOXSTATUS_APPEAR:
	case BOXSTATUS_CLOSED:
	default:
		openedImage = false;
		break;
	}

	float drawX =
		xOffset + pObj->x
		- (float)512 / 2 * drawZoom
		- rx
		+ shakeX;

	float drawY =
		STATUSWIN_Y + (rh - 4) * TSIZE
		- ry
		- (pObj->y - (float)512 * drawZoom - OBJIMGGAP + 16)
		+ shakeY;

	switch (pObj->etc)
	{
	default:
		color = castleBoxColor[castleOrder[robin.castle]];
		break;

	case BOX_CASTLE15:
	case BOX_CASTLE16:
	case BOX_CASTLE17:
	case BOX_CASTLE18:

	case BOX_REWARD0:
	case BOX_REWARD1:
	case BOX_REWARD2:
	case BOX_REWARD3:
	case BOX_REWARD4:
	case BOX_REWARD5:
	case BOX_REWARD6:
	case BOX_REWARD7:
		color = itemColor[frame % 10];
		break;
	}

	
	if (pObj->motion == BOXSTATUS_OPENING)
	{
		pObj->frame++;

		if (pObj->frame >= BOX_OPEN_FRAME)
		{
			pObj->frame = 0;
			pObj->motion = BOXSTATUS_OPENED;
		}
	}
	else if (pObj->motion == BOXSTATUS_CLOSING)
	{
		pObj->frame++;

		if (pObj->frame >= BOX_CLOSE_FRAME)
		{
			pObj->frame = 0;
			pObj->motion = BOXSTATUS_CLOSED;
		}
	}

	DrawCastleBoxXY(pObj->etc, openedImage, pObj->dirX, drawX, drawY, color, drawZoom);
}

void BoxDraw(OBJECT* pObj)
{
	switch (pObj->etc) {
	case BOX_INGAME:
		DrawNeutral(OBJ_BOX0 + pObj->motion, xOffset + pObj->x, STATUSWIN_Y + (rh - 4) * TSIZE - ry - (pObj->y - OBJIMGGAP), pObj->dirX, pObj->zoom);
		break;
	default:
	/*
	case BOX_CASTLE0:
	case BOX_CASTLE1:
	case BOX_CASTLE2:
	case BOX_CASTLE3:
	case BOX_CASTLE4:
	case BOX_CASTLE5:
	case BOX_CASTLE6:
	case BOX_CASTLE7:
	case BOX_CASTLE8:
	case BOX_CASTLE9:
	case BOX_CASTLE10:
	case BOX_CASTLE11:
	case BOX_CASTLE12:
	case BOX_CASTLE13:
	case BOX_CASTLE14:
	case BOX_CASTLE15:
	case BOX_CASTLE16:
	case BOX_CASTLE17:
	case BOX_CASTLE18:

	case BOX_REWARD0:
	case BOX_REWARD1:
	case BOX_REWARD2:
	case BOX_REWARD3:
	case BOX_REWARD4:
	case BOX_REWARD5:
	case BOX_REWARD6:
	case BOX_REWARD7:
	*/
		DrawCastleBox(pObj);
		break;
	}
}

#include "RaidRegionScenery.inc"

// Keep the exact scanline mask, but submit one polygon instead of a Sprite
// for every rounded-edge scanline. Reuse the existing white-geometry pool.
static void CardSurfaceMesh(int x,int top,int w,int h,int radius,int shape,int color){
 if(!texture[MEMRECT_IMG])LoadImg(MEMRECT_IMG);
 static std::vector<cocos2d::V3F_C4B_T2F> vertices;
 static std::vector<unsigned short> indices;
 vertices.clear();indices.clear();
 const unsigned char alpha=(unsigned char)(m_lgrpAlpha*255/32);
 const float tint=texture[MEMRECT_IMG]->hasPremultipliedAlpha()?alpha/255.f:1.f;
 const cocos2d::Color4B fill((unsigned char)(((color>>16)&255)*tint),(unsigned char)(((color>>8)&255)*tint),(unsigned char)((color&255)*tint),alpha);
 const cocos2d::Tex2F uv(.5f/texture[MEMRECT_IMG]->getPixelsWide(),.5f/texture[MEMRECT_IMG]->getPixelsHigh());
 const auto rect=[&](int left,int upper,int width,int height){
  if(AdaptiveUi::centeredMenu()&&!AdaptiveUi::inWorld()&&!AdaptiveUi::state().bypass&&gRenderTarget==gScreenBuffer&&left==0&&upper==DY&&width==DX&&height==DY){left=AdaptiveUi::sceneLeft();width=AdaptiveUi::sceneWidth();}
  if(HitZoomOn()){HitZoomPoint(&left,&upper);width=(int)(width*hitZoom);height=(int)(height*hitZoom);}
#ifdef CLIPPING
  if(left<clipX){width+=left-clipX;left=clipX;}if(left+width>clipX2)width=clipX2-left;
  if(upper>clipY){height-=upper-clipY;upper=clipY;}if(upper-height<clipY2)height=upper-clipY2;
#endif
  if(width<=0||height<=0)return;
  const unsigned short first=(unsigned short)vertices.size();
  const float xy[4][2]={{(float)left,(float)upper},{(float)(left+width),(float)upper},{(float)(left+width),(float)(upper-height)},{(float)left,(float)(upper-height)}};
  for(const auto& p:xy){cocos2d::V3F_C4B_T2F v;v.vertices={p[0],p[1],0};v.colors=fill;v.texCoords=uv;vertices.push_back(v);}
  for(int i:{0,1,2,0,2,3})indices.push_back(first+i);
 };
 const int r=Max(0,Min(radius,Min(w,h)/3));
 if(!r)rect(x,top,w,h);
 else {
  rect(x,top-r,w,h-2*r);
  for(int row=0;row<r;++row){
   const float d=r-row-.5f;
   const int cut=shape==0?Max(0,(int)(r-std::sqrt(Max(0.f,r*r-d*d)))):r-row;
   const int right=shape==3?0:cut;
   rect(x+cut,top-row,w-cut-right,1);rect(x+right,top-h+row+1,w-cut-right,1);
  }
 }
 if(vertices.empty())return;
 if(!texture[MERGE_SOLID_RECTS_IMG]){texture[MERGE_SOLID_RECTS_IMG]=texture[MEMRECT_IMG];texture[MERGE_SOLID_RECTS_IMG]->retain();}
 LoadSpriteFromTexture(MERGE_SOLID_RECTS_IMG);auto* sp=renderSprite[getSpriteIdx];
 sp->cocos2d::Node::setContentSize({(float)DX,(float)DY});sp->setAnchorPoint({0,0});sp->setPosition({0,0});sp->setScale(1);sp->setColor(cocos2d::Color3B::WHITE);sp->setOpacity(255);
 cocos2d::TrianglesCommand::Triangles triangles;
 triangles.verts=vertices.data();triangles.indices=indices.data();triangles.vertCount=(int)vertices.size();triangles.indexCount=(int)indices.size();
 cocos2d::PolygonInfo info;info.setTriangles(triangles);info.setRect(cocos2d::Rect(0,0,(float)DX,(float)DY));
 sp->setPolygonInfo(info);AfterSpriting(sp);
}

namespace {
struct UiSolidBatchState {
 int depth=0;
 std::vector<cocos2d::V3F_C4B_T2F> vertices;
 std::vector<unsigned short> indices;
};
UiSolidBatchState& uiSolidBatchState(){static UiSolidBatchState s;return s;}
}
void BeginUiSolidBatch(){
 auto& s=uiSolidBatchState();if(s.depth++==0){s.vertices.clear();s.indices.clear();}
}
static bool CollectUiSolidRect(int x,int top,int w,int h,int color){
 auto& s=uiSolidBatchState();if(!s.depth)return false;
 if(w<=0||h<=0)return true;
 if(!texture[MEMRECT_IMG])LoadImg(MEMRECT_IMG);
 CCASSERT(s.vertices.size()+4<65536,"UI geometry batch exceeds native index range");
 const unsigned short first=(unsigned short)s.vertices.size();
 const unsigned char alpha=(unsigned char)(m_lgrpAlpha*255/32);
 const float premultiply=texture[MEMRECT_IMG]->hasPremultipliedAlpha()?alpha/255.f:1.f;
 const cocos2d::Color4B fill((unsigned char)(((color>>16)&255)*premultiply),(unsigned char)(((color>>8)&255)*premultiply),(unsigned char)((color&255)*premultiply),alpha);
 const cocos2d::Tex2F uv(.5f/texture[MEMRECT_IMG]->getPixelsWide(),.5f/texture[MEMRECT_IMG]->getPixelsHigh());
 const float xy[4][2]={{(float)x,(float)top},{(float)(x+w),(float)top},{(float)(x+w),(float)(top-h)},{(float)x,(float)(top-h)}};
 for(const auto& p:xy){cocos2d::V3F_C4B_T2F v;v.vertices={p[0],p[1],0};v.colors=fill;v.texCoords=uv;s.vertices.push_back(v);}
 for(int i:{0,1,2,0,2,3})s.indices.push_back(first+i);
 return true;
}
void EndUiSolidBatch(){
 auto& s=uiSolidBatchState();CCASSERT(s.depth>0,"Unbalanced UI geometry scope");if(--s.depth||s.vertices.empty())return;
 if(!texture[MERGE_SOLID_RECTS_IMG]){texture[MERGE_SOLID_RECTS_IMG]=texture[MEMRECT_IMG];texture[MERGE_SOLID_RECTS_IMG]->retain();}
 LoadSpriteFromTexture(MERGE_SOLID_RECTS_IMG);auto* sp=renderSprite[getSpriteIdx];
 sp->cocos2d::Node::setContentSize({(float)DX,(float)DY});sp->setAnchorPoint({0,0});sp->setPosition({0,0});sp->setScale(1);sp->setColor(cocos2d::Color3B::WHITE);sp->setOpacity(255);
 cocos2d::TrianglesCommand::Triangles triangles;triangles.verts=s.vertices.data();triangles.indices=s.indices.data();triangles.vertCount=(int)s.vertices.size();triangles.indexCount=(int)s.indices.size();
 cocos2d::PolygonInfo info;info.setTriangles(triangles);info.setRect(cocos2d::Rect(0,0,(float)DX,(float)DY));sp->setPolygonInfo(info);AfterSpriting(sp);
}

// Cache only explicitly static icon painters, never text, ownership-dependent
// hero art, fades or animation. Separate RGB/coverage captures preserve the
// original straight-alpha compositing over arbitrary moving backgrounds.
static bool DrawCachedUiVisual(const std::string& key,int x,int top,int width,int height,bool allowCreate,const std::function<void(int,int,bool)>& paint){
 static const bool disabled=getenv("CS_UI_NO_ART_CACHE")!=nullptr;
 if(uiSolidBatchState().depth)return false;
 if(disabled||uiStaticCapture||m_lgrpAlpha!=32||width<=0||height<=0||width>512||height>512||gRenderTarget!=gScreenBuffer||HitZoomOn()||AdaptiveUi::enabled()||AdaptiveUi::inWorld()||AdaptiveUi::popupAnimating()||AdaptiveUi::panning()||AdaptiveUi::movingControls()||uiSceneMotionX!=0||uiSceneMotionY!=0)return false;
 static cocos2d::GLProgram* program=nullptr;
 if(!program){program=cocos2d::GLProgram::createWithByteArrays(cocos2d::ccPositionTextureColor_noMVP_vert,R"(
varying vec4 v_fragmentColor;
varying vec2 v_texCoord;
uniform sampler2D uCoverage;
uniform vec2 uExtent;
uniform vec2 uOrigin;
uniform vec2 uSize;
uniform vec4 uClip;
void main(){
 vec2 uv=v_texCoord/uExtent;
 vec2 p=uOrigin+vec2(uv.x,uv.y-1.0)*uSize;
 if(p.x<uClip.x||p.x>=uClip.z||p.y>uClip.y||p.y<=uClip.w)discard;
 gl_FragColor=vec4(texture2D(CC_Texture0,v_texCoord).rgb,texture2D(uCoverage,v_texCoord).r)*v_fragmentColor;
})");if(program)program->retain();else return false;}
 struct Entry {cocos2d::RenderTexture* rgb=nullptr; cocos2d::RenderTexture* coverage=nullptr;};
 static std::map<std::string,Entry> cache;
 auto found=cache.find(key);
 const int pad=std::max(4,UiAction::Sizing::px(UiAction::Sizing::InkOutline,DX/640.f)+3),w=width+pad*2,h=height+pad*2;
 if(found==cache.end()){
  if(!allowCreate||cache.size()>=128)return false;
  Entry e;e.rgb=cocos2d::RenderTexture::create(w,h);e.coverage=cocos2d::RenderTexture::create(w,h);if(!e.rgb||!e.coverage)return false;
  e.rgb->retain();e.coverage->retain();
  const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2,col=baseColor,gray=grayScale;
  uiStaticCapture=true;
  PushRenderTarget(e.rgb,nullptr,true);SetSectionClip(0,h,w,h,true);paint(pad,h-pad,false);PopRenderTarget();
  uiCoverageCapture=true;
  PushRenderTarget(e.coverage,nullptr,true);SetSectionClip(0,h,w,h,true);paint(pad,h-pad,true);PopRenderTarget();
  uiStaticCapture=uiCoverageCapture=false;clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;SetColor(col);grayScale=gray;
  found=cache.emplace(key,e).first;
  if(uiEquipmentPrewarming)++uiEquipmentWarmCreated;
 }
 if(uiEquipmentPrewarming)return true;
 static std::vector<cocos2d::Sprite*> pool;static unsigned stamp=~0u;static size_t slot=0;
 const unsigned frame=cocos2d::Director::getInstance()->getTotalFrames();if(stamp!=frame){stamp=frame;slot=0;}
 const auto& entry=found->second;auto* tex=entry.rgb->getSprite()->getTexture();tex->setAliasTexParameters();entry.coverage->getSprite()->getTexture()->setAliasTexParameters();
 if(slot==pool.size()){auto* q=cocos2d::Sprite::createWithTexture(tex);q->retain();q->setGLProgramState(cocos2d::GLProgramState::create(program));pool.push_back(q);}
 auto* q=pool[slot++];q->setTexture(tex);q->setFlippedY(true);q->setAnchorPoint({0,1});q->setTextureRect(cocos2d::Rect(0,0,(float)w,(float)h));q->setPosition({(float)(x-pad),(float)(top+pad)});q->setScale(1);q->setColor(cocos2d::Color3B::WHITE);q->setOpacity(255);q->setBlendFunc(cocos2d::BlendFunc::ALPHA_PREMULTIPLIED);
 auto* state=q->getGLProgramState();state->setUniformTexture("uCoverage",entry.coverage->getSprite()->getTexture());state->setUniformVec2("uExtent",{w/(float)tex->getPixelsWide(),h/(float)tex->getPixelsHigh()});state->setUniformVec2("uOrigin",{(float)(x-pad),(float)(top+pad)});state->setUniformVec2("uSize",{(float)w,(float)h});state->setUniformVec4("uClip",{(float)clipX,(float)clipY,(float)clipX2,(float)clipY2});
 AuditDrawnTexture(tex);AdaptiveUi::visit(q);return true;
}
static bool DrawCachedUiArtwork(const UiAction::Icon& art,int x,int top,int size,bool enabled){
 if(!art.staticArtwork||size>256)return false;
 std::ostringstream key;key<<"icon:"<<(uintptr_t)art.paint<<':'<<(uintptr_t)art.legacyPaint<<':'<<art.image<<':'<<art.tag<<':'<<size<<':'<<enabled<<':'<<DX;
 return DrawCachedUiVisual(key.str(),x,top,size,size,uiEquipmentPrewarming,[&](int left,int upper,bool coverage){DrawUiOutlinedIcon(art,left,upper,size,coverage||enabled);});
}
int WarmStaticUiArtwork(const UiAction::Icon& art,int size){
 if(AdaptiveUi::enabled()||gRenderTarget!=gScreenBuffer)return 0;
 const int alpha=m_lgrpAlpha,col=baseColor,gray=grayScale,before=uiEquipmentWarmCreated;
 SetAlpha(32);SetColor(0);grayScale=0;uiEquipmentPrewarming=true;
 DrawCachedUiArtwork(art,0,size,size,true);
 uiEquipmentPrewarming=false;SetAlpha(alpha);SetColor(col);grayScale=gray;return uiEquipmentWarmCreated-before;
}
void WarmEquipmentUiSurfaces(){
 if(AdaptiveUi::enabled()||gRenderTarget!=gScreenBuffer)return;
 static bool complete=false;if(complete)return;
 const int alpha=m_lgrpAlpha,col=baseColor,gray=grayScale;
 SetAlpha(32);SetColor(0);grayScale=0;uiEquipmentPrewarming=true;
 const int cell=(AdaptiveUi::menuWidth()-72)/6;
 const int sizes[][2]={{(int)(240.f*(cell/240.f)),(int)(332.f*(cell/240.f))},{72,72},{48,48}};
 for(const auto& size:sizes)for(int rank=1;rank<=6;++rank)for(int selected=0;selected<2;++selected)
  DrawIllustratedCardFrame(0,size[1],size[0],size[1],rank,selected!=0,ITEM_SWORD,rank-1,-1);
 uiEquipmentPrewarming=false;SetAlpha(alpha);SetColor(col);grayScale=gray;complete=true;
 if(const char* path=getenv("CS_UI_CACHE_PROFILE"))if(FILE* f=fopen(path,"a")){fprintf(f,"equipment startup_entries=%d list=%dx%d preview=72,48\n",uiEquipmentWarmCreated,sizes[0][0],sizes[0][1]);fclose(f);}
}

// Lightweight UI skin. One pooled quad per panel; no bitmap mockups in the UI.
#include "Data/CastleRoomUpgrades.h"
static int sReferencePanel=0;
static bool DrawRenewalPanelRaw(int x,int y,int w,int h,int fill,int edge){
 return DrawUiPanel(x,y,w,h,fill,edge,ContentPanel);
}

// Static menu surfaces share a bounded raster cache. Dynamic labels, prices,
// characters and hit regions are still drawn/registered every frame.
bool DrawRenewalPanel(int x,int y,int w,int h,int fill,int edge){
 if(IsOffscreenTarget()||!LobbySectionOwnsPopups())return DrawRenewalPanelRaw(x,y,w,h,fill,edge);
 if(w<2||h<2||x+w<=clipX||x>=clipX2||y<=clipY2||y-h>=clipY)return true;
 struct Entry {int w=0,h=0,fill=0,edge=0,style=0,used=-1;cocos2d::RenderTexture* target=nullptr;};
 static Entry entries[64];static size_t bytes=0;
 static std::vector<cocos2d::Sprite*> images;static int imageFrame=-1,slot=0;
 Entry* found=nullptr;
 for(auto& e:entries)if(e.target&&e.w==w&&e.h==h&&e.fill==fill&&e.edge==edge&&e.style==sReferencePanel){found=&e;break;}
 const size_t needed=(size_t)w*h*4,limit=8*1024*1024;
 if(!found){
  if(needed>limit)return DrawRenewalPanelRaw(x,y,w,h,fill,edge);
  while(bytes+needed>limit){
   Entry* oldest=nullptr;for(auto& e:entries)if(e.target&&e.used!=frame&&(!oldest||e.used<oldest->used))oldest=&e;
   if(!oldest)return DrawRenewalPanelRaw(x,y,w,h,fill,edge);
   bytes-=(size_t)oldest->w*oldest->h*4;oldest->target->release();*oldest=Entry();
  }
  for(auto& e:entries)if(!e.target){found=&e;break;}
  if(!found){
   for(auto& e:entries)if(e.used!=frame&&(!found||e.used<found->used))found=&e;
   if(!found)return DrawRenewalPanelRaw(x,y,w,h,fill,edge);
   bytes-=(size_t)found->w*found->h*4;found->target->release();*found=Entry();
  }
  found->target=cocos2d::RenderTexture::create(w,h);
  if(!found->target)return DrawRenewalPanelRaw(x,y,w,h,fill,edge);
  found->target->retain();found->w=w;found->h=h;found->fill=fill;found->edge=edge;found->style=sReferencePanel;bytes+=needed;
  const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2,alpha=m_lgrpAlpha;
  PushRenderTarget(found->target,nullptr,true);SetSectionClip(0,h,w,h,true);SetAlpha(ALPHA_MAX);
  const bool ok=DrawRenewalPanelRaw(0,h,w,h,fill,edge);
  PopRenderTarget();clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;SetAlpha(alpha);
  if(!ok){bytes-=needed;found->target->release();*found=Entry();return false;}
 }
 found->used=frame;
 if(imageFrame!=frame){imageFrame=frame;slot=0;}
 if(slot>=(int)images.size()){
  auto* image=cocos2d::Sprite::createWithTexture(found->target->getSprite()->getTexture());image->retain();images.push_back(image);
 }
 auto* image=images[slot++];image->setTexture(found->target->getSprite()->getTexture());image->setFlippedY(true);
 const int left=Max(x,clipX),right=Min(x+w,clipX2),top=Min(y,clipY),bottom=Max(y-h,clipY2);
 image->setTextureRect(cocos2d::Rect(left-x,bottom-(y-h),right-left,top-bottom));image->setAnchorPoint({0,1});
 image->setPosition({(float)left,(float)top});image->setOpacity(m_lgrpAlpha*255/32);AuditDrawnTexture(image->getTexture());AdaptiveUi::visit(image);return true;
}

void DrawMenuReferencePanel(int x,int top,int w,int h,int kind,int fill,int edge){
 if(AdaptiveUi::centeredMenu()&&x==0&&w==DX){x=AdaptiveUi::menuLeft();w=AdaptiveUi::menuWidth();}
 (void)kind;(void)fill;(void)edge;DrawUiRetroSurface(x,top,w,h,false,true);
}

void DrawMenuBackdropCrop(cocos2d::Texture2D*,int,int,int,int,int,int,int,int);
void DrawMenuRoomBackdrop(int x,int top,int w,int h,int castle,int room){
 if(w<=0||h<=0)return;
 if(x<=0&&x+w>=DX){x=12;w=DX-24;}
 const int img=MENU_RENEWAL_ROOM_IMG;
 if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto size=sprite[img]->getTexture()->getContentSizeInPixels();
 const int stripH=(int)size.height/3,strip=castle==0?2:room==0?1:0;
 const float scale=Max(w/size.width,h/(float)stripH);
 const int sw=Min((int)size.width,(int)(w/scale)),sh=Min(stripH,(int)(h/scale));
 const int sx=((int)size.width-sw)/2,sy=strip*stripH+(stripH-sh)/2;
 const int color=baseColor,alpha=m_lgrpAlpha;
 SetColor(0);
 DrawMenuBackdropCrop(sprite[img]->getTexture(),sx,sy,sw,sh,x,top,w,h);
 SetColor(color);SetAlpha(4);MemRect(x,top,w,h,0x092B30);SetAlpha(alpha);
}

void DrawMenuPlaque(const char* text,int x,int top,int w,int h,float size){
 SetFontColor(0xC8C4B7);
 FittedTextStrSolid(text,x+w/2,top-h/2+14,w-24,Max(24,h),size,CENTER,false);
}

// Shared menu navigation: one large, left-aligned back action.
// Google Material Icons arrow_back (Apache-2.0), rasterized from its 24px path.
void DrawMenuBackArrow(int x,int top,int size,int){
 UiSolidBatch solids;
 static const float points[][2]={{20,11},{7.83f,11},{13.42f,5.41f},{12,4},{4,12},{12,20},{13.41f,18.59f},{7.83f,13},{20,13}};
 const int ink=baseColor?baseColor:0xFFFFFF;
 for(int row=0;row<size;++row){
  const float sy=(row+.5f)*24.f/size;float lo=24,hi=0;
  for(int i=0,j=8;i<9;j=i++){
   const auto& a=points[j];const auto& b=points[i];
   if((a[1]>sy)!=(b[1]>sy)){const float at=a[0]+(sy-a[1])*(b[0]-a[0])/(b[1]-a[1]);lo=std::min(lo,at);hi=std::max(hi,at);}
  }
  const int l=(int)std::ceil(lo*size/24.f-.5f),r=(int)std::ceil(hi*size/24.f-.5f);
  if(r>l)MemRect(x+l,top-row,r-l,1,ink);
 }
}
void DrawMenuBackButton(int x,int top,int command){
 UiAction::Button back;back.surface=UiAction::Secondary;back.content=UiAction::IconText;
 back.sizeRole=UiAction::HeaderToolSize;back.command=command;back.primary.paint=DrawMenuBackArrow;
 if(AdaptiveUi::enabled()&&top>=DY-100){
  const int edge=(int)std::ceil(AdaptiveUi::minimumTouch());
  DrawUiActionButton(AdaptiveUi::centeredMenu()?AdaptiveUi::menuLeft()+12:x,DY-66,std::max(56,edge),std::max(56,edge),back);
 }else DrawUiActionButton(x,top,56*(DX/640.f),56*(DX/640.f),back);
}
// Rectangular, source-cropped background quads never bleed across window chrome.
void DrawMenuBackdropCrop(cocos2d::Texture2D* texture,int sx,int sy,int sw,int sh,int x,int top,int w,int h){
 DrawMenuBackdropCrop(texture,sx,sy,sw,sh,x,top,w,h,false);
}
void DrawMenuBackdropCrop(cocos2d::Texture2D* texture,int sx,int sy,int sw,int sh,int x,int top,int w,int h,bool mirror){
 if(!texture||w<=0||h<=0||sw<=0||sh<=0)return;
 const int left=Max(x,clipX),right=Min(x+w,clipX2),upper=Min(top,clipY),lower=Max(top-h,clipY2);
 if(left>=right||upper<=lower)return;
 static std::vector<cocos2d::Sprite*> quads;static unsigned stamp=~0u;static int slot=0;
 // Gameplay animation can stop on defeat or a modal. Queued draw commands
 // still need a fresh pool cursor on every renderer frame.
 const unsigned renderFrame=cocos2d::Director::getInstance()->getTotalFrames();
 if(stamp!=renderFrame){stamp=renderFrame;slot=0;}
 if(slot>=(int)quads.size()){auto* q=cocos2d::Sprite::createWithTexture(texture);q->retain();quads.push_back(q);}
 auto* q=quads[slot++];q->setTexture(texture);q->setFlippedY(false);q->setFlippedX(mirror);
 const float zx=sw/(float)w,zy=sh/(float)h;
 const float sourceX=sx+(mirror?sw-(right-x)*zx:(left-x)*zx);
 q->setTextureRect(cocos2d::Rect(sourceX,sy+(top-upper)*zy,(right-left)*zx,(upper-lower)*zy));
 q->setAnchorPoint({0,1});q->setPosition({(float)left,(float)upper});q->setScaleX(1/zx);q->setScaleY(1/zy);
 q->setColor(baseColor?cocos2d::Color3B((baseColor>>16)&255,(baseColor>>8)&255,baseColor&255):cocos2d::Color3B::WHITE);
 q->setGLProgram(cocos2d::GLProgramCache::getInstance()->getGLProgram(grayScale?"grayscale":cocos2d::GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP));
 q->setOpacity(m_lgrpAlpha*255/32);AuditDrawnTexture(texture);VisitConversationSceneSprite(q);
}
void DrawCastleMenuBackdrop(int x,int top,int w,int h,int castle){
 MergeRouletteCastleMenuBackdrop(Max(0,Min(9,castle)),x,top,w,h);
}

// Every castle has its own fitting room, including the painted circular dais.
void DrawHeroCastleBackdrop(int x,int top,int w,int h,int castle,bool grounded){
 castle=Max(0,Min(9,castle));
 static cocos2d::Texture2D* rooms[10]={};
 if(!rooms[castle]){
  char name[128];snprintf(name,sizeof(name),"res/menu_renewal-dressing-v3-castle-%02d.png",castle+1);
  const auto path=cocos2d::FileUtils::getInstance()->fullPathForFilename(name);
  if(!path.empty())rooms[castle]=cocos2d::Director::getInstance()->getTextureCache()->addImage(path);
 }
 auto* room=rooms[castle];
 if(!room){DrawMenuRoomBackdrop(x,top,w,h,1,1);return;}
 room->setAntiAliasTexParameters();
 const auto size=room->getContentSizeInPixels();const int tw=(int)size.width,th=(int)size.height;
 const float scale=Max(w/(float)tw,h/(float)th);
 const int sw=Min(tw,(int)(w/scale)),sh=Min(th,(int)(h/scale));
 DrawMenuBackdropCrop(room,(tw-sw)/2,grounded?th-sh:(th-sh)/2,sw,sh,x,top,w,h);
}

// Only the newly authored portrait library supplies surfaces and UI icons.
void portraitSkin(int kind,const Box& b,bool sliced=true){
 (void)sliced;DrawUiRetroSurface(b.x,b.y,b.w,b.h,kind==3,true);
}
void portraitGlyph(int glyph,const Box& b){
 if(glyph==8){const int n=std::min(b.w,b.h);DrawUiSettingsArtwork(b.x+(b.w-n)/2,b.y-(b.h-n)/2,n,0);return;}
 // Premium currency always uses the same blue diamond as prices and reward chips.
 if(glyph==6||glyph==7||glyph==3){const int size=std::min(b.w,b.h);DrawUiCurrencyArtwork(glyph==6?UiAction::GoldResource:glyph==7?UiAction::GemResource:UiAction::EnergyResource,b.x+(b.w-size)/2,b.y-(b.h-size)/2,size);return;}
 const int img=PORTRAIT_ICONS_IMG;if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto size=sprite[img]->getTexture()->getContentSizeInPixels();
 const int cw=(int)size.width/4,ch=(int)size.height/3;
 static const int bounds[12][4]={{77,131,323,312},{78,102,291,312},{56,102,270,320},{67,106,247,322},{95,70,303,292},{71,83,297,282},{59,75,264,284},{40,80,277,285},{77,36,324,282},{44,15,296,294},{22,44,296,282},{21,53,292,278}};
 const auto& q=bounds[std::max(0,std::min(11,glyph))];const int w=q[2]-q[0],h=q[3]-q[1];
 const float z=std::min(b.w/(float)w,b.h/(float)h);
 artCut(img,{(glyph%4)*cw+q[0],(glyph/4)*ch+q[1],w,h},
  {b.x+(int)((b.w-w*z)*.5f),b.y-(int)((b.h-h*z)*.5f),(int)(w*z),(int)(h*z)});
}
bool enemyBoardTint=false;   //공성전: 상대의 판은 붉은 칸으로 그린다
int drawnPortraitGridTiles=0;
void portraitTile(const Box& b,float angle,bool warehouse){
 ++drawnPortraitGridTiles;
 if(warehouse&&angle==0){DrawUiPanel(b.x,b.y,b.w,b.h,0x292D32,0x6B727B,NeutralPanel);return;}
 const int depthColor=enemyBoardTint?0x5A1E22:0x24464E,faceColor=enemyBoardTint?0xFF7C72:0xD0FFFF;
 const int img=PORTRAIT_UI_FIRST_IMG+1;if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto size=sprite[img]->getTexture()->getContentSizeInPixels();
 const int depth=std::max(2,(int)(3*DX/640.f)),previous=baseColor;
 Box face={b.x+1,b.y-1,b.w-2,b.h-depth-1};
 if(enemyBoardTint&&angle==0){   //상대의 칸: 붉은 테두리의 어두운 붉은 칸. 사각형 몇 개라 가볍다.
  SolidRects batch;const int edge=std::max(2,(int)(2*DX/640.f));
  mergeRect(face.x,face.y,face.w,face.h+depth,0xC9362F);
  mergeRect(face.x+edge,face.y-edge,face.w-2*edge,face.h+depth-2*edge,0x3A1217);
  return;
 }
 if(angle!=0){
  const float z=std::min(face.w/size.width,face.h/size.height);
  SetColor(depthColor);
  RotateImage((int)size.width,(int)size.height,0,0,face.x+face.w/2,face.y-face.h/2-depth,false,angle,0,0,z,cocos2d::Vec2(.5f,.5f),sprite[img],img);
  SetColor(faceColor);
  RotateImage((int)size.width,(int)size.height,0,0,face.x+face.w/2,face.y-face.h/2,false,angle,0,0,z,cocos2d::Vec2(.5f,.5f),sprite[img],img);
 }else{
  const MergeCastleArt::Rect source={0,0,(int)size.width,(int)size.height};
  SetColor(depthColor);nineSlice(img,source,{face.x,face.y-depth,face.w,face.h},38);
  SetColor(faceColor);nineSlice(img,source,face,38);
 }
 SetColor(previous);
}
void portraitCog(const Box& b,float angle,int tint=0){
 const int img=PORTRAIT_ROULETTE_GEAR_IMG;if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto& f=MergeCastleArt::UiFrames[MergeCastleArt::Gear];
 const float z=std::min(b.w/(float)f.w,b.h/(float)f.h);
 const int previous=baseColor;SetColor(tint);
 RotateImage(f.w,f.h,f.x,f.y,b.x+b.w/2,b.y-b.h/2,false,angle,0,0,z,cocos2d::Vec2(.5f,.5f),sprite[img],img);
 SetColor(previous);
}
bool drawPortraitCastleAmbientImage(int img,const Box& b,bool mirror,float scale);
void portraitImage(int img,const Box& b,bool mirror=false){
 if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto size=sprite[img]->getTexture()->getContentSizeInPixels();
 const float z=std::min(b.w/size.width,b.h/size.height);
 const Box actual={b.x+(int)((b.w-size.width*z)*.5f),b.y-(int)((b.h-size.height*z)*.5f),(int)(size.width*z),(int)(size.height*z)};
 if(drawPortraitCastleAmbientImage(img,actual,mirror,z))return;
 DrawImage((int)size.width,(int)size.height,0,0,b.x+(int)((b.w-size.width*z)*.5f),
  b.y-(int)((b.h-size.height*z)*.5f),mirror,0,0,0,0,z,sprite[img],img);
}
void portraitDemonHeartIcon(const Box& b){
 const int cmf=CMF_NPC_HEART,pose=PO_C122_HEART;
 if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
 const auto* q=cmfMotionImgSize[cmf]+pose*4;
 const float z=std::min(b.w/(float)std::max(1,(int)q[2]),b.h/(float)std::max(1,(int)q[3]));
 const int previous=baseColor;SetColor(0);
 DrawCmfDetail(cmf,pose,b.x+b.w/2-(int)((q[0]+q[2]*.5f)*z),b.y-(int)((b.h-q[3]*z)*.5f)+(int)(q[1]*z),RIGHT,z,false,false);
 SetColor(previous);
}
void portraitHeroIcon(const Box& b){
 const int cmf=hero.cmf;if(cmf<0||cmf>=MAXCMF)return;
 if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
 const int pose=GetHeroLoopMotion(cmf,HEROLOOP_NEUTRAL,0);if(pose<0||pose>=cmf_m_cnt[cmf])return;
 const auto* bounds=cmfMotionImgSize[cmf]+pose*4;
 const float z=std::min((b.w-4.f*DX/640.f)/std::max(1,(int)bounds[2]),(b.h-4.f*DX/640.f)/std::max(1,(int)bounds[3]));
 const int x=b.x+b.w/2-(int)((bounds[0]+bounds[2]*.5f)*z);
 const int y=b.y-(int)((b.h-bounds[3]*z)*.5f)+(int)(bounds[1]*z);
 const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2,previous=baseColor;
 SetSectionClip(b.x,b.y,b.w,b.h,false);SetColor(0);
 DrawPlayer(&hero,pose,x,y,RIGHT,z,0,false,true);
 SetColor(previous);clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;
}
Box portraitBackdropBox(int ground){
 const float s=DX/640.f;const int fixedGround=ground-(int)portraitCameraY;
 const int img=PORTRAIT_NIGHT_IMG;if(!sprite[img])LoadImg(img);if(!sprite[img])return {0,0,0,0};
 const auto size=sprite[img]->getTexture()->getContentSizeInPixels();
 const float z=std::max(AdaptiveUi::sceneWidth()/size.width,(DY-70*s-fixedGround)/(.825f*size.height));
 return {-(int)std::fmod(visualCastleScrollSeconds()*110.f*s,std::max(1.f,size.width*z-AdaptiveUi::sceneWidth()+1)),
  fixedGround+(int)(size.height*.825f*z),(int)(size.width*z),(int)(size.height*z)};
}
int portraitBridgeTop=0,portraitBridgeBottom=0;
int portraitRailGround=0,portraitRailTop=0,portraitRailBottom=0;
void portraitArchBridge(int top,int bottom){
 portraitBridgeTop=portraitBridgeBottom=0;if(top<=bottom)return;
 const int region=std::max(0,std::min(14,StageBg::s_region)),img=StageBg::Img(StageBg::SlotRail);
 if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto& cycle=StageRailArt::Cycles[region];
 const int sourceTop=50,sourceWidth=cycle[1]-cycle[0],sourceHeight=cycle[3]-90-sourceTop;
 const float s=DX/640.f,z=.40f*s;
 const int period=std::max(1,(int)(sourceWidth*z)),offset=(int)std::fmod(visualCastleScrollSeconds()*110*s,(float)period);
 const int left=clipX,right=clipX2,upper=clipY,lower=clipY2,alpha=m_lgrpAlpha;
 clipY=std::min(clipY,top);clipY2=std::max(clipY2,bottom);
 auto* stone=sprite[img]->getTexture();
 // Raw source crops bypass the regional scrolling shader, preserving pier anchors.
 for(int x=-offset;x<AdaptiveUi::sceneWidth();x+=period)DrawMenuBackdropCrop(stone,cycle[0],sourceTop,sourceWidth,sourceHeight,x,top,(int)(sourceWidth*z+.5f),(int)(sourceHeight*z+.5f));
 const int pierTop=top-(int)(sourceHeight*z)+2;
 if(pierTop>bottom){
  static cocos2d::Texture2D* pier=nullptr;
  if(!pier)pier=cocos2d::Director::getInstance()->getTextureCache()->addImage("res/portrait-bridge-pier-mist.png");
  if(pier){
   const auto size=pier->getContentSizeInPixels();const float scale=.40f*s;
   const int width=(int)(size.width*scale),length=std::min((int)(size.height*scale),(int)((pierTop-bottom)*.98f));
   const int bands=24;
   for(int x=-offset-period;x<AdaptiveUi::sceneWidth();x+=period)for(int pillar=0;pillar<2;++pillar){
    const int center=x+pillar*period/2;
    for(int band=0;band<bands;++band){
     const int from=length*band/bands,to=length*(band+1)/bands;if(to<=from)continue;
     const float t=(band+.5f)/bands,fade=1-BaseCamp::ease(t,.15f,.96f);
     SetAlpha((int)(alpha*fade));
     DrawMenuBackdropCrop(pier,0,(int)(from/scale),(int)size.width,std::max(1,(int)((to-from)/scale)),center-width/2,pierTop-from,width,to-from);
    }
   }
  }
 }
 SetAlpha(alpha);clipX=left;clipX2=right;clipY=upper;clipY2=lower;
 portraitBridgeTop=top;portraitBridgeBottom=bottom;
}

void portraitRailForeground(int ground,float worldZoom);
float portraitRailGauge(float worldZoom);
// The front walking lane is one native 13px stone course shallower (14 -> 1).
constexpr int PortraitRailFrontDepth=1;
void portraitNight(int ground,float worldZoom=0,int bridgeBottom=0){
 const int savedX=clipX,savedY=clipY,savedX2=clipX2,savedY2=clipY2;
 AdaptiveUi::BackgroundScope continuousBackground;
 if(AdaptiveUi::inBackground())SetSectionClip(0,AdaptiveUi::sceneTop(DY),AdaptiveUi::sceneWidth(),AdaptiveUi::sceneTop(DY)-AdaptiveUi::sceneBottom(0),true);
 portraitBridgeTop=portraitBridgeBottom=0;
 const bool foregroundLane=!siegeActive;
 portraitRailGround=ground+(foregroundLane?PortraitGame::battleRailOffset(DX,portraitRailGauge(worldZoom)):0);
 portraitRailTop=portraitRailBottom=portraitRailGround;
 const float s=DX/640.f;
 const bool home=drawHandle==MD_LOBBY||drawHandle==MD_TITLE;
 if(home){
  RailDayDrawSky(ground);
  RailDayDrawClouds(ground); // Independent drifting layer behind the fixed skyline/castle.
  const int image=PORTRAIT_NIGHT_IMG;if(!sprite[image])LoadImg(image);
  const Box bg=portraitBackdropBox(ground);
  RailDayDrawBackdrop(image,bg.x,bg.y,bg.w,bg.h);
 }else{
  double sceneryHour=0.0;
  if(review&&std::getenv("CS_RAID_SCENERY_HOUR"))sceneryHour=std::atof(std::getenv("CS_RAID_SCENERY_HOUR"));
  DrawRaidRegionBackdrop(run.encounterScene(),ground,visualCastleScrollSeconds(),sceneryHour);
 }
 demonRealmBack(ground);
 {
  const bool sample=review&&std::getenv("CS_PORTRAIT_SAMPLE_ASSETS")&&std::getenv("CS_PORTRAIT_SAMPLE_ASSEMBLED")&&std::getenv("CS_PORTRAIT_SAMPLE_GROUND");
  const int road=sample?PORTRAIT_WHEEL_FIRST_IMG:PORTRAIT_RAIL_IMG;if(!sprite[road])LoadImg(road);
  if(sprite[road]){const auto q=sprite[road]->getTexture()->getContentSizeInPixels();const float rz=sample?DX/q.width:s;
   const char* rail=sample?std::getenv("CS_PORTRAIT_SAMPLE_RAIL_Y"):nullptr;
   const int top=portraitRailGround+(int)((rail?std::atof(rail):sample?q.height*.70f:26.f)*rz);
   portraitRailTop=top;portraitRailBottom=top-(int)(q.height*rz);
   if(!sample)portraitArchBridge(foregroundLane?ground-(int)(PortraitRailFrontDepth*s):top-(int)(q.height*rz)+1,bridgeBottom+(!active?(int)portraitCameraY:0));
   const int period=std::max(1,(int)(q.width*rz));
   const int offset=(int)std::fmod(visualCastleScrollSeconds()*110.f*s,(float)period);
   if(sample||!foregroundLane)for(int x=-offset;x<AdaptiveUi::sceneWidth();x+=period)
    DrawImage((int)q.width,(int)q.height,0,0,x,top,false,0,0,0,0,rz,sprite[road],road);
  }
 }
 portraitRailForeground(ground,worldZoom);
 clipX=savedX;clipY=savedY;clipX2=savedX2;clipY2=savedY2;
}
// Draw each track once, with an independent stone walking lane in front.
// Rows 25..31 still contain the atlas's second metal rail and sleepers. Only
// rows 32 onward are plain stone; repeating the earlier slice adds false rails.
void portraitRailForeground(int ground,float worldZoom){
 const int img=PORTRAIT_RAIL_IMG;if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto q=sprite[img]->getTexture()->getContentSizeInPixels();const float s=DX/640.f;
 const int period=std::max(1,(int)(q.width*s));
 const int offset=(int)std::fmod(visualCastleScrollSeconds()*110.f*s,(float)period);
 const float gauge=portraitRailGauge(worldZoom);
 if(siegeActive){
  const int top=ground+(int)std::ceil(std::max(40*s,gauge+12*s)),bottom=ground-(int)(14*s);
  for(int x=-offset;x<AdaptiveUi::sceneWidth();x+=period){
   DrawMenuBackdropCrop(sprite[img]->getTexture(),0,11,(int)q.width,2,x,top,period,top-bottom);
   for(int side=0;side<2;++side){
    const int contact=ground+(side?(int)gauge:0);
    DrawMenuBackdropCrop(sprite[img]->getTexture(),0,11,(int)q.width,10,x,contact+(int)(2*s),period,(int)(10*s));
   }
   DrawMenuBackdropCrop(sprite[img]->getTexture(),0,25,(int)q.width,(int)q.height-25,x,ground-(int)(14*s),period,(int)((q.height-25)*s));
  }
  return;
 }
 const int trackGround=portraitRailGround;
 const int stoneY=32;
 const int top=ground+(int)std::ceil(std::max(40*s,gauge+12*s));
 const int bottom=ground-(int)(PortraitRailFrontDepth*s);
 portraitRailTop=top;portraitRailBottom=bottom-(int)(6*s);
 for(int x=-offset;x<AdaptiveUi::sceneWidth();x+=period){
  // Keep the authored stone texture at native scale; stretching a two-pixel
  // slice turns its joints into tall stripes behind the heroes.
  const int stoneHeight=std::max(1,(int)((q.height-stoneY)*s));
  for(int y=top;y>bottom;y-=stoneHeight){
   const int h=std::min(stoneHeight,y-bottom);
   DrawMenuBackdropCrop(sprite[img]->getTexture(),0,stoneY,(int)q.width,std::max(1,(int)std::ceil(h/s)),x,y,period,h);
  }
  // One original rail strip per axle plane. Both retain their own sleepers.
  for(int side=0;side<2;++side){
   const int contact=trackGround+(side?(int)gauge:0);
   DrawMenuBackdropCrop(sprite[img]->getTexture(),0,11,(int)q.width,10,x,contact,period,std::max(1,(int)(6*s)));
  }
  DrawMenuBackdropCrop(sprite[img]->getTexture(),0,stoneY,(int)q.width,(int)q.height-stoneY,x,bottom,period,std::max(1,(int)(6*s)));
 }
}

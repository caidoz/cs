// Runtime source rectangles refer to original generated PNGs, never screenshot strips.
void artCut(int img,const MergeCastleArt::Rect& r,const Box& b) {
    if(!sprite[img])LoadImg(img);
    if(sprite[img]&&r.w>0&&r.h>0&&b.w>0&&b.h>0)
        DrawImageScale(r.w,r.h,r.x,r.y,b.x,b.y,false,0,0,0,0,b.w/(float)r.w,b.h/(float)r.h,sprite[img],img);
}
void uiArt(int ui,const Box& b){
 const auto& f=MergeCastleArt::UiFrames[ui];
 if(ui==MergeCastleArt::Board){
  const int p=std::max(1,(int)(22*DX/640.f)),edge=100;
  const int sx[4]={f.x,f.x+edge,f.x+f.w-edge,f.x+f.w},sy[4]={f.y,f.y+edge,f.y+f.h-edge,f.y+f.h};
  const int dx[4]={b.x,b.x+p,b.x+b.w-p,b.x+b.w},dy[4]={b.y,b.y-p,b.y-b.h+p,b.y-b.h};
  for(int r=0;r<3;++r)for(int c=0;c<3;++c)artCut(MERGE_REBUILD_UI_IMG+ui,{sx[c],sy[r],sx[c+1]-sx[c],sy[r+1]-sy[r]},
   {dx[c],dy[r],dx[c+1]-dx[c],dy[r]-dy[r+1]});
  return;
 }
 const float z=std::min(b.w/(float)f.w,b.h/(float)f.h);
 const int w=(int)(f.w*z),h=(int)(f.h*z);
 artCut(MERGE_REBUILD_UI_IMG+ui,f,{b.x+(b.w-w)/2,b.y-(b.h-h)/2,w,h});
}
//---- 9조각 그리기 ----
//
//정사각 그림을 직사각 상자에 그냥 늘이면 테두리 경사와 모서리가 찌그러진다(1×2 칸의 발판).
//네 모서리는 크기를 지키고, 네 변은 한 방향으로만, 가운데만 양쪽으로 늘인다.
//edge 는 원본 픽셀 기준 모서리 크기. 모서리는 상자가 작아지는 쪽 배율로 같이 줄어든다.
void nineSlice(int img,const MergeCastleArt::Rect& f,const Box& b,int edge){
 if(!sprite[img])LoadImg(img);if(!sprite[img]||b.w<=0||b.h<=0)return;
 const float k=std::min(b.w/(float)f.w,b.h/(float)f.h);
 const int cw=std::max(1,std::min(b.w/2,(int)(edge*k))),ch=std::max(1,std::min(b.h/2,(int)(edge*k)));
 const int sx[4]={f.x,f.x+edge,f.x+f.w-edge,f.x+f.w},sy[4]={f.y,f.y+edge,f.y+f.h-edge,f.y+f.h};
 const int dx[4]={b.x,b.x+cw,b.x+b.w-cw,b.x+b.w},dy[4]={b.y,b.y-ch,b.y-b.h+ch,b.y-b.h};
 //조각 사이에 실금이 서지 않게 가운데 줄·열을 먼저 1픽셀 넓게 깔고, 모서리와 변을 그 위에 얹는다.
 //배율이 정수가 아니면 조각 경계가 반 픽셀씩 비어 밑판이 비친다.
 static const int order[9][2]={{1,1},{0,1},{2,1},{1,0},{1,2},{0,0},{2,0},{0,2},{2,2}};
 // The stationary deck tiles submit the same nine source pieces as one mesh.
 // Retain the native clipping/zoom path at viewport edges and during impacts.
 static const bool slow=getenv("CS_MERGE_SLOW_TILE_MESH")!=nullptr;
 const bool mesh=!slow&&img==PORTRAIT_UI_FIRST_IMG+1&&!HitZoomOn()&&b.x-1>=clipX&&b.x+b.w+1<=clipX2&&b.y+1<=clipY&&b.y-b.h-1>=clipY2;
 cocos2d::V3F_C4B_T2F vertices[36];unsigned short indices[54];int count=0;
 auto* tex=sprite[img]->getTexture();
 const unsigned char alpha=(unsigned char)(m_lgrpAlpha*255/32);
 const float tint=tex->hasPremultipliedAlpha()?alpha/255.f:1.f;
 const int color=baseColor?baseColor:0xFFFFFF;
 const cocos2d::Color4B fill((unsigned char)(((color>>16)&255)*tint),(unsigned char)(((color>>8)&255)*tint),(unsigned char)((color&255)*tint),alpha);
 for(const auto& rc:order){
  const int r=rc[0],c=rc[1];
  const int w=sx[c+1]-sx[c],h=sy[r+1]-sy[r];
  int x0=dx[c],x1=dx[c+1],y0=dy[r],y1=dy[r+1];
  if(c==1){x0-=1;x1+=1;} if(r==1){y0+=1;y1-=1;}
  const int dw=x1-x0,dh=y0-y1;
  if(w<=0||h<=0||dw<=0||dh<=0)continue;
  if(!mesh){DrawImageScale(w,h,sx[c],sy[r],x0,y0,false,0,0,0,0,dw/(float)w,dh/(float)h,sprite[img],img);continue;}
  const float xy[4][2]={{(float)x0,(float)y0},{(float)x1,(float)y0},{(float)x1,(float)y1},{(float)x0,(float)y1}};
  for(int i=0;i<4;++i){auto& v=vertices[count*4+i];v.vertices={xy[i][0],xy[i][1],0};v.colors=fill;v.texCoords={(float)(i==1||i==2?sx[c+1]:sx[c])/tex->getPixelsWide(),(float)(i>=2?sy[r+1]:sy[r])/tex->getPixelsHigh()};}
  const int offsets[]={0,1,2,0,2,3};for(int i=0;i<6;++i)indices[count*6+i]=(unsigned short)(count*4+offsets[i]);++count;
 }
 if(mesh&&count){
  static std::vector<cocos2d::Sprite*> pool;static unsigned stamp=~0u;static size_t slot=0;
  const unsigned frame=cocos2d::Director::getInstance()->getTotalFrames();if(stamp!=frame){stamp=frame;slot=0;}
  if(slot==pool.size()){auto* q=cocos2d::Sprite::createWithTexture(tex);q->retain();pool.push_back(q);}
  auto* q=pool[slot++];q->setTexture(tex);q->cocos2d::Node::setContentSize({(float)DX,(float)DY});q->setAnchorPoint({0,0});q->setPosition({0,0});q->setScale(1);q->setColor(cocos2d::Color3B::WHITE);q->setOpacity(255);
  q->setBlendFunc(BLEND_ORIGIN);
  q->setGLProgram(cocos2d::GLProgramCache::getInstance()->getGLProgram(grayScale?"grayscale":baseColor==0xFFFFFF?"whitescale":cocos2d::GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP));
  cocos2d::TrianglesCommand::Triangles triangles;triangles.verts=vertices;triangles.indices=indices;triangles.vertCount=count*4;triangles.indexCount=count*6;
  cocos2d::PolygonInfo info;info.setTriangles(triangles);info.setRect(cocos2d::Rect(0,0,(float)DX,(float)DY));q->setPolygonInfo(info);
  AuditDrawnTexture(tex);VisitConversationSceneSprite(q);
 }
}
void portraitTile(const Box& b,float angle,bool warehouse=false);
void padArt(int index,const Box& b,float angle=0){
 (void)index;(void)angle;const int img=PORTRAIT_UI_FIRST_IMG+1;
 if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto sz=sprite[img]->getTexture()->getContentSizeInPixels();
 nineSlice(img,{0,0,(int)sz.width,(int)sz.height},b,30);
}

//---- 등급 발판 ----
//
//블록 밑판은 등급 색을 **테두리에만** 둔다(2026-11-23). 판 전체가 금·보라·파랑이면 그림이 색에 묻히고
//빈 칸(크림·청록 바둑판)과도 구분이 흐려졌다. 등급 테두리 안쪽은 네이비 한 색이다.
//합성판의 단계색. 한눈에 갈리도록 메뉴의 차분한 색(QuietCard)보다 선명하게 쓴다.
int gridRankColor(int rank){
 static const int colors[6]={0x93A4B0,0x45D977,0x3FA9FF,0xB56CFF,0xFFB72E,0xFF5A52};
 return colors[QuietCard::Rank(rank)-1];
}
void gradePad(int level,const Box& b,int itemType=-1){
 DrawQuietCardFrameColor(b.x,b.y,b.w,b.h,level,false,itemType,gridRankColor(level));
}

Box slotWindow(const Box& b,int i){
 const int xs[3]={500,925,1355},ws[3]={330,330,325};
 const int at=std::max(0,std::min(2,i));
 const auto& f=MergeCastleArt::UiFrames[MergeCastleArt::Slot];
 return {b.x+(xs[at]-f.x)*b.w/f.w,b.y-(170-f.y)*b.h/f.h,ws[at]*b.w/f.w,380*b.h/f.h};

}

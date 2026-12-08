// Layers reuse the original RGBA texture. No generated facade or palette replaces it.
namespace CastleAmbientFx {
struct Region {int kind,x,y,w,h;int anchorX=0,anchorY=0;Box protect={0,0,0,0};};
float reviewClock=-1;
bool enabled=true;
float clock(){return reviewClock>=0?reviewClock:CastleSmokeObject::clock();}
std::vector<Region> regions(int c,bool interior,int width,int height){
 std::vector<Region> out;
 const auto add=[&](int kind,int x,int y,int w,int h){out.push_back({kind,x,y,w,h});};
 const auto fire=[&](float x,float y,float w=.14f,float h=.08f){add(4,(int)((x-w/2)*width),(int)((y-h/2)*height),(int)(w*width),(int)(h*height));};
 if(c==1)add(3,327,3,91,56);
 if(c==5)add(3,380,2,143,61);
 if(c==3)out.push_back({2,371,0,121,64,393,63,{365,60,65,30}});
 if(c==4)out.push_back({2,379,0,160,76,411,60,{363,55,103,40}});
 if(c==5)out.push_back({2,124,170,116,80,146,248,{120,246,58,30}});
 if(c==6)out.push_back({2,330,0,185,85,372,62,{320,57,100,35}});
 if(c==7)out.push_back({2,31,244,104,87,118,331,{93,330,57,30}});
 if(c==18&&!interior)out.push_back({2,260,674,130,84,280,758,{250,758,60,30}});
 if(interior){
  for(int i=CastleInteriorParts::Begin(c);i<CastleInteriorParts::End(c);++i){const auto& p=CastleInteriorParts::Parts[i];if(p.structure)continue;
   const std::string name=p.name;
   if(name.find(u8"주방")!=std::string::npos||name.find(u8"대장간")!=std::string::npos||name.find(u8"동력")!=std::string::npos||name.find(u8"증기")!=std::string::npos||name.find(u8"공방")!=std::string::npos)
    add(4,p.x+3,p.y+3,p.w-6,p.h-6);
   else if(name.find(u8"수족관")!=std::string::npos)add(6,p.x+3,p.y+3,p.w-6,p.h-6);
   else if(name.find(u8"마법")!=std::string::npos||name.find(u8"연금")!=std::string::npos)add(5,p.x+3,p.y+3,p.w-6,p.h-6);
  }
 }else{
  if(c==4)fire(.585f,.475f,.12f,.07f);
  if(c==5)fire(.40f,.70f,.12f,.07f);
  if(c==6)fire(.58f,.78f,.12f,.07f);
  if(c==7)fire(.50f,.80f,.12f,.07f);
  if(c==8)fire(.63f,.82f,.12f,.07f);
  if(c==9)fire(.67f,.72f,.13f,.08f);
  if(c==10)fire(.65f,.50f,.13f,.07f);
  if(c==11)fire(.41f,.65f,.12f,.07f);
  if(c==12){fire(.44f,.71f);add(5,268,0,266,350);}
  if(c==13){fire(.40f,.67f);add(5,(int)(width*.27f),(int)(height*.18f),(int)(width*.23f),(int)(height*.26f));}
  if(c==14){fire(.43f,.74f);fire(.40f,.37f,.13f,.09f);add(5,322,430,77,105);}
  if(c==15){fire(.40f,.82f);fire(.27f,.55f,.13f,.09f);add(5,285,657,76,108);}
  if(c==16){fire(.39f,.86f);fire(.14f,.67f,.13f,.09f);add(5,270,670,72,105);}
  if(c==17){fire(.49f,.86f);fire(.18f,.63f,.13f,.09f);add(5,456,875,60,77);}
  if(c==18){fire(.49f,.86f);fire(.26f,.48f,.13f,.09f);add(5,478,924,70,80);add(5,425,820,98,59);}
 }
 for(auto& r:out){r.x=std::max(0,r.x);r.y=std::max(0,r.y);r.w=std::min(r.w,width-r.x);r.h=std::min(r.h,height-r.y);}
 return out;
}
bool image(int img,const Box& b,bool mirror,float sourceScale){
 int c=-1;bool interior=false;
 if(img>=PORTRAIT_CASTLE_FIRST_IMG&&img<PORTRAIT_CASTLE_FIRST_IMG+19)c=img-PORTRAIT_CASTLE_FIRST_IMG;
 else if(img>=PORTRAIT_INTERIOR_FIRST_IMG&&img<PORTRAIT_INTERIOR_FIRST_IMG+19){c=img-PORTRAIT_INTERIOR_FIRST_IMG;interior=true;}
 if(!enabled||c<0||!sprite[img]||grayScale||baseColor)return false;
 const auto size=sprite[img]->getTexture()->getContentSizeInPixels();const int width=(int)size.width,height=(int)size.height;
 const auto fx=regions(c,interior,width,height);if(fx.empty())return false;
 const float z=sourceScale,time=clock();
 const auto crop=[&](const Box& r){if(r.w<=0||r.h<=0)return;
  DrawImage(r.w,r.h,r.x,r.y,b.x+(int)((mirror?width-r.x-r.w:r.x)*z),b.y-(int)(r.y*z),mirror,0,0,0,0,z,sprite[img],img);
 };
 // One full-size base pass preserves original sampling outside the effect pixels.
 cocos2d::Vec4 zones[2],guards[2];cocos2d::Vec2 kinds;int zone=0;
 for(const auto& r:fx)if(r.kind<=3&&zone<2){zones[zone]={r.x/(float)width,r.y/(float)height,r.w/(float)width,r.h/(float)height};
  guards[zone]={r.protect.x/(float)width,r.protect.y/(float)height,r.protect.w/(float)width,r.protect.h/(float)height};if(zone==0)kinds.x=(float)r.kind;else kinds.y=(float)r.kind;++zone;
 }
 SetCastleAmbientBase(zones[0],zones[1],guards[0],guards[1],kinds);
 SetCastleAmbientEffect(7,time,cocos2d::Vec4(),c==18&&!interior?420.f/width:-1.f);crop({0,0,width,height});
 for(const auto& r:fx){const cocos2d::Vec4 protect(r.protect.x/(float)width,r.protect.y/(float)height,r.protect.w/(float)width,r.protect.h/(float)height);
  if(r.kind!=2){SetCastleAmbientEffect(r.kind,time,protect);crop({r.x,r.y,r.w,r.h});}
  if(r.kind==2){
   SetCastleAmbientEffect(1,time,protect,c==18&&!interior?420.f/width:-1.f);const int alpha=m_lgrpAlpha;
   for(int puff=0;puff<3;++puff){const float t=std::fmod(time*.22f+puff/3.f,1.f),grow=.45f+.75f*t;
    const float direction=mirror?-1.f:1.f;
    const float anchor=b.x+(mirror?width-r.anchorX:r.anchorX)*z;
    const float left=anchor+direction*((r.x-r.anchorX)*grow+t*32)*z-(mirror?r.w*grow*z:0);
    const float top=b.y-r.anchorY*z+(r.anchorY-r.y)*grow*z+t*24*z;
    SetAlpha((int)(alpha*std::min(1.f,t*10)*(1-t)));
    DrawImage(r.w,r.h,r.x,r.y,(int)left,(int)top,mirror,0,0,0,0,z*grow,sprite[img],img);
   }SetAlpha(alpha);
  }
 }
 SetCastleAmbientEffect(0,time);return true;
}
}
bool drawPortraitCastleAmbientImage(int img,const Box& b,bool mirror,float scale){return CastleAmbientFx::image(img,b,mirror,scale);}

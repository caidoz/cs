#include "RailDayCycle.h"
#include "RailStoryModel.h"
#include "LobbyCloudMotion.h"
#include <ctime>
#include <chrono>
namespace RailDay {
double previewHour=-1,elapsed=0,rate=0,ambientSeconds=0,cloudSeconds=0;
static auto ambientAt=std::chrono::steady_clock::now();
bool testing(){return getenv("CS_RAIL_DAY_REVIEW")||getenv("CS_RAIL_STORY_REVIEW");}
bool visible(){return testing()||(!getenv("CS_CASTLE_REVIEW_PATH")&&!getenv("CS_MERGE_REVIEW"));}
int color(LobbySkyCycle::RGB c){return ((int)c.r<<16)|((int)c.g<<8)|(int)c.b;}
// Derive the upper terrain edge from the existing source, once. Colour-keying
// the full image also erases matching dark pixels inside trees and walls.
cocos2d::Texture2D* skyline(int image){
 static cocos2d::Texture2D* edge=nullptr;if(edge)return edge;
 cocos2d::Image source;if(!source.initWithImageFile(GetResourceName(RES_IMG,image)))return nullptr;
 const int w=source.getWidth(),h=source.getHeight(),channels=source.getDataLen()/(w*h);
 if(channels<3)return nullptr;const auto* pixels=source.getData();std::vector<unsigned char> heights(w*4),stars(w*h,0);
 for(int y=0;y<(int)(h*.60f);++y)for(int x=0;x<w;++x){const auto* c=pixels+(y*w+x)*channels;
  if(c[0]<170||c[1]<150||c[0]<c[2]||c[1]<c[2])continue;
  // A source star has dim blue edge pixels as well as an amber/white centre.
  for(int yy=std::max(0,y-8);yy<=std::min(h-1,y+8);++yy)for(int xx=std::max(0,x-8);xx<=std::min(w-1,x+8);++xx)stars[yy*w+xx]=1;
 }
 for(int x=0;x<w;++x){int boundary=(int)(h*.78f),run=0;
  for(int y=(int)(h*.40f);y<(int)(h*.78f);++y){const auto* c=pixels+(y*w+x)*channels;
   const bool star=stars[y*w+x]!=0;
   const bool solid=!star&&(c[0]>8||c[1]>13||c[2]>34);
   run=solid?run+1:0;if(run==3){boundary=y-2;break;}
  }
  const unsigned int encoded=(unsigned int)(boundary*65535.0/h);
  heights[x*4]=(unsigned char)(encoded>>8);heights[x*4+1]=(unsigned char)(encoded&255);heights[x*4+2]=0;heights[x*4+3]=255;
 }
 edge=new cocos2d::Texture2D();if(!edge->initWithData(heights.data(),heights.size(),cocos2d::Texture2D::PixelFormat::RGBA8888,w,1,cocos2d::Size(w,1))){edge->release();edge=nullptr;return nullptr;}
 edge->setAliasTexParameters();return edge;
}
}
double RailDayHour(){
 if(RailDay::previewHour>=0)return RailDayCycle::preview(RailDay::previewHour,RailDay::elapsed,RailDay::rate);
 if(robin.railStory>=RailStoryModel::Ruins&&robin.railStory<=RailStoryModel::Battle)return 18.75;
 const auto now=std::time(nullptr);const auto* local=std::localtime(&now);
 return local?local->tm_hour+local->tm_min/60.0+local->tm_sec/3600.0:12;
}
void RailDayUpdate(float delta){
 const auto now=std::chrono::steady_clock::now();
 const double elapsed=std::chrono::duration<double>(now-RailDay::ambientAt).count();RailDay::ambientAt=now;
 // Decoration follows elapsed presentation time even when a frame takes >100ms.
 // The cap only avoids a large jump when resuming from a suspended application.
 if((drawHandle==MD_LOBBY||drawHandle==MD_TITLE)&&std::isfinite(elapsed)&&elapsed>0){
  RailDay::ambientSeconds=std::fmod(RailDay::ambientSeconds+std::min(1.0,elapsed),3600.0);
  RailDay::cloudSeconds+=std::min(1.0,elapsed); // No hourly phase reset or dependence on rail motion.
 }
 if(std::isfinite(delta)&&delta>0&&RailDay::previewHour>=0)RailDay::elapsed+=std::min(1.f,delta);
}
void RailDayPreview(int mode){
 const double h=RailDayHour();
 if(mode==2){RailDay::previewHour=-1;RailDay::rate=0;RailDay::elapsed=0;return;}
 RailDay::previewHour=RailDayCycle::wrap(h+(mode==0?6:0));RailDay::elapsed=0;
 RailDay::rate=mode==1?(RailDay::rate?0:3600):0;
}
void RailDayDrawSky(int ground){
 const bool home=drawHandle==MD_LOBBY||drawHandle==MD_TITLE;
 const double sceneHour=home?22.0:RailDayHour();
 const auto p=RailDayCycle::palette(sceneHour);
 if(!home&&!RailDay::visible()){MemRect(0,DY,AdaptiveUi::sceneWidth(),DY,0x030A13);return;}
 MemRect(0,DY,AdaptiveUi::sceneWidth(),DY,0x030A13);
 const int height=std::max(1,DY-ground);
 const int bands=std::min(128,(int)DY);
 for(int band=0;band<bands;++band){const int y=DY-DY*band/bands,h=DY*(band+1)/bands-DY*band/bands;const auto c=LobbySkyCycle::mix(p.top,p.horizon,std::min(1.f,(DY-y+h*.5f)/height));MemRect(0,y,AdaptiveUi::sceneWidth(),h,RailDay::color(c));}
 const double hour=sceneHour;const bool sun=hour>=6&&hour<19;
 const float t=(float)(sun?(hour-6)/13:RailDayCycle::wrap(hour-19)/11);
 const float s=DX/640.f;const int pixel=std::max(1,(int)(2*s)),r=std::max(7,(int)(home?30*s:sun?18*s:16*s));
 // Keep the orbit in the exposed sky beside the castle and below title art.
 const int x=(int)(DX*(home?.72f:.58f+.30f*t)),y=ground+(int)(height*(home?.60f:.22f+.30f*std::sin(t*3.14159265f)));
 for(int row=-r;row<=r;row+=pixel){
  const int half=(int)(std::sqrt((float)std::max(0,r*r-row*row))/pixel)*pixel;
  if(home)MemRect(x-half,y+row,2*half+pixel,pixel,row>r/2?0xC8DDED:0xE4EEF1);
  else if(sun)MemRect(x-half,y+row,2*half+pixel,pixel,0xFFE5A0);
  else {const int inner=(int)(std::sqrt((float)std::max(0,r*r-(row-3*pixel)*(row-3*pixel)))/pixel)*pixel;
   const int cut=x+6*pixel-inner;const int end=std::min(x+half+pixel,cut);
   if(end>x-half)MemRect(x-half,y+row,end-(x-half),pixel,0xD7E3F0);
  }
 }
 if(home){
  // Restrained pixel craters keep the moon readable as scenery, not a flat lamp.
  const int spots[3][3]={{-11,8,5},{9,-9,7},{12,13,3}};
  for(const auto& spot:spots){
   const int cx=x+int(spot[0]*s),cy=y+int(spot[1]*s),rr=std::max(pixel,int(spot[2]*s));
   for(int row=-rr;row<=rr;row+=pixel){
    const int half=int(std::sqrt(float(std::max(0,rr*rr-row*row)))/pixel)*pixel;
    MemRect(cx-half,cy+row,2*half+pixel,pixel,0xBDCEDD);
   }
  }
 }
 // The bridge is in the foreground, not the bottom of the world. Continue
 // distant wooded hills all the way behind its arches and fading piers.
 const auto farLand=LobbySkyCycle::mix({75,111,104},{12,25,40},p.night);
 const auto nearLand=LobbySkyCycle::mix({42,83,70},{5,16,27},p.night);
 const int step=std::max(2,(int)(8*s));
 for(int layer=0;layer<2;++layer)for(int x=0;x<DX;x+=step){
  const float u=x/std::max(1.f,s),rise=layer?-175.f:-85.f;
  const int ridge=ground+(int)((rise+std::sin(u*.011f+layer*2.f)*16.f+std::sin(u*.031f+layer)*7.f)*s);
  MemRect(x,ridge,std::min(step,DX-x),std::max(0,ridge),RailDay::color(layer?nearLand:farLand));
 }
 const int mistTop=std::max(0,ground-(int)(230*s));
 for(int band=0;band<32&&mistTop>0;++band){const int y=mistTop-mistTop*band/32,h=mistTop*(band+1)/32-mistTop*band/32;
  MemRect(0,y,AdaptiveUi::sceneWidth(),h,RailDay::color(LobbySkyCycle::mix(nearLand,p.horizon,.22f*band/31.f)));
 }
}
void RailDayDrawClouds(int ground){
 const bool home=drawHandle==MD_LOBBY||drawHandle==MD_TITLE;
 const double hour=home?22.0:RailDayHour();const auto p=RailDayCycle::palette(hour);
 const float s=DX/640.f;const int height=std::max(1,DY-ground),unit=std::max(2,(int)(6*s));
 const int starts[]={8,3,2,0,1},ends[]={12,13,16,18,17};
 const float at[]={.16f,.53f,.87f},high[]={.74f,.48f,.85f};
 const auto cloud=LobbySkyCycle::mix({237,242,232},{48,59,83},p.night);
 for(int c=0;c<3;++c){
  const int cx=home?(int)LobbyCloudMotion::left(c,RailDay::cloudSeconds,DX,unit):(int)(DX*at[c]+std::fmod(hour*(3+c),48.0)*s)-8*unit;
  const int cy=ground+(int)(height*high[c]);
  for(int row=0;row<5;++row)MemRect(cx+starts[row]*unit,cy-row*unit,(ends[row]-starts[row])*unit,unit,RailDay::color(LobbySkyCycle::mix(cloud,p.horizon,row*.05f)));
 }
}
void RailDayDrawBackdrop(int image,int x,int top,int w,int h){
 if(!sprite[image])LoadImg(image);if(!sprite[image])return;
 const bool home=drawHandle==MD_LOBBY||drawHandle==MD_TITLE;
 const auto dim=sprite[image]->getTexture()->getContentSizeInPixels();const auto p=RailDayCycle::palette(home?22.0:RailDayHour());
 if(!home&&!RailDay::visible()){DrawImageScale((int)dim.width,(int)dim.height,0,0,x,top,false,0,0,0,0,w/dim.width,w/dim.width,sprite[image],image);return;}
 auto* edge=RailDay::skyline(image);if(!edge)return;
 static cocos2d::GLProgram* shader=nullptr;
 if(!shader){const char* frag=R"(
#ifdef GL_ES
precision mediump float;
#endif
varying vec2 v_texCoord;
varying vec4 v_fragmentColor;
uniform vec2 uExtent;
uniform sampler2D uSkyline;
uniform float uDay;
uniform float uAmbientPhase;
uniform float uDrift;
void main(){
 vec2 uv=v_texCoord/uExtent,sourceUV=v_texCoord;
 if(uDrift>0.){uv.x=fract(uv.x+uDrift);sourceUV=uv*uExtent;}
 vec4 c=texture2D(CC_Texture0,sourceUV);
 vec3 base=c.rgb/max(c.a,.001);float lum=dot(base,vec3(.2126,.7152,.0722));
 vec4 height=texture2D(uSkyline,vec2(uv.x,.5));
 float boundary=(height.r*65280.+height.g*255.)/65535.;
 float sky=max(1.-step(boundary,uv.y),step(.85,uv.y));
 float star=step(.55,base.r)*step(.45,base.g)*(1.-step(.60,uv.y));
 float alpha=c.a*((1.-sky)+sky*star*(1.-uDay));
 vec3 daylight=base*vec3(1.25,1.65,1.04)+vec3(.012,.024,.009);
 vec3 graded=mix(base,daylight,uDay);
 float warm=step(.55,base.r)*step(.40,base.g)*(1.-step(base.r,base.b+.10));
 // Keep each narrow window together, and exclude the yellow ground plants.
 warm*=1.-step(.72,uv.y);
 vec2 cell=floor(uv*vec2(128.,16.));
 // Small integer arithmetic also keeps phases distinct on mediump mobile GPUs.
 float seed=mod(mod(cell.x,17.)*5.+mod(cell.y,17.)*3.,17.)/17.;
 float pulse=.60+.40*sin(uAmbientPhase*(2.+floor(seed*3.))+seed*6.2831853);
 graded*=mix(1.,pulse,warm*(1.-uDay)*step(0.,uAmbientPhase));
 gl_FragColor=vec4(clamp(graded,0.,1.)*alpha,alpha)*v_fragmentColor;
})";
  shader=cocos2d::GLProgram::createWithByteArrays(cocos2d::ccPositionTextureColor_noMVP_vert,frag);if(shader)shader->retain();
 }
 if(!shader)return;
 if(!texture[image])LoadTexture(image);if(!texture[image])return;
 LoadSpriteFromTexture(image);auto* src=renderSprite[getSpriteIdx];src->setPosition({(float)x,(float)top});src->setTextureRect(cocos2d::Rect(0,0,dim.width,dim.height));src->setScale(w/dim.width);src->setColor(cocos2d::Color3B::WHITE);src->setOpacity(m_lgrpAlpha*255/32);
 auto* state=cocos2d::GLProgramState::getOrCreateWithGLProgram(shader);const auto* tex=src->getTexture();
 state->setUniformVec2("uExtent",{dim.width/tex->getPixelsWide(),dim.height/tex->getPixelsHigh()});
 state->setUniformTexture("uSkyline",edge);
 // Optional native comparison study: fixed castle/rail with a very slow skyline drift.
 const bool parallaxPreview=home&&getenv("CS_LOBBY_PARALLAX_PREVIEW");
 state->setUniformFloat("uDrift",parallaxPreview?(float)(std::fmod(RailDay::cloudSeconds*1.2*(DX/640.0),std::max(1,w))/std::max(1,w)):0.f);
 state->setUniformFloat("uAmbientPhase",home?(float)(std::fmod(RailDay::ambientSeconds,12.0)*6.28318530718/12.0):-1.f);state->setUniformFloat("uDay",1-p.night);
 src->setGLProgramState(state);src->setBlendFunc(cocos2d::BlendFunc::ALPHA_PREMULTIPLIED);AfterSpriting(src);
}
void RailDayDrawAmbient(int ground){
 if(!RailDay::visible())return;const int a=m_lgrpAlpha;const auto p=RailDayCycle::palette(RailDayHour());
 SetAlpha((int)(6*p.night));MemRect(0,DY,DX,std::max(0,DY-ground),0x101D38);SetAlpha(a);
}
void RailDayDebugDraw(){
 if(!DebugControlsOpen()||drawHandle!=MD_LOBBY)return;
 const float s=DX/640.f;const int y=DY-(int)(120*s),w=(int)(112*s),h=(int)(40*s),x=DX-(int)(368*s);
 DrawUiButton(x,y,w,h,u8"시간 +6h",1900000700);
 DrawUiButton(x+(int)(120*s),y,w,h,RailDay::rate?u8"정지":u8"×3600",1900000701);
 DrawUiButton(x+(int)(240*s),y,w,h,u8"실제시각",1900000702);
 const double time=RailDayHour();char text[96];snprintf(text,sizeof(text),u8"로비 %02d:%02d · %s",(int)time,(int)(time*60)%60,RailDay::previewHour<0?u8"실제 시각":u8"연출 미리보기");
 DrawUiOutlinedText(text,x,y-(int)(48*s),(int)(352*s),(int)(24*s),16);
}

bool RailDayReviewAt(int sample){
 if(!RailDay::testing())return false;const auto gold=robin.gold,heart=robin.heart;const auto material=robin.castleRepair.materialIncomeTs;const auto income=robin.castleIncomeTs;
 if(sample<4){const int hours[]={6,12,18,0};RailDay::previewHour=hours[sample];RailDay::rate=0;RailDay::elapsed=0;}
 else {RailDay::previewHour=12;RailDay::rate=0;RailDay::elapsed=0;RailDayPreview(1);RailDayUpdate(1);if(std::abs(RailDayHour()-13)>.001)return false;RailDayPreview(0);if(std::abs(RailDayHour()-19)>.001)return false;RailDayPreview(2);if(RailDay::previewHour>=0)return false;}
 return robin.gold==gold&&robin.heart==heart&&robin.castleRepair.materialIncomeTs==material&&robin.castleIncomeTs==income;
}

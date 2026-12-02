#include "RailDayCycle.h"
#include "RailStoryModel.h"
#include <ctime>
namespace RailDay {
double previewHour=-1,elapsed=0,rate=0;
bool testing(){return getenv("CS_RAIL_DAY_REVIEW")||getenv("CS_RAIL_STORY_REVIEW");}
bool visible(){return testing()||(!getenv("CS_CASTLE_REVIEW_PATH")&&!getenv("CS_MERGE_REVIEW"));}
int color(LobbySkyCycle::RGB c){return ((int)c.r<<16)|((int)c.g<<8)|(int)c.b;}
}
double RailDayHour(){
 if(RailDay::previewHour>=0)return RailDayCycle::preview(RailDay::previewHour,RailDay::elapsed,RailDay::rate);
 if(robin.railStory>=RailStoryModel::Ruins&&robin.railStory<=RailStoryModel::Battle)return 18.75;
 const auto now=std::time(nullptr);const auto* local=std::localtime(&now);
 return local?local->tm_hour+local->tm_min/60.0+local->tm_sec/3600.0:12;
}
void RailDayUpdate(float delta){if(std::isfinite(delta)&&delta>0&&RailDay::previewHour>=0)RailDay::elapsed+=std::min(1.f,delta);}
void RailDayPreview(int mode){
 const double h=RailDayHour();
 if(mode==2){RailDay::previewHour=-1;RailDay::rate=0;RailDay::elapsed=0;return;}
 RailDay::previewHour=RailDayCycle::wrap(h+(mode==0?6:0));RailDay::elapsed=0;
 RailDay::rate=mode==1?(RailDay::rate?0:3600):0;
}
void RailDayDrawSky(int ground){
 const auto p=RailDayCycle::palette(RailDayHour());
 if(!RailDay::visible()||p.night>.999f){MemRect(0,DY,DX,DY,0x030A13);return;}
 MemRect(0,DY,DX,DY,0x030A13);
 const int height=std::max(1,DY-ground);
 for(int band=0;band<16;++band){const auto c=LobbySkyCycle::mix(p.top,p.horizon,band/15.f);const int y=DY-height*band/16,h=height*(band+1)/16-height*band/16;MemRect(0,y,DX,h,RailDay::color(c));}
 const double hour=RailDayHour();const bool sun=hour>=6&&hour<18;
 const float t=(float)(sun?(hour-6)/12:RailDayCycle::wrap(hour-18)/12);
 const int r=std::max(5,(int)(10*DX/640.f)),x=(int)(DX*(.13f+.74f*t)),y=ground+(int)(height*(.30f+.48f*std::sin(t*3.14159265f)));
 for(int row=-r;row<=r;++row){const int half=(int)std::sqrt((float)(r*r-row*row));MemRect(x-half,y+row,2*half+1,1,sun?0xFFE4A1:0xCCD9EF);}
}
void RailDayDrawBackdrop(int image,int x,int top,int w,int h){
 if(!sprite[image])LoadImg(image);if(!sprite[image])return;
 const auto dim=sprite[image]->getTexture()->getContentSizeInPixels();const auto p=RailDayCycle::palette(RailDayHour());
 if(!RailDay::visible()||p.night>.999f){DrawImageScale((int)dim.width,(int)dim.height,0,0,x,top,false,0,0,0,0,w/dim.width,w/dim.width,sprite[image],image);return;}
 static cocos2d::GLProgram* shader=nullptr;
 if(!shader){const char* frag=R"(
#ifdef GL_ES
precision mediump float;
#endif
varying vec2 v_texCoord;
varying vec4 v_fragmentColor;
uniform vec2 uExtent;
uniform vec3 uTop;
uniform vec3 uHorizon;
uniform float uDay;
void main(){
 vec4 c=texture2D(CC_Texture0,v_texCoord);vec2 uv=v_texCoord/uExtent;
 vec3 base=c.rgb/max(c.a,.001);float lum=dot(base,vec3(.2126,.7152,.0722));
 vec3 sky=mix(uTop,uHorizon,clamp(uv.y,0.,1.));
 vec3 graded=base*(1.+uDay*.35)+sky*(1.-clamp(lum*4.,0.,1.))*uDay*.64;
 float star=smoothstep(.6,.9,lum)*(1.-smoothstep(.45,.75,uv.y))*uDay;
 graded=mix(graded,sky,star*.95);
 gl_FragColor=vec4(clamp(graded,0.,1.)*c.a,c.a)*v_fragmentColor;
})";
  shader=cocos2d::GLProgram::createWithByteArrays(cocos2d::ccPositionTextureColor_noMVP_vert,frag);if(shader)shader->retain();
 }
 if(!shader)return;
 if(!texture[image])LoadTexture(image);if(!texture[image])return;
 LoadSpriteFromTexture(image);auto* src=renderSprite[getSpriteIdx];src->setPosition({(float)x,(float)top});src->setTextureRect(cocos2d::Rect(0,0,dim.width,dim.height));src->setScale(w/dim.width);src->setColor(cocos2d::Color3B::WHITE);src->setOpacity(m_lgrpAlpha*255/32);
 auto* state=cocos2d::GLProgramState::getOrCreateWithGLProgram(shader);const auto* tex=src->getTexture();
 state->setUniformVec2("uExtent",{dim.width/tex->getPixelsWide(),dim.height/tex->getPixelsHigh()});
 state->setUniformVec3("uTop",{p.top.r/255,p.top.g/255,p.top.b/255});state->setUniformVec3("uHorizon",{p.horizon.r/255,p.horizon.g/255,p.horizon.b/255});state->setUniformFloat("uDay",1-p.night);
 src->setGLProgramState(state);src->setBlendFunc(cocos2d::BlendFunc::ALPHA_PREMULTIPLIED);AfterSpriting(src);
}
void RailDayDrawAmbient(int ground){
 if(!RailDay::visible())return;const int a=m_lgrpAlpha;const auto p=RailDayCycle::palette(RailDayHour());
 SetAlpha((int)(4*p.night));MemRect(0,DY,DX,std::max(0,DY-ground),0x17254A);SetAlpha(a);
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

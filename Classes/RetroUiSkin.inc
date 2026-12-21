static bool UiContentSurface(int x,int y,int w,int h,int fill,int edge,bool neutral=false){
 static cocos2d::GLProgram* program=nullptr;
 static std::vector<cocos2d::GLProgramState*> states;
 if(!program){
  const char* fragment=R"(
#ifdef GL_ES
precision mediump float;
varying lowp vec4 v_fragmentColor;
#else
varying vec4 v_fragmentColor;
#endif
varying vec2 v_texCoord;
uniform vec2 uExtent;
uniform vec2 uSize;
uniform vec2 uOrigin;
uniform vec4 uClip;
uniform vec3 uFill;
uniform vec3 uEdge;
uniform float uRadius;
uniform float uNeutral;
float rounded(vec2 p,vec2 halfSize,float radius){
 vec2 q=abs(p)-(halfSize-radius);
 return length(max(q,0.0))+min(max(q.x,q.y),0.0)-radius;
}
float outline(vec2 p){
 vec2 halfSize=uSize*.5-vec2(2.0,3.0);
 return rounded(p,halfSize,uRadius);
}
void main(){
 vec2 uv=v_texCoord/uExtent;
 vec2 screen=uOrigin+vec2(uv.x,-uv.y)*uSize;
 if(screen.x<uClip.x||screen.x>uClip.z||screen.y>uClip.y||screen.y<uClip.w)discard;
 vec2 p=(uv-.5)*uSize;
 float d=outline(p);
 float a=1.0-smoothstep(-.5,.5,d);
 float border=smoothstep(-1.5,-.5,d);
 vec3 body=mix(vec3(.026,.046,.064),uFill*.55,.35);
 vec3 metal=mix(vec3(.16,.22,.25),uEdge,.18);
 body=mix(body,uFill,uNeutral);metal=mix(metal,uEdge,uNeutral);
 vec3 color=mix(body,metal,border);
 float shadow=0.0;
 gl_FragColor=vec4(color*a, a+(1.0-a)*shadow)*v_fragmentColor.a;
})";
  program=cocos2d::GLProgram::createWithByteArrays(cocos2d::ccPositionTextureColor_noMVP_vert,fragment);
  if(!program)return false;program->retain();
 }
 LoadSpriteFromTexture(MEMRECT_IMG);auto* target=renderSprite[getSpriteIdx];
 if(states.size()<=(size_t)getSpriteIdx)states.resize(getSpriteIdx+1,nullptr);
 auto*& state=states[getSpriteIdx];
 if(!state){state=cocos2d::GLProgramState::create(program);state->retain();}
 const auto rgb=[](int c){return cocos2d::Vec3(((c>>16)&255)/255.f,((c>>8)&255)/255.f,(c&255)/255.f);};
 target->setPosition(cocos2d::Vec2(x,y));target->setTextureRect(cocos2d::Rect(0,0,w,h));
 target->setColor(cocos2d::Color3B::WHITE);
 auto* texture=target->getTexture();
 state->setUniformVec2("uExtent",cocos2d::Vec2(w/(float)texture->getPixelsWide(),h/(float)texture->getPixelsHigh()));
 state->setUniformVec2("uSize",cocos2d::Vec2(w,h));
 state->setUniformVec2("uOrigin",cocos2d::Vec2(x,y));
 state->setUniformVec4("uClip",cocos2d::Vec4(clipX,clipY,clipX2,clipY2));
 state->setUniformVec3("uFill",rgb(fill));state->setUniformVec3("uEdge",rgb(edge));
 state->setUniformFloat("uNeutral",neutral?1.f:0.f);
 state->setUniformFloat("uRadius",w>=DX-8&&h>200?0.f:(float)Min(5,Min(w,h)/4));
 target->setGLProgramState(state);target->setBlendFunc(cocos2d::BlendFunc::ALPHA_PREMULTIPLIED);
 AfterSpriting(target);return true;
}

#include "RetroUiLayout.h"
// One analytic nine-patch for every popup. No texture or stretched corners.
static void UiPopupSurface(int x,int top,int w,int h){
 if(w<=0||h<=0)return;
 const int alpha=m_lgrpAlpha,color=baseColor,p=RetroUi::Pixel(DX);SetColor(0);
 const RetroUi::Rect bounds={x,top,w,h};
 for(int i=0;i<9;++i){const auto q=RetroUi::Slice(bounds,DX,i);const auto& r=q.r;
  MemRect(r.x,r.top,r.w,r.h,0x111821);
  if(q.row==0)MemRect(r.x,r.top,r.w,p,0xA7AFB8);
  if(q.row==2)MemRect(r.x,r.top-r.h+p,r.w,p,0x66717E);
  if(q.column==0)MemRect(r.x,r.top,p,r.h,0xA7AFB8);
  if(q.column==2)MemRect(r.x+r.w-p,r.top,p,r.h,0x66717E);
 }
 MemRect(x+p,top-p,w-2*p,p,0x070B11);MemRect(x+p,top-h+2*p,w-2*p,p,0x070B11);
 MemRect(x+p,top-p,p,h-2*p,0x070B11);MemRect(x+w-2*p,top-p,p,h-2*p,0x070B11);
 SetColor(color);SetAlpha(alpha);
}
void DrawUiRetroSurface(int x,int top,int w,int h,bool selected,bool enabled){
 if(w<=0||h<=0)return;const int p=RetroUi::Pixel(DX),color=baseColor;SetColor(0);
 MemRect(x,top,w,h,enabled?0x17212C:0x10161D);MemRectFrameThick(x,top,w,h,selected?0x8DB8AE:enabled?0x556473:0x303D49,p);
 if(selected&&h>6*p)MemRect(x+3*p,top-3*p,2*p,h-6*p,0x8DB8AE);SetColor(color);
}
void DrawUiPopupClose(int x,int top,int size){
 UiAction::Button ui;ui.surface=UiAction::PopupClose;
 DrawUiActionButton(x,top,size,size,ui);
}

void DrawUiPopupFrame(int x,int top,int w,int h){DrawUiPanel(x,top,w,h,0,0,PopupPanel);}

// Original texture pixels only: no recoloring, brightness multiplier or replacement art.
static int castleAmbientKind=0;
static float castleAmbientClock=0,castleAmbientRestoreX=-1;
static cocos2d::Vec4 castleAmbientProtect;
static cocos2d::Vec4 castleAmbientZones[2],castleAmbientZoneProtect[2];
static cocos2d::Vec2 castleAmbientZoneKinds;
void SetCastleAmbientBase(const cocos2d::Vec4& first,const cocos2d::Vec4& second,const cocos2d::Vec4& protectFirst,const cocos2d::Vec4& protectSecond,const cocos2d::Vec2& kinds){
 castleAmbientZones[0]=first;castleAmbientZones[1]=second;castleAmbientZoneProtect[0]=protectFirst;castleAmbientZoneProtect[1]=protectSecond;castleAmbientZoneKinds=kinds;
}
void SetCastleAmbientEffect(int kind,float clock,const cocos2d::Vec4& protect,float restoreX){
 castleAmbientKind=kind;castleAmbientClock=clock;castleAmbientProtect=protect;castleAmbientRestoreX=restoreX;
}
static void ApplyCastleAmbientEffect(cocos2d::Sprite* target){
 static cocos2d::GLProgram* program=nullptr;
 if(!castleAmbientKind){
  if(program&&target->getGLProgram()==program)target->setGLProgram(cocos2d::GLProgramCache::getInstance()->getGLProgram(cocos2d::GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP));
  return;
 }
 if(!program){program=cocos2d::GLProgram::createWithByteArrays(cocos2d::ccPositionTextureColor_noMVP_vert,R"(
#ifdef GL_ES
precision mediump float;
#endif
varying vec2 v_texCoord;
uniform float uKind,uClock,uRestore,uMasked,uFlip,uOpacity;
uniform vec4 uCrop,uProtect,uBounds,uCircle;
uniform vec2 uTexel;
uniform vec4 uZone0,uZone1,uGuard0,uGuard1;
uniform vec2 uZoneKinds;
float inside(vec2 p,vec4 r){return step(r.x,p.x)*step(r.y,p.y)*step(p.x,r.x+r.z)*step(p.y,r.y+r.w);}
// Traced original plume contour: avoid classifying similarly colored masonry as smoke.
float royalPlume(vec2 p){
 if(p.y<682.0||p.y>=758.0)return 0.0;
 vec2 edge;
 if(p.y<686.0)edge=mix(vec2(344,358),vec2(337,371),(p.y-682.0)/4.0);
 else if(p.y<690.0)edge=mix(vec2(337,371),vec2(331,375),(p.y-686.0)/4.0);
 else if(p.y<694.0)edge=mix(vec2(331,375),vec2(329,379),(p.y-690.0)/4.0);
 else if(p.y<698.0)edge=mix(vec2(329,379),vec2(327,381),(p.y-694.0)/4.0);
 else if(p.y<702.0)edge=mix(vec2(327,381),vec2(308,382),(p.y-698.0)/4.0);
 else if(p.y<706.0)edge=mix(vec2(308,382),vec2(308,375),(p.y-702.0)/4.0);
 else if(p.y<710.0)edge=mix(vec2(308,375),vec2(305,375),(p.y-706.0)/4.0);
 else if(p.y<714.0)edge=mix(vec2(305,375),vec2(302,372),(p.y-710.0)/4.0);
 else if(p.y<718.0)edge=mix(vec2(302,372),vec2(301,371),(p.y-714.0)/4.0);
 else if(p.y<722.0)edge=mix(vec2(301,371),vec2(288,369),(p.y-718.0)/4.0);
 else if(p.y<726.0)edge=mix(vec2(288,369),vec2(282,355),(p.y-722.0)/4.0);
 else if(p.y<730.0)edge=mix(vec2(282,355),vec2(281,344),(p.y-726.0)/4.0);
 else if(p.y<734.0)edge=mix(vec2(281,344),vec2(275,343),(p.y-730.0)/4.0);
 else if(p.y<738.0)edge=mix(vec2(275,343),vec2(271,336),(p.y-734.0)/4.0);
 else if(p.y<742.0)edge=mix(vec2(271,336),vec2(270,330),(p.y-738.0)/4.0);
 else if(p.y<746.0)edge=mix(vec2(270,330),vec2(270,320),(p.y-742.0)/4.0);
 else if(p.y<750.0)edge=mix(vec2(270,320),vec2(269,315),(p.y-746.0)/4.0);
 else if(p.y<754.0)edge=mix(vec2(269,315),vec2(269,298),(p.y-750.0)/4.0);
 else edge=vec2(269,298);
 return smoothstep(edge.x-1.0,edge.x+1.0,p.x)*(1.0-smoothstep(edge.y-1.0,edge.y+1.0,p.x))*smoothstep(682.0,685.0,p.y);
}
void main(){
 vec2 local=(v_texCoord-uCrop.xy)/uCrop.zw;
 vec4 original=texture2D(CC_Texture0,v_texCoord),p=original;
 float keep=1.0-inside(v_texCoord,uProtect);
 if(uKind>6.5){
  float m0=inside(v_texCoord,uZone0)*(1.0-inside(v_texCoord,uGuard0));
  float m1=inside(v_texCoord,uZone1)*(1.0-inside(v_texCoord,uGuard1));
  m0*=uZoneKinds.x<.5?0.0:uZoneKinds.x<2.5?(uRestore<0.0?1.0:royalPlume(v_texCoord/uTexel)):1.0;
  m1*=uZoneKinds.y<.5?0.0:uZoneKinds.y<2.5?(uRestore<0.0?1.0:royalPlume(v_texCoord/uTexel)):1.0;
  float m=max(m0,m1);p=mix(original,uRestore<0.0?vec4(0.0):texture2D(CC_Texture0,vec2(uRestore,v_texCoord.y)),m);
 }else if(uKind<2.5){
  float m=(uRestore<0.0?1.0:royalPlume(v_texCoord/uTexel))*keep;
  if(uKind<1.5)p=original*m;
  else p=mix(original,uRestore<0.0?vec4(0.0):texture2D(CC_Texture0,vec2(uRestore,v_texCoord.y)),m);
 }else{
  vec2 uv=v_texCoord;
  if(uKind<3.5)uv.y+=sin(uClock*2.4+local.x*7.0)*uTexel.y*4.0*local.x*local.x;
  else if(uKind<4.5){float warm=smoothstep(.72,.92,original.r)*smoothstep(.12,.25,original.g-original.b);uv.y+=sin(uClock*4.3+local.x*12.0)*uTexel.y*2.0*warm;}
  else if(uKind<5.5){float violet=smoothstep(.12,.30,original.b-original.g)*smoothstep(.08,.25,original.r-original.g);uv.x+=sin(uClock*1.4+local.y*9.0)*uTexel.x*1.5*violet;}
  else {float blue=smoothstep(.08,.25,original.b-original.r);uv.x+=sin(uClock*2.1+local.y*25.0)*uTexel.x*2.0*blue;}
  uv=clamp(uv,uCrop.xy+uTexel*.5,uCrop.xy+uCrop.zw-uTexel*.5);
  p=texture2D(CC_Texture0,uv);
 }
 float coverage=1.0;
 if(uMasked>.5){vec2 v=local;if(uFlip>.5)v.x=1.0-v.x;vec2 world=uBounds.xy+vec2(v.x,1.0-v.y)*uBounds.zw;
  coverage=1.0-smoothstep(uCircle.z-1.0,uCircle.z+1.0,distance(world,uCircle.xy));if(uCircle.w>.5)coverage=1.0-coverage;
 }
 gl_FragColor=p*coverage*uOpacity;
})");if(program)program->retain();}
 auto* state=CampEffectState(target,program);if(!state)return;
 auto* texture=target->getTexture();const auto r=target->getTextureRect(),b=target->getBoundingBox();
 state->setUniformFloat("uKind",(float)castleAmbientKind);state->setUniformFloat("uClock",castleAmbientClock);state->setUniformFloat("uRestore",castleAmbientRestoreX);
 state->setUniformFloat("uOpacity",castleAmbientKind==1?target->getOpacity()/255.f:1.f);
 state->setUniformVec2("uTexel",{1.f/texture->getPixelsWide(),1.f/texture->getPixelsHigh()});
 state->setUniformVec4("uCrop",{r.origin.x/texture->getPixelsWide(),r.origin.y/texture->getPixelsHigh(),r.size.width/texture->getPixelsWide(),r.size.height/texture->getPixelsHigh()});
 state->setUniformVec4("uProtect",castleAmbientProtect);
 state->setUniformVec4("uZone0",castleAmbientZones[0]);state->setUniformVec4("uZone1",castleAmbientZones[1]);
 state->setUniformVec4("uGuard0",castleAmbientZoneProtect[0]);state->setUniformVec4("uGuard1",castleAmbientZoneProtect[1]);state->setUniformVec2("uZoneKinds",castleAmbientZoneKinds);
 state->setUniformFloat("uMasked",castleRevealMaskActive?1.f:0.f);state->setUniformFloat("uFlip",target->isFlippedX()?1.f:0.f);
 state->setUniformVec4("uBounds",{b.origin.x,b.origin.y,b.size.width,b.size.height});
 state->setUniformVec4("uCircle",{castleRevealMaskCenter.x,castleRevealMaskCenter.y,castleRevealMaskRadius,castleRevealMaskExterior?1.f:0.f});
}

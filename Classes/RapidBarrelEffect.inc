// Rotate the longitudinal barrel texture and elliptical muzzle face only.
// The original carriage, collars and exterior silhouette stay fixed.
void ApplyRapidBarrelEffect(cocos2d::Sprite* target,float angle){
 static cocos2d::GLProgram* program=nullptr;
 if(!program){program=cocos2d::GLProgram::createWithByteArrays(cocos2d::ccPositionTextureColor_noMVP_vert,R"(
#ifdef GL_ES
precision mediump float;
#endif
varying vec4 v_fragmentColor;
varying vec2 v_texCoord;
uniform vec4 uSource;
uniform vec2 uTextureSize;
uniform float uPhase;
void main(){
 vec2 p=v_texCoord*uTextureSize-uSource.xy;
 vec2 samplePoint=p;
 // Painted barrel highlights travel around the shaft, behind the fixed bands.
 if(p.x>81.0&&p.x<134.0&&p.y>10.0&&p.y<63.0){
  samplePoint.y=10.0+mod(p.y-10.0+uPhase*8.8,53.0);
 }
 // Rotate in the gun's foreshortened cross-section, not in screen space.
 vec2 radius=vec2(14.5,27.0),q=(p-vec2(167.0,35.0))/radius;
 if(dot(q,q)<1.0){
  float c=cos(uPhase),s=sin(uPhase);
  samplePoint=vec2(167.0,35.0)+vec2(c*q.x+s*q.y,-s*q.x+c*q.y)*radius;
 }
 vec4 original=texture2D(CC_Texture0,v_texCoord);
 vec4 pixel=texture2D(CC_Texture0,(floor(samplePoint)+vec2(.5)+uSource.xy)/uTextureSize);
 gl_FragColor=vec4(pixel.rgb,min(pixel.a,original.a))*v_fragmentColor;
})");if(program)program->retain();}
 if(!program)return;
 auto* state=cocos2d::GLProgramState::create(program);target->setGLProgramState(state);
 const auto r=target->getTextureRect();auto* texture=target->getTexture();
 state->setUniformVec4("uSource",{r.origin.x,r.origin.y,r.size.width,r.size.height});
 state->setUniformVec2("uTextureSize",{(float)texture->getPixelsWide(),(float)texture->getPixelsHigh()});
 state->setUniformFloat("uPhase",std::fmod(angle,6.2831853f));
}

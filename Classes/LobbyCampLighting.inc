// Scoped light affects only camp actors, never HUD, battle actors or castle artwork.
static bool lobbyCampLightActive=false;
static cocos2d::Vec2 lobbyCampLightPosition;
static float lobbyCampLightRadius=1,lobbyCampLightTime=0;
static int campfireLitSpriteCount=0;
int CampfireLitSpriteCount(){return campfireLitSpriteCount;}
void SetLobbyCampLight(bool enabled,float x,float y,float radius,float time){
 if(enabled)campfireLitSpriteCount=0;
 lobbyCampLightActive=enabled;lobbyCampLightPosition={x,y};lobbyCampLightRadius=radius;lobbyCampLightTime=time;
}
static cocos2d::GLProgramState* CampEffectState(cocos2d::Sprite* target,cocos2d::GLProgram* program){
 if(!program)return nullptr;
 auto* state=target->getGLProgramState();
 if(!state||state->getGLProgram()!=program){state=cocos2d::GLProgramState::create(program);target->setGLProgramState(state);}
 return state;
}
static void ApplyLobbyCampLight(cocos2d::Sprite* target){
 if(!lobbyCampLightActive)return;
 static cocos2d::GLProgram* program=nullptr;
 if(!program){program=cocos2d::GLProgram::createWithByteArrays(cocos2d::ccPositionTextureColor_noMVP_vert,R"(
#ifdef GL_ES
precision mediump float;
#endif
varying vec4 v_fragmentColor;
varying vec2 v_texCoord;
uniform vec4 uUv;
uniform vec4 uBounds;
uniform vec4 uLight;
uniform float uFlicker;
void main(){
 vec4 p=texture2D(CC_Texture0,v_texCoord)*v_fragmentColor;
 vec2 uv=(v_texCoord-uUv.xy)/uUv.zw;
 if(uLight.w>0.5)uv.x=1.0-uv.x;
 vec2 world=uBounds.xy+vec2(uv.x,1.0-uv.y)*uBounds.zw;
 vec2 d=world-uLight.xy;
 float falloff=pow(max(0.0,1.0-length(d)/uLight.z),1.35);
 // Warm diffuse lift retains original palette, alpha and sprite outlines.
 float facing=.65+.35*(1.0-abs(uv.x-.5)*2.0);
 p.rgb+=vec3(1.0,.43,.09)*falloff*facing*uFlicker*(.12+.48*p.rgb)*p.a;
 gl_FragColor=p;
})");if(program)program->retain();}
 auto* state=CampEffectState(target,program);if(!state)return;
 const auto rect=target->getTextureRect();auto* tex=target->getTexture();const auto b=target->getBoundingBox();
 const float dx=Max(b.getMinX()-lobbyCampLightPosition.x,Max(0.f,lobbyCampLightPosition.x-b.getMaxX()));
 const float dy=Max(b.getMinY()-lobbyCampLightPosition.y,Max(0.f,lobbyCampLightPosition.y-b.getMaxY()));
 if(dx*dx+dy*dy<lobbyCampLightRadius*lobbyCampLightRadius)++campfireLitSpriteCount;
 state->setUniformVec4("uUv",{rect.origin.x/tex->getPixelsWide(),rect.origin.y/tex->getPixelsHigh(),rect.size.width/tex->getPixelsWide(),rect.size.height/tex->getPixelsHigh()});
 state->setUniformVec4("uBounds",{b.origin.x,b.origin.y,b.size.width,b.size.height});
 state->setUniformVec4("uLight",{lobbyCampLightPosition.x,lobbyCampLightPosition.y,lobbyCampLightRadius,target->isFlippedX()?1.f:0.f});
 state->setUniformFloat("uFlicker",.70f+.035f*std::sin(lobbyCampLightTime*2.1f)+.02f*std::sin(lobbyCampLightTime*3.7f));
}
// Scoped circular cutaway uses native sprite bounds, independent of display density.
static bool castleRevealMaskActive=false,castleRevealMaskExterior=false;
static cocos2d::Vec2 castleRevealMaskCenter;
static float castleRevealMaskRadius=0;
void SetCastleRevealMask(bool enabled,float x,float y,float radius,bool exterior){
 castleRevealMaskActive=enabled;castleRevealMaskCenter={x,y};castleRevealMaskRadius=radius;castleRevealMaskExterior=exterior;
}
static void ApplyCastleRevealMask(cocos2d::Sprite* target){
 if(!castleRevealMaskActive)return;
 static cocos2d::GLProgram* program=nullptr;
 if(!program){program=cocos2d::GLProgram::createWithByteArrays(cocos2d::ccPositionTextureColor_noMVP_vert,R"(
#ifdef GL_ES
precision mediump float;
#endif
varying vec4 v_fragmentColor;
varying vec2 v_texCoord;
uniform vec4 uUv;
uniform vec4 uBounds;
uniform vec4 uCircle;
void main(){
 vec2 uv=(v_texCoord-uUv.xy)/uUv.zw;
 vec2 world=uBounds.xy+vec2(uv.x,1.0-uv.y)*uBounds.zw;
 float mask=1.0-smoothstep(uCircle.z-1.0,uCircle.z+1.0,distance(world,uCircle.xy));
 if(uCircle.w>.5)mask=1.0-mask;
 gl_FragColor=texture2D(CC_Texture0,v_texCoord)*v_fragmentColor*mask;
})");if(program)program->retain();}
 auto* state=CampEffectState(target,program);if(!state)return;
 const auto r=target->getTextureRect();auto* t=target->getTexture();const auto b=target->getBoundingBox();
 state->setUniformVec4("uUv",{r.origin.x/t->getPixelsWide(),r.origin.y/t->getPixelsHigh(),r.size.width/t->getPixelsWide(),r.size.height/t->getPixelsHigh()});
 state->setUniformVec4("uBounds",{b.origin.x,b.origin.y,b.size.width,b.size.height});
 state->setUniformVec4("uCircle",{castleRevealMaskCenter.x,castleRevealMaskCenter.y,castleRevealMaskRadius,castleRevealMaskExterior?1.f:0.f});
}

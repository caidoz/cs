// Included after the shared sprite renderer in Func_Graphics.cpp.
#include "RaidRegionScenery.h"
namespace RaidRegionScenery {DrawStats LastDraw;}
static void DrawRaidRegionView(int region,int viewX,int viewTop,int viewW,int viewH,int ground,float travel,double hour){
 using namespace RaidRegionScenery;
 region=std::max(0,std::min(Count-1,region));
 LastDraw=DrawStats();LastDraw.scene=region;
 const auto c=Regions[Biomes[region]];const float s=(AdaptiveUi::inBackground()?DX:viewW)/640.f;
 const int viewBottom=viewTop-viewH;
 const int topColor=shade(c.sky,hour,0),horizon=shade(c.horizon,hour,1);
 const int savedAlpha=m_lgrpAlpha,savedColor=baseColor;
 const int oldX=clipX,oldY=clipY,oldX2=clipX2,oldY2=clipY2;
 SetSectionClip(viewX,viewTop,viewW,viewH,false);
 const auto restore=[&](){clipX=oldX;clipY=oldY;clipX2=oldX2;clipY2=oldY2;SetAlpha(savedAlpha);SetColor(savedColor);};
 SetAlpha(32);SetColor(0);
 for(int band=0;band<32;++band){
  const int top=viewTop-viewH*band/32,bottom=viewTop-viewH*(band+1)/32;
  const auto color=LobbySkyCycle::mix(rgb(topColor),rgb(horizon),std::min(1.f,band/22.f));
  MemRect(viewX,top,viewW,top-bottom,pack(color));
 }
 const int image=STAGEBG_FIRST_IMG+imageOffset(region);
 LastDraw.image=image;
 if(!sprite[image])LoadImg(image);
 if(!sprite[image]){restore();return;}
 if(!texture[image])LoadTexture(image);
 if(!texture[image]){restore();return;}
 auto* atlas=texture[image];atlas->setAliasTexParameters();
 const auto size=atlas->getContentSizeInPixels();const int half=int(size.height)/2;
 static cocos2d::GLProgram* shader=nullptr;
 if(!shader){shader=cocos2d::GLProgram::createWithByteArrays(cocos2d::ccPositionTextureColor_noMVP_vert,R"(
#ifdef GL_ES
precision mediump float;
#endif
varying vec2 v_texCoord;
varying vec4 v_fragmentColor;
uniform vec2 uPixel;
uniform vec2 uRows;
void main(){
 vec2 at=(floor(v_texCoord/uPixel)+.5)*uPixel;
 vec4 ink=texture2D(CC_Texture0,at);
 float alpha=(1.-step(.50,dot(ink.rgb,vec3(.299,.587,.114))))*v_fragmentColor.a;
 // Ignore any ink bleed at the divider between the two authored strips.
 alpha*=step(uRows.x+(uRows.y-uRows.x)*.04,at.y)*(1.-step(uRows.y,at.y));
 gl_FragColor=vec4(v_fragmentColor.rgb*alpha,alpha);
})");if(shader)shader->retain();}
 for(int layer=0;layer<2;++layer){
  const int color=shade(layer?c.nearLand:c.farLand,hour,layer?3:2);
  const float tile=float(AdaptiveUi::inBackground()?DX:viewW),zoom=tile/size.width;
  const int top=ground+int((layer?240:360)*s),bottom=top-int(half*zoom);
  if(bottom>viewBottom){const int y=std::min(viewTop,bottom);MemRect(viewX,y,viewW,y-viewBottom,color);}
  const float distance=std::max(0.f,travel)*(layer?15.4f:3.2f)*s;
  const int first=int(std::floor(distance/tile));const float offset=distance-first*tile;
  for(int i=0;i<(int)std::ceil(viewW/tile)+2;++i){
   const int left=viewX+int(std::floor(-offset+i*tile));if(left>=viewX+viewW)break;
   const int clippedLeft=std::max(viewX,left),clippedRight=std::min(viewX+viewW,left+int(tile));
   const int clippedTop=std::min(viewTop,top),clippedBottom=std::max(viewBottom,bottom);
   if(clippedRight<=clippedLeft||clippedTop<=clippedBottom)continue;
   const bool mirror=((first+i)&1)!=0;
   const float sw=(clippedRight-clippedLeft)/zoom,sh=(clippedTop-clippedBottom)/zoom;
   float sx=(clippedLeft-left)/zoom;if(mirror)sx=size.width-sx-sw;
   LoadSpriteFromTexture(image);auto* src=renderSprite[getSpriteIdx];
   src->setTextureRect(cocos2d::Rect(sx,layer*half+(top-clippedTop)/zoom,sw,sh));
   src->setPosition({float(clippedLeft),float(clippedTop)});src->setScale(zoom);
   src->setFlippedX(mirror);src->setFlippedY(false);
   src->setColor(cocos2d::Color3B((color>>16)&255,(color>>8)&255,color&255));src->setOpacity(255);
   if(shader){auto* state=cocos2d::GLProgramState::create(shader);
    const float pixel=std::max(1.f,std::floor(size.width/256.f));
    state->setUniformVec2("uPixel",{pixel/atlas->getPixelsWide(),pixel/atlas->getPixelsHigh()});src->setGLProgramState(state);
    state->setUniformVec2("uRows",{layer*half/float(atlas->getPixelsHigh()),(layer+1)*half/float(atlas->getPixelsHigh())});
   }
   src->setBlendFunc(cocos2d::BlendFunc::ALPHA_PREMULTIPLIED);AfterSpriting(src);
   LastDraw.layers|=1<<layer;LastDraw.shader=shader!=nullptr;
   LastDraw.uniform&=std::abs(src->getScaleX()-src->getScaleY())<.0001f;
  }
 }
 restore();
}
void DrawRaidRegionBackdrop(int scene,int ground,float travel,double hour){const int top=AdaptiveUi::sceneTop(DY),bottom=AdaptiveUi::sceneBottom(0);DrawRaidRegionView(scene,0,top,AdaptiveUi::inBackground()?AdaptiveUi::sceneWidth():DX,top-bottom,ground,travel,hour);}
void DrawRaidRegionPreview(int scene,int x,int top,int w,int h,double hour){DrawRaidRegionView(scene,x,top,w,h,top-h+int(4*w/640.f),0,hour);}

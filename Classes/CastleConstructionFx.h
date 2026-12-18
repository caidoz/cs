#pragma once
#include <chrono>
#include <cmath>
void DrawMenuBackdropCrop(cocos2d::Texture2D*,int,int,int,int,int,int,int,int);
inline double& CastleConstructionWorkReviewClock(){static double value=-1;return value;}
inline float CastleConstructionHammerAngle(float phase){
 const auto ease=[](float t){return t*t*(3-2*t);};
 if(phase<.40f)return -55-30*ease(phase/.40f);
 if(phase<.55f)return -85+130*ease((phase-.40f)/.15f);
 if(phase<.72f)return 45-25*ease((phase-.55f)/.17f);
 return 20-75*ease((phase-.72f)/.28f);
}
inline void DrawCastleConstructionHammer(cocos2d::Texture2D* atlas,int cell,float gripX,float gripY,float width,float angle){
 static std::vector<cocos2d::Sprite*> pool;static unsigned stamp=~0u;static int slot=0;
 const unsigned frame=cocos2d::Director::getInstance()->getTotalFrames();if(stamp!=frame){stamp=frame;slot=0;}
 if(slot>=(int)pool.size()){auto* sprite=cocos2d::Sprite::createWithTexture(atlas);sprite->retain();pool.push_back(sprite);}
 auto* sprite=pool[slot++];sprite->setTexture(atlas);sprite->setTextureRect({0,0,(float)cell,(float)cell});
 sprite->setAnchorPoint({.75f,.10f});sprite->setPosition({gripX,gripY});sprite->setScale(width/cell);sprite->setRotation(-angle);
 sprite->setColor(cocos2d::Color3B::WHITE);sprite->setOpacity(m_lgrpAlpha*255/32);VisitConversationSceneSprite(sprite);
}
inline int* CastleConstructionWorkBounds(){static int bounds[4]={};return bounds;}
// Shared room-local work tools. Uses wall animation time; never edits a job receipt.
inline void DrawCastleConstructionWork(int x,int top,int w,int h){
 const auto& job=robin.castleConstruction;
 if(!job.version||job.committed||MC_knlCurrentTimeStamp()>=job.until||w<=0||h<=0)return;
 const double clock=CastleConstructionWorkReviewClock()>=0?CastleConstructionWorkReviewClock():std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
 const float s=DX/640.f,t=(float)std::fmod(clock,60.0),beat=(float)(std::fmod(clock,.85)/.85);
 // Keep the tools readable even on the small facility thumbnail. Their anchor
 // remains the actual room, while the transparent sprites extend beyond it.
 const float z=std::max(.85f,std::min(1.35f,w/(140.f*s)))*s;
 const float cx=x+w*.5f,cy=top-h*.5f;
 int* bounds=CastleConstructionWorkBounds();bounds[0]=(int)(cx-78*z);bounds[1]=(int)(cy+110*z);bounds[2]=(int)(228*z);bounds[3]=(int)(190*z);
 const int old=m_lgrpAlpha;
 auto* atlas=cocos2d::Director::getInstance()->getTextureCache()->addImage("res/construction-tools-v1.png");
 if(atlas){
  atlas->setAliasTexParameters();const auto size=atlas->getContentSizeInPixels();const int cell=(int)size.width/2;
  const auto sprite=[&](int col,int row,float left,float y,float width){DrawMenuBackdropCrop(atlas,col*cell,row*cell,cell,cell,(int)left,(int)y,(int)width,(int)width);};
  if(beat>=.55f&&beat<.80f){
   const float dust=(beat-.55f)/.25f;SetAlpha((int)(old*(1-dust)));
   sprite(dust<.5f?0:1,1,cx-60*z,cy+37*z,(64+30*dust)*z);
  }
  SetAlpha(old);
  // Grip stays planted. At 45 degrees the actual head (0.23,0.25 in the
  // source cell) reaches the facility contact point (cx-20,cy+20).
  const float headX=-.52f*84*z,headY=.65f*84*z,cs=.70710678f;
  const float gripX=cx-20*z-(headX-headY)*cs,gripY=cy+20*z-(headX+headY)*cs;
  DrawCastleConstructionHammer(atlas,cell,gripX,gripY,84*z,CastleConstructionHammerAngle(beat));
  sprite(1,0,cx-7*z+std::sin(t*11)*8*z,cy+32*z,94*z);
 }
 SetAlpha(old);
 // Throttle globally across the world and menu views, and stop with the real timer.
 static long long lastHitCycle=-1;static double lastSaw=-1;
 const long long cycle=(long long)std::floor(clock/.85);
 if(beat>=.55f&&cycle!=lastHitCycle){lastHitCycle=cycle;PlayMusic(M_IRON);}
 if(clock-lastSaw>1.4){lastSaw=clock;PlayMusic(M_MACHINE);}
}

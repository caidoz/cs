#pragma once
#include <chrono>
#include <cmath>
void DrawMenuBackdropCrop(cocos2d::Texture2D*,int,int,int,int,int,int,int,int);
inline int* CastleConstructionWorkBounds(){static int bounds[4]={};return bounds;}
// Shared room-local work tools. Uses wall animation time; never edits a job receipt.
inline void DrawCastleConstructionWork(int x,int top,int w,int h){
 const auto& job=robin.castleConstruction;
 if(!job.version||job.committed||MC_knlCurrentTimeStamp()>=job.until||w<=0||h<=0)return;
 const double clock=std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
 const float s=DX/640.f,t=(float)std::fmod(clock,60.0),beat=std::fmod(t,.7f)/.7f;
 // Keep the tools readable even on the small facility thumbnail. Their anchor
 // remains the actual room, while the transparent sprites extend beyond it.
 const float z=std::max(.85f,std::min(1.35f,w/(140.f*s)))*s;
 const float cx=x+w*.5f,cy=top-h*.5f,lift=std::sin(beat*3.14159265f)*18*z;
 int* bounds=CastleConstructionWorkBounds();bounds[0]=(int)(cx-78*z);bounds[1]=(int)(cy+76*z);bounds[2]=(int)(156*z);bounds[3]=(int)(150*z);
 const int old=m_lgrpAlpha;
 auto* atlas=cocos2d::Director::getInstance()->getTextureCache()->addImage("res/construction-tools-v1.png");
 if(atlas){
  atlas->setAliasTexParameters();const auto size=atlas->getContentSizeInPixels();const int cell=(int)size.width/2;
  const auto sprite=[&](int col,int row,float left,float y,float width){DrawMenuBackdropCrop(atlas,col*cell,row*cell,cell,cell,(int)left,(int)y,(int)width,(int)width);};
  SetAlpha((int)(old*(.45f+.45f*(1-beat))));
  sprite(beat<.48f?0:1,1,cx-60*z,cy+37*z,120*z);
  SetAlpha(old);
  sprite(0,0,cx-72*z,cy+73*z+lift,84*z);
  sprite(1,0,cx-7*z+std::sin(t*11)*8*z,cy+32*z,94*z);
 }
 SetAlpha(old);
 // Throttle globally across the world and menu views, and stop with the real timer.
 static double lastHit=-1,lastSaw=-1;
 if(beat<.16f&&clock-lastHit>.56){lastHit=clock;PlayMusic(M_IRON);}
 if(clock-lastSaw>1.4){lastSaw=clock;PlayMusic(M_MACHINE);}
}

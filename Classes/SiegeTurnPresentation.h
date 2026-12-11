#pragma once
#include <algorithm>
#include <cmath>

// Presentation only: no battle RNG, energy, ownership or saved state.
namespace SiegeTurnPresentation {
struct Rect {float x,y,w,h;}; // y is the upper edge, as in the native renderer.
inline Rect profile(int width,int height,int side){
 const float s=width/640.f;
 const int gap=(int)(8*s),left=(int)(12*s),w=(width-(int)(80*s)-gap)/2;
 return {(float)(left+side*(w+gap)),height-8*s,(float)w,(float)(int)(44*s)};
}
inline float overlap(Rect a,Rect b){
 return std::max(0.f,std::min(a.x+a.w,b.x+b.w)-std::max(a.x,b.x))*
        std::max(0.f,std::min(a.y,b.y)-std::max(a.y-a.h,b.y-b.h));
}
struct Plan {
 Rect actions,reel,board,bottom;float coverage=0;bool compact=false;
};
constexpr float MaxBattleCoverage=.30f;
inline Plan plan(int width,int height,int columns,int rows,int cell,int bottomTop,int arenaBottom,int reelWidth,int reelHeight){
 const float s=width/640.f;Plan p;
 // Three standard action faces above the enemy housing, below pause/back.
 const int margin=(int)(24*s),gap=(int)(12*s);
 const int buttonWidth=(width-2*margin-2*gap)/3;
 p.actions={(float)margin,height-64*s,(float)(3*buttonWidth+2*gap),(float)(int)(64*s)};
 p.reel={(width-reelWidth)*.5f,p.actions.y-p.actions.h-16*s,(float)reelWidth,(float)reelHeight};
 p.board={(width-columns*cell)*.5f,p.reel.y-p.reel.h-16*s,(float)(columns*cell),(float)(rows*cell)};
 p.bottom={p.board.x,(float)bottomTop,p.board.w,p.board.h};
 // Measure visible frame bounds, including the roulette's side gears.
 const Rect reel={p.reel.x-30*s,p.reel.y+8*s,p.reel.w+60*s,p.reel.h+16*s};
 const Rect board={p.board.x-8*s,p.board.y+8*s,p.board.w+16*s,p.board.h+16*s};
 const Rect battlefield={0,(float)height,(float)width,(float)std::max(1,height-arenaBottom)};
 Rect intersection={std::max(reel.x,board.x),std::min(reel.y,board.y),0,0};
 intersection.w=std::max(0.f,std::min(reel.x+reel.w,board.x+board.w)-intersection.x);
 intersection.h=std::max(0.f,intersection.y-std::max(reel.y-reel.h,board.y-board.h));
 p.coverage=(overlap(profile(width,height,0),battlefield)+overlap(profile(width,height,1),battlefield)+overlap(p.actions,battlefield)+overlap(reel,battlefield)+overlap(board,battlefield)-overlap(intersection,battlefield))/(battlefield.w*battlefield.h);
 p.compact=p.coverage>MaxBattleCoverage;
 return p;
}
inline float unit(float t){return std::max(0.f,std::min(1.f,t));}
inline float ease(float t){t=unit(t);return 1-(1-t)*(1-t)*(1-t);}
inline float clunk(float t){
 t=unit(t);if(t>=1)return 1;
 // A small, damped mechanical settle, never scaling the cards or text.
 return 1-std::pow(1-t,3.f)+std::sin(t*3.14159265f*4)*t*(1-t)*.20f;
}
inline Rect mix(Rect a,Rect b,float t){return {a.x+(b.x-a.x)*t,a.y+(b.y-a.y)*t,a.w,a.h};}
// All enemy panels share a short anticipation dip, then accelerate upward together.
inline float launchOffset(const Plan& p,int height,float age){
 const float scale=p.actions.h/64.f;
 const float dip=18*scale;
 if(age<.14f)return -dip*std::sin(unit(age/.14f)*1.57079633f);
 const float t=unit((age-.14f)/.28f);
 const float travel=height-(p.board.y-p.board.h)+40*scale;
 return -dip+(travel+dip)*t*t*t;
}
enum Stage {Hidden,Entering,Planning,Clearing,Fighting,Leaving};
struct State {
 Stage stage=Hidden;float age=0;bool compact=false,alreadyCleared=false;
 void reset(){stage=Hidden;age=0;compact=false;alreadyCleared=false;}
 void begin(bool transient){compact=transient;age=0;stage=compact?Entering:Planning;}
 void attack(){if(stage==Planning){stage=compact?Clearing:Fighting;age=0;}}
 void leave(){if(stage==Leaving||stage==Hidden)return;alreadyCleared=stage==Fighting;stage=compact?Leaving:Hidden;age=0;}
 void advance(float dt){
  age+=std::max(0.f,std::min(.1f,dt));
  if(stage==Entering&&age>=.64f){stage=Planning;age=0;}
  if(stage==Clearing&&age>=.42f){stage=Fighting;age=0;}
  if(stage==Leaving&&age>=.42f){stage=Hidden;age=0;}
 }
 bool arriving()const{return stage==Entering;}
 bool attackReady()const{return stage==Fighting;}
 Rect actions(const Plan& p,int height)const{
  Rect result=p.actions;result.y+=reel(p,height).y-p.reel.y;return result;
 }
 Rect reel(const Plan& p,int height)const{
  Rect off=p.reel;off.y+=launchOffset(p,height,.42f);
  if(!compact)return p.reel;
  if(stage==Entering){Rect entry=p.reel;entry.y=height+p.reel.h+32;return mix(entry,p.reel,clunk(age/.34f));}
  if(stage==Planning)return p.reel;
  if(stage==Clearing||(stage==Leaving&&!alreadyCleared)){Rect r=p.reel;r.y+=launchOffset(p,height,age);return r;}
  return off;
 }
 Rect board(const Plan& p,int height)const{
  Rect off=p.board;off.y+=launchOffset(p,height,.42f);
  if(!compact)return p.board;
  if(stage==Entering){Rect entry=p.board;entry.y=height+p.board.h+32;return mix(entry,p.board,clunk((age-.14f)/.50f));}
  if(stage==Planning)return p.board;
  if(stage==Clearing||(stage==Leaving&&!alreadyCleared)){Rect r=p.board;r.y+=launchOffset(p,height,age);return r;}
  return off;
 }
};
}

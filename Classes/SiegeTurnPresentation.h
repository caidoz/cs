#pragma once
#include <algorithm>
#include <cmath>

// Presentation only: no battle RNG, energy, ownership or saved state.
namespace SiegeTurnPresentation {
struct Rect {float x,y,w,h;}; // y is the upper edge, as in the native renderer.
inline float overlap(Rect a,Rect b){
 return std::max(0.f,std::min(a.x+a.w,b.x+b.w)-std::max(a.x,b.x))*
        std::max(0.f,std::min(a.y,b.y)-std::max(a.y-a.h,b.y-b.h));
}
struct Plan {
 Rect reel,board,bottom;float coverage=0;bool compact=false;
};
constexpr float MaxBattleCoverage=.30f;
inline Plan plan(int width,int height,int columns,int rows,int cell,int bottomTop,int arenaBottom,int reelWidth,int reelHeight){
 const float s=width/640.f;Plan p;
 p.reel={(width-reelWidth)*.5f,height-56*s,(float)reelWidth,(float)reelHeight};
 p.board={(width-columns*cell)*.5f,p.reel.y-p.reel.h-16*s,(float)(columns*cell),(float)(rows*cell)};
 p.bottom={p.board.x,(float)bottomTop,p.board.w,p.board.h};
 // Measure visible frame bounds, including the roulette's side gears.
 const Rect reel={p.reel.x-30*s,p.reel.y+8*s,p.reel.w+60*s,p.reel.h+16*s};
 const Rect board={p.board.x-8*s,p.board.y+8*s,p.board.w+16*s,p.board.h+16*s};
 const Rect battlefield={0,(float)height,(float)width,(float)std::max(1,height-arenaBottom)};
 Rect intersection={std::max(reel.x,board.x),std::min(reel.y,board.y),0,0};
 intersection.w=std::max(0.f,std::min(reel.x+reel.w,board.x+board.w)-intersection.x);
 intersection.h=std::max(0.f,intersection.y-std::max(reel.y-reel.h,board.y-board.h));
 p.coverage=(overlap(reel,battlefield)+overlap(board,battlefield)-overlap(intersection,battlefield))/(battlefield.w*battlefield.h);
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
enum Stage {Hidden,Entering,Planning,Clearing,Fighting,Leaving};
struct State {
 Stage stage=Hidden;float age=0;bool compact=false,exitFromBottom=false;
 void reset(){stage=Hidden;age=0;compact=false;exitFromBottom=false;}
 void begin(bool transient){compact=transient;age=0;stage=compact?Entering:Planning;}
 void attack(){if(stage==Planning){stage=compact?Clearing:Fighting;age=0;}}
 void leave(){if(stage==Leaving||stage==Hidden)return;exitFromBottom=stage==Fighting;stage=compact?Leaving:Hidden;age=0;}
 void advance(float dt){
  age+=std::max(0.f,std::min(.1f,dt));
  if(stage==Entering&&age>=.64f){stage=Planning;age=0;}
  if(stage==Clearing&&age>=.60f){stage=Fighting;age=0;}
  if(stage==Leaving&&age>=.40f){stage=Hidden;age=0;}
 }
 bool arriving()const{return stage==Entering;}
 bool attackReady()const{return stage==Fighting;}
 Rect reel(const Plan& p,int height)const{
  Rect off=p.reel;off.y=height+p.reel.h+32;
  if(!compact)return p.reel;
  if(stage==Entering)return mix(off,p.reel,clunk(age/.34f));
  if(stage==Planning)return p.reel;
  if(stage==Clearing)return mix(p.reel,off,ease(age/.24f));
  if(stage==Leaving&&!exitFromBottom)return mix(p.reel,off,ease(age/.24f));
  return off;
 }
 Rect board(const Plan& p,int height)const{
  Rect off=p.board;off.y=height+p.board.h+32;
  if(!compact)return p.board;
  if(stage==Entering)return mix(off,p.board,clunk((age-.14f)/.50f));
  if(stage==Planning)return p.board;
  if(stage==Clearing)return mix(p.board,p.bottom,ease((age-.24f)/.36f));
  if(stage==Fighting)return p.bottom;
  if(stage==Leaving){Rect out=p.board;out.y=-24;return mix(exitFromBottom?p.bottom:p.board,out,ease(age/.40f));}
  return off;
 }
};
}

#include "../../Classes/SiegeTurnPresentation.h"
#include "../../Classes/PortraitGameLayout.h"
#include "../../Classes/RouletteCardMotion.h"
#include <cassert>
#include <cstdio>
using namespace SiegeTurnPresentation;
int main(){
 for(int width:{320,640,1080})for(int height640:{851,1069,1138,1280,1387,1391,1408,1436,1495,1571})for(int columns:{4,5,6,7,8}){
  const int height=(int)(height640*width/640.f);const auto b=PortraitGame::battle(width,height,4,columns);
  const auto p=plan(width,height,columns,4,b.cell,b.boardTop,b.boardTop+(int)(54*b.scale),b.slotWidth,b.slotHeight);
  assert(p.coverage>=0&&p.coverage<=1&&p.compact==(p.coverage>MaxBattleCoverage));
  assert(p.reel.y-p.reel.h>p.board.y&&p.board.w<=width);
  assert(p.actions.y<=height-48*width/640.f&&p.actions.x>=0&&p.actions.x+p.actions.w<=width);
  const auto own=profile(width,height,0),enemy=profile(width,height,1);
  assert(own.y==enemy.y&&own.h==enemy.h&&own.x>=0&&own.x+own.w<enemy.x);
  assert(enemy.x+enemy.w<=width-54*width/640.f); // Pause button remains outside both profiles.
  assert(own.y-own.h>=p.actions.y+10*width/640.f);
  const int margin=(int)(24*b.scale),gap=(int)(12*b.scale);
  assert(p.actions.h==b.actionHeight);
  assert((p.actions.w-2*gap)/3==(width-2*margin-2*gap)/3);
  assert(p.actions.y-p.actions.h>=p.reel.y+16*width/640.f-.01f);
  if(width==640)std::printf("OBS viewport=%dx%d cells=%d coverage=%.6f compact=%d\n",width,height,columns*4,p.coverage,p.compact);
  for(int fps:{24,30,60,120}){
   State state;state.begin(p.compact);const float dt=1.f/fps;
   int frames=0;while(state.arriving()){auto r=state.reel(p,height),g=state.board(p,height),a=state.actions(p,height);assert(r.w==p.reel.w&&g.w==p.board.w&&g.h==p.board.h);assert(std::abs(a.y-r.y-(p.actions.y-p.reel.y))<.01f);assert(++frames<fps*2);state.advance(dt);}
   assert(state.stage==Planning);
   const auto planned=state.board(p,height);assert(std::abs(planned.y-p.board.y)<.01f);
   state.attack();frames=0;
   if(p.compact){
    for(float age:{0.f,.07f,.14f,.24f,.34f,.42f}){
     state.age=age;
     const auto r=state.reel(p,height),g=state.board(p,height),a=state.actions(p,height);
     assert(std::abs((r.y-p.reel.y)-(g.y-p.board.y))<.01f);
     assert(std::abs((a.y-p.actions.y)-(g.y-p.board.y))<.01f);
     if(age>0&&age<=.14f)assert(g.y<p.board.y);
     if(age==.42f)assert(g.y-g.h>height);
    }
    state.age=0;
   }
   while(!state.attackReady()){assert(++frames<fps*2);state.advance(dt);}
   const auto reel=state.reel(p,height),grid=state.board(p,height);
   if(p.compact){assert(reel.y-reel.h>height&&grid.y-grid.h>height);}
   else{assert(reel.y==p.reel.y&&grid.y==p.board.y);}
   state.leave();frames=0;
   while(state.stage!=Hidden){assert(++frames<fps*2);state.advance(dt);}
   // Spin-only turns also finish instead of waiting for a nonexistent attack.
   state.begin(p.compact);while(state.arriving())state.advance(dt);state.leave();frames=0;
   while(state.stage!=Hidden){assert(++frames<fps*2);state.advance(dt);}
   state.reset();assert(state.stage==Hidden&&!state.compact);
  }
 }
 const auto small=PortraitGame::battle(640,851,4,4),tall=PortraitGame::battle(640,1408,4,4);
 assert(plan(640,851,4,4,small.cell,small.boardTop,small.boardTop+54,small.slotWidth,small.slotHeight).compact);
 // Full-sized opponent actions can also require sequential panels on tall screens.
 const auto tallPlan=plan(640,1408,4,4,tall.cell,tall.boardTop,tall.boardTop+54,tall.slotWidth,tall.slotHeight);
 assert(tallPlan.compact==(tallPlan.coverage>MaxBattleCoverage));
 for(float scale:{.5f,1.f,1.6875f})for(float targetY:{100.f,800.f}){
  using RouletteCardMotion::sample;
  const auto start=sample(200,400,300,targetY,0,scale),end=sample(200,400,300,targetY,1,scale);
  assert(start.x==200&&start.y==400&&end.x==300&&std::abs(end.y-targetY)<.001f);
  const auto kick=sample(200,400,300,targetY,.08f,scale);
  assert((kick.x-200)*100+(kick.y-400)*(targetY-400)<0); // Opposes travel on both sides.
  const auto land=sample(200,400,300,targetY,.89f,scale);
  assert(land.y<targetY&&land.pulse>1.07f);
  // Single-precision sin(pi) may be a few ULP below zero at the endpoint.
  for(int f=0;f<=120;++f){const auto pose=sample(200,400,300,targetY,f/120.f,scale);assert(std::isfinite(pose.x)&&std::isfinite(pose.y)&&pose.sizeProgress>=0&&pose.sizeProgress<=1&&pose.pulse>=.99999f&&pose.pulse<=1.081f);}
 }
 std::puts("PASS coverage-based PVP panels, sequential clocks, unchanged card bounds and attack/exit gates across widths, capacities and frame rates");
}

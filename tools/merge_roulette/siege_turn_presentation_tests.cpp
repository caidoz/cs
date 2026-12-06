#include "../../Classes/SiegeTurnPresentation.h"
#include "../../Classes/PortraitGameLayout.h"
#include <cassert>
#include <cstdio>
using namespace SiegeTurnPresentation;
int main(){
 for(int width:{320,640,1080})for(int height640:{851,1069,1138,1280,1387,1391,1408,1436,1495,1571})for(int columns:{4,5,6,7,8}){
  const int height=(int)(height640*width/640.f);const auto b=PortraitGame::battle(width,height,4,columns);
  const auto p=plan(width,height,columns,4,b.cell,b.boardTop,b.boardTop+(int)(54*b.scale),b.slotWidth,b.slotHeight);
  assert(p.coverage>=0&&p.coverage<=1&&p.compact==(p.coverage>MaxBattleCoverage));
  assert(p.reel.y-p.reel.h>p.board.y&&p.board.w<=width);
  if(width==640)std::printf("OBS viewport=%dx%d cells=%d coverage=%.6f compact=%d\n",width,height,columns*4,p.coverage,p.compact);
  for(int fps:{24,30,60,120}){
   State state;state.begin(p.compact);const float dt=1.f/fps;
   int frames=0;while(state.arriving()){auto r=state.reel(p,height),g=state.board(p,height);assert(r.w==p.reel.w&&g.w==p.board.w&&g.h==p.board.h);assert(++frames<fps*2);state.advance(dt);}
   assert(state.stage==Planning);
   const auto planned=state.board(p,height);assert(std::abs(planned.y-p.board.y)<.01f);
   state.attack();frames=0;
   while(!state.attackReady()){assert(++frames<fps*2);state.advance(dt);}
   const auto reel=state.reel(p,height),grid=state.board(p,height);
   if(p.compact){assert(reel.y-reel.h>height&&std::abs(grid.y-p.bottom.y)<.01f);}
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
 assert(!plan(640,1408,4,4,tall.cell,tall.boardTop,tall.boardTop+54,tall.slotWidth,tall.slotHeight).compact);
 std::puts("PASS coverage-based PVP panels, sequential clocks, unchanged card bounds and attack/exit gates across widths, capacities and frame rates");
}

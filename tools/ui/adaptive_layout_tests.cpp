#include "AdaptiveLayout.h"
#include "BossAttackCamera.h"
#include "PortraitGameLayout.h"
#include "UiViewportSizing.h"
#include "SignInButtonMetrics.h"
#include "CombatGridProjection.h"
#include "RetroUiLayout.h"
#include <cassert>
#include <cstdio>
namespace AdaptiveUi {bool testWide=false;bool wideLobby(){return testWide;}}
int main(){
 using namespace AdaptiveUi;
 int checks=0;
 state()=State();
 state().layout=calculate(1280,900,false,true);state().fixedCombatActors=true;
 for(float extent:{640.f,1200.f,2400.f}){state().cameraLeft=0;state().cameraRight=extent;state().cameraTop=extent;WorldScope camera(600,2000);assert(state().worldScale==1);}
 state()=State();
 state().layout=calculate(1280,900,false,true);
 state().layout.worldWidth=state().layout.width;state().layout.worldX=state().layout.controlsX=0;
 state().siegeMode=[](){return true;};state().siegeEnemyTurn=[](){return false;};
 assert(wideSiege()&&!uprightGrid()&&controlOrigin()==0);
 for(float seam:{.46f,.5f,.54f}){
  const auto hinge=siegeLayout(calculate(1280,900,false,true,seam,.02f),900.f/1280,seam,.02f);
  assert(640<=hinge.width*(seam-.01f)&&hinge.width-640>=hinge.width*(seam+.01f));
 }
 {SiegeSideScope foe(true);float x=24,y=100;point(x,y);assert(x==state().layout.width-640+24);}
 state().siegeEnemyTurn=[](){return true;};assert(controlOrigin()==state().layout.width-640);
 {SiegeSideScope friendly(false);float x=24,y=100;point(x,y);assert(x==24);}
 {WorldScope camera(600,900);assert(state().worldScale==1&&state().worldDy==0);}
 state()=State();
 for(auto dims:{std::pair<float,float>{360,800},{412,915},{384,832}})for(float seam:{.46f,.5f,.54f}){
  state().layout=tabletopLayout(dims.first,dims.second,seam,.01f);state().dpPerLogical=dims.first/640;
  assert(tabletop()&&!uprightGrid());
  const auto& l=state().layout;assert(l.controlsHeight+l.gap<=l.worldBottom+.01f&&l.worldBottom<l.height);
  for(int cols=4;cols<=8;++cols){const auto b=PortraitGame::battle(640,l.logicalHeight,4,cols);
   assert(b.boardTop<l.controlsHeight&&b.boardBottom>b.slotTop&&b.slotTop-b.slotHeight>b.energyTop);
   assert(b.actionHeight*state().dpPerLogical>=47.99f&&cols*b.cell<=592);++checks;
  }
  state().cameraLeft=0;state().cameraRight=640;state().cameraTop=1400;
  {WorldScope camera(600,1400);float x=320,y=600;point(x,y);assert(y>=l.worldBottom&&y<l.height);}
 }
 assert(!tabletopLayout(360,800,.1f,0).tabletop);
 state()=State();
 for(auto viewport:{std::pair<float,float>{884,981},{1024,923},{1024,1366},{1366,1024},{640,850}})for(bool hand:{false,true}){
  const auto battle=calculate(viewport.first,viewport.second,false,hand);
  const auto menu=centeredMenuLayout(battle,viewport.first,viewport.second);
  assert(menu.centeredMenu&&menu.logicalHeight>=849&&menu.battleHeight==battle.logicalHeight);
  assert(std::abs(menu.controlsX+320-menu.width*.5f)<.01f);
  assert(std::abs(menu.width/menu.height-viewport.first/viewport.second)<.001f);
  state().layout=menu;state().dpPerLogical=viewport.first/menu.width;
  float x=320,y=menu.height*.5f;point(x,y);assert(std::abs(x-menu.width*.5f)<.01f);
  const auto dialog=RetroUi::Dialog(640,menu.logicalHeight),close=RetroUi::Close(dialog,640);
  assert(dialog.w>=menu.width*.89f&&dialog.h>=menu.height*.74f);
  assert(close.x+close.w<=dialog.x+dialog.w&&close.top<=dialog.top);
  assert(close.w*state().dpPerLogical>=47.9f);
  assert(sceneLeft()<=dialog.x&&sceneLeft()+sceneWidth()>=dialog.x+dialog.w);++checks;
  state().popupOpen=true;state().popupScale=.2f;
  float cx=320,cy=menu.height*.5f;point(cx,cy);assert(std::abs(cx-menu.width*.5f)<.01f&&std::abs(cy-menu.height*.5f)<.01f);
  const float originalHeader=1.6f;state().layout.headerScale=originalHeader*menu.width/battle.width;
  const float physicalHeader=headerUiScale()*state().dpPerLogical;
  assert(std::abs(physicalHeader-originalHeader*viewport.first/battle.width)<.001f);
  {HeaderScope header;assert(!popupAnimating());assert(std::abs(scale()-headerUiScale())<.001f);}
  state().popupOpen=false;state().popupScale=1;
 }
 state().layout=Layout();state().dpPerLogical=1;
 for(int columns=4;columns<=8;++columns)for(bool upright:{false,true}){
  for(int w=1;w<=3;++w)for(int h=1;h<=3;++h)
   for(int x=0;x+w<=columns;++x)for(int y=0;y+h<=4;++y){
    const auto r=CombatGridProjection::display(upright,columns,x,y,w,h);
    assert(r.x>=0&&r.y>=0&&r.x+r.w<=(upright?4:columns)&&r.y+r.h<=(upright?columns:4));
    const auto center=CombatGridProjection::logical(upright,columns,r.x+r.w*.5f,r.y+r.h*.5f);
    assert(center.x==x+w*.5f&&center.y==y+h*.5f);
    for(int gx=0;gx<w;++gx)for(int gy=0;gy<h;++gy){
     const auto tile=CombatGridProjection::display(upright,columns,x+gx,y+gy,1,1);
     const auto pick=CombatGridProjection::logical(upright,columns,tile.x+.5f,tile.y+.5f);
     assert((int)pick.x==x+gx&&(int)pick.y==y+gy);
    }
    ++checks;
   }
 }
 for(auto dims:{std::pair<float,float>{1280,900},{884,980},{1024,1366},{1004,1427}}){
  for(bool left:{false,true})for(float hinge:{0.f,.5f,.43f}){
   auto l=calculate(dims.first,dims.second,false,left,hinge,hinge?.02f:0);
   assert(l.split&&l.worldWidth>0&&l.controlsX>=0&&l.controlsX+640<=l.width+.1f);
   assert(l.worldX+l.worldWidth<=l.width+.1f);
   assert(l.worldX+l.worldWidth<=l.controlsX+.1f||l.controlsX+640<=l.worldX+.1f);
   state().layout=l;
   float x=128,y=250;point(x,y);assert(std::abs(x-(128+l.controlsX))<.01f&&y==250);
   {WorldScope camera(500,l.height);float px=250,py=530;point(px,py);
    assert(std::abs((px-l.worldX-state().worldDx)/state().worldScale-250)<.01f);
    assert(std::abs((py-state().worldDy)/state().worldScale-530)<.01f);
    {BackgroundScope background;float left=0,top=(float)sceneTop((int)l.height);point(left,top);
     assert(std::abs(left)<.01f&&top>=l.height);
     float right=(float)sceneWidth(),bottom=(float)sceneBottom(0);point(right,bottom);
     assert(right>=l.width&&bottom<=.01f);
    }
    float restoredX=250,restoredY=530;point(restoredX,restoredY);
    assert(std::abs(restoredX-px)<.01f&&std::abs(restoredY-py)<.01f);
   }
   assert(state().worldDepth==0&&state().worldScale==1);++checks;
  }
 }
 for(auto dims:{std::pair<float,float>{390,844},{390,900},{430,950},{820,390},{580,900}}){
  assert(!calculate(dims.first,dims.second,false,false).split);++checks;
 }
 assert(calculate(590,900,true,false).split);
 assert(!calculate(575,900,true,false).split);
 assert(!calculate(884,980,false,false,.1f,.04f).split);
 for(int height:{857,1071,1309,1420,1490,1728,1820})for(int columns=4;columns<=8;++columns){
  state().layout.split=false;const auto reference=PortraitGame::battle(640,height,4,columns);
  state().layout.split=true;const auto b=PortraitGame::battle(640,height,4,columns);
  assert(std::abs((b.boardTop+b.boardBottom)*.5f-height*.5f)<=.5f);
  assert(b.boardBottom-b.slotTop>=24);
  assert(b.statsTop-b.boardTop>=64);
  assert(b.slotTop-b.slotHeight>b.energyTop);
  assert(b.energyTop>b.actionTop&&b.actionTop-b.actionHeight>=24);
  assert(b.actionTop<=88&&b.energyTop<=136);
  assert(b.statsTop<height-78);
  assert(b.ground==reference.ground);++checks;
 }
 for(bool left:{false,true})for(float edge:{-120.f,-480.f,-900.f}){
  state().layout=calculate(884,981,false,left);state().cameraLeft=edge;state().cameraRight=672;
  {WorldScope camera(336,1420);float x=edge,y=336;point(x,y);
   assert(x>=state().layout.worldX-.01f);
   x=672;y=336;point(x,y);assert(x<=state().layout.worldX+state().layout.worldWidth+.01f);
   assert(sceneLeft()<=edge);++checks;}
 }
 state().cameraLeft=0;state().cameraRight=640;
 for(auto viewport:{std::pair<float,float>{884,1029},{1024,880},{884,981},{1024,923}}){
  state().layout=calculate(viewport.first,viewport.second,false,true);
  assert(std::abs(state().layout.width-1280)<.01f);
  const auto small=PortraitGame::battle(640,state().layout.logicalHeight,4,4);
  const auto full=PortraitGame::battle(640,state().layout.logicalHeight,4,8);
  assert(small.cell==full.cell&&full.cell*4<=592);
  assert(full.cell*viewport.first/1280.f>=48.f);++checks;
 }
 for(auto viewport:{std::pair<float,float>{884,1029},{1024,880},{884,981},{1024,923}}){
  state().layout=calculate(viewport.first,viewport.second,false,true);
  state().cameraLeft=-480;state().cameraRight=672;state().cameraTop=1700;
  {WorldScope camera(500,1100);float x=0,y=state().cameraTop;point(x,y);
   assert(y<=state().layout.height-63);
   assert(sceneTop(1100)>=state().cameraTop);++checks;}
 }
 state().cameraTop=0;
 for(auto viewport:{std::pair<float,float>{884,1029},{1024,880},{884,981},{1024,923}}){
  state().layout=calculate(viewport.first,viewport.second,false,true);
  state().cameraLeft=-240;state().cameraRight=400;state().cameraTop=1300;state().heightFocused=true;
  {WorldScope camera(500,1100);float x=0,y=1300;point(x,y);
   assert(std::abs(y-(state().layout.height-16))<.01f);
   x=400;y=500;point(x,y);assert(std::abs(x-(state().layout.worldX+state().layout.worldWidth-16))<.01f);
   assert(std::abs(y-state().layout.height*.28f)<.01f);++checks;}
 }
 state().heightFocused=false;state().cameraTop=0;
 for(float widthDp:{600.f,707.f,820.f,1024.f})for(float aspect:{.86f,1.16f}){
  state().layout=calculate(widthDp,std::max(600.f,widthDp/aspect),false,true);state().dpPerLogical=widthDp/state().layout.width;testWide=true;
  assert(headerUiScale()*56*state().dpPerLogical>=47.99f);
  for(int height:{52,64,74})assert(lobbyButtonHeight(height)*state().dpPerLogical>=47.99f);
  const auto combat=PortraitGame::battle(640,state().layout.logicalHeight,4,8);assert(combat.actionHeight*state().dpPerLogical>=47.99f);
  assert(80*lobbyUiScale()*state().dpPerLogical>=48);
  assert(592*lobbyUiScale()<=state().layout.width-96+.01f);
  assert(lobbyShortcutTop(2)-lobbyButtonHeight(110)>=0);
  {HeaderScope header;float x=12,y=state().layout.height-10;point(x,y);
   assert(std::abs(x-(headerInfoOffset()+12*headerUiScale()))<.01f);
   float right=508,roof=state().layout.height-10;point(right,roof);
   // Resource cells may shift left to reserve both settings and mail tools.
   // Preserve readable size and no overlap instead of requiring exact centering.
   assert(x>=11&&right<=state().layout.width-11);
   assert((x+right)*.5f<=state().layout.width*.5f+.01f);
   float tool=headerToolX(0),toolTop=state().layout.height-10;point(tool,toolTop);
   assert(tool>=right+15&&tool+56*headerUiScale()<=state().layout.width-11);
   float mail=headerToolX(1),mailTop=state().layout.height-10-headerToolDrop(1);point(mail,mailTop);
   if(headerToolsStacked())assert(mailTop+15<=toolTop-56*headerUiScale());
   else assert(mail>=right+15&&mail+56*headerUiScale()+15<=tool);
   assert(std::abs(y-(state().layout.height-10*headerUiScale()))<.01f);
   assert(scale()==headerUiScale());}
  assert(state().uiScale==1&&state().uiOffsetX==0);testWide=false;++checks;
 }
 const auto compact=UiViewportSizing::title(850,640,850,1,false,1);
 assert(compact.width==320&&compact.height==48);
 const auto larger=UiViewportSizing::title(850,1280,1700,2,false,1);
 assert(larger.width==compact.width&&larger.height==compact.height&&larger.gap==compact.gap&&larger.bottom==compact.bottom);
 const auto medium=UiViewportSizing::title(850,960,1275,1.5f,false,1);assert(medium.width==compact.width&&medium.height==compact.height&&medium.zoom==1);
 for(float dp:{.45f,.55f,.614f,.8f,1.f,1.5f,2.f})for(float style:{1.f,1.35f,1.67f,1.97f}){
  const auto g=UiViewportSizing::title(1400,1280*dp,1400*dp,dp,true,style);
  assert(g.height*dp>=47.99f&&g.width<=576&&g.zoom>=.85f&&g.zoom<=1.35f);
  // Provider artwork owns its geometry instead of ordinary AutoSize bounds.
  const int face=SignInButtonMetrics::targetHeight(g.height,dp);
  const int guestTop=std::max(g.bottom,40+face+g.gap+face);
  assert(face==g.height&&face*dp>=47.99f&&guestTop-face>=28&&guestTop+2*(face+g.gap)<1400);++checks;
 }
 const auto retina2=UiViewportSizing::title(1387,786.f/2,1704.f/2,393.f/640,false,1);
 const auto retina3=UiViewportSizing::title(1387,1179.f/3,2556.f/3,393.f/640,false,1);
 assert(retina2.width==retina3.width&&retina2.height==retina3.height);
 for(float pan:{0.f,-60.f,-500.f,-900.f})for(float bottom:{120.f,518.f,980.f}){const float ui=BossAttackCamera::controls(pan,bottom,12);assert(ui>=pan&&ui<=0&&bottom+ui>=11.999f);++checks;}
 for(float feet:{400.f,600.f,800.f})for(float zoom:{1.f,1.26f,1.36f})for(float pan:{0.f,-60.f,-500.f}){
  const float bar=feet-40,minimum=bar+12;
  const float safe=BossAttackCamera::keepAbove(pan,zoom*feet,minimum);
  assert(zoom*feet+safe>=minimum-.001f&&safe>=pan);
  if(zoom*feet+pan>=minimum)assert(safe==pan);
  ++checks;
 }
 for(float height:{850.f,1069.f,1408.f})for(float top:{720.f,940.f,1120.f}){
  BossAttackCamera::State pan;const float safe=height-112;pan.begin(top,top-400,safe,0);
  for(int f=0;f<12;++f){pan.advance();assert(pan.y<=0&&pan.y>=pan.target);}
  assert(pan.ready()&&top+pan.y<=safe+.001f);const float parked=pan.y;
  for(int f=0;f<50;++f)pan.advance();assert(pan.y==parked);
  pan.release();for(int f=0;f<18;++f)pan.advance();assert(pan.y==0&&pan.ready());++checks;
 }
 {const auto saved=AdaptiveUi::state();auto& state=AdaptiveUi::state();state.layout.split=false;state.popupOpen=false;state.bypass=0;state.worldDepth=1;
  {AdaptiveUi::PanScope pan(-120);float x=200,y=600;AdaptiveUi::point(x,y);assert(x==200&&y==480&&AdaptiveUi::scale()==1&&AdaptiveUi::sceneTop(850)==970);
   state.worldDepth=0;x=200;y=600;AdaptiveUi::point(x,y);assert(x==200&&y==600);}
  {AdaptiveUi::ControlPanScope pan(-120);state.worldDepth=0;float x=200,y=600;AdaptiveUi::point(x,y);assert(x==200&&y==480&&AdaptiveUi::scale()==1);state.worldDepth=1;x=200;y=600;AdaptiveUi::point(x,y);assert(x==200&&y==600);}
  AdaptiveUi::state()=saved;++checks;
 }
 std::printf("PASS %d viewport/hand/hinge and inverse-input cases; compact/hysteresis boundaries and translation-only boss focus\n",checks);
}

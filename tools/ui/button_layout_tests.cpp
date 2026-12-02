#include "../../Classes/UiActionButton.h"
#include "../../Classes/RaisedButtonStyle.h"
#include <cassert>
#include <iostream>
int main(){
 using namespace UiAction;
 assert(Sizing::resourceWidth(6)==136&&Sizing::resourceWidth(10)==184&&Sizing::resourceWidth(30)==200);
 assert(Sizing::amount(50000)=="50,000"&&Sizing::amount(99990000)=="99,990,000");
 long long value=0;assert(Sizing::parseAmount("99,990,000",value)&&value==99990000);
 assert(!Sizing::parseAmount("999999999999999999999999",value)&&!Sizing::parseAmount("1/3",value));
 const int selectedHeight=Sizing::navigationHeight(74,true),selectedIcon=Sizing::navigationIcon(116,selectedHeight,true);
 assert(Sizing::navigationIcon(116,74,false)==60&&selectedIcon==62);
 assert(selectedHeight==90&&selectedIcon>Sizing::navigationIcon(116,74,false));
 assert(selectedHeight-2-selectedIcon-Sizing::InkOutline>=Sizing::NavCaption);
 for(float scale:{.75f,1.f,1.5f}){
  const int utilityTop=Sizing::px(252,scale),utilityHeight=Sizing::px(52,scale);
  const auto utility=Sizing::bounds(40,utilityTop,176,utilityHeight,LobbyUtilitySize,scale);
  assert(utility.top==utilityTop&&utility.h==utilityHeight);
  const auto b=Sizing::bounds(40,200,30,20,AutoSize,scale);
  assert(b.w>=Sizing::px(Sizing::MinWidth,scale)&&b.h>=Sizing::px(Sizing::MinHeight,scale));
  assert(std::abs((b.x+b.w*.5f)-55.f)<=1&&std::abs((b.top-b.h*.5f)-190.f)<=1);
  const auto t=Sizing::bounds(40,200,30,20,ToolSize,scale);
  assert(t.w==Sizing::px(Sizing::ToolEdge,scale)&&t.w==t.h);
 }
 for(int width:{120,174,252,360})for(int amount:{8,24,48}){
  const int size=30,pad=10,gap=6;
  auto p=UiAction::place(UiAction::SplitIcons,width,size,std::min(amount,width-2*pad-2*size-2*gap),pad,gap);
  assert(p.primary==pad);
  assert(p.secondary>=p.primary+size+gap);
  assert(p.text>=p.secondary+size+gap);
  assert(p.text+p.width==width-pad);
 }
 for(int fill:{RaisedButton::Red,RaisedButton::Green,RaisedButton::Blue,RaisedButton::Yellow}){
  auto p=RaisedButton::palette(fill,false);
  for(int color:{p.face,p.depth,p.edge,p.light})assert(((color>>16)&255)==((color>>8)&255)&&((color>>8)&255)==(color&255));
 }
 std::cout<<"PASS split icons anchor to opposite edges; disabled palettes are truly grayscale\n";
}

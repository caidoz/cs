#include "../../Classes/UiActionButton.h"
#include "../../Classes/RaisedButtonStyle.h"
#include <cassert>
#include <iostream>
int main(){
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

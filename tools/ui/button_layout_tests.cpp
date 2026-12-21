#include "../../Classes/UiActionButton.h"
#include "../../Classes/RaisedButtonStyle.h"
#include "../../Classes/PixelTextStyle.h"
#include <cassert>
#include <cmath>
#include <iostream>
int main(){
 using namespace UiAction;
 assert(Sizing::resourceWidth(6)==176&&Sizing::resourceWidth(10)==304&&Sizing::resourceWidth(30)>320);
 assert(Sizing::amount(50000)=="50,000"&&Sizing::amount(99990000)=="99,990,000");
 long long value=0;assert(Sizing::parseAmount("99,990,000",value)&&value==99990000);
 assert(!Sizing::parseAmount("999999999999999999999999",value)&&!Sizing::parseAmount("1/3",value));
 // Content chooses a fixed pattern; a full-width layout slot is not a size request.
 for(int needed:{0,60,96,97,176,177,304,400,1200}){
  int w=Sizing::width(needed);assert(w==96||w==176||w==304);assert(w<=320);
 }
 for(int requested:{20,32,40,48,54,64,120,600})
  for(SizeRole role:{AutoSize,PriceSize,StandardSize,PrimarySize})assert(Sizing::height(role,requested)==48);
 assert(Sizing::height(CompactSize,100)==32);
 const auto start=Sizing::bounds(188,184,264,72,LobbyStartSize,1.f,136);
 assert(start.x==188&&start.top==184&&start.w==264&&start.h==72);
 assert(start.top-start.h==112); // Original bottom edge; retain clearance above selected dock.
 assert(Sizing::height(LanguageChoiceSize,48)==64&&Sizing::height(LanguageChoiceSize,96)==96);
 assert(PixelTextStyle::On(RaisedButton::palette(0x53616B).face)==PixelTextStyle::Light);
 assert(Sizing::width(400,ContentWidth,true)==400);
 for(float scale:{.75f,1.f,1.5f}){
  auto b=Sizing::bounds(0,200,(int)(600*scale),(int)(180*scale),AutoSize,scale,70);
  assert(b.w==Sizing::px(96,scale)&&b.h==Sizing::px(48,scale));
 }
 // Icon-only battle actions must keep the authored slot, regardless of content width.
 for(float scale:{.75f,1.f,1.5f})for(int logicalH:{64,80}){
  const int x=Sizing::px(24,scale),top=Sizing::px(76,scale),w=Sizing::px(189,scale),h=Sizing::px(logicalH,scale);
  const auto battle=Sizing::bounds(x,top,w,h,BattleActionSize,scale,76);
  assert(battle.x==x&&battle.top==top&&battle.w==w&&battle.h==h);
  assert(Sizing::height(BattleActionSize,logicalH)==logicalH);
 }
 inputBounds().push_back({{0,200,600,100},{252,174,96,48},true});
 int x=0,y=200,w=600,h=100;assert(remapInput(x,y,w,h));assert(x==252&&y==174&&w==96&&h==48);
 inputBounds().back().enabled=false;x=0;y=200;w=600;h=100;assert(!remapInput(x,y,w,h));inputBounds().clear();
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
  const auto luminance=[](int color){const auto channel=[](int c){const double s=c/255.;return s<=.04045?s/12.92:std::pow((s+.055)/1.055,2.4);};return .2126*channel((color>>16)&255)+.7152*channel((color>>8)&255)+.0722*channel(color&255);};
  const int ink=PixelTextStyle::On(p.face);const double a=luminance(ink),b=luminance(p.face),contrast=(std::max(a,b)+.05)/(std::min(a,b)+.05);
  if(ink!=PixelTextStyle::Light||contrast<7.){std::cerr<<"FAIL disabled caption readability: face="<<p.face<<" ink="<<ink<<" contrast="<<contrast<<"\n";return 1;}
 }
 std::cout<<"PASS split icons anchor to opposite edges; disabled palettes are grayscale with readable light captions (contrast >= 7)\n";
}

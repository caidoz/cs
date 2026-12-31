#include "../../Classes/UiButtonColorPolicy.h"
#include "../../Classes/PixelTextStyle.h"
#include "../../Classes/RaisedButtonStyle.h"
#include <cassert>
#include <iostream>
int main(){
 using namespace UiButtonColorPolicy;
 for(int face:{Yellow,Green,Blue,Red}){
  const int text=ink(face);
  assert(text==LightText);
  assert(PixelTextStyle::OutlinePixels==1);
  assert(contrast(text,PixelTextStyle::OutlineColor)>=7.);
  const auto disabled=RaisedButton::palette(face,false);
  assert(contrast(DisabledText,disabled.face)>=7.);
  std::cout<<std::hex<<face<<" / "<<text<<std::dec<<" contrast="<<contrast(text,face)<<"\n";
 }
 assert(PixelTextStyle::captionInkOverride()==-1);
 {PixelTextStyle::CaptionInkScope dark(DarkText);
  assert(PixelTextStyle::captionInkOverride()==DarkText);
  {PixelTextStyle::CaptionInkScope white(LightText);assert(PixelTextStyle::captionInkOverride()==LightText);}
  assert(PixelTextStyle::captionInkOverride()==DarkText);
 }
 assert(PixelTextStyle::captionInkOverride()==-1);
 std::cout<<"PASS all menu captions white with one-pixel black edge; disabled >= 7:1; nested caption ink never leaks into body text\n";
}

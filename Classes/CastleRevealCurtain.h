#pragma once
#include <algorithm>
#include <cmath>

// Presentation seconds only. Construction deadlines and receipts never use it.
namespace CastleRevealCurtain {
constexpr int Panels=7;
constexpr float Release=12.f,Landing=.98f,FadeStart=1.55f,FadeDuration=.65f;
enum Phase {Unfolding,Hanging,Falling,Piled,Gone};
struct Frame {
 float seam[Panels+1]={},alpha=1,impact=0;
 Phase phase=Unfolding;
};
inline float unit(float x){return std::max(0.f,std::min(1.f,x));}
inline float smooth(float x){x=unit(x);return x*x*(3-2*x);}
inline Frame sample(float age,float height){
 Frame f;const float fold=std::min(8.f,height/(Panels*2)),panel=height/Panels;
 if(age<Release){
  for(int i=0;i<Panels;++i){
   const float opened=smooth((age-.25f-i*.19f)/.58f);
   f.seam[i+1]=f.seam[i]+fold+(panel-fold)*opened;
  }
  f.phase=age>=2.f?Hanging:Unfolding;
 }else{
  const float t=age-Release,pile=height*.12f,fall=(height-pile)*(t/Landing)*(t/Landing);
  for(int i=0;i<=Panels;++i)
   f.seam[i]=std::min(panel*i+fall,height-pile+pile*i/Panels);
  f.impact=t>=Landing?std::exp(-(t-Landing)*7.f)*std::sin((t-Landing)*19.f):0;
  f.alpha=1-smooth((t-FadeStart)/FadeDuration);
  f.phase=t<Landing?Falling:f.alpha>0?Piled:Gone;
 }
 return f;
}
}

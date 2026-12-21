#include "../../Classes/TitleCruisePresentation.h"
#include <cassert>
#include "../../Classes/SignInButtonMetrics.h"
#include <cmath>
#include <cstdio>
int main(){
 for(float dp:{.5f,.586f,1.f,2.f})for(int requested:{32,48,80,120}){
  const int hit=SignInButtonMetrics::targetHeight(requested,dp);
  const int paint=SignInButtonMetrics::paintHeight(hit,dp,true);
  assert(hit*dp>=56.f-.001f&&paint<=hit);
  assert(paint==hit);
  assert(SignInButtonMetrics::paintHeight(hit,dp,false)==hit);
 }
 using namespace TitleCruise;
 assert(distance(-1)==0&&distance(Arrival)==0);
 float previous=0;
 for(int i=0;i<=3600;++i){
  const float age=i/60.f,current=distance(age),step=current-previous;
  assert(current>=0&&step>=-.0001f&&step<=Speed/60+.001f);previous=current;
 }
 const float join=Arrival+Ramp;
 assert(std::abs(distance(join-.001f)-distance(join))<Speed*.0011f);
 assert(std::abs((distance(20)-distance(10))/10-Speed)<.0001f);
 assert(Speed==4.f);
 std::puts("PASS stationary arrival boundary, smooth ramp, monotonic 4px/s title cruise");
}

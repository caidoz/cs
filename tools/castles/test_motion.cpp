#include "../../Classes/BaseCampPresentation.h"
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
 for(int c=0;c<19;++c){
  assert(BaseCamp::speed(1.65f,c)==0);assert(BaseCamp::distance(1.65f,c)==0);
  float last=0,previousSpeed=0;
  for(float age=1.65f;age<BaseCamp::duration(c);age+=.01f){
   const float d=BaseCamp::distance(age,c),v=BaseCamp::speed(age,c);
   assert(d>=last&&v>=previousSpeed);last=d;previousSpeed=v;
   if(age>1.66f&&age<BaseCamp::duration(c)-.01f){const float derivative=(BaseCamp::distance(age+.001f,c)-BaseCamp::distance(age-.001f,c))/.002f;assert(std::abs(derivative-v)<.4f);}
  }
  assert(std::abs(BaseCamp::travel(BaseCamp::duration(c),c)-1.f)<.0001f);
  if(c){assert(BaseCamp::duration(c)>BaseCamp::duration(c-1));assert(BaseCamp::speed(2.f,c)<BaseCamp::speed(2.f,c-1));}
 }
 assert(BaseCamp::arrivalProgress(0,18)==0&&BaseCamp::arrivalProgress(1,18)==1);
 assert(BaseCamp::arrivalProgress(.2f,18)<BaseCamp::arrivalProgress(.2f,0));
 std::printf("PASS 19 castle masses: zero initial speed, monotonic acceleration, distance derivative equals wheel/rail speed, heavier castles start slower\n");
}

#include "../../Classes/LobbyCloudMotion.h"
#include "../../Classes/OutdoorCompanionScale.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <initializer_list>
int main(){
 for(double width:{640.,960.})for(int layer=0;layer<3;++layer){
  const double scale=width/640.,unit=6*scale,span=width+18*unit;
  for(double seconds:{0.,10.,3599.9,3600.,7200.,1000000.}){
   const double a=LobbyCloudMotion::left(layer,seconds,width,unit),b=LobbyCloudMotion::left(layer,seconds+.1,width,unit);
   assert(a>=-18*unit&&a<width);
   const double delta=std::fmod(b-a+span*.5+span,span)-span*.5;
   assert(std::abs(delta-(-.8-layer*.15)*scale)<.000001);
  }
 }
 // Physical-size assertions stay independent of the implementation's ratio.
 assert(std::abs(OutdoorCompanionScale::zoom(1)*60-54)<.0001);
 assert(std::abs(OutdoorCompanionScale::zoom(1)*50-45)<.0001);
 assert(std::abs(OutdoorCompanionScale::zoom(2)*60-108)<.0001);
 puts("PASS continuous cloud wrap/hour boundaries and independent 54px/45px outdoor bodies");
}

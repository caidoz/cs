#pragma once
#include <algorithm>
namespace DemonArrival {
inline float ease(float t){t=std::max(0.f,std::min(1.f,t));return t*t*(3-2*t);}
struct State {
 int age=-1,exit=-1,key=-1;
 void clear(){age=exit=key=-1;}
 bool visible()const{return age>=0;}
 void step(bool present,int encounter){
  if(present){if(age<0||key!=encounter||exit>=0){age=0;key=encounter;}else ++age;exit=-1;}
  else if(age>=0){if(exit<0)exit=0;else if(++exit>=90)clear();}
 }
 float opacity()const{return !visible()?0.f:exit<0?1.f:1-ease(exit/90.f);}
 float rise()const{return ease((age-28)/132.f);}
 float impact()const{return age<0?0.f:ease(age/36.f)*(1-ease((age-172)/120.f))*opacity();}
};
}

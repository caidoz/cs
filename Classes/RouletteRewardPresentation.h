#pragma once
#include <algorithm>
namespace RouletteReward {
inline int rank(int value){return std::max(1,std::min(6,value));}
inline bool premium(int value){return rank(value)>=4;}
inline const char* title(int value){return value>=6?"MYTHIC":value==5?"LEGENDARY":value==4?"EPIC":"";}
inline float flightScale(int value,float progress){
 if(!premium(value))return 1.f;
 const float enter=std::min(1.f,std::max(0.f,progress/.12f));
 const float settle=std::min(1.f,std::max(0.f,(1.f-progress)/.20f));
 return 1.f+std::min(enter,settle);
}
inline int particles(int value,bool merge){return 4+rank(value)*3+(merge?4:0);}
inline int duration(int value){return 22+rank(value)*4;}
inline float reach(int value){return 20.f+rank(value)*11.f;}
}

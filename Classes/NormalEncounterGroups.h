#pragma once
#include <algorithm>
namespace NormalEncounterGroups {
inline int count(int stage,int wave){
 stage=std::max(0,stage);wave=std::max(0,std::min(14,wave));
 if(wave==4||wave==9||wave==14)return 1;
 if(stage==0)return wave<5?1:2;
 if(stage<3)return (wave+stage)%3==0?1:2;
 return (wave+stage)%3==0?2:3;
}
inline float scale(int count){return count>=3?.62f:count==2?.78f:1.f;}
}

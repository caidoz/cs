#pragma once
#include <algorithm>
#include <cmath>
#include <vector>

namespace NativeActorTravel {
inline float towards(float from,float to,float step,int elapsed){
 const float distance=std::min(std::abs(to-from),std::max(0.f,step)*std::max(0,elapsed));
 return from+(to>=from?distance:-distance);
}
inline int duration(float from,float to,float step){
 return step>0?(int)std::ceil(std::abs(to-from)/step):0;
}
// Each entry is one native simulation tick. Repeat the authored status cycle;
// clamp only the last step at the requested endpoint, never stretch the clip.
struct Walk {
 std::vector<float> distance{0};
 std::vector<int> motion;
 int ticks() const{return (int)motion.size();}
 float at(int tick) const{return distance[std::max(0,std::min(tick,(int)distance.size()-1))];}
 int pose(int tick,int fallback) const{return motion.empty()?fallback:motion[std::max(0,std::min(tick-1,(int)motion.size()-1))];}
};
inline Walk walk(const std::vector<int>& poses,const std::vector<float>& cycle,float length,float scale){
 Walk result;
 if(length<=0||poses.empty()||cycle.size()!=poses.size()+1||cycle.back()<=0||scale<=0)return result;
 const int count=(int)poses.size();
 const int cycles=(int)std::ceil(length/(cycle.back()*scale));
 for(int tick=0;tick<count*cycles&&result.distance.back()<length;++tick){
  const int frame=tick%count;
  result.motion.push_back(poses[frame]);
  result.distance.push_back(std::min(length,result.distance.back()+std::max(0.f,cycle[frame+1]-cycle[frame])*scale));
 }
 return result;
}
}

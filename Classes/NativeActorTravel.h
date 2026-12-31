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
inline float cycleDistance(const signed short* stride,int count,int tick){
 if(!stride||count<=0||tick<=0)return 0;
 float cycle=0,tail=0;for(int i=0;i<count;++i){const float step=std::abs((float)stride[i]);cycle+=step;if(i<tick%count)tail+=step;}
 return cycle*(tick/count)+tail;
}
inline float patrol(float from,float center,float radius,float distance,int* direction=nullptr){
 const int sign=center>=from?1:-1;const float approach=std::abs(center-from);
 if(distance<=approach){if(direction)*direction=sign;return from+sign*std::max(0.f,distance);}
 if(radius<=0){if(direction)*direction=sign;return center;}
 const float width=radius*2;float phase=std::fmod(radius+sign*(distance-approach),width*2);if(phase<0)phase+=width*2;
 if(direction)*direction=phase==0?1:phase==width?-1:(phase<width?sign:-sign);
 return center-radius+(phase<=width?phase:2*width-phase);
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
inline Walk walk(const std::vector<int>& poses,const std::vector<float>& cycle,float length,float scale,float minimumStep=0){
 Walk result;
 if(length<=0||poses.empty()||cycle.size()!=poses.size()+1||cycle.back()<=0||scale<=0)return result;
 const int count=(int)poses.size();
 float span=0;for(int i=0;i<count;++i)span+=std::max(minimumStep,std::max(0.f,cycle[i+1]-cycle[i])*scale);
 const int cycles=(int)std::ceil(length/span);
 for(int tick=0;tick<count*cycles&&result.distance.back()<length;++tick){
  const int frame=tick%count;
  result.motion.push_back(poses[frame]);
  result.distance.push_back(std::min(length,result.distance.back()+std::max(minimumStep,std::max(0.f,cycle[frame+1]-cycle[frame])*scale)));
 }
 return result;
}
}

#pragma once
#include <algorithm>
#include <limits>
namespace HeroLevel {
constexpr int Max=99;
inline int addExperience(int current,int earned){
 const long long total=std::max(0,current)+(long long)std::max(0,earned);
 return (int)std::min(total,(long long)std::numeric_limits<int>::max());
}
template<class Threshold> inline int advance(int level,long long total,Threshold threshold){
 int result=std::max(1,std::min(Max,level));
 while(result<Max&&total>=threshold(result))++result;
 return result;
}
}

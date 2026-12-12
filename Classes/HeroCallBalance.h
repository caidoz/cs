#pragma once
#include <algorithm>
namespace HeroCallBalance {
// Skill tier already contains its entire 2.5x step. Keep actual training and
// captain growth, without multiplying native NPC base STR and merge stars again.
inline long long base(long long trained,long long firstLevel,long long captain,int facilityPct){
 const long long training=20*std::max(1LL,trained)/std::max(1LL,firstLevel);
 return std::max(std::max(1LL,captain),training)*(100+facilityPct)/100;
}
inline long long power(long long base,int percent,int star){
 const long long tier=std::max(1LL,base*percent/100),merge=1LL<<std::max(0,std::min(5,star-1));
 return std::max(1LL,(tier+merge/2)/merge);
}
}

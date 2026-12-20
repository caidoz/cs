#pragma once
#include <algorithm>
namespace BattleSupply {
// Saved account levels are zero based. Supply is a per-sortie allowance.
inline int allowance(int savedLevel) {
    const int level=std::max(0,std::min(99,savedLevel))+1;
    return level>=50?20:level>=40?18:level>=30?16:level>=25?14:
           level>=20?12:level>=15?10:level>=10?8:level>=5?6:4;
}
inline int nextLevel(int savedLevel) {
    for(int level:{5,10,15,20,25,30,40,50})if(savedLevel+1<level)return level;
    return 0;
}
inline int cost(int nativeStars,bool basic=false) {
    return basic?0:std::max(1,std::min(6,nativeStars));
}
}

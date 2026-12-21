#pragma once
#include <algorithm>
namespace BattleSupply {
// Saved account levels are zero based. Supply is a per-sortie allowance.
inline int allowance(int savedLevel) {
    return 10+std::max(0,std::min(99,savedLevel));
}
inline int nextLevel(int savedLevel) {
    const int level=std::max(0,std::min(99,savedLevel));
    return level<99?level+2:0;
}
inline int cost(int nativeStars,bool basic=false) {
    (void)basic; // Basic cards are protected, but still consume supply.
    return std::max(1,std::min(6,nativeStars));
}
template<class Cards> inline int total(const Cards& cards){
    int value=0;for(const auto& card:cards)value+=cost(card.level);return value;
}
}

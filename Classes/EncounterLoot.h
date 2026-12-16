#pragma once
#include <algorithm>
namespace EncounterLoot {
struct Rule {int stars[4];};
// Percentages sum to 100. Normal monsters never produce 5/6-star cards.
static const Rule Rules[19]={
 {{95,5,0,0}},{{90,10,0,0}},{{85,14,1,0}},{{80,18,2,0}},{{75,22,3,0}},
 {{70,25,5,0}},{{65,29,6,0}},{{60,32,8,0}},{{55,34,10,1}},{{52,35,12,1}},
 {{49,36,14,1}},{{46,37,16,1}},{{43,38,18,1}},{{40,40,19,1}},{{38,41,20,1}},
 {{36,42,20,2}},{{34,43,21,2}},{{32,44,22,2}},{{30,45,23,2}}};
inline int stage(int c){return std::max(0,std::min(18,c));}
inline int star(int c,int roll){roll=std::max(0,std::min(99,roll));for(int i=0;i<4;++i){roll-=Rules[stage(c)].stars[i];if(roll<0)return i+1;}return 4;}
inline int cards(int wave){return (wave+1)%5==0?2:1;}
// Deterministic chest appearance by encounter position, never a second rarity
// lottery. Item stars come from the castle row above, independently of skin.
inline int skin(int wave){return wave>=14?2:(wave+1)%5==0?1:0;}
// Milestone chests advertise a real minimum rarity, not only a different skin.
inline int rewardStar(int castle,int wave,int roll){return std::max(1+skin(wave),star(castle,roll));}
// Gear / companion / existing material, in that order.
inline int category(int roll){return roll<65?0:roll<90?1:2;}
}

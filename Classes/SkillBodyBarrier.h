#pragma once
#include <algorithm>
namespace SkillBodyBarrier {
constexpr int ContactInset=8; // Native pixels; actor zoom is applied by the caller.
// Body geometry, not the weapon/projectile attack rectangle. Armor piercing
// does not grant passage; only an actual multi-target action bypasses this.
inline int position(int wanted,int leadingOffset,int enemyNear,int direction,bool area){
 if(area)return wanted;
 const int limit=enemyNear-leadingOffset+(direction>0?ContactInset-1:1-ContactInset);
 return direction>0?std::min(wanted,limit):std::max(wanted,limit);
}
}

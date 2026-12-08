#pragma once
#include <limits>
// Separate from raid proof rewards. A normal clear cannot consume raid currency.
namespace HeroRegionFragmentLedger {
constexpr int Amount=3,Limit=3;
inline bool canClaim(int receipt,int day){
 if(receipt<0||day<=0||day>std::numeric_limits<int>::max()/4)return false;
 const int savedDay=receipt/4,used=receipt%4;
 return day>=savedDay&&(day>savedDay||used<Limit);
}
inline int afterClaim(int receipt,int day){
 if(!canClaim(receipt,day))return receipt;
 return day*4+(receipt/4==day?receipt%4:0)+1;
}
}

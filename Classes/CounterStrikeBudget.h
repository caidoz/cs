#pragma once
#include <algorithm>
#include <vector>
// One paid counter, split across native contact events. Planning never hurts HP.
namespace EnemyStrike {
struct Contact {long long damage=0,guard=0,raw=0;int index=0;bool last=false;};
struct Budget {
 long long raw=0,blocked=0,landedRaw=0;
 int count=0,delivered=0,piercePct=0,slot=-1,clock=0;
 unsigned mask=~0u;int powerPct=100;
 bool statusApplied=false,castleTarget=false;
 float originX=0,originY=0;
 std::vector<int> frames;
 bool active()const{return count>0&&delivered<count;}
 static long long prefix(long long value,int i,int n){return n>0?value/n*i+std::min<long long>(i,value%n):0;}
 long long blockedPrefix(long long value)const{
  const long long pierced=value/100*piercePct+(value%100)*piercePct/100;
  return std::min(blocked,value-pierced);
 }
 Contact next(bool landed=true){
  Contact hit;if(!active())return hit;
  const long long before=prefix(raw,delivered,count),after=prefix(raw,delivered+1,count);
  hit.index=delivered++;hit.raw=landed?after-before:0;
  hit.guard=blockedPrefix(landedRaw+hit.raw)-blockedPrefix(landedRaw);landedRaw+=hit.raw;
  hit.damage=hit.raw-hit.guard;hit.last=delivered==count;return hit;
 }
};
}

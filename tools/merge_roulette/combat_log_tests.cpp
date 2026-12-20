#include "../../Classes/CombatLogPresentation.h"
#include <cassert>
#include <cmath>
#include <iostream>
int main(){
 using namespace CombatLog;Feed f;
 f.push(Damage,1,0,1);f.push(Healing,2,-5,1);assert(f.entries.empty());
 f.push(Damage,1,7,1);f.advance(.1f);f.push(Damage,1,9,1);
 assert(f.entries.size()==1&&f.entries[0].amount==16&&f.entries[0].hits==2&&f.entries[0].age==0);
 f.push(Absorbed,3,12,1);f.push(Damage,2,4,1);f.push(Damage,101,3,1);
 assert(f.entries.size()==4); // Different actual targets and outcomes never combine.
 f.push(Damage,1,5,2);assert(f.entries.size()==5&&f.entries.back().amount==5);
 const float old=f.entries[0].slot;f.advance(.1f);assert(f.entries[0].slot>old);
 const float age=f.entries.back().age;f.advance(0);assert(f.entries.back().age==age);
 f.push(Status,2,0,2,3);assert(f.entries.back().detail==3);
 f.push(Damage,1,std::numeric_limits<long long>::max(),3);f.push(Damage,1,1,3);
 assert(f.entries.back().amount==std::numeric_limits<long long>::max());
 for(int i=0;i<80;++i)f.push(Damage,1,1,100+i);
 assert(f.entries.size()==Feed::Capacity);
 f.advance(1);for(const auto& e:f.entries)assert(Feed::opacity(e)>=0&&Feed::opacity(e)<=1);
 f.advance(7);assert(f.entries.empty());
 f.push(Defeated,1,0);f.clear();assert(f.entries.empty());
 std::cout<<"PASS combat log groups delivered hits, preserves targets/outcomes, scrolls upward, expires and stays bounded\n";
}

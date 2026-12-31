#include <cassert>
#include <cstdio>
#include "../../Classes/ProgressionEconomy.h"
int main(){
 for(int target=1;target<=3;++target){
  int state[Progression::StateCount]={};long long gems=Progression::gridCost(target-1)+321;
  assert(Progression::buyGrid(state,0,target,gems));assert(gems==321&&Progression::gridLevel(state[0],0)==target);
  for(int lower=1;lower<=target;++lower){const long long before=gems;assert(!Progression::buyGrid(state,0,lower,gems));assert(gems==before);}
 }
 for(int owned=0;owned<4;++owned){
  int state[Progression::StateCount]={};state[0]=owned;long long gems=99999;
  assert(Progression::gridLevel(owned,1)==4);
  for(int target=1;target<=3;++target)assert(!Progression::buyGrid(state,1,target,gems));
  assert(gems==99999&&state[0]==owned); // Preserve real gem-purchase history.
 }
 int state[Progression::StateCount]={};long long gems=14999;
 assert(!Progression::buyGrid(state,0,3,gems)&&gems==14999&&state[0]==0);
 assert(!Progression::buyGrid(state,0,0,gems)&&!Progression::buyGrid(state,0,4,gems));
 state[0]=1;gems=15000;assert(Progression::buyGrid(state,0,3,gems)&&gems==0&&state[0]==3);
 std::puts("PASS direct higher-tier purchases, lower-tier inclusion, exact original prices, insufficient funds and paid entitlement dominance without forged history");
}

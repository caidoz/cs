#include "../../Classes/HeroRegionFragmentLedger.h"
#include <cassert>
#include <cstdio>
int main(){
 using namespace HeroRegionFragmentLedger;int receipt=0,total=0;
 for(int day=1;day<=10000;++day){
  for(int repeat=0;repeat<20;++repeat){const int before=receipt;
   if(canClaim(receipt,day)){receipt=afterClaim(receipt,day);total+=Amount;assert(repeat<Limit);}
   else{assert(repeat>=Limit);assert(afterClaim(receipt,day)==before);}
  }
  assert(receipt==day*4+Limit&&total==day*Limit*Amount);
  assert(!canClaim(receipt,day-1)&&!canClaim(receipt,0));
  const int restored=receipt;assert(!canClaim(restored,day));
 }
 assert(!canClaim(-1,10)&&!canClaim(0,0)&&!canClaim(0,std::numeric_limits<int>::max()));
 std::puts("PASS 10000 days: first three regional grants only, cold receipt, next day and rollback guard");
}

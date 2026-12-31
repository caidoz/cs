#include "../../Classes/MergeOwnedGearPolicy.h"
#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <cstdio>
int main(){
 for(int n=1;n<=35;++n){
  unsigned long long start=0;
  for(int d=0;d<n;++d){const auto w=1ULL<<(n-d-1);
   assert(MergeOwnedGear::detailForTicket(start,n)==d);
   assert(MergeOwnedGear::detailForTicket(start+w-1,n)==d);
   start+=w;
  }
  assert(start==MergeOwnedGear::totalWeight(n));assert(MergeOwnedGear::detailForTicket(start,n)==-1);
 }
 for(int n=1;n<=8;++n){unsigned counts[8]={};for(unsigned t=0;t<MergeOwnedGear::totalWeight(n);++t)++counts[MergeOwnedGear::detailForTicket(t,n)];for(int d=0;d<n;++d)assert(counts[d]==(1u<<(n-d-1)));}
 // Highest-detail ticket and rejection of the unused N-bit ticket.
 unsigned calls=0;auto random=[&calls](unsigned limit){++calls;return calls<=3?limit-1:0u;};
 assert(MergeOwnedGear::drawDetail(35,random)==0&&calls==6);
 assert(MergeOwnedGear::detailForTicket(MergeOwnedGear::totalWeight(35)-1,35)==34);
 unsigned highCalls=0;auto highest=[&highCalls](unsigned limit){++highCalls;return highCalls==3?limit-2:limit-1;};
 assert(MergeOwnedGear::drawDetail(35,highest)==34&&highCalls==3);
 MergeRoulette::Run source;source.choosing=false;MergeRoulette::Block b;b.x=b.y=0;b.family=MergeRoulette::Sword;b.level=6;b.ownedId=3000000000000000034LL;b.ownedDetail=34;b.ownedPower=100;b.ownedW=b.ownedH=1;source.board={b};MergeRoulette::Run restored;assert(restored.decode(source.encode())&&restored.encode()==source.encode());
 puts("PASS all 35 ownership caps and detail interval boundaries; exhaustive eight-step weights; 35-bit rejection; virtual detail save roundtrip");
}

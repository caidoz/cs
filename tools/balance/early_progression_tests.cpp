#include "../../Classes/EarlyProgression.h"
#include <cassert>
#include <cstdio>
#include <limits>
int main(){
 using namespace EarlyProgression;
 State s;initialize(s,false);double fraction=0;
 assert(s.version==Version&&remaining(s)==14400&&entryCost(s)==0&&refund(s)==0);
 // Even aggressive replaying and repeated defeats cannot exhaust entry energy.
 for(int cadence:{120,300,600,1200}){
  State fresh;initialize(fresh,false);double clock=0;int wallet=35,entries=0;
  for(int second=0;second<FreeSeconds;++second){
   if(second%cadence==0){const int quote=entryCost(fresh);assert(quote==0);wallet-=quote;fresh.lastEntryCost=quote;wallet+=refund(fresh);++entries;}
   advance(fresh,1,clock);assert(wallet==35);
  }
  assert(entryCost(fresh)==5&&entries==FreeSeconds/cadence);
 }
 s.seconds=FreeSeconds-1;const int pending=entryCost(s);advance(s,1,fraction);
 s.lastEntryCost=pending;assert(pending==0&&refund(s)==0&&entryCost(s)==5);
 s.lastEntryCost=5;assert(refund(s)==2);
 auto persisted=s;initialize(persisted,false);assert(persisted.seconds==FreeSeconds&&persisted.lastEntryCost==5);
 State established;initialize(established,true);assert(remaining(established)==0&&entryCost(established)==5);
 for(Mode mode:{Normal,Expedition,Raid,Siege})assert(unlocked(established,mode,false,0));
 State newcomer;initialize(newcomer,false);
 for(Mode mode:{Expedition,Raid,Siege}){
  assert(!unlocked(newcomer,mode,false,1000));
  assert(!unlocked(newcomer,mode,true,waves(mode)-1));
  assert(unlocked(newcomer,mode,true,waves(mode)));
  newcomer.seconds=minutes(mode)*60;assert(unlocked(newcomer,mode,true,0));newcomer.seconds=0;
 }
 const int before=newcomer.seconds;
 advance(newcomer,-100,fraction);advance(newcomer,std::numeric_limits<double>::quiet_NaN(),fraction);
 assert(newcomer.seconds==before);
 std::puts("PASS 4h free entry at 2/5/10/20-minute replay cadence, zero-wallet eligibility, no refund farming, expiry quote, restart state, legacy access and mode milestones");
}

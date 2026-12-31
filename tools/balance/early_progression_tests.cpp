#include "../../Classes/EarlyProgression.h"
#include <cassert>
#include <cstdio>
#include <limits>
int main(){
 using namespace EarlyProgression;
 State s;initialize(s,false);double fraction=0;
 assert(s.version==Version&&remaining(s)==14400&&entryCost(s)==5&&refund(s)==0);
 // Every entry reserves five; final clears return five once, defeats return none.
 for(int cadence:{120,300,600,1200}){
  State fresh;initialize(fresh,false);double clock=0;int wallet=35,entries=0;
  for(int second=0;second<FreeSeconds;++second){
   if(second%cadence==0&&wallet>=5){const int quote=entryCost(fresh);assert(quote==5);wallet-=quote;fresh.lastEntryCost=quote;assert(claimClearRefund(fresh,false)==0);wallet+=claimClearRefund(fresh,true);assert(claimClearRefund(fresh,true)==0);++entries;}
   advance(fresh,1,clock);assert(wallet>=0);
  }
  assert(entryCost(fresh)==5&&entries==(FreeSeconds-1)/cadence+1&&wallet==35);
 }
 s.seconds=FreeSeconds-1;const int pending=entryCost(s);advance(s,1,fraction);
 s.lastEntryCost=pending;assert(pending==5&&refund(s)==5&&entryCost(s)==5);
 State oldFree=s;oldFree.lastEntryCost=0;assert(refund(oldFree)==0&&entryCost(oldFree)==5);
 s.lastEntryCost=5;assert(refund(s)==5);
 {State paid=s;int wallet=30;assert(claimClearRefund(paid,false)==0&&paid.lastEntryCost==5&&wallet==30);
  auto resumed=paid;wallet+=claimClearRefund(resumed,true);assert(wallet==35&&resumed.lastEntryCost==0);
  auto replay=resumed;assert(claimClearRefund(replay,true)==0&&wallet==35);
  State free=paid;free.lastEntryCost=0;assert(claimClearRefund(free,true)==0);
  State lost=paid;assert(claimClearRefund(lost,false)==0&&lost.lastEntryCost==5);}
 auto persisted=s;initialize(persisted,false);assert(persisted.seconds==FreeSeconds&&persisted.lastEntryCost==5);
 State established;initialize(established,true);assert(remaining(established)==0&&entryCost(established)==5);
 for(Mode mode:{Normal,Expedition})assert(unlocked(established,mode,false,0));
 State newcomer;initialize(newcomer,false);
 for(Mode mode:{Expedition}){
  assert(!unlocked(newcomer,mode,false,1000));
  assert(!unlocked(newcomer,mode,true,waves(mode)-1));
  assert(unlocked(newcomer,mode,true,waves(mode)));
  newcomer.seconds=minutes(mode)*60;assert(unlocked(newcomer,mode,true,0));newcomer.seconds=0;
 }
 for(Mode mode:{Raid,Siege}){
  const int boundary=requiredAccountLevel(mode)-1;
  for(bool legacy:{false,true})for(int wins:{0,10000})for(int seconds:{0,FreeSeconds}){
   State account;initialize(account,legacy);account.seconds=seconds;
   assert(!unlocked(account,mode,true,wins,boundary-1));
   assert(unlocked(account,mode,true,wins,boundary));
   assert(unlocked(account,mode,true,wins,99));
   assert(!unlocked(account,mode,false,wins,99));
  }
 }
 const int before=newcomer.seconds;
 advance(newcomer,-100,fraction);advance(newcomer,std::numeric_limits<double>::quiet_NaN(),fraction);
 assert(newcomer.seconds==before);
 std::puts("PASS paid entry/save compatibility; expedition unchanged; raid displayed Lv5 and siege Lv10 boundaries, tutorial gate, no time/win/legacy bypass");
}

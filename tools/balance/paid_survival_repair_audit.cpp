// Economic sensitivity, not a claim of native campaign completion.
#include "../../Classes/CastleRepairModel.h"
#include "../../Classes/BalancePacing.h"
#include "../../Classes/CastleMenuModel.h"
#include <cassert>
#include <iostream>
int main(){
 std::cout<<"castle,facility_level,damaged_rooms,repair_gold,serial_repair_seconds,quoted_loot_at_100k,baseline_8h_income,net_after_loot_and_repairs\n";
 for(int c=0;c<19;++c)for(int level:{1,5})for(int n=1;n<=3;++n){
  if(n>CastleMenuModel::ActualRoomCount(c))continue;
  CastleRepair::State s;CastleRepair::normalize(s,c);
  long long wallet=100000,now=86400;int total=0,elapsed=0,loot=0;
  for(int r=0;r<n;++r)s.damage[r]=100;
  assert(!CastleRepair::healthy(s));
  for(int r=0;r<n;++r){
   const auto quoted=std::min(wallet/10,1500LL*(c+1));wallet-=quoted;loot+=(int)quoted;
   const int cost=CastleRepair::price(s,r,level),seconds=CastleRepair::seconds(s,r,level);
   const auto before=wallet;assert(CastleRepair::start(s,r,level,now,wallet));assert(wallet==before-cost);
   if(r+1<n)assert(!CastleRepair::start(s,r+1,level,now,wallet));
   assert(CastleRepair::effect(s,r,100)==0);
   assert(s.until[r]==now+seconds);CastleRepair::settle(s,now+seconds-1);assert(s.damage[r]==100);
   now+=seconds;elapsed+=seconds;total+=cost;CastleRepair::settle(s,now);assert(!s.damage[r]);
   const auto receipt=s.until[r];assert(CastleRepair::acknowledge(s,r,receipt));assert(!CastleRepair::acknowledge(s,r,receipt));
  }
  assert(CastleRepair::healthy(s));
  const auto income=8*BalancePacing::incomeHour(c,0);
  std::cout<<c+1<<','<<level<<','<<n<<','<<total<<','<<elapsed<<','<<loot<<','<<income<<','<<income-loot-total<<'\n';
 }
 CastleRepair::State poor;CastleRepair::normalize(poor,18);poor.damage[0]=100;long long gold=0;
 assert(!CastleRepair::start(poor,0,5,86400,gold));assert(gold==0&&poor.damage[0]==100&&poor.until[0]==0);
}

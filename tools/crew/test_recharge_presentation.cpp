#include "../../Classes/CrewRechargePresentation.h"
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
 CrewRechargePresentation fx;unsigned frame=0;
 fx.sample(0,3,.016f,frame++);assert(fx.amount==1&&fx.glow()==0);
 fx.sample(3,3,.016f,frame++);assert(fx.amount==0);
 for(int i=0;i<5;++i)fx.sample(2,3,.1f,frame++);
 assert(fx.amount==0); // Ending the casting turn is not visible waiting progress.
 fx.sample(1,3,.1f,frame++);assert(fx.amount>0&&fx.amount<.5f);
 const auto amount=fx.amount;fx.sample(1,3,.1f,frame-1);assert(fx.amount==amount);
 for(int i=0;i<4;++i)fx.sample(1,3,.1f,frame++);assert(std::abs(fx.amount-.5f)<.0001f);
 fx.sample(0,3,.1f,frame++);assert(fx.amount<1&&fx.glow()==0);
 for(int i=0;i<4;++i)fx.sample(0,3,.1f,frame++);assert(fx.amount==1&&fx.glow()>0);
 for(int i=0;i<10;++i)fx.sample(0,3,.1f,frame++);assert(fx.glow()==0);
 CrewRechargePresentation cold;cold.sample(1,3,.1f,frame++);assert(std::abs(cold.amount-.5f)<.0001f&&cold.glow()==0);
 for(int interval=1;interval<=3;++interval){
  assert(CrewRechargePresentation::progress(interval,interval)==0);
  assert(CrewRechargePresentation::progress(0,interval)==1);
  assert(CrewRechargePresentation::progress(interval-1,interval)==(interval==1?1.f:0.f));
 }
 std::puts("PASS recharge: cast turn empty, 3-turn cycle 0/50/100, one/two-turn edges, duplicate frame and glow");
}

#include "../../Classes/CrewRechargePresentation.h"
#include <cassert>
#include <cmath>
int main(){
 CrewRechargePresentation fx;unsigned frame=0;
 fx.sample(0,3,.016f,frame++);assert(fx.amount==1&&fx.glow()==0);
 fx.sample(3,3,.016f,frame++);assert(fx.amount==0);
 fx.sample(2,3,.1f,frame++);assert(fx.amount>0&&fx.amount<1.f/3);
 const auto amount=fx.amount;fx.sample(2,3,.1f,frame-1);assert(fx.amount==amount);
 for(int i=0;i<4;++i)fx.sample(2,3,.1f,frame++);assert(std::abs(fx.amount-1.f/3)<.0001f);
 fx.sample(1,3,.1f,frame++);assert(fx.amount>1.f/3&&fx.amount<2.f/3);
 for(int i=0;i<4;++i)fx.sample(1,3,.1f,frame++);assert(std::abs(fx.amount-2.f/3)<.0001f);
 fx.sample(0,3,.1f,frame++);assert(fx.amount<1&&fx.glow()==0);
 for(int i=0;i<4;++i)fx.sample(0,3,.1f,frame++);assert(fx.amount==1&&fx.glow()>0);
 for(int i=0;i<10;++i)fx.sample(0,3,.1f,frame++);assert(fx.glow()==0);
 CrewRechargePresentation cold;cold.sample(1,3,.1f,frame++);assert(std::abs(cold.amount-2.f/3)<.0001f&&cold.glow()==0);
}

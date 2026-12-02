#include <cassert>
#include <cstring>
#include "../../Classes/CastleRepairModel.h"
int main(){
 using namespace CastleRepair;State s;normalize(s,0);const auto level=[](int){return 5;};
 assert(healthy(s));assert(incoming(s,1,true,86400,1,1200,level)&&healthy(s));
 assert(incoming(s,2,false,86401,1,1200,level)&&!healthy(s));
 const auto before=s;assert(!incoming(s,2,false,86402,1,1200,level));assert(!std::memcmp(&before,&s,sizeof(s)));
 assert(s.damage[0]==25&&s.damage[Turret]==25);assert(effect(s,0,100)==88);
 long long poor=0;assert(!start(s,0,5,86402,poor)&&poor==0);
 long long gold=10000;const int cost=price(s,0,5);assert(start(s,0,5,86402,gold)&&gold==10000-cost);
 const auto deadline=s.until[0];assert(!start(s,0,5,86403,gold));assert(!start(s,Turret,5,86403,gold));
 assert(incoming(s,3,false,86404,1,1200,level)&&s.until[0]==deadline&&s.damage[0]==25);
 settle(s,deadline);assert(!damaged(s,0)&&damaged(s,Turret));assert(effect(s,0,100)==100);
 for(int i=4;i<20;++i)incoming(s,i,false,86405,1,1200,level);
 assert(s.invasions==DailyInvasions&&s.losses==DailyLosses&&s.liability<=1200);
 for(int day=2;day<20;++day)incoming(s,20+day,false,86400LL*day,1,1200,level);
 assert(price(s,0,5)+price(s,Turret,5)<=1200);
 s.raidProofDay=123456;s.materialIncomeTs=98765;normalize(s,1);assert(healthy(s)&&s.castle==1&&s.raidProofDay==123456&&s.materialIncomeTs==98765);
}

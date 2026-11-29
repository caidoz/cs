#include "../../Classes/CombatSkillPresentation.h"
#include <cassert>
#include <iostream>
int main(){
 using namespace CombatSkill;
 assert(profile(1,14).kind==Rockets&&profile(1,17).kind==Satellite);
 assert(profile(1,13).kind==Flame&&profile(0,20).kind==Heal&&profile(1,18).kind==Heal);
 assert(nativeSkill(2,22)==-1&&nativeSkill(1,22)==59);
 int total=0;
 for(int h=0;h<3;++h)for(int slot=0;slot<(h==2?11:12);++slot){
  assert(nativeSkill(h,11+slot)>=0);
  for(int count=1;count<=30;++count)for(long long damage:{0LL,1LL,2LL,17LL,999LL,1000000001LL}){
   long long sum=0;for(int i=0;i<count;++i){const auto part=share(damage,i,count);assert(part>=0);sum+=part;}
   assert(sum==damage);
  }
  ++total;
 }
 assert(total==35);
 for(int i=0;i<5;++i)assert(share(1000,i,5)==200);
 assert(share(1003,0,5)==201&&share(1003,3,5)==200);
 assert(healing(90,100,25)==10&&healing(100,100,25)==0&&healing(0,100,25)==25);
 assert(ease(0)==0&&ease(1)==1&&spring(1)==0);
 std::cout<<"PASS35 native skill IDs, exact split damage, heal caps and soft easing\n";
}

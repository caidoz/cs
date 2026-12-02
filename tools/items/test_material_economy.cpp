#include "../../Classes/MaterialEconomy.h"
#include <cassert>
int main(){
 using namespace MaterialEconomy;
 for(int slot=0;slot<6;++slot)for(int hero=0;hero<3;++hero)for(int star=1;star<=6;++star){
  long long gold=0;int basic=0,rare=0;
  for(int level=0;level<6;++level){const auto q=equipment(slot,hero,star,level);
   assert(q.materials[0].family>=0&&q.materials[0].family<4&&q.materials[0].detail==0);
   assert(q.materials[0].count==2*star*(level+1));gold+=q.gold;basic+=q.materials[0].count;rare+=q.materials[1].count;
  }
  assert(gold==1050LL*star*star&&basic==42*star&&rare==(star>=5?21:0));
  assert(equipment(slot,hero,star,6).gold==0);
 }
 for(int c=0;c<19;++c)for(int effect=0;effect<12;++effect)for(int lv=0;lv<5;++lv){
  const auto q=castle(c,lv,effect,false);assert(q.materials[0].family!=q.materials[1].family);
  assert(q.materials[0].count==3*(lv+1)*(1+c/4));assert(q.materials[1].count==2*(lv+1)*(1+c/4));
 }
 assert(ticks(-1)==0&&ticks(599)==0&&ticks(600)==1&&ticks(28800)==48&&ticks(864000)==48);
 assert(production(Iron,48).count==96&&production(Cloth,48).count==48);
 for(int t=0;t<8;++t){assert(expedition(Iron,t).count==8*(t+1));assert(expedition(Leather,t).count==4*(t+1));}
}

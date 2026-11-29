#include "../../Classes/RealtimeDefenseModel.h"
#include <cassert>
#include <iostream>
int main(){
 using namespace RealtimeDefense;
 Model m;m.reset(10000,100,0);
 for(int i=0;i<300;++i)m.advance(1.f/60,4);
 assert(m.time>4.9f&&m.enemies.size()>=3&&m.enemies.front().x<1.f);
 const int id=m.enemies.front().id,kills=m.kills;
 assert(m.damage(id,999999)&&m.kills==kills+1&&!m.damage(id,999999));
 Model weak,strong;weak.reset(10000,100,0);strong.reset(10000,100,100);
 for(int i=0;i<1000;++i){weak.advance(1.f/60,4);strong.advance(1.f/60,4);}
 assert(weak.castleHits>0&&strong.hp>weak.hp&&weak.hp>=0);
 Model win;win.reset(10000,100,0);
 for(int i=0;i<10000&&!win.won;++i){win.advance(1.f/60,4);for(auto& e:win.enemies)win.damage(e.id,999999);}
 assert(win.won&&win.kills==24&&win.wave==2);
 const float done=win.time;win.advance(10,4);assert(win.time==done);
 Model frozen;frozen.reset(100,100,0);frozen.advance(0,4);assert(frozen.time==0&&frozen.enemies.empty());
 std::cout<<"PASS concurrent enemy clock, collision damage/kill idempotence, armor,3-wave clear and pause\n";
}

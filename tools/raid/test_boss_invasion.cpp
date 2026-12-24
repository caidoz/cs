#include "../../Classes/BossInvasion.h"
#include <cassert>
#include <cstdio>
int main(){
 using namespace BossInvasion;
 assert(!unlocked(4)&&unlocked(5)&&Cost==30&&Duration==259200);
 State s;begin(s,1000,4,2);s.value[Hp]=700;s.value[MaxHp]=1000;
 earn(s,99);earn(s,101);assert(s.value[Gold]==19);
 assert(!expire(s,260199)&&s.value[Hp]==700&&s.value[Gold]==19);
 State loaded;for(int i=0;i<WireSize;++i)read(loaded,i,byte(s,i));
 assert(valid(loaded));for(int i=0;i<8;++i)assert(s.value[i]==loaded.value[i]);
 assert(expire(loaded,260200)&&loaded.value[Gold]==0&&loaded.value[Hp]==0);
 assert(!expire(loaded,260201));
 s.value[Status]=Cleared;assert(!expire(s,999999));
 s.value[Hp]=1001;assert(!valid(s));
 s.value[Hp]=1;s.value[Gold]=INT64_MAX-1;earn(s,999);assert(s.value[Gold]==INT64_MAX);
 std::puts("PASS stage gate, 30 energy, damage/10, exact 72-hour deadline, persistence, expiry and overflow");
}

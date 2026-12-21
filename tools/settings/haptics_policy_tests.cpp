#include "../../Classes/HapticFeedbackPolicy.h"
#include <cassert>
#include <cstdio>
int main(){
 HapticFeedback::Gate gate;
 assert(!gate.accept(false,true,0)&&!gate.accept(true,false,0));
 assert(gate.accept(true,true,0));
 assert(!gate.accept(true,true,.01)&&!gate.accept(true,true,.119));
 assert(gate.accept(true,true,.121));
 assert(!gate.accept(false,true,1)&&!gate.accept(true,false,1));
 assert(gate.accept(true,true,1));
 int accepted=0;HapticFeedback::Gate chain;
 for(int n=0;n<100;++n)accepted+=chain.accept(true,true,n*.01);
 assert(accepted>=7&&accepted<=9);
 puts("PASS OFF and unsupported devices emit nothing; one pulse per accepted event; rapid merge chains throttled to <=9 per second");
}

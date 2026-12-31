#include "../../Classes/SkillBodyBarrier.h"
#include <cassert>
#include <cstdio>
int main(){
 using SkillBodyBarrier::position;
 assert(position(120,12,100,1,false)==95);
 assert(position(60,12,100,1,false)==60);
 assert(position(10,-12,50,-1,false)==55);
 assert(position(90,-12,50,-1,false)==90);
 assert(position(120,12,100,1,true)==120);
 assert(position(10,-12,50,-1,true)==10);
 for(int wanted=-500;wanted<=500;++wanted)for(int width:{0,1,12,40}){
  assert(position(wanted,width,100,1,false)+width<=107);
  assert(position(wanted,-width,-100,-1,false)-width>=-107);
 }
 puts("PASS single-target body stop, mirrored travel, retreat, body widths and unchanged area passage");
}

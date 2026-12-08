#include "../../Classes/CelebrationAudio.h"
#include <cassert>
#include <cstdio>
#include <initializer_list>
int main(){
 for(bool large:{false,true}){
  unsigned delivered=0;int bursts=0,cheers=0;
  assert(CelebrationAudio::due(-.001f,delivered,large)==0);
  for(int frame=0;frame<=600;++frame){
   const float t=frame/120.f;
   const unsigned due=CelebrationAudio::due(t,delivered,large);delivered|=due;
   for(int i=0;i<5;++i)if(due&(1u<<i)){if(i==1)++cheers;else ++bursts;}
   assert(CelebrationAudio::due(t,delivered,large)==0);
  }
  assert(cheers==1&&bursts==(large?4:1));
  assert(delivered==(large?31u:3u));
 }
 assert(CelebrationAudio::due(.119f,1,false)==0);
 assert(CelebrationAudio::due(.12f,1,false)==2);
 assert(CelebrationAudio::due(10.f,0,true)==31);
 std::puts("PASS celebration first-particle timing, delayed cheer, repeat-draw idempotence, bounded burst counts and skipped frames");
}

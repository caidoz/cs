#include "../../Classes/Data/LobbyLiveOps.h"
#include <cassert>
#include <cstring>
#include <cstdio>
int main(){
 const char* events[]={"welcome","daily","weekly","growth","journey"};
 const char* packages[]={"starter","gemmonth","energymonth","premium","gold","treasure","hero"};
 for(int c=0;c<2;++c){
  const int expected=c?7:5;assert(LobbyLiveOps::DisplayCount(c,true)==expected);
  assert(LobbyLiveOps::DisplayCount(c,false)==(c?18:17));
  int previous=-1;
  for(int n=0;n<expected;++n){const int index=LobbyLiveOps::DisplayIndex(c,n,true);
   assert(index>previous&&index<LobbyLiveOps::Count(c));previous=index;
   assert(std::strcmp(LobbyLiveOps::At(c,index).id,c?packages[n]:events[n])==0);
   if(c&&index!=3&&index!=4)assert(LobbyLiveOps::ActualProduct(index));
  }
  for(int n=0;n<LobbyLiveOps::Count(c);++n)assert(LobbyLiveOps::DisplayIndex(c,n,false)==n);
  assert(LobbyLiveOps::DisplayIndex(c,-1,true)==-1&&LobbyLiveOps::DisplayIndex(c,expected,true)==-1);
  // On tall screens the nine-slot capacity must never index missing live tiles.
  for(int slots=1;slots<=9;++slots)for(int first=0;first<expected;++first)
   for(int n=0;n<slots&&first+n<expected;++n)assert(LobbyLiveOps::DisplayIndex(c,first+n,true)>=0);
 }
 std::puts("PASS release catalog: 5 live events, 7 real products/legacy benefits, stable authored IDs, bounded tall-screen slots; development 17/18 retained");
}

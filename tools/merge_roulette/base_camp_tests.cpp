#include "../../Classes/BaseCampPresentation.h"
#include <cassert>
#include <iostream>
int main(){
 using namespace BaseCamp;
 assert(travel(-1)==0&&closure(-1)==0&&uiExit(-1)==0);
 for(int i=0;i<4;++i){assert(boarding(0,i)==0&&boarding(1.15f,i)==1.f);float last=0;for(int n=0;n<=115;++n){const float q=boarding(n/100.f,i);assert(q>=last&&q<=1);last=q;}}
 assert(BoardRun>0&&BoardJump>BoardRun&&BoardJump<1);
 //문은 사람이 뛰기 전에 열리고, 모두 들어간 뒤에 닫히고, 달리기 전에 사라진다.
 assert(gateOpen(.30f)==1&&gateOpen(1.14f)==1&&gateOpen(1.45f)==0&&gateShow(1.72f)==0&&gateShow(1.4f)==1);
 assert(closure(1.15f)==0&&closure(1.65f)==1);
 assert(travel(1.65f)==0&&travel(duration())==1);
 assert(uiExit(.4f)==1);
 float previous=0;for(int i=0;i<=285;++i){float q=travel(i/100.f);assert(q>=previous&&q>=0&&q<=1);previous=q;}
 assert(wander(0,1)!=wander(1,1));
 std::cout<<"PASS boarding precedes the closing gate and closure, closure precedes travel, UI exits and scale interpolation is bounded\n";
}

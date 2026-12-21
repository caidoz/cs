#include "../../Classes/AtmosphereSample.h"
#include <cassert>
#include <cmath>
#include <cstdio>
int main(){
 using namespace AtmosphereSample;
 assert(beat(0)==Parked&&beat(8)==Rush&&beat(22)==Omen&&beat(25)==Threat&&beat(31)==Relief&&beat(36)==Rest);
 assert(music(0)==GameBgm::SamplePeace&&music(12)==GameBgm::SampleRush&&music(24)==GameBgm::SampleTension&&music(35)==GameBgm::SamplePeace);
 float prior=0;
 for(int i=0;i<=3800;++i){float d=travel(i*.01f);assert(d>=prior-.001f);assert(d-prior<1.51f);prior=d;}
 assert(travel(0)==0&&travel(8)==0&&travel(38)==1800);
 for(float t:{8.f,10.f,20.f,22.f})assert(std::abs(travel(t-.0001f)-travel(t+.0001f))<.04f);
 puts("PASS parked/rush/omen/threat/relief routing and continuous shared wheel/rail distance");
}

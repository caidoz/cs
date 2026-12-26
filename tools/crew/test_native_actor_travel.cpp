#include "../../Classes/NativeActorTravel.h"
#include <cassert>
#include <cmath>
#include <iostream>
int main(){
 const std::vector<int> poses={11,12,13};const std::vector<float> stride={0,4,4,7};
 const auto path=NativeActorTravel::walk(poses,stride,20,1);
 const float expected[]={0,4,4,7,11,11,14,18,18,20};
 assert(path.ticks()==9);
 for(int i=0;i<10;++i)assert(path.at(i)==expected[i]);
 assert(path.pose(1,0)==11&&path.pose(2,0)==12&&path.pose(3,0)==13&&path.pose(4,0)==11);
 const auto scaled=NativeActorTravel::walk(poses,stride,20,2);assert(scaled.ticks()==4);
 assert(scaled.at(1)==8&&scaled.at(2)==8&&scaled.at(3)==14&&scaled.at(4)==20);
 assert(NativeActorTravel::walk(poses,{0,0,0,0},20,1).ticks()==0);
 const int approach=NativeActorTravel::duration(100,120,3),back=NativeActorTravel::duration(150,100,3);
 assert(approach==7&&back==17);
 assert(NativeActorTravel::towards(100,120,3,6)==118&&NativeActorTravel::towards(100,120,3,7)==120);
 assert(NativeActorTravel::towards(150,100,3,7)==129&&NativeActorTravel::towards(150,100,3,17)==100);
 assert(NativeActorTravel::towards(120,100,3,6)==102&&NativeActorTravel::towards(120,100,3,7)==100);
 std::cout<<"PASS authored stride pauses and repeats; final-step clamp; scale; stationary clips; independent approach/return distance and speed\n";
}

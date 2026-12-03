#include "../../Classes/PlatformAudioPath.h"
#include <cassert>
#include <fstream>
#include <iostream>
int main(int argc,char** argv){
 assert(argc==2);std::ifstream input(argv[1]);assert(input);std::string source,apple;int count=0;
 while(input>>source>>apple){
#if CC_TARGET_PLATFORM == CC_PLATFORM_IOS
  assert(PlatformAudioPath(source)==apple);
#else
  assert(PlatformAudioPath(source)==source);
#endif
  ++count;
 }
 assert(count==48);assert(PlatformAudioPath("").empty());assert(PlatformAudioPath("fonts/font.ttf")=="fonts/font.ttf");
 std::cout<<"PASS 48 approved audio routes and non-audio paths\n";
}

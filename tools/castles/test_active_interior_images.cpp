#include "../../Classes/Data/CastleInteriorParts.h"
#include <cassert>
#include <iostream>
int main(){
 bool seen[CastleInteriorParts::ImageCount]={};int rooms=0,structure=0;
 for(int part=0;part<CastleInteriorParts::Count;++part){
  const int image=CastleInteriorParts::ImageIndex(part);
  if(CastleInteriorParts::Parts[part].structure){++structure;assert(image==-1);continue;}
  assert(image>=0&&image<CastleInteriorParts::ImageCount&&!seen[image]);seen[image]=true;
  assert(CastleInteriorParts::PartIndex(image)==part);++rooms;
 }
 assert(rooms==192&&structure==19&&CastleInteriorParts::ImageIndex(-1)==-1);
 assert(CastleInteriorParts::PartIndex(192)==-1&&CastleInteriorParts::PartIndex(-1)==-1);
 for(bool active:seen)assert(active);
 std::cout<<"PASS all 192 room images roundtrip; 19 structure slots cannot load artwork\n";
}

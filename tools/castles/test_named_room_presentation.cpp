#include <algorithm>
#include <cassert>
#include <cstdio>
#include <fstream>
#include <set>
#include <string>
#include "../../Classes/Config/BalanceGenerated.h"
#include "../../Classes/CastleRoomGrowth.h"
int main(int argc,char** argv){
 assert(argc==2);std::ofstream out(argv[1],std::ios::binary);
 out<<"castle\troom\tname\teffect\tdescription\tstep\tbase_display\tmax_display\n";
 int total=0;std::set<int> effects;
 for(int c=0;c<19;++c){std::set<std::string> names;
  for(int r=0;r<CastleRoomGrowth::Count(c);++r){const auto& room=CastleRoomGrowth::Room(c,r);
   assert(!room.structure&&room.castle==c&&room.local==r&&room.name&&*room.name&&names.insert(room.name).second);
   assert(room.effect>=0&&room.effect<CastleRoomGrowth::EffectCount&&*CastleRoomGrowth::Description(room.effect));
   effects.insert(room.effect);++total;
   for(int saved=0;saved<=5;++saved){assert(CastleRoomGrowth::DisplayLevel(saved)==saved+1);assert(CastleRoomGrowth::Value(c,r,saved)==room.step*saved);}
   out<<c+1<<'\t'<<r+1<<'\t'<<room.name<<'\t'<<CastleRoomGrowth::Names[room.effect]<<'\t'<<CastleRoomGrowth::Description(room.effect)<<'\t'<<room.step<<"\t1\t6\n";
  }
 }
 assert(total==192&&effects.size()==12);
 assert(std::string(CastleRoomGrowth::Topic(u8"주방"))==u8"은");
 assert(std::string(CastleRoomGrowth::Topic(u8"무기고"))==u8"는");
 assert(std::string(CastleRoomGrowth::Room(0,0).name)==u8"주방"&&CastleRoomGrowth::Room(0,0).effect==CastleRoomGrowth::Income);
 assert(std::strstr(CastleRoomGrowth::Description(CastleRoomGrowth::Income),u8"골드 자동 생산량"));
 assert(!std::strstr(CastleRoomGrowth::Description(CastleRoomGrowth::Income),u8"원정"));
 CastleMenuModel::Progress p={};p.version=4;p.owned=1;const auto before=p;
 for(int effect=0;effect<12;++effect){CastleRoomGrowth::Description(effect);CastleRoomGrowth::Bonus(p,0,effect);}
 assert(!std::memcmp(&p,&before,sizeof(p)));
 std::puts("PASS all 19 castles / 192 named rooms / 12 real effects, unique local names, 1..6 display and unchanged 0..5 arithmetic/save state");
}

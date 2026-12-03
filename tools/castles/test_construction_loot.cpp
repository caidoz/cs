#include "../../Classes/CastleConstructionModel.h"
#include "../../Classes/EncounterLoot.h"
#include <cassert>
#include <cstring>
#include <iostream>
#include <fstream>
#include <sstream>
int main(){
 using namespace CastleConstruction;
 std::ifstream table("content/encounter-loot.tsv");std::string line;assert(std::getline(table,line));
 for(int c=0;c<19;++c){
  assert(std::getline(table,line));std::istringstream row(line);int id,weights[4],gear,crew,material,gold;row>>id>>weights[0]>>weights[1]>>weights[2]>>weights[3]>>gear>>crew>>material>>gold;
  assert(id==c+1&&gear==65&&crew==25&&material==10&&gold==150+75*c);
  for(int n=0;n<4;++n)assert(weights[n]==EncounterLoot::Rules[c].stars[n]);
  int sum=0,observed[4]={};for(int n:EncounterLoot::Rules[c].stars)sum+=n;assert(sum==100);
  for(int r=0;r<100;++r)++observed[EncounterLoot::star(c,r)-1];
  for(int r=0;r<4;++r)assert(observed[r]==EncounterLoot::Rules[c].stars[r]);
  for(int wave=0;wave<15;++wave){assert(EncounterLoot::cards(wave)==((wave+1)%5==0?2:1));assert(EncounterLoot::skin(wave)>=0&&EncounterLoot::skin(wave)<=2);}
  for(int kind=1;kind<=3;++kind)for(int lv=0;lv<5;++lv){
   if(kind==Expansion&&c==18)continue;
   State s;assert(!busy(s));assert(start(s,kind,c,kind==Turret?24:0,lv,500,100000));
   assert(valid(s)&&remaining(s,100000)==seconds(kind,c,lv));
   const auto paid=s;assert(!start(s,kind,c,0,lv,500,100001));assert(!std::memcmp(&s,&paid,sizeof(s)));
   State loaded;std::memcpy(&loaded,&paid,sizeof(s));assert(valid(loaded));
   assert(remaining(loaded,loaded.until)==0&&remaining(loaded,loaded.until+86400)==0);
   loaded.until=loaded.started+7*86400+1;assert(!valid(loaded));
   loaded=paid;loaded.committed=1;assert(busy(loaded));loaded=State();assert(!busy(loaded));
  }
 }
 State invalid;assert(!start(invalid,Expansion,18,0,0,500,100000));assert(!start(invalid,Room,0,0,0,0,100000));
 assert(seconds(Room,0,0)==30&&seconds(Turret,0,0)==45&&seconds(Expansion,0,0)==300&&seconds(Expansion,17,0)==21600);
 std::cout<<"PASS construction duration persistence duplicate guards and all 19 drop tables\n";
}

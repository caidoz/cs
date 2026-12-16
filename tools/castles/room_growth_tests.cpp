#include "../../Classes/CastleRoomGrowth.h"
#include <cassert>
#include <cstdio>
#include <cstring>
using namespace CastleMenuModel;
using namespace CastleRoomGrowth;
int main(){
 int old[4]={};Progress p={};Migrate(p,0,old);
 assert(p.version==4&&sizeof(p)==108&&ActualRoomCount(0)==1);
 assert(Room(0,0).effect==Income&&Bonus(p,0,HeroAttack)==0&&Bonus(p,0,TurretDamage)==0);
 for(int c=0;c<19;++c){
  assert(ActualRoomCount(c)>0&&ActualRoomCount(c)<=ActualRoomCapacity);
  if(c)assert(ActualRoomCount(c)>=ActualRoomCount(c-1));
  for(int r=0;r<ActualRoomCount(c);++r){
   const auto& part=Room(c,r);assert(!part.structure&&part.effect>=0&&part.effect<EffectCount&&part.step>0);
  }
 }
 long long gold=99990000;const auto before=p; // Enough for repeated full-ladder cost tests.
 assert(!UpgradeActualRoom(p,1,0,gold)&&!UpgradeActualRoom(p,0,-1,gold)&&!UpgradeActualRoom(p,0,1,gold));
 assert(!memcmp(&before,&p,sizeof(p)));
 long long empty=0;assert(!UpgradeActualRoom(p,0,0,empty));
 for(int lv=0;lv<5;++lv){const auto wallet=gold;assert(UpgradeActualRoom(p,0,0,gold));assert(wallet-gold==ActualRoomCost(0,lv));assert(Bonus(p,0,Income)==6*(lv+1));}
 assert(!UpgradeActualRoom(p,0,0,gold)&&!Unlocked(p,1));
 Turret(p,0)=5;assert(Unlocked(p,1));const auto wallet=gold;
 // Expansion depends on completed rooms/turret, never a cleared-stage gate.
 assert(Advance(p,0,gold,0)&&gold==wallet-GoldPrice(1));
 assert(Current(p)==1&&ActualRoomLevel(p,1,1)==5); // Kitchen investment inherited.
 assert(ActualRoomLevel(p,1,0)==0&&ActualRoomLevel(p,1,2)==0&&ActualRoomLevel(p,1,3)==0);
 assert(ActualRoomLevel(p,0,0)==5&&!UpgradeActualRoom(p,0,0,gold));
 // One room upgrade must not change another room, role, or the turret.
 p={};p.version=3;p.owned=(1u<<19)-1;Turret(p,18)=3;p.rooms[9][1]=2;
 Migrate(p,18,old);assert(TurretLevel(p,18)==3&&RoomLevel(p,18,1)==2);
 const auto migrated=p;Migrate(p,18,old);assert(!memcmp(&p,&migrated,sizeof(p)));
 for(int r=0;r<ActualRoomCapacity;++r)ActualRoomSlot(p,r)=0;
 const int r=0;assert(Room(18,r).effect==BombardCrew);const int turret=TurretLevel(p,18);
 assert(UpgradeActualRoom(p,18,r,gold));
 assert(CrewBonus(p,18,1)==4&&CrewBonus(p,18,0)==0&&CrewBonus(p,18,2)==0&&CrewBonus(p,18,3)==0);
 assert(Bonus(p,18,HeroAttack)==0&&Bonus(p,18,TurretDamage)==0&&ActualRoomLevel(p,18,1)==0&&TurretLevel(p,18)==turret);
 for(int c=0;c<19;++c){
  p={};p.version=4;p.owned=(1u<<(c+1))-1;
  for(int r=0;r<ActualRoomCount(c);++r)for(int lv=0;lv<5;++lv)assert(UpgradeActualRoom(p,c,r,gold));
  assert(!ActualRoomsReady(p,c));Turret(p,c)=5;assert(ActualRoomsReady(p,c));
  for(int e=0;e<EffectCount;++e)assert(Bonus(p,c,e)>=0&&Bonus(p,c,e)<=240);
 }
 // Byte-for-byte network field roundtrip; no schema or raw ROBINDATA expansion.
 Progress roundtrip={};roundtrip.version=p.version;roundtrip.owned=p.owned;
 memcpy(roundtrip.parts,p.parts,sizeof(p.parts));memcpy(roundtrip.rooms,p.rooms,sizeof(p.rooms));
 assert(!memcmp(&p,&roundtrip,sizeof(p)));
 p={};Migrate(p,0,old);
 for(int c=0;c<19;++c){
  for(int r=0;r<ActualRoomCount(c);++r)while(ActualRoomLevel(p,c,r)<5)assert(UpgradeActualRoom(p,c,r,gold));
  Turret(p,c)=5;int effect[EffectCount];for(int e=0;e<EffectCount;++e)effect[e]=Bonus(p,c,e);
  if(c<18){assert(Advance(p,c,gold,c+1));for(int e=0;e<EffectCount;++e)assert(Bonus(p,c+1,e)==effect[e]);}
  for(int i=0;i<10;++i)for(int j=0;j<5;++j)assert(p.parts[i][j]<=5&&p.rooms[i][j]<=5);
 }
 assert(Bonus(p,18,Income)>=30&&Bonus(p,18,TurretDamage)>0&&Bonus(p,18,BombardCrew)>0);
 assert(CapacityBonus(-1)==0&&CapacityBonus(15)==15&&CapacityBonus(60)==60&&CapacityBonus(1295)==60);
 assert(EnergyCapacity==11&&Bonus(p,18,EnergyCapacity)==60);
 puts("PASS 19 castles / 192 independent rooms / migration, inheritance without stat loss, costs, role isolation and save layout");
}

#include <cassert>
#include <cstring>
#include "../../Classes/CastleMenuModel.h"
int main(){using namespace CastleMenuModel;static_assert(sizeof(Progress)==108,"raw save layout");Progress p={};p.version=2;p.owned=1023;int old[5]={};Migrate(p,0,old);assert(p.version==4&&p.owned==1);long long gold=1000000000;
for(int c=0;c<19;++c){assert(Current(p)==c);assert(!Advance(p,c,gold,19));for(int r=0;r<ActualRoomCount(c);++r)while(ActualRoomLevel(p,c,r)<5)assert(UpgradeActualRoom(p,c,r,gold));while(TurretLevel(p,c)<5)assert(Upgrade(p,c,3,false,gold));if(c<18){long long poor=GoldPrice(c+1)-1;assert(RequiredStage(c+1)==c+1);assert(!Advance(p,c,poor,c+1));long long full=gold;assert(!Advance(p,c,full,c)&&full==gold);assert(Advance(p,c,gold,c+1));assert(!Advance(p,c,gold,19));}}
assert(Current(p)==18);assert(!Advance(p,18,gold,19));Progress copy=p;Migrate(p,18,old);assert(!memcmp(&p,&copy,sizeof(p)));for(int c=0;c<19;++c)assert(TurretLevel(p,c)==5);return 0;}

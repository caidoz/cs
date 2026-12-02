#include "../../Classes/CollectionRewardMotion.h"
#include <cassert>
int main(){
 using namespace CollectionRewardMotion;
 assert(!valuable(Other,0,6)&&!valuable(Ore,0,6)&&!valuable(Gear,0,4));
 assert(valuable(Gear,0,5)&&valuable(Crew,0,6)&&valuable(Ore,5,0)&&valuable(Ore,6,0));
 assert(valuable(Essence,18,0)&&valuable(Essence,40,0)&&!valuable(Essence,0,6));
 assert(pose(0,false).y>0&&pose(Drop,false).impact==1);
 assert(pose(Drop,true).scale>pose(Drop,false).scale);
 assert(pose(Drop+3,true).angle>0&&pose(Drop+6,true).angle<0);
 for(bool good:{false,true}){auto p=pose(duration(good),good);assert(p.y==0&&p.scale==1&&p.angle==0&&p.impact==0);}
}

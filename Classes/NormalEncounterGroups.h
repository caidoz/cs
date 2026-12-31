#pragma once
#include <algorithm>
#include "RegionalEncounterPlan.h"
#include "Config/RenderConstants.h"
#include "WorldActorScale.h"
namespace NormalEncounterGroups {
inline int count(int stage,int wave){return RegionalEncounter::count(stage,wave);}
// Formation size never changes an actor's world scale.
inline float scale(int count){return 1.f;}
// UI artwork tables never determine combat size.
inline float monsterZoom(int bossTier){return (bossTier>0?BOSSZOOM:MONSTERZOOM)*WorldActorScale::Multiplier;}
inline float rearOffset(int count,float spacing){return (3-std::max(1,std::min(3,count)))*spacing*.5f;}
}

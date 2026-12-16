#pragma once
#include <algorithm>
#include "RegionalEncounterPlan.h"
namespace NormalEncounterGroups {
inline int count(int stage,int wave){return RegionalEncounter::count(stage,wave);}
// Formation size never changes an actor's world scale.
inline float scale(int count){return 1.f;}
// Final sprite zoom, not another multiplier on the legacy per-species zoom.
inline float monsterZoom(float authoredZoom,int bossTier){return bossTier>0?1.5f:1.2f;}
}

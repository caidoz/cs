#pragma once
#include "MergeRouletteModel.h"
#include "Data/MergeTreeData.h"

namespace MergeCrewGrowth {
// Inventory gates the base cards that can enter the reels. Higher battle-only
// merge results follow the authored ladder without granting persistent ownership.
inline void complete(MergeRoulette::Roster& roster,unsigned heroMask){
 for(int crew=0;crew<MergeTrees::CrewCount;++crew){
  const int owner=MergeTrees::OwnerHero(crew),star=MergeTrees::Star(crew);
  if(star>=2&&owner>=0&&(heroMask&(1u<<owner)))
   roster.add(MergeTrees::Role(crew),star,crew);
 }
}
}

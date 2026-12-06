#pragma once
#include "MergeRouletteModel.h"
#include "Data/MergeTreeData.h"
namespace HeroPartyBalance {
// Joining heroes are additive, off-board attackers. Their unlocked crew must
// not silently raise enemy HP against the captain's unchanged equipment grid.
inline long long difficultyPower(const MergeRoulette::Stats& stats,const MergeRoulette::Roster& roster,int captain){
 long long power=std::max(1LL,stats.weapon*MergeRoulette::Run::HeroGearPct/100);
 for(int role=0;role<MergeRoulette::Roles;++role)for(int star=1;star<=MergeRoulette::MaxLevel;++star)
  for(int k=0;k<roster.count[role][star];++k){const int c=roster.crew[role][star][k];
   if(c>=0&&c<64&&MergeTrees::OwnerHero(c)==captain)power=std::max(power,stats.crew[c].power);
  }
 return power;
}
}

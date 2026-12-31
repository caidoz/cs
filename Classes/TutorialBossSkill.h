#pragma once
#include "MergeRouletteModel.h"
// Commit a tutorial-only skill budget before the new paid attack is journaled.
// Settle through the ordinary native contact pipeline; never edit enemy HP here.
namespace TutorialBossSkill {
inline bool commit(MergeRoulette::Run& run,int teachingCrew){
    using namespace MergeRoulette;
    if(!run.attacking||run.nextShot!=0||run.contactShot>=0||run.field.active||run.stage!=0||run.wave!=2||run.monsterHealth()<=0)return false;
    for(int index=0;index<(int)run.shots.size();++index){
        const Shot& original=run.shots[index];
        if(original.block.family<0||original.block.family>=Roles||original.block.crew!=teachingCrew||!original.skillActive||original.damage<=0)continue;
        const auto defeats=[&](long long damage){Run probe=run;probe.planningContact=false;probe.contactShot=-1;probe.nextShot=index;probe.shots[index].damage=damage;return probe.step()&&probe.monsterHealth()==0;};
        long long high=std::max(original.damage,run.monsterHealth());
        while(!defeats(high)&&high<1000000000000000LL)high=std::min(1000000000000000LL,high*2);
        if(!defeats(high))return false;
        long long low=original.damage;
        while(low<high){const auto mid=low+(high-low)/2;if(defeats(mid))high=mid;else low=mid+1;}
        run.shots[index].damage=low;return true;
    }
    return false;
}
}

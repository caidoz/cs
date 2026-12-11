#pragma once
#include "../../Classes/QACannonTactics.h"

// QA input planning only. Never alter game rules, inventory or future draws.
namespace QAGrowthPlan {
inline int investment(const MergeRoulette::Run& run){
 int total=0;
 for(const auto& card:run.board)if(card.placed()&&!card.weaponHero)
  total+=1<<(std::max(1,std::min(6,card.level))-1);
 return total;
}
inline bool spinEarly(const MergeRoulette::Run& run,const MergeRoulette::Stats& stats,
                      int encounterSpins,const QACannonTactics::Outcome& attack,
                      const QACannonTactics::Outcome& cannon){
 using namespace MergeRoulette;
 if(run.monsterNpc<0||run.field.active||!run.canSpin()||run.wave>=14||encounterSpins||
    run.battleEnergy<3||run.spins<=1||run.freeCells()<3)return false;
 bool supply=false;
 for(const auto& card:run.board)if(card.placed()&&card.family==Boots&&run.bootSupply(card.level)>0)supply=true;
 const int target=run.wave<4?6:run.wave<9?12:18;
 const bool needSupply=!supply&&run.spins>3;
 if(investment(run)>=target&&!needSupply)return false;
 const long long damage=std::max(attack.damage,cannon.damage);
 if(!attack.lethal&&!cannon.lethal&&attack.energy<run.battleEnergy&&
    (damage<=0||1+(run.enemyHp+run.enemyGuard-1)/damage>run.battleEnergy-2))return false;
 // A spin costs an action and owes a counter. Model the current board's pass
 // without looking at or granting any of the unknown upcoming result cards.
 Run pass=run;
 if(!pass.spendBattleEnergy()||!pass.passTurn(stats))return false;
 while(pass.step()){}
 pass.finish();
 return !pass.lost&&pass.lives>0&&pass.lives>=std::max(1LL,run.lives/2);
}
}

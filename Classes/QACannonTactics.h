#pragma once
#include "MergeRouletteModel.h"
// Read-only QA policy. Execute copies of the real turn model, including guard,
// automatic heroes, counterattack and attack-only supply recovery.
namespace QACannonTactics {
struct Outcome {bool legal=false,lethal=false,lost=false;long long damage=0,hp=0,remaining=0;int energy=0;};
inline Outcome forecast(const MergeRoulette::Run& source,const MergeRoulette::Stats& stats,long long shell,bool cannon){
 Outcome out;if(source.battleEnergy<=0||!source.boardResolved())return out;
 auto copy=source;const long long before=copy.monsterHealth()+copy.enemyGuard;
 out.legal=cannon?copy.fireCannon(stats,shell):copy.attack(stats);if(!out.legal)return out;
 copy.spendBattleEnergy();while(copy.step()){}
 out.lethal=copy.monsterHealth()<=0;out.remaining=copy.monsterHealth()+copy.enemyGuard;
 out.damage=std::max(0LL,before-out.remaining);
 const int supply=copy.finish();copy.battleEnergy=std::min((int)MergeRoulette::Run::BattleEnergyMax,copy.battleEnergy+supply);
 out.energy=copy.battleEnergy;out.hp=copy.lives;out.lost=copy.lost;return out;
}
inline bool preferCannon(const Outcome& attack,const Outcome& cannon){
 if(!cannon.legal||cannon.lost)return false;
 if(!attack.legal||attack.lost)return true;
 if(attack.lethal)return false; // Keep attack's supply recovery when either kills.
 if(cannon.lethal)return true;
 if(cannon.damage<=attack.damage)return false;
 // Reserve one attack action when the board actually restores supply. This
 // permits cannon -> attack -> cannon cycles without assuming free energy.
 if(cannon.energy>=1&&attack.energy>cannon.energy)return true;
 const long long best=std::max(attack.damage,cannon.damage);
 const long long turns=best>0?1+(cannon.remaining-1)/best:1000000;
 return cannon.energy>=turns||attack.energy<=cannon.energy;
}
}

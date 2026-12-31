#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/ProgressionEconomy.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
int main(){
 Run r;r.choosing=false;r.campaignStage=0;r.prepareEncounterPlan();r.setVitals(100,20);r.setCastleHealth(900);
 r.enemyHp=37;r.enemyMax=100;r.battleEnergy=0;r.lost=true;r.lives=0;r.guard=0;r.castleHealth=0;
 const auto before=r.encode();Run expected=r;expected.lost=false;expected.lives=expected.maxLives;expected.guard=expected.guardMax;
 expected.castleHealth=expected.castleHealthMax;expected.battleEnergy=Run::BattleEnergyMax;expected.resting=false;
 assert(r.canRewardedContinue()&&r.continueAfterRewardedAd());assert(r.encode()==expected.encode());
 const auto once=r.encode();assert(!r.continueAfterRewardedAd()&&r.encode()==once);
 Run loaded;assert(loaded.decode(once)&&loaded.encode()==once);
 Run lost;assert(lost.decode(before)&&lost.canRewardedContinue());
 lost.attacking=true;assert(!lost.continueAfterRewardedAd());lost.attacking=false;lost.choosing=true;assert(!lost.continueAfterRewardedAd());
 lost.choosing=false;assert(lost.continueAfterRewardedAd()&&lost.encode()==once);
 Run exhausted=r;exhausted.battleEnergy=0;exhausted.lost=true;assert(exhausted.continueAfterRewardedAd());
 Progression::AdSession ad;auto token=ad.begin(4);assert(token&&!ad.begin(4));
 assert(!ad.earn(token+1)&&ad.earn(token)&&!ad.earn(token));ad.close(token);assert(!ad.earn(token));
 token=ad.begin(4);ad.close(token);assert(!ad.earn(token));assert(!ad.begin(5));
 std::puts("PASS rewarded continuation: exact saved run, recovery, busy guards, completion/cancel/stale/duplicate");
}

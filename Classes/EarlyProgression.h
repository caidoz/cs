#pragma once
#include <algorithm>
#include <cmath>
#include "BalancePacing.h"
// First-session pacing, independent of wall time, recovery clocks and battle RNG.
namespace EarlyProgression {
constexpr int Version=1,FreeSeconds=BalancePacing::IntroFreeSeconds;
enum Mode { Normal, Expedition, Raid, Siege };
struct State {
 // Reserved regionClears now stores day*4+regional-fragment claims, not a
 // lifetime region count. Existing field IDs and the twenty-byte layout stay.
 int version=0,seconds=0,legacy=0,regionClears=0,lastEntryCost=5;
};
inline void initialize(State& s,bool existing){if(s.version==Version)return;s=State();s.version=Version;s.legacy=existing?1:0;s.seconds=existing?FreeSeconds:0;s.lastEntryCost=existing?5:0;}
inline int remaining(const State& s){return s.legacy?0:std::max(0,FreeSeconds-std::max(0,s.seconds));}
// Paid from the first sortie. Retain the historical clock for mode unlocks/saves.
inline int entryCost(const State&,int regular=5){return regular;}
inline int refund(const State& s,int regular=5){return std::min(std::max(0,s.lastEntryCost),regular);}
// One ordinary admitted run owns lastEntryCost. Consume its quote with the wallet settlement.
inline int claimClearRefund(State& s,bool finalBossCleared){
 if(!finalBossCleared)return 0;
 const int paid=refund(s);s.lastEntryCost=0;return paid;
}
inline int minutes(Mode mode){return mode==Expedition?BalancePacing::IntroExpeditionMinutes:mode==Raid?BalancePacing::IntroRaidMinutes:mode==Siege?BalancePacing::IntroSiegeMinutes:0;}
inline int waves(Mode mode){return mode==Expedition?15:mode==Raid?30:mode==Siege?45:0;}
inline int requiredAccountLevel(Mode mode){return mode==Raid?5:mode==Siege?10:1;}
// Account levels in saves are zero-based; requirements are the displayed level.
inline bool unlocked(const State& s,Mode mode,bool tutorialDone,int wins,int savedAccountLevel=0){
 if(mode==Raid||mode==Siege)return tutorialDone&&savedAccountLevel>=requiredAccountLevel(mode)-1;
 return mode==Normal||s.legacy||(tutorialDone&&(s.seconds>=minutes(mode)*60||wins>=waves(mode)));
}
inline int advance(State& s,double dt,double& fraction){
 if(s.version!=Version||s.legacy||!std::isfinite(dt)||dt<=0)return 0;
 fraction+=std::min(1.,dt);const int seconds=(int)fraction;fraction-=seconds;
 const int before=s.seconds;s.seconds=std::min(FreeSeconds,std::max(0,s.seconds)+seconds);return s.seconds-before;
}
}
bool CrewFeatureUnlocked();
const char* CrewFeatureRequirement();
void EarlyProgressionEnsure();
void EarlyProgressionActivity();
void EarlyProgressionUpdate(float delta);
void EarlyProgressionFlush();
int EarlyBattleEntryCost();
bool EarlyModeUnlocked(EarlyProgression::Mode mode);
const char* EarlyModeRequirement(EarlyProgression::Mode mode);

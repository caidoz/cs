#pragma once
// Generated from content/combat-effect-timing.tsv by tools/crew/build_effect_timing.py.
namespace CombatEffectTiming {
enum Kind {Slow,Blind,Poison,Stun,Curse,Burn,Bleed,Empower,Expose,Mitigation,Summon,Heal,ShieldRefill,Cleanse,Count};
static const unsigned char Duration[Count]={2,2,2,1,2,2,3,1,1,1,3,0,0,0};
inline int statusTurns(int status){return status>=0&&status<5?Duration[status]:0;}
inline int dotTurns(int kind){return kind==1?Duration[Burn]:kind==2?Duration[Poison]:kind==3?Duration[Bleed]:0;}
inline bool enemyAges(int status,bool fresh){return status!=Poison||!fresh;}
}

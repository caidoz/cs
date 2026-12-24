#pragma once
#include "CombatSkillPresentation.h"
namespace SkillAudio {
// Existing approved effect bank. Launch cues stay on native animation events.
inline int launch(int cue){return cue==35?33:cue;}
inline int impact(int hero,CombatSkill::Kind kind){
 if(kind==CombatSkill::Rockets)return 43; // explosion
 if(kind==CombatSkill::Beam||kind==CombatSkill::Satellite||kind==CombatSkill::Bolt||kind==CombatSkill::Flame)return 34;
 return hero==1?34:33;
}
inline bool contactDue(int index,int count,int frame,int previous){return index==0||index==count-1||frame-previous>=6;}
}

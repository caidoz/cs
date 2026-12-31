#pragma once
#include "Data/HeroSkillStrength.h"
// True only inside the isolated native skill-object replay scope.
extern bool nativeSkillObjectReplay;
extern int (*nativeSkillObjectHit)(int object);
extern float nativeSkillObjectScale;
extern int nativeSkillObjectFloor, nativeSkillObjectCeiling;
enum { NativeGuidedShotLimit=HeroSkillStrength::GuidedShots };
enum { NativeDianaBasicMuzzleX=24 };

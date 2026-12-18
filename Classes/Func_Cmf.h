#pragma once

#include "cocos2d.h"
// Object 그리기 관련
void CmfRead(int, int);
int GetHeroLoopMotion(int cmfSlot, int chain, int frameIdx);

// Read-only visual clocks: complete authored idle loops, without advancing AI.
int GetHeroNeutralMotion(int cmfSlot,int frameIdx);
int GetNpcNeutralMotion(int npc,int frameIdx,int fallbackHold=6);

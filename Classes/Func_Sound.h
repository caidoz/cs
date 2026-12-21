#pragma once
#include "GameBgm.h"

#ifndef _FUNC_SOUND_H_
#define _FUNC_SOUND_H_

// Sound 관련
void PlayMusic(int);
void Stop(void);
void StopGameSfx();
int GameBgmVoiceCount();
int GameBgmStartCount();
bool GameTurretSfxNativeReview(const char* path);
void TimerMusic(void);
void EffectSound(int);
bool VibrationSupported();
void LightHaptic();
void Vibration(void);

#endif

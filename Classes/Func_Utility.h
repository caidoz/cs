#include <string>
#pragma once
#include "AccountUpgradeStars.h"

#ifndef _FUNC_UTILITY_H_
#define _FUNC_UTILITY_H_


// Utility 함수들
int TextToString(char* src, int count, char* dst);
void DrawPlayerCostume(
	int type,
	int weaponDetail, int weaponGrade,
	int gloveDetail, int gloveGrade,
	int helmDetail, int helmGrade,
	int armorDetail, int armorGrade,
	int pantsDetail, int pantsGrade,
	int bootsDetail, int bootsGrade,
	int x, int y, int dirX, int attackMotion, float zoom);
void StatusDraw(int x, int y, float zoom);
void EnemyUserProfileDraw_Box(HOUSE* housePtr, int x, int y, float zoom);
void EnemyUserProfileDraw(HOUSE* housePtr, int x, int y, float zoom);
void SocialProfileImageDraw(int profileIdx, int x, int y, float size);
void EffectDrawOnlyBg(int, float zoom);
void EffectDraw(int, float zoom);
void DrawTouchPoint(void);
long long GetCurrentTimeMs();
#endif

void SocialProfilePhotoDraw(const std::string& url,int x,int top,int size);
// Account identity: photo and raw nickname always render together. Coordinates are native pixels.
void DrawUserProfile(const std::string& picture,const std::string& nickname,int x,int top,int size,int nameX,int nameTop,int nameWidth,int nameHeight,float textZoom);

int SocialProfilePhotoState(const std::string& url);

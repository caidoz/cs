#pragma once
#include "Core.h"

#ifndef _FUNC_BAR_H_
#define _FUNC_BAR_H_
void DrawBarIcon(int type, int x, int y, float zoom);
void BarDraw(BAR*, float zoom);
namespace BarUi {
enum Style { Gold, Purple, Ornate, Backing };
// Presentation data only. Callers retain ownership of values and touch commands.
struct View {
 int fillColor=0x2A9ECE;
 int x=0,top=0,w=0,h=0,frameHeight=0,fontPixels=24,color=0xFFFFFF;
 Style style=Gold;const char* text="";bool right=false,plus=false;
 int icon=0,iconSize=0,iconInset=0,iconTag=0,level=-1;
 float iconPulse=1.f,progress=-1.f;bool full=false,shine=false;
 int progressInset=0; // Optional visible fill origin relative to x, beyond an overhanging icon.
 bool headerNumbers=false;int levelFontPixels=18;
 void (*paintIcon)(int,int,int,int)=nullptr;
};
float numberWidth(const char* text,int logicalPixels);
}
void BarDraw(const BarUi::View& view);

extern long long gLobbyGoldInFlight;	//성 금고에서 날아오는 중인 골드. 표시에서만 뺀다
void MedalBarDraw(int, int, long long, bool, float zoom);
void PvpEventBarDraw(GAMEEVENT*, int, int, int, int, int, bool, bool, float);
void DevilHeartDraw(int x, int y, float zoom);
void GoldBarDraw(long long count, int icon, int x, int y, int alpha, float zoom, bool shopPlus = false);
void BattleCoinBarDraw(long long count, int icon, int x, int y, int alpha, float zoom);
void ExpBarWideDraw(int lv, long long count, int x, int y, float zoom);
void HeartBarDraw(int count, int max, int x, int y, int alpha, float zoom);
void BossHeartBarDraw(long long count, long long max, int x, int y, int alpha,
	float zoom);
void ExpBarDraw(int lv, long long count, int x, int y, int alpha, float zoom);
void ShieldBarDraw(long long count, long long max, int x, int y, float zoom, int hpColor);
void SimpleHpBarDraw(long long count, long long max, int x, int y, float zoom, int hpColor);
void HpBarDraw(int type, long long count, long long max, int x, int y, float zoom);
void DayBarDraw(int day, int x, int y, float zoom);
void CastlePromoDraw(int x, int y, float zoom);
void WaveBarDraw(int life, int maxLife, int x, int y, float zoom);
void BarAddStop(BAR* barP);

#endif

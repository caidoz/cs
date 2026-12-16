#pragma once

#ifndef _FUNC_OBJECT_H_
#define _FUNC_OBJECT_H_
#include "BattleStatusView.h"
BattleStatusView::List ObjectBattleStatuses(const OBJECT& object);
float BattleStatusHeadOffset(const OBJECT&,int motion,float zoom);
void DrawBattleStatusHud(const BattleStatusView::List& statuses,float x,float head,float scale,int clock,int maxColumns=5);

// Object 그리기 관련
void GetMotionPtr(OBJECT* pObj);
void DrawObj(OBJECT *);

//화면에서 차지하는 크기. 적을 그리는 차례를 정하는 데 쓴다.
int GetDrawSize(OBJECT* pObj);
void DrawPlayer(OBJECT *, int motion, int x, int y, int dirF, float zoom, float rotation, bool center, bool shadow);
void DrawPlayer(OBJECT *, int motion, int x, int y, int dirF, float zoom, float rotation, bool center, bool shadow, bool hideWeapon);
void DrawCmf(OBJECT *pObj, float rotation, float zoom, bool center);
void DrawCmfDetail(int cmf, int motion, int x, int y, int dirF, float zoom, float rotation, bool center);
void DrawCmfDetailShadow(int cmf, int motion, int x, int y, int dirF, float zoom);
void DrawEffect(int, int, int, int, float rotation, float zoom);
void DrawNeutral(int idx, int x, int y, int dirF, float zoom);
void DrawBgEffect(int, int, int, int, float zoom);
void DrawEmoticon(int type, int icon, int frame, int x, int y, float zoom);
void PlayerDraw(OBJECT *);
void NormalDraw(OBJECT *);
void BulletLaserDraw(OBJECT *);
void BulletGuidedDraw(OBJECT *);
void BulletSateliteDraw(OBJECT *);
void BulletHealDraw(OBJECT *);
void BulletBoomerangDraw(OBJECT *);
void BulletItemDraw(OBJECT *);
void BulletCrewDraw(OBJECT* pObj);
void EnemyProfileDraw(int x, int y, int enemyIdx, int star, int lv, float zoom);
void EnemyDraw(OBJECT *);
void CloudDraw(OBJECT *);
void SpiderDraw(OBJECT *);
void SkelDraw(OBJECT *);
void MachineDraw(OBJECT *);
void LaserDraw(OBJECT *);
void GhostDraw(OBJECT *);
void VanishDraw(OBJECT *);
void RegenDraw(OBJECT *);
void NeutralDraw(OBJECT *);
int GetTypeFromCmf(int cmf);
int GetDistanceTile(OBJECT* pObj, int dist);
void DianaStoneMove(OBJECT* pObj);

#endif

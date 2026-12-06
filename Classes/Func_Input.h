#pragma once
#ifndef _FUNC_INPUT_H_
#define _FUNC_INPUT_H_
// KeyPress
void KeyCore(void);
void TitleKey(void);
void PlayKey(int);
void DemoKey(void);
void AlertKey(void);
void ClearRoom(void);
bool IsMovingSkill(int idx);
void HotKeyPress(OBJECT *, int);
void GachaKey(void);
void NewCardKey(void);

// KeyRelease
void ReleaseCore(bool dispatchKey = true);
void PlayRelease(OBJECT *);
void ReleasePlayer(OBJECT *);

// Touch 관련
int GetTouchFunc(int, int);
void ExecTouchFunc(int, int);
int GetRectPoint(int, int, int, int, int, int);
void ResetRectPoint(void);
extern bool gTouchRectLocked;	//팝업이 떠 있으면 참
bool IsTouchFuncEnabled(int func);
void SetRectPoint(int rx, int ry, int width, int height, int func);
void touchFunc(int func);
void RaiseHeartBet(void);
void SaveFlag(int whitch);

// JoyStick 관련
bool IsBoxRewardBusy(void);
bool JoyStickPressPossible(void);
bool menuPressPossible(void);
void JoyStickPressGoldQuest(void);
void BoxOpen(void);
void JoyStickRelease(void);

int GetBetHeart(int itemDetail, int itemGrade, int betGrade);

int printCoords(void);
void OpenAcquiredHeroMenu(int hero);
int printBoxCoords(void);
bool rectContainsTouchPoint(int x, int y, int w, int h);

//버튼 감촉. 기능 번호를 키로 눌림/튀어오름 상태를 들고 있는다.
void SetButtonPress(int func);
void ClearButtonPress(bool pop);
void UpdateButtonPress(void);
float GetButtonScale(int func, int x, int y, int w, int h);
float GetButtonPressScale(int x, int y, int w, int h);
#endif

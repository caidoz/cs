#pragma once
// Shared, read-only combat information. Inventory actions keep their existing handlers.
enum GameDetailKind { DetailCastle, DetailHero, DetailCrew, DetailGear };
void GameDetailDraw(int kind,ITEM* item=nullptr,int subject=-1);
void GameDetailEntry(int kind,int subject,int x,int top,int w,int h);
void GameDetailOverlayDraw();
bool GameDetailCommand(int command);
bool GameDetailTouch(int phase,int id,float x,float y);
void GameDetailReviewDraw(int view);
bool GameDetailEquipmentScrollReview();
void GameDetailBeginFrame();
bool GameDetailOverlayOpen();

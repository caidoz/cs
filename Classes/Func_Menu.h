#pragma once
#ifndef _FUNC_MENU_H_
#define _FUNC_MENU_H_
void DrawShopPackageArt(int entry,int x,int top,int size);
bool LobbyMainMenuDockVisible();

#define MENUUIDATACNT 7

#define BUTTON_COLOR_WHITE 0
#define BUTTON_COLOR_PURPLE 1
#define BUTTON_COLOR_GREEN 2
#define BUTTON_COLOR_BLUE 3
#define BUTTON_COLOR_BROWN 4
#define BUTTON_COLOR_BEIGE 5

#define BUTTON_TOTALCOLOR 6

#define BUTTON_SIZE_LARGE 0
#define BUTTON_SIZE_MID 1
#define BUTTON_SIZE_SMALL 2

#define BUTTON_TOTALSIZE 3

const signed int crewMenuUiData[] = {
	640, 153, 0, 0, 0, 0, MENU_IMG,//상단창
	
	332, 114, 641, 0, 154, 4, MENU_IMG,//타이틀 창
};

const signed int equipMenuUiData[] = {
	640, 149, 0, 154, 0, 0, MENU_IMG,//상단창

	290, 128, 641, 155, 176, 4, MENU_IMG,//타이틀 창

	//597, 326, 0, 543, 19, 130, MENU_IMG,//현재 캐릭터 셋업
};

const signed int shopMenuUiData[] = {
	640, 137, 0, 304, 0, 0, MENU_IMG,//상단창

	337, 114, 641, 305, 152, 16, MENU_IMG,//타이틀 창
};

const signed int castleMenuUiData[] = {
	640, 163, 0, 442, 0, -17, MENU_IMG,//상단창

	346, 112, 654, 453, 147, 12, MENU_IMG,//타이틀 창
};

const int buttonImgData[] = {
	176, 40, 1, 638, UI_NEW_IMG,//화이트 Large
	//128, 40, 178, 638, UI_NEW_IMG,//화이트 Mid
	//80, 40, 307, 638, UI_NEW_IMG,//화이트 Small

	176, 40, 1, 720, UI_NEW_IMG,//보라 Large
	//128, 40, 178, 720, UI_NEW_IMG,//보라 Mid
	//80, 40, 307, 720, UI_NEW_IMG,//보라 Small

	176, 40, 1, 761, UI_NEW_IMG,//초록 Large
	//128, 40, 178, 761, UI_NEW_IMG,//초록 Mid
	//80, 40, 307, 761, UI_NEW_IMG,//초록 Small

	176, 40, 1, 802, UI_NEW_IMG,//파랑 Large
	//128, 40, 178, 802, UI_NEW_IMG,//파랑 Mid
	//80, 40, 307, 802, UI_NEW_IMG,//파랑 Small	

	176, 40, 1, 843, UI_NEW_IMG,//갈색 Large
	//128, 40, 178, 843, UI_NEW_IMG,//갈색 Mid
	//80, 40, 307, 843, UI_NEW_IMG,//갈색 Small

	176, 40, 1, 884, UI_NEW_IMG,//베이지 Large
	//128, 40, 178, 884, UI_NEW_IMG,//베이지 Mid
	//80, 40, 307, 884, UI_NEW_IMG,//베이지 Small	

	176, 40, 1, 925, UI_NEW_IMG,//다크그레이 Large
	//128, 40, 178, 884, UI_NEW_IMG,//베이지 Mid
	//80, 40, 307, 884, UI_NEW_IMG,//베이지 Small	

};

const int equipBgData[] = {
	240, 332, 0, 0, 0, 0,
	240, 332, 240, 0, 0, 0,
	240, 332, 240 * 2, 0, 0, 0,
	240, 332, 240 * 3, 0, 0, 0,
	240, 332, 0, 332, 0, 0,
	240, 332, 240, 332, 0, 0,
	
};

// Menu & UI 관련 함수
void NewsDraw(int x, int y, float zoom);
void GiftDraw(int x, int y, float zoom);
void DailyQuestDraw(int x, int y, float zoom);
void ShopDraw(int, int, float zoom);

//상점 목록의 구역 번호. ShopJumpToIapSection() 에 넘긴다.
//
//성은 상품이 아니라 갈래다. 카드 대신 들어가는 버튼 하나만 놓는다.
//좌상단 구매유도 버튼이 이 번호로 뛰어온다.
//성이 맨 앞이다. 가장 중요한 판매 요소라 골드 상품보다 위에 둔다.
enum {
	SHOPSEC_CASTLE = 0,
	SHOPSEC_GOLD,
	SHOPSEC_HEART,
	SHOPSEC_GEMS,
	SHOPSEC_BOX,
	SHOPSEC_PASS,
	TOTALSHOPSEC,
};
void CastleMenuDraw(int x, int y, float zoom);
void StarShopDraw(int, int);
void CrewListDraw(int x, int y, float zoom);
void HeroSelectButtonList(int x, int y, float zoom, int selected, bool touchActive, bool horizontal);
void HeroStatDraw(OBJECT * pObj, int x, int y, float zoom);
void ItemDetailDraw(ITEM * it, int x, int y, float zoom, bool equipped, bool onlyInfo);
//동료 상세보기. winH는 (x, y)부터 아래로 쓸 수 있는 높이(픽셀)다.
void CrewDetailDraw(ITEM* it, int x, int y, float zoom, float winH);
void BossRaidDetailDraw(void);

//장비 상세보기(팝업). 동료 상세와 같은 틀을 쓴다.
//얻지 않은 장비는 여기까지 오지 않는다(Func_Input.cpp에서 막는다).
void EquipDetailDraw(ITEM* it);

//---- 도감 ----
int CodexScrollDy(void);			//목록 길이로 잡은 스크롤 한계
void CodexPick(int slot);			//보이는 칸 번호로 상세를 연다
void CodexClose(void);				//상세 -> 덮개 차례로 닫는다
void CodexSetTab(int tab);			//전체 / 무기 / 방어구 / 장신구
void CodexToggleMiss(void);			//안 얻은 것만 보기
void CodexReset(void);
bool CodexOverlayOpen(void);
void CodexOverlaySetOpen(bool on);
void CodexOverlayDraw(void);		//전투 화면 위에 얹는 도감
void ItemOptionCompareDraw(ITEM * it1, ITEM * it2, int x, int y, float zoom);
void ItemOptionDraw(ITEM * it, int x, int y, float zoom, bool equipped);
void EquipInfoDraw(ITEM * it, int x, int y, int itemType, int itemDetail, int itemGrade, int depth, int menuX, float zoom);
void DrawCombatPower(long long pow, int icon, int x, int y, int alpha, float zoom);
void StarBarDraw(long long pow, int icon, int x, int y, int alpha, float zoom, bool premiumBar = false);
void IapConfirmDraw(int itemType, int detail, int x, int y, float zoom);
void GachaRatesDraw(int boxDetail);
void GachaRatesScrollOpen();
void GachaRatesScrollClose();
bool GachaRatesScrollAtBottomReview();
void ShopJumpToIapSection(int section);
void ShopSelectPixelCategory(int category);
bool ShopCatalogTouch(int command);
bool ShopPurchaseExistingBox(int detail);
bool ShopSpecReviewChecks();
bool ShopCurrencyReviewChecks();
void StageProgressDraw(int x, int y, int current, int progress, float zoom);
void RemainedTurnDraw(int x, int y, int current, int progress, float zoom);
void StageInfoDraw(int stage, int room, long long combatPower, bool cur, int x, int y, float zoom);
void StageListDraw(int x, int y, int status, int frame);
void CrewUpgradeMenuDraw(int x, int y, float zoom);
void HowToGetHeroesDraw(int x, int y, float zoom);
void HowToGetCrewsDraw(int x, int y, float zoom);
void CollectionsDraw(int x, int y, float zoom);
void CollectionDetailListDraw(int x, int y, int collectionIdx, float zoom);
void CalendarDraw(int, int, float zoom);
void OptionDraw(int, int, float zoom);
void BattleAbandonCommand(void);
void OptionLanguageDraw(int x, int y, float zoom);
void OptionPushAlarmDraw(int x, int y, float zoom);
void OptionHelpDraw(int x, int y, float zoom);
void SocialDraw(int x, int y, float zoom);
void SocialSetTab(int tab);
void SocialSetView(int view);
void SocialSetSubTab(int tab);
void JokboDraw(int, int, float zoom);
void LevelUpMenuDraw(int lv, int status, int x, int y, float zoom);

int GetBoxGold(int boxType);
int GetBoxQuestItem(int boxType);
int GetBoxHeartItem(int boxType);
long long GetBoxPrice(int, int);

int GetItemCategoryCnt(int category);
int GetScrollDy(int);
void SetAlert(int);
void OutOfAlert(void);
void DrawHandleExec(int drawIdx);
void AlertDraw(void);
void GachaDraw(void);
void NewCollectionDraw(int x, int y, float zoom);
void NewCardDraw(void);

void DrawItemCardBack(
	int itemStar,
	int x,
	int y,
	float zoom,
	int backFrame);

// 동료 편성 메뉴 그리기
void DrawEquipmentCollectibleCard(int type,int detail,int grade,int enhancement,int x,int top,int w,int h,bool selected=false);
#ifdef GAMEDEBUG
void DrawMenuCollectibleCardReview(int index,int x,int top,int w,int h);
#endif
void DrawItemCard(
	int itemType,
	int itemDetail,
	int itemGrade,
	int itemLv,
	long itemCnt,
	bool empty,
	int x,
	int y,
	int text,
	float zoom,
	bool ani,
	int buttonTouchFunc,
	int cardTouchFunc,
	int selectedFrame,
	int backFrame,
	bool cardFrame=true,int enhancement=-1,bool showOwnedBar=true);

void CastleMenuOpen(void);
void CastleMenuFocusFacility(int room);
void CastleMenuFocusRoom(int room);
bool CastleMenuRoomBounds(int room,int* bounds);
bool CastleMenuCommand(int func);
bool CastleSelectDeparture(int castle);
bool CastleMenuSwipe(float fromX,float fromY,float toX,float toY);
bool CastleMenuTouch(int phase,int id,float x,float y);
bool CastleMenuBlockPending(int room);
void CastleProgressEnsure(void);
int CastleEquipmentCapacity(int castle);
int CastleInventoryCapacity(int castle);
int CastleCannonDamagePercent(int castle);
int CastleCannonCooldown(int castle);
int CastleVisualPartLevel(int castle,int part);
int CastleTeamBonus(int kind);
int GetCrewInventoryIdx(int type);
void CrewMenuDraw(int x, int y, float zoom);
void DrawButton(int x, int y, int color, int size, int icon, int text, bool ani, float zoomX, float zoomY);

#endif

bool EquipmentMenuV2Drag(int,int,int,int,int,int);
bool EquipmentMenuV2Touch(int phase,int id,float x,float y);
bool EquipmentMenuV2MergeCommand(int command);

bool EquipmentMenuV2ReviewChecks();

bool EquipmentMenuV2ReviewEquipping();

bool CastleMenuFinalDrag(int,int,int,int,int);

bool CastleMenuFinalReviewChecks();

void CastleMenuModuleReviewSet(int,int);
bool EquipDetailStatsTouch(int phase,int id,float x,float y);
bool EquipmentDetailStatsReview(int step);

int CastleMenuGrowthBrowse();
bool CastleMenuGrowthPending();
void ShopMonthlyDraw(int x,int top,int w,int h,int kind);
bool ShopMonthlyClaim();
void ShopSupplyIcon(int kind,int x,int top,int size);
void ShopOpenPackageTab(int entry=-1);
void ShopOpenBattleDeckCatalog();

int ProgressionGridLevel();
bool ProgressionRequestBattleContinueAd();
bool ProgressionContinueAdReviewEvent(int event,bool stale=false);
void ProgressionBossWin();
bool HeroFragmentSourcesNativeReview();
void ProgressionWaveWin();
void ProgressionOpen(int view);
void ProgressionOpenFromLobby(int view);
void MonsterJournalOpen();
bool MonsterJournalCommand(int command);
int ProgressionActiveView();
const char* ProgressionNoticeForReview();
bool ProgressionBack();
bool ProgressionMusicEvent();
void ProgressionDraw();
bool ProgressionTouch(int command);
bool ProgressionHasClaimable(int view);
bool ShopHasClaimableSupply();
bool RailStoryActive();
bool RailStoryOverlayActive();
bool RailStoryCampActive();
bool RailStoryConversationActive();
bool RailStoryConversationReturning();
bool RailStoryOpeningCast();
bool RailStoryIntroDraw();
void RailStoryUpdate();
void RailStoryDraw();
bool RailStoryTouch(int phase,int finger,float x,float y);
bool RailStoryCommand(int command);
void EquipmentMenuFocusItem(long long id);
void EquipmentMenuHeroGuideOpen(int hero);
void EquipmentMenuHeroSelect(int hero);
// Read-only attention queries. Acknowledgement occurs only after a real detail tap.
bool UiHasAttention(int command);
bool UiItemHasAttention(int index);
bool UiHeroHasAttention(int hero);
bool UiCastlePartHasAttention(int part);
void UiAcknowledgeItem(int index);
void UiAttentionInvalidate();
bool ProgressionReviewChecks();
bool ProgressionRecommendationReview(int choice);
bool ProgressionAttendanceReview(bool prepare);
void ProgressionReviewPassFixtures();
bool ProgressionPassReviewChecks(bool bottom);

// Persistent, paid-once construction queue. Presentation never advances combat clocks.
bool CastleConstructionBusy();
bool CastleConstructionPresentationActive();
bool CastleMenuCompletionSurface();
bool CastleConstructionMenuPresentationDraw();
void CastleConstructionUpdate();
bool CastleConstructionCommit();
void CastleConstructionAcknowledge();
const char* CastleConstructionLabel();
void CastleConstructionDrawStatus(int x,int top,int width);
void CastleConstructionDrawCompletedPart(int x,int top,int width,int height);
bool CastleConstructionTransactionReview();
bool CastleConstructionReviewPrepare(int kind,int castle,bool committed,int part=0);

void DrawCastleRepairPart(int castle,int part,int x,int top,int width,int height);

bool CrewPresetCommand(int func);
bool SettingsOptionsTouch(int phase,int id,float x,float y);
int CrewPresetCollectedCount();
int CrewPresetSelectedSlot();
void CrewMenuFocusItem(int inventoryIndex);

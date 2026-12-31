#pragma once
#include "UiSolidBatch.h"
#include "PixelTextStyle.h"
int ChestImageId(int detail);
bool CollectCastleSupply();
void DrawFormationGridPreview(int columns,int x,int top,int width,int height);
int AccountBattleGridCapacity(int expansion);
void DrawAccountBattleGridPreview(int expansion,int x,int top,int width,int height,int owned=-1);
void DrawBattleGridProductArtwork(int expansion,int x,int top,int width,int height);
void DrawShopPremiumArtworkEffect(int x,int top,int width,int height,int rank,bool deckFrame=false);
void DrawShopPremiumArtworkAura(int x,int top,int width,int height,int rank,bool deckFrame=false);
void DrawHeroFragmentRewardCard(int hero,int count,int x,int top,int w,int h,bool cardFrame=true,bool animatedBorder=true);
void DrawHeroFragmentRewardBorder(int x,int top,int w,int h,float scale=1,float angle=0);
void DrawUnitCardFrame(int x,int top,int w,int h,int rank,bool selected=false,bool locked=false);
void DrawCrewCollectionFrame(int x,int top,int w,int h,int rank,bool locked);
std::string CrewCollectionDisplayName(const char* name,int width,float zoom);
void DrawUnitCardProgress(int x,int top,int w,int h,long long have,long long need);
void DrawHeroUnitCard(int hero,int x,int top,int w,int h,float portraitZoom,bool selected=false);
#include "UiActionButton.h"
void RailDayUpdate(float delta);
double RailDayHour();
void RailDayPreview(int mode);
void RailDayDrawSky(int ground);
void RailDayDrawClouds(int ground);
void RailDayDrawBackdrop(int image,int x,int top,int w,int h);
void RailDayDrawAmbient(int ground);
void RailDayDebugDraw();
void DrawUiCurrencyArtwork(UiAction::Resource resource,int x,int top,int size);
void DrawUiCurrencyIcon(UiAction::Resource resource,int x,int top,int size,bool enabled=true);
// Content-only reward card: outlined artwork above a centered quantity.
void DrawRewardIconCard(int type,int detail,int grade,long long count,int x,int top,int w,int h,bool cardFrame=false,UiAction::Resource currency=UiAction::NoResource,const char* amountText=nullptr);
void DrawClippedRewardIconCard(int type,int detail,int grade,long long count,int x,int top,int w,int h,UiAction::Resource currency=UiAction::NoResource);
#define BOX_OPEN_FRAME           10
#define BOX_OPEN_CHANGE_FRAME     6
#define BOX_CLOSE_FRAME           8

// 공격 줌
bool HitZoomOn(void);
void HitZoomPoint(int* x, int* y);
void HitZoomUpdate(void);
void HitZoomPause(void);
void HitZoomResume(void);
void SetFocusZoom(int obj);
void ClearFocusZoom(void);
void ClearCombatZoom(void);
void RequestFocusZoom(int obj, int priority);
void ClearFocusZoomRequest(void);

// Image Handling & Drawing
void LoadImg(int);
bool RuntimeImageAvailable(int);
void LoadTexture(int);
void LoadSpriteFromTexture(int);
void LoadFontLabelFromString(std::string);
void AfterSpriting(cocos2d::Sprite*);
void AuditDrawnTexture(cocos2d::Texture2D*);
int GetSpriteIndex(int);
void FreeImg(int);
std::string GetResourceName(int, int);
void DrawBuffer(int x, int y, int w, int h, cocos2d::RenderTexture*);
void DrawArray(int, int, int, float zoom);
void RotateImage(int w, int h, int xs, int ys, int x, int y, bool flipX, float rotation, int effect, int alpha, float zoom, Vec2 anchorPoint, cocos2d::Sprite * src, int srcIdx);
void DrawSwordAtHand(int detail, float x, float y, float rotation, bool flipX, float zoom, int alpha, int effect);
bool DrawBootsInBox(int type, int detail, int x, int y, int w, int h, int alpha);
bool DrawBootsInBoxRot(int type, int detail, int x, int y, int w, int h, int alpha);
bool DrawPantsInBox(int type, int detail, int x, int y, int w, int h, int alpha);
bool DrawGloveInBox(int type, int detail, int x, int y, int w, int h, int alpha);
bool DrawArmorInBox(int type, int detail, int x, int y, int w, int h, int alpha);
bool DrawGridItemInBox(int type,int detail,int x,int y,int w,int h,int alpha,int rotate=0,int contentBottomInset=-1);
bool DrawItemSeriesInBox(int icon, int x, int y, int w, int h, int alpha, bool rotate=false);
void DrawImage(int w, int h, int xs, int ys, int x, int y, bool flipX, int cmfRotation, float rotation, int effect, int alpha, float zoom, cocos2d::Sprite * src, int srcIdx);
void DrawImageScale(int w, int h, int xs, int ys, int x, int y, bool flipX, int cmfRotation, float rotation, int effect, int alpha, float zoomX, float zoomY, cocos2d::Sprite* src, int srcIdx);
void ShadowImage(int, int, int, int, int, int, int, float);
void ShadowImageAxes(int, int, int, int, int, int, int, float, float);
void ProcessWave(void);
void Waterize(int, int, int, int);
void ZoomImage(int, int, int);
void GammaImage(int, int, float);
void InitContext(void);

// Screen Buffer / Render Target
void InitScreenBuffer(void);
void WarmEquipmentUiSurfaces();
int WarmStaticUiArtwork(const UiAction::Icon&,int);
void WarmLobbyUiSurfaces();
void BeginScreenBuffer(void);
void EndScreenBuffer(void);
void PushRenderTarget(cocos2d::RenderTexture* dest, cocos2d::Layer* layer, bool clear = false);
void PopRenderTarget(void);
bool IsOffscreenTarget(void);

//스팟라이트. 매 프레임 켜주면 유지되고, 안 켜면 자동으로 꺼진다.
void SetSpotlight(float x, float y, float inner, float radius, float darkness);
void SetSpotlightKeepRect(float x, float y, float w, float h, float soft);

void SetSectionClip(int, int, int, int, bool);
void UnSectionClip(bool);
void SetColor(int);
void SetFontColor(int);
void ScreenDarken(int);
void MemRectFrameThick(int, int, int, int, int, int);
void MemRect(int x, int y, int w, int h, int fillCol);
void MemRectFrame(int, int, int, int, int);
void MemRectBoth(int, int, int, int, int, int);
void MemRectRound(int, int, int, int, int, int);
void DrawFrame(int, int, int, int, int);
void DrawLabelPanel(int x, int y, int w, int h);
void DrawWindow5(int x, int y, int w, int h, int mapIdx, float zoom, int mapOffsetY);
void DrawWindow4(int, int, int, int, int, float zoom);
void DrawWindow3(int, int, int, int, int, float zoom);
void DrawRoundBar(int x, int y, float percent, int type, int color, int alpha, float zoom);
void DrawGuage(int x, int y, int w, int h, long cur, long max, int bgCol, int fullCol, float zoom);
float DrawRouletteNumIcon(long long, int, int, int, bool, int align, float zoom);
void DrawLabelStr(int x, int y, char* str, float zoom);
void DrawLabel(int, int, int, float zoom);
void DrawStageLabel(int x, int y, int textIdx, int stage, int room, bool label, float zoom);
int GetStageGroundY(void);
void DrawDiorama(int x, int y, int type, float zoom);
void DrawDioramaEnemy(int x, int y, int stage, int room, float zoom, int dropFrame);
void DrawDioramaCrew(HOUSE* housePtr, int x, int y, float zoom, int dropFrame, bool hand, bool star, int emoticon);
void DrawStageDiorama(int x, int y, int stage, int room, bool label, float zoom, bool cur, bool hand, bool star);
void GradiationFrame(int, int, int, int, int);
void SetBlend(int, int);
void UnSetBlend(void);
void SetAlpha(int);
float GetAlphaWidth(int, int, float);
float GetAlphaWidth2(int, float);
float GetGoldAlphaWidth(int idx, int type, float zoom);
float GetGoldAlphaTextWidth(const char* text, int type, float zoom);
void DrawGoldAlpha(int x, int y, int idx, int type, float zoom, int align, bool ani, float rotation);
void DrawGoldAlphaText(int x, int y, const char* text, int type, float zoom, int align, bool ani, float rotation);
void DrawAlpha(int x, int y, int idx, int type, float zoom, float rotation);
void DrawAlpha2(int x, int y, int idx, float zoom, float rotation);
void CenterAlpha(int, int, int, int, float, float);
void DrawAlphaFrame(int, int, int, int, int, float, float);
void addCommasToNumber(int number, bool showSign, char* result, size_t bufferSize);
int GetNumFigure(long long int);
float GetNumDx2(long long int num, int sign, int digit, bool comma, float zoom, bool fixed);
float GetNumDx(long long int num, int sign, int font, int digit, bool comma, float zoom, bool fixed);
float GetGoldNumDx(long long int, int, int, bool, float);
float GetBigNumGoldDx(long long int num, int sign, int font, int digit, bool comma, float width, float zoom);
float GetBigNumDx(long long int num, int sign, int font, int digit, bool comma, float width, float zoom, bool fixed);
void DrawXNumGold(long long int num, int x, int y, bool ani, float zoom, int align, int digit);
void DrawSlashNum(int min, int max, int x, int y, float width, float zoom);
float DrawNumTTF(long long int num, int x, int y, int font, int align, int digit, bool sign, bool comma, float zoom, bool fixed);
void DrawNum2(long long int num, int x, int y, int align, int digit, int sign, bool comma, float zoom, bool fixed);
void DrawImageNum(long long int num, int x, int y, int font, int align, int digit, int sign, bool comma, float zoom, bool fixed);
void DrawGoldNum(long long int num, int x, int y, int align, int digit, int sign, bool comma, float zoom);
// Coin + gold digits, shared by prices and balances. Default matches four-choice shop.
float DrawGoldAmount(long long amount,int x,int top,int maxWidth=0,int align=CENTER,float scale=1.0f);
bool CastleRoomUpgradeShaderValid();
void SetCastleRoomFeather(bool enabled);
void SetCastleRoomSilhouette(int image,float x=0,float y=0,float w=0,float h=0,float sx=0,float sy=0,float sw=1,float sh=1);
void DrawBigNumGold(long long int num, int x, int y, int font, int align, int digit, int sign, float width, bool comma, float zoom);
float DrawBigNumTTF(long long int num, int x, int y, int font, int align, int digit, int sign, float width, bool comma, float zoom, bool fixed);
void DrawBigNum(long long int num, int x, int y, int font, int align, int digit, int sign, float width, bool comma, float zoom, bool fixed);
void DrawNum2AutoSpaceing(long long int num, int x, int y, int align, int digit, int sign, float width, bool comma, float zoom, bool fixed, bool bold);
void DrawBigNum2Bold(long long int num, int x, int y, int align, int digit, int sign, float width, bool comma, float zoom, bool fixed);
void DrawBigNum2(long long int num, int x, int y, int align, int digit, int sign, float width, bool comma, float zoom, bool fixed);
void DrawStarNum(int icon, int star, int x, int y, float zoom);
void DrawStar(int icon, int x, int y, int cnt, int curMax, int max, int align, bool bigStar, float zoom);
void DrawHeartButton(int cnt, int x, int y, float zoom, bool ani, bool betFrame);
void DrawAttackButton(int cnt, int x, int y, float zoom, bool ani, bool betFrame, int downFrame);
void JoyStickDraw(int cnt, int x, int y, float joyDx, float joyDy, float joyPower, float zoom, bool ani, bool betFrame, int downFrame);
void DrawJumpButton(int cnt, int x, int y, float zoom, bool ani, bool betFrame, int downFrame);
int GetMaxShield(void);
int GetInitHeart(void);
int GetHeartAmount(void);
void DrawBuyButton(int x, int y, int w, int h, int fra, int frameColor, long long amount, int currency, float zoom, bool ani, int sign, float discount);
void DrawTextButton(int x, int y, int w, int h, int fra, int gray, float zoom, bool ani, int textIdx);
void DrawMaxButton(int x, int y, int w, int h, int alphaIdx, float zoom);
void DrawTouchLargeButton(int, int, int, int, const char*, int, int, float zoom);

//---- 글자가 꽉 차는 네모 버튼 ----
//
//버튼 · 글자 · 터치영역을 한 번에 그린다. 글자 크기는 버튼 안에 맞춰
//스스로 정하므로 자리마다 배율을 눈대중으로 박을 일이 없다.
//
//    on       지금 고른 것인가 (금빛)
//    enabled  누를 수 있는가 (false 면 터치영역도 안 잡는다)
// Compatibility adapters only. All rendering goes through DrawUiActionButton.
#pragma pack(push, 4)
struct UiButtonStyle {
 int fill=0x17444A,edge=0xEAC58A,text=0xFFF0CD;
 float zoom=1.f;
 int stacked=0;
 int iconSize=32;
 void (*icon)(int,int,int)=nullptr;
};
#pragma pack(pop)
static_assert(sizeof(UiButtonStyle)==24+sizeof(void*),"UI button style must have identical layout in every translation unit");
float UiMinimumTextZoom();
float UiTextSizeZoom(PixelTextStyle::Size size);
float UiTextLineHeight(float zoom);
void DrawUiTextBox(const char* text,int x,int top,int w,int h,int color,float zoom=1.f);
std::string UiNameDisplay(const std::string& name,int width,float zoom);
int UiWrappedTextHeight(const char* text,int width,float zoom);
// Shared input, popup panels and dialogs. UiButtonControls.inc.
void UiButtonPointer(int phase,int id,float x,float y);
bool UiButtonPressed(int x,int top,int w,int h);
enum UiPanelStyle { PopupPanel, ContentPanel, NeutralPanel, TranslucentPopupPanel };
bool DrawUiPanel(int x,int top,int w,int h,int fill,int edge,UiPanelStyle style=PopupPanel);
// Existing cached rounded information surface, independent of button styling.
bool DrawRenewalPanel(int x,int top,int w,int h,int fill,int edge);
void DrawUiPopupFrame(int x,int top,int w,int h);
void DrawUiRetroSurface(int x,int top,int w,int h,bool selected=false,bool enabled=true);
void DrawUiPopupClose(int x,int top,int size);
void UiDialogRect(int* x,int* top,int* w,int* h);
void UiDialogButtonRect(int index,int count,int* x,int* top,int* w,int* h);
void DrawUiDialog(const char* title,const char* message,const char* note,int buttonCount,const char* const* labels,const int* funcs,const int* fills,const bool* enabled);
void DrawUiNetworkError(bool connecting,int retryCommand);
void DrawUiButton(int x, int y, int w, int h, const char* text, int func,
	bool on = false, bool enabled = true);
void DrawUiButton(int x,int y,int w,int h,const char* text,int func,bool on,bool enabled,const UiButtonStyle& style);
void DrawUiTabButton(int x,int top,int w,int h,const char* text,int command,bool selected,bool enabled=true);

//아이콘이 왼쪽에 붙는 같은 버튼. 글자를 비우면 아이콘만 한가운데에 놓는다.
void DrawUiButtonIcon(int x, int y, int w, int h, int icon, const char* text,
	int func, bool on = false, bool enabled = true);
void DrawUiButtonIcon(int x,int y,int w,int h,int icon,const char* text,int func,bool on,bool enabled,const UiButtonStyle& style);
void DrawAlarmMark(int x, int y, int count, float zoom);
void DrawPlusMark(int x, int y, float zoom);
void DrawXMark(int x, int y, float zoom);

// Item Showing
void DrawIcon(int idx, int x, int y, float zoom, int solid, bool ani, bool shadow, float thickness);
int GetHeroSkillIcon(int heroSkillIdx);

void DrawSkillIcon(int, int, int, float);
void DrawBuffCard(int debuffIdx, int centerX, int centerY, float zoom, float rotation = 0.0f);
void DrawCrewBulletIcon(int idx, int x, int y, float zoom);
void DrawUiClockIcon(int x,int top,int size);
int GetCrewBulletAni(int idx);
//x, y는 아이콘의 한가운데다(DrawCrewBulletIcon()은 좌상단).
void DrawCrewBulletAni(int idx, int x, int y, float zoom, int ani, int aniFrame, int dirX);
// ownerObj가 동료이면 해당 동료 카드의 배경을 먼저 그리고 스킬 아이콘과
// 프레임을 차례로 올린다. 카드 렌더링 순서는 이 함수 하나가 책임진다.
void DrawSkillCard(int skillIdx, int lv, int x, int y, float zoom,
	int iconOverride = 0, int ownerObj = -1);
void DrawLock(int lv, int x, int y, float zoom);
void DrawPercent(float num, int x, int y, float zoom, int align);
void DrawLv(int lv, int x, int y, float zoom, int align);
void DrawItemIcon(ITEM* it, OBJECT* pObj, int x, int y, float zoom);
void DrawMedalReward(int attackTypeIdx, int x, int y, int w, int h, int step, int str, bool ani, float zoom);
void DrawRedDot(int x, int y, int color, int num, float zoom);
int GetUpgradeLv(int type);
void DrawLevelUpCard(int type, int lv, bool locked, int x, int y, float zoom);
void DrawRewardCardRange(int type, int grade, int detail, long long startCnt, long long endCnt, int x, int y, float zoom, bool cardFrame);
void DrawRewardCard(int type, int detail, int grade, int lv, long long count, int x, int y, bool ani, float zoom, int cardFrame, bool newItem, bool showValue, int curStar, int maxStar, bool shadow, int openFrame);
float GetEquipIconWidth(int itemType, int itemDetail, int itemGrade, float zoom);
void DrawEquipIcon(int itemType, int itemDetail, int itemGrade, int x, int y, float zoom, bool iconAni);
void DrawEquipmentEnhancementBadge(int enhancement,int x,int top,float scale=1.f);
void DrawItemValue(int itemType, int itemDetail, int itemGrade, int itemLv, int x, int y, int align, int plusLv, float zoom, float numWidth);
void DrawRouletteCard(int actionCardIdx, int str, int x, int y, float zoom, int alpha, bool ani, int owner, int lockOpenFrame);
void HitCountCheck(OBJECT* pObj);
void DrawHitCount(OBJECT* pObj, int x, int y, float zoom);
void DrawHitCombo(int count, int x, int y, float zoom);
float GetHitComboNumberWidth(int count,float zoom);
float GetHitComboCaptionWidth(float zoom);
void DrawCycle(int x, int y, int w, int h, int cycle, int full, float zoom);
void DrawTime(int x, int y, int atime, int type, int align, float zoom);
void PushButtonDraw(int betType, int x, int y, int motion, float zoom, bool autoPlayText);
void DrawHand(int, int, int, float);
void DrawHandAtTarget(int x, int y, int frame, float zoom);
void DrawMenuBackButton(int x,int top,int command);
void DrawMenuPlaque(const char* text,int x,int top,int w,int h,float size=1.f);
void DrawMenuReferencePanel(int x,int top,int w,int h,int kind=0,int fill=0x10383D,int edge=0xF1C47E);
void DrawCastleRoomLevelArt(int castle,int room,int level,int x,int top,int w,int h);
void DrawCastleRoomLevelLayers(int castle,int x,int top,int w,int h);
void DrawMenuBackdropCrop(cocos2d::Texture2D* texture,int sx,int sy,int sw,int sh,int x,int top,int w,int h);
void DrawMenuBackdropCrop(cocos2d::Texture2D* texture,int sx,int sy,int sw,int sh,int x,int top,int w,int h,bool mirror);
void DrawScroll(int x, int y, int h, int type);
void DrawEmptyBox(int, int, int, int);
void BoxInfoDraw(int boxType, int x, int y, float zoom);
void DrawBox(int boxType, int x, int y, int dirX, int motion, int solid, bool ani, bool opened, bool shadow, float zoom);
void DrawCastleBoxXY(int index, bool opened, int dirX, int x, int y, int color, float zoom);
void DrawChestAtlasFrame(int image,bool opened,int x,int top,bool mirrored,float zoom);
void DrawCastleBox(OBJECT* pObj);
void BoxDraw(OBJECT* pObj);
void DrawPixelPanel(int x,int y,int w,int h,int fill=0x102638,int edge=0x43859B);
// Shared flat pixel skin. Legacy helper name retained for existing callers.
bool DrawSd3dPanel(int x,int y,int w,int h,int style=1);

void DrawMenuRoomBackdrop(int x,int top,int w,int h,int castle=1,int room=1);

// Filled type-specific pixel cards, shared by rewards and inventory.
void DrawQuietCardFrame(int x,int top,int w,int h,int rank,bool selected=false,int itemType=-1);
void DrawIllustratedCardFrame(int x,int top,int w,int h,int rank,bool selected,int itemType,int backgroundIndex,int borderTint=-1);

// Scoped atmospheric perspective for the distant special castle only.
void SetDistantCastleHaze(bool enabled);
void SetConversationSceneTransform(float zoom,float dx,float dy);
void TransformConversationScenePoint(float& x,float& y);
void VisitConversationSceneSprite(cocos2d::Sprite* sprite);
void SetCastleAmbientEffect(int kind,float clock,const cocos2d::Vec4& protect=cocos2d::Vec4(),float restoreX=-1.f);
void SetCastleAmbientBase(const cocos2d::Vec4& first,const cocos2d::Vec4& second,const cocos2d::Vec4& protectFirst,const cocos2d::Vec4& protectSecond,const cocos2d::Vec2& kinds);

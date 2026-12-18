#include "Core.h"
#include "Data.h"
#include "Func.h"
#include "network/HttpClient.h"
#include <map>
#include <chrono>
#include "ProfilePicturePolicy.h"
#include "GameLocalization.h"

void DrawUserProfile(const std::string& picture,const std::string& nickname,int x,int top,int size,int nameX,int nameTop,int nameWidth,int nameHeight,float textZoom){
 SocialProfilePhotoDraw(picture,x,top,size);
 const std::string name=nickname.empty()?GameLocalization::render("Guest"):nickname;
 GameLocalization::RawScope raw;
 const auto display=UiNameDisplay(name,nameWidth,textZoom);
 DrawUiTextBox(display.c_str(),nameX,nameTop,nameWidth,nameHeight,0xFFFFFF,textZoom);
}

//소스가 UTF-8로 통일되면서 문자열 리터럴이 이미 UTF-8이다.
//예전에는 CP949를 UTF-8로 바꿔 Label에 넘겼지만 이제 변환할 것이 없다.
//호출부를 그대로 두려고 복사만 한다. Convert_Char_KSC5601_To_UCS2()와
//unicode_table은 이제 쓰이지 않는다.
int TextToString(char* src, int count, char* dst)
{
	int len = 0;

	while (len < count && src[len]) {
		dst[len] = src[len];
		len++;
	}

	dst[len] = '\0';

	return len;
}

void DrawPlayerCostume(
	int type,
	int weaponDetail, int weaponGrade,
	int gloveDetail, int gloveGrade,
	int helmDetail, int helmGrade,
	int armorDetail, int armorGrade,
	int pantsDetail, int pantsGrade,
	int bootsDetail, int bootsGrade,

	int x, int y, int dirX, int attackMotion, float zoom)
{
	ao[SOLDIER].x = x;
	ao[SOLDIER].y = y;

	ao[SOLDIER].type = ao[SOLDIER].cmf = type;

	if (weaponDetail == -1) {
		ao[SOLDIER].equipImg[EQUIP_WEAPON] = 0;
		ao[SOLDIER].equip[EQUIP_WEAPON].type = EMPTY;
	}
	else {
		ao[SOLDIER].equipImg[EQUIP_WEAPON] = 1 + weaponDetail;
		ao[SOLDIER].equip[EQUIP_WEAPON].detail = weaponDetail;
		ao[SOLDIER].equip[EQUIP_WEAPON].type = ITEM_SWORD + ao[SOLDIER].type;

	}
	ao[SOLDIER].equip[EQUIP_WEAPON].grade = weaponGrade;

	if (gloveDetail == -1) {
		ao[SOLDIER].equipImg[EQUIP_GLOVE] = 0;
		ao[SOLDIER].equip[EQUIP_GLOVE].type = EMPTY;
	}
	else {
		ao[SOLDIER].equipImg[EQUIP_GLOVE] = 1 + gloveDetail;
		ao[SOLDIER].equip[EQUIP_GLOVE].detail = gloveDetail;
		ao[SOLDIER].equip[EQUIP_GLOVE].type = ITEM_GUNTLET + ao[SOLDIER].type;

	}
	ao[SOLDIER].equip[EQUIP_GLOVE].grade = gloveGrade;

	if (helmDetail == -1) {
		ao[SOLDIER].equipImg[EQUIP_HELM] = 0;
		ao[SOLDIER].equip[EQUIP_HELM].type = EMPTY;
	}
	else {
		ao[SOLDIER].equipImg[EQUIP_HELM] = 1 + helmDetail;
		ao[SOLDIER].equip[EQUIP_HELM].detail = helmDetail;
		ao[SOLDIER].equip[EQUIP_HELM].type = ITEM_HELM + ao[SOLDIER].type;

	}
	ao[SOLDIER].equip[EQUIP_HELM].grade = helmGrade;

	if (armorDetail == -1) {
		ao[SOLDIER].equipImg[EQUIP_ARMOR] = 0;
		ao[SOLDIER].equip[EQUIP_ARMOR].type = EMPTY;
	}
	else {
		ao[SOLDIER].equipImg[EQUIP_ARMOR] = 1 + armorDetail;
		ao[SOLDIER].equip[EQUIP_ARMOR].detail = armorDetail;
		ao[SOLDIER].equip[EQUIP_ARMOR].type = ITEM_ARMOR + ao[SOLDIER].type;

	}
	ao[SOLDIER].equip[EQUIP_ARMOR].grade = armorGrade;

	if (pantsDetail == -1) {
		ao[SOLDIER].equipImg[EQUIP_PANTS] = 0;
		ao[SOLDIER].equip[EQUIP_PANTS].type = EMPTY;
	}
	else {
		ao[SOLDIER].equipImg[EQUIP_PANTS] = 1 + pantsDetail;
		ao[SOLDIER].equip[EQUIP_PANTS].detail = pantsDetail;
		ao[SOLDIER].equip[EQUIP_PANTS].type = ITEM_KILT + ao[SOLDIER].type;

	}
	ao[SOLDIER].equip[EQUIP_PANTS].grade = pantsGrade;

	if (bootsDetail == -1) {
		ao[SOLDIER].equipImg[EQUIP_BOOTS] = 0;
		ao[SOLDIER].equip[EQUIP_BOOTS].type = EMPTY;
	}
	else {
		ao[SOLDIER].equipImg[EQUIP_BOOTS] = 1 + bootsDetail;
		ao[SOLDIER].equip[EQUIP_BOOTS].detail = bootsDetail;
		ao[SOLDIER].equip[EQUIP_BOOTS].type = ITEM_GREAVES + ao[SOLDIER].type;

	}
	ao[SOLDIER].equip[EQUIP_BOOTS].grade = bootsGrade;

	DrawPlayer(&ao[SOLDIER], (attackMotion == 2 ? motionData[64 + (ao[SOLDIER].frame / 2 % 32)] : (attackMotion == true ? motionData[ao[SOLDIER].frame / 2 % 64] : 0)), x, y, dirX, zoom, false, false, true);
	ao[SOLDIER].frame++;
}

void StatusDraw(int x, int y, float zoom)
{
	int nearEnemy = NearEnemy(&ao[raidPlayer]);
	int xGap, yGap;

	int stageBossIdx = GetStageBossIdx();
	int stageBossType = GetStageBossType();
	int stageBossMaxHp = (robin.stage * TOTALROOM + robin.room + 1) * (100 + enemyData[stageBossType * ENEMYDATASIZE + ENEMYDATA_ADDHP]);


	xGap = -4 * _2X;
	yGap = TSIZE;

#ifdef CENTERDISPLAY

	switch (drawHandle) {
	case MD_BATTLE:
		break;
	case MD_PLAY:
	case MD_DEMO:
	//case MD_BATTLE:

		//스테이지 정보


		if (waveStatus == WAVESTATUS_READY) {
			//TEST

			//SetRectPoint(x + (float)(BATTLEPOSITION_ENEMY_X - 40 * _2X) * zoom, STATUSWIN_Y + (float)136 * _2X * zoom, (float)(80 * _2X) * zoom, (float)(80 * _2X) * zoom, TOUCH_FUNC_POPUP_STAGEREWARD);

			//if (robin.gold >= GetStageAdmissionFee()) {
			//	SetRectPoint(x + (float)(BATTLEPOSITION_ENEMY_X - 40 * _2X * STAGESTARBUTTONZOOM) * zoom, STATUSWIN_Y + (float)(56) * _2X * zoom, (float)(80 * _2X) * STAGESTARBUTTONZOOM * zoom, (float)BUYBUTTON_Y * STAGESTARBUTTONZOOM * zoom, TOUCH_FUNC_GOTOPLAY);
			//}


		}
		else if (waveStatus == WAVESTATUS_PLAY) {
			ao[ITEMBOX].y += ao[ITEMBOX].dy;
			if (ao[ITEMBOX].y >= 1024 * _2X)
				ao[ITEMBOX].y = 1024 * _2X;
		}
		else if (waveStatus == WAVESTATUS_END) {
			ao[ITEMBOX].y += ao[ITEMBOX].dy;
			if (ao[ITEMBOX].y < ao[ITEMBOX].ny)
				ao[ITEMBOX].y = ao[ITEMBOX].ny;
		}


		break;
	case MD_RAID:


		break;
	case MD_BOSSRAID:

		break;
	}

#else

#endif
}

void EnemyUserProfileDraw_Box(HOUSE* housePtr, int x, int y, float zoom)
{
	float width = 0;
	float iconZoom = zoom * 0.8f;

	//long long betCnt = housePtr->gold * GetBetHeart(ao[PLAYER].equip[EQUIP_WEAPON].detail, ao[PLAYER].equip[EQUIP_WEAPON].grade, bet);
	long long betCnt = housePtr->gold;


	DrawImage(25 * _2X, 57 * _2X, 0 * _2X, 130 * _2X, x + (float)(RAIDGOLDBARWIDTH)*zoom / 2 - (float)25 * _2X * zoom, y + (float)-0 * _2X * zoom, false, false, false, false, false, zoom, sprite[MAP_OBJ_IMG + MAPTYPE_CASTLE], MAP_OBJ_IMG + MAPTYPE_CASTLE);
	DrawImage(25 * _2X, 57 * _2X, 0 * _2X, 130 * _2X, x + (float)(RAIDGOLDBARWIDTH)*zoom / 2 - (float)25 * _2X * zoom + (float)25 * _2X * zoom, y + (float)-0 * _2X * zoom, true, false, false, false, false, zoom, sprite[MAP_OBJ_IMG + MAPTYPE_CASTLE], MAP_OBJ_IMG + MAPTYPE_CASTLE);
	DrawLabel(x, y - (float)(RAIDGOLDBARHEIGHT - 16 * _2X) * zoom, TEXT_NICKNAME + robin.enemyUserIdx, 0.6f * zoom);


	DrawFrame(x + (float)(RAIDGOLDBARWIDTH - PROFILEIMG_X * 0.85f) / 2 * zoom + (float)-1 * _2X * zoom, y - (float)(23 * _2X) * zoom, (float)(PROFILEIMG_X + 2 * _2X) * 0.85f * zoom, (float)(PROFILEIMG_Y + 2 * _2X) * 0.8f * zoom, FRAME_SHOPBALLOON);
	SocialProfileImageDraw((int)housePtr->userProfileImgIdx,
		x + (int)((RAIDGOLDBARWIDTH - PROFILEIMG_X * 0.85f) / 2 * zoom),
		y - (int)(22 * _2X * zoom), PROFILEIMG_X * 0.85f * zoom);




	width = (float)(ITEMICONSIZE + 2 * _2X) * iconZoom + GetBigNumDx(betCnt, false, NUM_FONT_NORMAL, false, true, (float)(RAIDGOLDBARWIDTH - PROFILEIMG_X) * zoom, zoom, false);

	DrawIcon(ICON_GOLD + frame % GOLDICONFRAME, x + (float)(RAIDGOLDBARWIDTH / 2 * zoom - width / 2), y - (float)(10 * _2X) * zoom, iconZoom, COLOR_BROWN, false, false, true);
#ifdef NUMTTF
	DrawBigNumTTF(betCnt, x + (float)(RAIDGOLDBARWIDTH / 2 * zoom - width / 2) + (float)(ITEMICONSIZE + 2 * _2X) * iconZoom, y - (float)(10 * _2X + 1 * _2X) * zoom, NUM_FONT_NORMAL, LEFT, false, false, (float)(RAIDGOLDBARWIDTH - PROFILEIMG_X) * zoom, true, zoom, false);
#else
	DrawBigNum(betCnt, x + (float)(RAIDGOLDBARWIDTH / 2 * zoom - width / 2) + (float)(ITEMICONSIZE + 2 * _2X) * iconZoom, y - (float)(10 * _2X + 1 * _2X) * zoom, NUM_FONT_NORMAL, LEFT, false, false, (float)(RAIDGOLDBARWIDTH - PROFILEIMG_X) * zoom, true, zoom, false);
#endif

}

void EnemyUserProfileDraw(HOUSE* housePtr, int x, int y, float zoom)
{
	float width = 0;
	float iconZoom = zoom * 1.2f;
	float profileZoom = zoom * 1.5f;
	long long betCnt = housePtr->gold;

	width = (float)PROFILEIMG_X * profileZoom + (float)(ITEMICONSIZE + 2 * _2X) * iconZoom + GetBigNumDx(betCnt, false, NUM_FONT_NORMAL, false, true, (float)(RAIDGOLDBARWIDTH - PROFILEIMG_X) * zoom, zoom * 1.5f, false);

	DrawLabel(x - width / 2 + (float)(PROFILEIMG_X + 4 * _2X) * profileZoom, y, TEXT_NICKNAME + robin.enemyUserIdx, zoom);


	DrawFrame(x - width / 2, y - (float)(1 * _2X) * zoom, (float)(PROFILEIMG_X + 2 * _2X) * profileZoom, (float)(PROFILEIMG_Y + 2 * _2X) * profileZoom, FRAME_SHOPBALLOON);
	SocialProfileImageDraw((int)housePtr->userProfileImgIdx,
		(int)(x - width / 2 + _2X * zoom),
		(int)(y - 2 * _2X * zoom), PROFILEIMG_X * profileZoom);

	
	DrawIcon(ICON_GOLD + frame % GOLDICONFRAME, x - width / 2 + (float)(PROFILEIMG_X + 4 * _2X) * profileZoom, y - (float)(32 * _2X) * zoom, iconZoom, COLOR_BROWN, false, false, true);
#ifdef NUMTTF
	DrawBigNumTTF(betCnt, x + (float)(RAIDGOLDBARWIDTH / 2 * zoom - width / 2) + (float)(ITEMICONSIZE + 2 * _2X) * iconZoom, y - (float)(10 * _2X + 1 * _2X) * zoom, NUM_FONT_NORMAL, LEFT, false, false, (float)(RAIDGOLDBARWIDTH - PROFILEIMG_X) * zoom, true, zoom, false);
#else
	DrawBigNum(betCnt, x - width / 2 + (float)(PROFILEIMG_X + 4 * _2X) * profileZoom + (float)(ITEMICONSIZE + 2 * _2X) * iconZoom, y - (float)(32 * _2X) * zoom, NUM_FONT_NORMAL, LEFT, false, false, width, true, zoom * 1.5f, false);
#endif

}

void SocialProfileImageDraw(int profileIdx, int x, int y, float size)
{
	if(!sprite[PROFILE_IMG])LoadImg(PROFILE_IMG);
	//profile.png: 1024x1024, 256x256 프로필 4열 x 4행.
	profileIdx %= 16;
	if (profileIdx < 0)
		profileIdx += 16;
	const int srcX = (profileIdx % 4) * 256;
	const int srcY = (profileIdx / 4) * 256;
	DrawImage(256, 256, srcX, srcY, x, y,
		false, false, false, false, false, size / 256.0f,
		sprite[PROFILE_IMG], PROFILE_IMG);
}

void EffectDrawOnlyBg(int yPos, float zoom)
{
	int i, j, y;
	const unsigned char* bgPtr;
	const unsigned short* bgPtrShort;
	signed short* bbPtr = bubbleXY;
	OBJECT* pPlayer;

#ifndef BGEFFECTDRAW
	return;
#endif

	//수중 거품
	for (i = 0; i < 6; i++, bbPtr += 2) {
		if (*bbPtr || *(bbPtr + 1)) {
			if (drawHandle == MD_PLAY) {
				DrawArray(IMG_BUBBLE_SWAMP0 + (mapData[7] == MAPTYPE_SWAMP ? 0 : 2), (float)(xOffset + *bbPtr - rx - 7 * _2X + Random(4)) * zoom, yPos + (float)((rh - 4) * TSIZE + *(bbPtr + 1) - ry - 7 * _2X + Random(4) * _2X) * zoom, zoom);
				DrawArray(IMG_BUBBLE_SWAMP1 + (mapData[7] == MAPTYPE_SWAMP ? 0 : 2), (float)(xOffset + *bbPtr - rx - 3 * _2X + Random(4)) * zoom, yPos + (float)((rh - 4) * TSIZE + *(bbPtr + 1) - ry - 3 * _2X + Random(4) * _2X) * zoom, zoom);
			}
			else {
				DrawArray(IMG_BUBBLE_SWAMP0 + (mapData[7] == MAPTYPE_SWAMP ? 0 : 2), (float)(xOffset + *bbPtr - rx - 7 * _2X) * zoom, yPos + (float)((rh - 4) * TSIZE + *(bbPtr + 1) - ry - 7 * _2X) * zoom, zoom);
				DrawArray(IMG_BUBBLE_SWAMP1 + (mapData[7] == MAPTYPE_SWAMP ? 0 : 2), (float)(xOffset + *bbPtr - rx - 3 * _2X) * zoom, yPos + (float)((rh - 4) * TSIZE + *(bbPtr + 1) - ry - 3 * _2X) * zoom, zoom);
			}
		}
	}

	//수면효과
	for (i = 0; i < mapData[4]; i++) {
		if (mapRect[i * 5 + 4] == 254) {
			SetAlpha(24);

			for (j = 0; j < mapRect[i * 5 + 2]; j += 3)
				//water.bmp
				DrawImage(Min((mapRect[i * 5 + 2] - j) * 16, 48) * _2X, 12 * _2X, 0 * _2X, 16 * _2X + ((robin.playtime / 2 + j) % 3) * 28 * _2X, (float)(xOffset + ((mapRect[i * 5] + j) << 4) * _2X - rx) * zoom, yPos + (float)((rh - 4) * TSIZE + (mapRect[i * 5 + 1] << 4) * _2X - ry - 12 * _2X) * zoom, false, false, false, false, false, zoom, sprite[WATER_IMG], WATER_IMG);

			//웨이브
			for (j = 0; j < realPlayerCnt; j++) {
				pPlayer = &ao[PLAYER + j];

				if (pPlayer->x >= (mapRect[i * 5] << 4) * _2X && pPlayer->x <= ((mapRect[i * 5] + mapRect[i * 5 + 2]) << 4) * _2X && pPlayer->y >= (mapRect[i * 5 + 1] << 4) * _2X - 12 * _2X && pPlayer->y <= (mapRect[i * 5 + 1] << 4) * _2X + 12 * _2X) {
					bgPtrShort = &atlanticeImg[swampSplash[(robin.playtime % 6) * 4] * 4];
					DrawImage(*(bgPtrShort + 2), *(bgPtrShort + 3), *bgPtrShort, *(bgPtrShort + 1), (float)(xOffset + pPlayer->x + swampSplash[(robin.playtime % 6) * 4 + 1 + pPlayer->dirF] - rx) * zoom, yPos + (float)((rh - 4) * TSIZE + (mapRect[i * 5 + 1] << 4) * _2X - 6 * _2X + swampSplash[(robin.playtime % 6) * 4 + 3] - ry) * zoom, false, false, false, false, false, zoom, sprite[WATER_IMG], WATER_IMG);
				}
			}

			SetAlpha(32);
		}
	}

	pPlayer = &ao[raidPlayer];

	//입수효과
	if (splash.frame && splashType != 0) {
		if (splashType == 1) {
			//아래쪽
			bgPtrShort = &atlanticeImg[swampSplash[(splash.frame - 1) * 4] * 4];
			DrawImage(*(bgPtrShort + 2), *(bgPtrShort + 3), *bgPtrShort, *(bgPtrShort + 1), (float)(xOffset + splash.x + swampSplash[(splash.frame - 1) * 4 + 1 + pPlayer->dirF] - rx) * zoom, yPos + (float)((rh - 4) * TSIZE + splash.y + swampSplash[(splash.frame - 1) * 4 + 3] - ry + 4 * _2X) * zoom, false, false, false, false, false, zoom, sprite[WATER_IMG], WATER_IMG);

			bgPtrShort = &atlanticeImg[swampSplash[(splash.frame + 5) * 4] * 4];
			DrawImage(*(bgPtrShort + 2), *(bgPtrShort + 3), *bgPtrShort, *(bgPtrShort + 1), (float)(xOffset + splash.x + swampSplash[(splash.frame + 5) * 4 + 1 + splash.dir] - rx) * zoom, yPos + (float)((rh - 4) * TSIZE + splash.y + swampSplash[(splash.frame + 5) * 4 + 3] - ry) * zoom, false, false, false, false, false, 1.0f, sprite[WATER_IMG], WATER_IMG);
		}
		else
			DrawBgEffect(BG4_SIDE2 + 1 - splash.frame, (float)(xOffset + splash.x - rx) * zoom, yPos + (float)((rh - 4) * TSIZE + splash.y - ry) * zoom, splash.dir, zoom);
	}

	//수중 사각형
	switch (mapData[7]) {
	case MAPTYPE_SWAMP:
	case MAPTYPE_ATLANTICE:
	case MAPTYPE_FROST:
	case MAPTYPE_CASTLE:
		SetAlpha(16);

		for (i = 0; i < mapData[4]; i++) {
			bgPtr = &mapRect[i * 5];

			if (*(bgPtr + 4) < 254) {
				MemRect((float)(xOffset + (*bgPtr << 3) * _2X - rx) * zoom, yPos + (float)((rh - 4) * TSIZE - (*(bgPtr + 1) << 3) * _2X - ry) * zoom, (float)(*(bgPtr + 2) << 3) * _2X * zoom, (float)(*(bgPtr + 3) << 3) * _2X * zoom, 0x392439);

				if (mapData[7] != MAPTYPE_SWAMP/* && option.effect*/) {
					for (j = 0; j < *(bgPtr + 3); j += 2)
						Waterize((float)(xOffset + (*bgPtr << 3) * _2X - rx) * zoom, yPos + (float)((rh - 4) * TSIZE - ((*(bgPtr + 1) + j) << 3) * _2X - ry) * zoom, (float)(*(bgPtr + 2) << 3) * _2X * zoom, (float)Min(16, (*(bgPtr + 3) - j) << 3) * _2X * zoom);
				}
			}
		}

		SetAlpha(32);
		break;
	case MAPTYPE_SEWAGE:
		//하수구 폭포
		for (i = 0; i < mapData[4]; i++) {
			bgPtr = &mapRect[i * 5];
			y = (rh - 4) * TSIZE - (*(bgPtr + 1) << 4) * _2X - ry;
			j = (*bgPtr << 4) * _2X - rx - *(bgPtr + 2) * _2X / 2;

			//if (PxlUp(pPlayer) - ry > y + *(bgPtr + 3) && PxlLeft(pPlayer) - rx < j + *(bgPtr + 2) && PxlRight(pPlayer) - rx > j)

			SetAlpha(16);
			MemRect((float)(xOffset + j) * zoom, yPos + (float)(y + *(bgPtr + 3) * _2X) * zoom, (float)*(bgPtr + 2) * _2X * zoom, 1000, 0x1C6DCC);
			SetAlpha(32);

			DrawBgEffect((*(bgPtr + 2) == 10 ? 5 : 0) + BG5_WATERFALL0 + (robin.playtime % 5), (float)(xOffset + (*bgPtr << 4) * _2X - rx) * zoom, yPos + (float)y * zoom, 0, zoom);

			do {
				DrawBgEffect((*(bgPtr + 2) == 10 ? 5 : 0) + BG5_WATER0 + (robin.playtime % 5), (float)(xOffset + (*bgPtr << 4) * _2X - rx) * zoom, yPos + (float)y * zoom, 0, zoom);
				y -= sewageFallHeight[(*(bgPtr + 2) == 10 ? 5 : 0) + (robin.playtime % 5)];
			} while (y > 0);
#ifdef CLIPPING
			if (clipY2 > 0) {
#endif
				y = (rh - 4) * TSIZE - (*(bgPtr + 1) << 4) * _2X - ry;
				j = (*bgPtr << 4) * _2X - rx - *(bgPtr + 2) * _2X / 2;


				SetAlpha(8);
				MemRect((float)(xOffset + j) * zoom, yPos + (float)(y + *(bgPtr + 3) * _2X) * zoom, (float)(*(bgPtr + 2) * _2X) * zoom, 1000, 0x1C6DCC);

				do {
					DrawBgEffect((*(bgPtr + 2) == 10 ? 5 : 0) + BG5_WATER0 + (robin.playtime % 5), (float)(xOffset + (*bgPtr << 4) * _2X - rx) * zoom, yPos + (float)y * zoom, 0, zoom);
					y -= (float)(sewageFallHeight[(*(bgPtr + 2) == 10 ? 5 : 0) + (robin.playtime % 5)]) * zoom;
				} while (y > 0);

				//UnSectionClip(false);
				SetAlpha(24);

				if (pPlayer->active)
					DrawBgEffect(2000 + BG_WATERFALL_SPLASH0 + (*(bgPtr + 2) == 10 ? 3 : 0) + robin.playtime % 3, (float)(xOffset + (*bgPtr << 4) * _2X - rx) * zoom, yPos + (float)(pPlayer->y - OBJIMGGAP - ry) * zoom, 0, zoom);
#ifdef CLIPPING
			}
#endif

			SetAlpha(32);
		}
		break;
	case MAPTYPE_DARKNESS:
		//어둠의 정령 진흙
		for (i = 0; i < mapData[5]; i++) {
			signed short* mbObj = &mapBackObj[i * 3];

			if (*mbObj == IMG_BG14_1) {
				bgPtrShort = &backObjImg[Abs(*mbObj) * 4];
				y = (rh - 4) * TSIZE - ry - (*(mbObj + 2) + 16 * _2X);

				SetAlpha(24);
				MemRect((float)(xOffset - rx + *(mbObj + 1) + 2 * _2X) * zoom, yPos + (float)y * zoom, (float)22 * _2X * zoom, 1000, 0x826C44);
				SetAlpha(32);

				DrawBgEffect(BG14_WATERFALL0 + (robin.playtime % 5), (float)(xOffset - rx + *(mbObj + 1) + 13 * _2X) * zoom, yPos + (float)y * zoom, 0, zoom);

				do {
					DrawBgEffect(BG14_WATER0 + (robin.playtime % 5), (float)(xOffset - rx + *(mbObj + 1) + 13 * _2X) * zoom, yPos + (float)y * zoom, 0, zoom);
					y -= sewageFallHeight[robin.playtime % 5];
				} while (y > 0);

#ifdef CLIPPING
				if (clipY2 > 0) {
#endif
					y = (rh - 4) * TSIZE - ry - (*(mbObj + 2) + 16 * _2X);

					SetAlpha(8);
					MemRect((float)(xOffset - rx + *(mbObj + 1) + 2 * _2X) * zoom, yPos + (float)y * zoom, (float)22 * _2X * zoom, 1000, 0x826C44);

					DrawBgEffect(BG14_WATERFALL0 + (robin.playtime % 5), (float)(xOffset - rx + *(mbObj + 1) + 13 * _2X) * zoom, yPos + (float)y * zoom, 0, zoom);

					do {
						DrawBgEffect(BG14_WATER0 + (robin.playtime % 5), (float)(xOffset - rx + *(mbObj + 1) + 13 * _2X) * zoom, yPos + (float)y * zoom, 0, zoom);
						y -= sewageFallHeight[robin.playtime % 5];
					} while (y > 0);

					SetAlpha(24);

					if (pPlayer->active)
						DrawBgEffect(2000 + BG_WATERFALL_SPLASH0 + robin.playtime % 3, (float)(xOffset - rx + *(mbObj + 1) + 13 * _2X) * zoom, yPos + (float)((rh - 4) * TSIZE + pPlayer->y - OBJIMGGAP - ry) * zoom, 0, zoom);
#ifdef CLIPPING
				}
#endif
				SetAlpha(32);
			}
		}
		break;
	}

	//물
	for (i = 0; i < mapData[4]; i++) {
		if (mapRect[i * 5 + 4] == EMPTY) {
			//수면
			if (mapData[7] == MAPTYPE_SWAMP) {
				//톨레아습지
				for (j = 0; j < mapRect[i * 5 + 2]; j++) {
					bgPtrShort = &swampImg[(((robin.playtime / 2 + j) % 3) + 5) * 4];
					DrawImage(*(bgPtrShort + 2), *(bgPtrShort + 3), *bgPtrShort, *(bgPtrShort + 1), (float)(xOffset + ((mapRect[i * 5] + j) << 4) * _2X - rx) * zoom, yPos + (float)((rh - 4) * TSIZE - (16 + (mapRect[i * 5 + 1] << 4) * _2X + ((robin.playtime / 2 % 3) % 2)) - ry) * zoom, false, false, false, false, false, zoom, sprite[MAP_OBJ_IMG], MAP_OBJ_IMG);
				}
			}
			else {
				//아틀란티스
				SetAlpha(24);
				//수면
				for (j = 0; j < mapRect[i * 5 + 2]; j += 3)
					//water.bmp
					DrawImage(Min((mapRect[i * 5 + 2] - j) * 16, 48) * _2X, 12 * _2X, 0, 16 * _2X + ((robin.playtime / 2 + j) % 3) * 28 * _2X, (float)(xOffset + ((mapRect[i * 5] + j) << 4) * _2X - rx) * zoom, yPos + (float)((rh - 4) * TSIZE - (16 * _2X + (mapRect[i * 5 + 1] << 4) * _2X) - ry) * zoom, false, false, false, false, false, zoom, sprite[WATER_IMG], WATER_IMG);

				SetAlpha(32);
			}

			//웨이브
			if (pPlayer->x >= (mapRect[i * 5] << 4) * _2X && pPlayer->x <= ((mapRect[i * 5] + mapRect[i * 5 + 2]) << 4) * _2X && pPlayer->y >= (mapRect[i * 5 + 1] << 4) * _2X + 16 * _2X && pPlayer->y <= (mapRect[i * 5 + 1] << 4) * _2X + 40 * _2X) {
				int imgFile;

				if (mapData[7] == MAPTYPE_SWAMP) {
					//톨레아습지
					SetAlpha(16);
					bgPtrShort = &swampImg[swampSplash[(robin.playtime % 6) * 4] * 4];
					imgFile = MAP_OBJ_IMG;
				}
				else {
					//아틀란티스
					SetAlpha(24);
					bgPtrShort = &atlanticeImg[swampSplash[(robin.playtime % 6) * 4] * 4];
					imgFile = WATER_IMG;
				}

				DrawImage(*(bgPtrShort + 2), *(bgPtrShort + 3), *bgPtrShort, *(bgPtrShort + 1), (float)(xOffset + pPlayer->x + swampSplash[(robin.playtime % 6) * 4 + 1 + pPlayer->dirF] - rx) * zoom, yPos + (float)((rh - 4) * TSIZE - ((mapRect[i * 5 + 1] << 4) * _2X + 22 * _2X + swampSplash[(robin.playtime % 6) * 4 + 3]) - ry) * zoom, false, false, false, false, false, zoom, sprite[imgFile], imgFile);
				SetAlpha(32);
			}
		}
	}

	//입수효과
	if (splash.frame && splashType == 0) {
		int imgFile;

		if (mapData[7] == MAPTYPE_SWAMP) {
			SetAlpha(16);
			bgPtrShort = &swampImg[swampSplash[(splash.frame - 1) * 4] * 4];
			imgFile = MAP_OBJ_IMG;
		}
		else {
			bgPtrShort = &atlanticeImg[swampSplash[(splash.frame - 1) * 4] * 4];
			imgFile = WATER_IMG;
		}

		DrawImage(*(bgPtrShort + 2), *(bgPtrShort + 3), *bgPtrShort, *(bgPtrShort + 1), (float)(xOffset + splash.x + swampSplash[(splash.frame - 1) * 4 + 1 + pPlayer->dirF] - rx) * zoom, yPos + (float)((rh - 4) * TSIZE + splash.y + swampSplash[(splash.frame - 1) * 4 + 3] - ry + 4) * zoom, false, false, false, false, false, zoom, sprite[imgFile], imgFile);

		if (mapData[7] == MAPTYPE_SWAMP)
			bgPtrShort = &swampImg[swampSplash[(splash.frame + 5) * 4] * 4];
		else
			bgPtrShort = &atlanticeImg[swampSplash[(splash.frame + 5) * 4] * 4];

		DrawImage(*(bgPtrShort + 2), *(bgPtrShort + 3), *bgPtrShort, *(bgPtrShort + 1), (float)(xOffset + splash.x + swampSplash[(splash.frame + 5) * 4 + 1 + splash.dir] - rx) * zoom, yPos + (float)((rh - 4) * TSIZE + splash.y + swampSplash[(splash.frame + 5) * 4 + 3] - ry) * zoom, false, false, false, false, false, zoom, sprite[imgFile], imgFile);

		SetAlpha(32);
	}

	//if (option.effect) {
	switch (mapData[7]) {
	case MAPTYPE_PLAIN:
		//아델라인 평원 나비
		for (i = 0; i < MAXBGOBJECT; i++) {
			if (bgObj[i].active)
				DrawBgEffect(BG7_BUTTERFLY0 + (robin.playtime / 2 + i) % 3, (float)(xOffset + bgObj[i].x - rx) * zoom, yPos + (float)((rh - 4) * TSIZE - bgObj[i].y - ry) * zoom, bgObj[i].etc, zoom);
			else
				break;
		}
	case MAPTYPE_TOLEM:
	case MAPTYPE_VALLEY:
	case MAPTYPE_ELF:
	case MAPTYPE_LIGHT:
	case MAPTYPE_CASTLE:
		//햇살
		j = (robin.playtime + (drawHandle == MD_PLAY ? Random(3) : 0)) % 24;

		grayScale = 0;

		//GammaImage(0, 5, gScreenBuffer);

		SetAlpha(24 + areaFrame);
		DrawBgEffect(1000 + sunShineMotion[j], (float)DX * zoom, yPos + (float)((rh - 4) * TSIZE) * zoom, 0, zoom);

		if (sunShineMotion[24 + j] >= 0)
			DrawBgEffect(1000 + sunShineMotion[24 + j], (float)(DX - 192 * _2X) * zoom, yPos + (float)((rh - 4) * TSIZE - 176 * _2X) * zoom, 0, zoom);

		SetAlpha(32);
		break;
	case MAPTYPE_SWAMP:

		//안개
		for (i = 0; i < MAXBGOBJECT; i++) {
			if (bgObj[i].active)
				DrawBgEffect(BG2_MIST0 + bgObj[i].etc, (float)(bgObj[i].x - rx) * zoom, yPos + (float)((rh - 4) * TSIZE - bgObj[i].y - ry) * zoom, 0, zoom);
			else
				break;
		}
		break;
	}
	//}
}

void EffectDraw(int yPos, float zoom)
{
	int i, j, y;
	OBJECT* pPlayer;

	pPlayer = &ao[raidPlayer];

	EffectDrawOnlyBg(yPos, zoom);

	//산소 처리
	if (pPlayer->O2 != OXYGEN && isDemo == false && pPlayer->dead == false) {
		MemRect((float)(xOffset + pPlayer->x - rx - 12 * _2X) * zoom, (float)(pPlayer->y - ry - OBJIMGGAP - 32 * _2X) * zoom, (float)24 * _2X * zoom, (float)2 * _2X * zoom, 0xCC0000);
		MemRect((float)(xOffset + pPlayer->x - rx - 12 * _2X) * zoom, (float)(pPlayer->y - ry - OBJIMGGAP - 32 * _2X) * zoom, (float)pPlayer->O2 * 24 * _2X / OXYGEN * zoom, (float)2 * _2X * zoom, 0x00FF00);
	}

	i = TOTALHITMARK;

	do {
		i--;

		if (hitMark[i].frame > 0 && hitMark[i].etc == HITMARK_LARGE) {
			//if (option.effect)
			GammaImage(48 - hitMark[i].frame * 2, 0, zoom);
			//GammaImage(16 + hitMark[i].frame * 4, 0);
			break;
		}
	} while (i > 0);

#ifdef HITMARKSHOW
	//if (option.effect)
	for (i = 0; i < TOTALHITMARK; i++) {
		if (hitMark[i].frame > 0) {
			if (hitMark[i].x != 0 || hitMark[i].y != 0) {

				DrawEffect(1000 - 1 + hitMarkData[hitMark[i].type * 3 + (hitMark[i].etc == 0 ? 0 : 1)] + hitMark[i].frame, (float)(xOffset + hitMark[i].x - rx), (float)(STATUSWIN_Y + (rh - 4) * TSIZE - hitMark[i].y - ry + OBJIMGGAP), hitMark[i].dir, false, hitMark[i].zoom);

				if (hitMark[i].etc == HITMARK_LARGE && hitMark[i].frame < 4)
					//if (option.effect)
					DrawEffect(HIT_LARGE1 - 1 + hitMark[i].frame, (float)(xOffset + hitMark[i].x - rx), (float)(STATUSWIN_Y + (rh - 4) * TSIZE - hitMark[i].y - ry + OBJIMGGAP + 8 * _2X), hitMark[i].dir, false, hitMark[i].zoom);
			}
		}
	}
#endif

	if (pPlayer->inTile == SWAMP) {
		//늪지일때
		if (pPlayer->debuf[BLIND] && pPlayer->debuf[BLIND] >= 8)
			GammaImage(0, 7, zoom);
		else //if (option.effect)
			GammaImage(0, 1, zoom);
	}
	else if (pPlayer->debuf[BLIND])
		//실명일때
		GammaImage(0, 7, zoom);

	//if (option.effect) {
	if (effect.edge) {
		if (effect.edge > 0)
			GammaImage(effect.edge, 2, zoom);
		else
			GammaImage(-effect.edge, 3, zoom);

		effect.edge /= 2;
	}
	//}

	UnSectionClip(false);

	/*
	//대미지 숫자
	for (i = 0; i < TOTALHITMARK; i++) {
		if (dmgInfo[i].type > 0) {
			int tMag = 0;

			if (dmgInfo[i].color)
				SetColor(dmgInfo[i].color);

			if (dmgInfo[i].pos < BULLET)
				SetBlend(12, 0xFF0000);

			j = dmgInfoData[DMGNUMFRAME + dmgInfo[i].frame];

			if (dmgInfo[i].type == 2) {
				if (dmgInfo[i].frame < 5) {
					tMag++;
					SetAlpha(32 - dmgInfo[i].frame * 4);
					MemRect(0, -ry + dmgInfo[i].y + (float)20 * _2X * dmgInfo[i].zoom, DX, 2 * _2X, 0xFFFFFF);
					m_lgrpAlpha -= 3;
					MemRect(0, -ry + dmgInfo[i].y + (float)19 * _2X * dmgInfo[i].zoom, DX, 1 * _2X, 0xFFFFFF);
					MemRect(0, -ry + dmgInfo[i].y + (float)22 * _2X * dmgInfo[i].zoom, DX, 1 * _2X, 0xFFFFFF);
					m_lgrpAlpha -= 3;
					MemRect(0, -ry + dmgInfo[i].y + (float)18 * _2X * dmgInfo[i].zoom, DX, 1 * _2X, 0xFFFFFF);
					MemRect(0, -ry + dmgInfo[i].y + (float)23 * _2X * dmgInfo[i].zoom, DX, 1 * _2X, 0xFFFFFF);
					m_lgrpAlpha -= 3;
					MemRect(0, -ry + dmgInfo[i].y + (float)17 * _2X * dmgInfo[i].zoom, DX, 1 * _2X, 0xFFFFFF);
					MemRect(0, -ry + dmgInfo[i].y + (float)24 * _2X * dmgInfo[i].zoom, DX, 1 * _2X, 0xFFFFFF);
					m_lgrpAlpha -= 3;
					MemRect(0, -ry + dmgInfo[i].y + (float)16 * _2X * dmgInfo[i].zoom, DX, 1 * _2X, 0xFFFFFF);
					MemRect(0, -ry + dmgInfo[i].y + (float)25 * _2X * dmgInfo[i].zoom, DX, 1 * _2X, 0xFFFFFF);
					m_lgrpAlpha -= 3;
					MemRect(0, -ry + dmgInfo[i].y + (float)15 * _2X * dmgInfo[i].zoom, DX, 1 * _2X, 0xFFFFFF);
					MemRect(0, -ry + dmgInfo[i].y + (float)26 * _2X * dmgInfo[i].zoom, DX, 1 * _2X, 0xFFFFFF);
					m_lgrpAlpha = 0;
					//SetAlpha(32);
				}
				else
					j = NUM_FONT_NORMAL;
			}

			if (dmgInfo[i].frame < 2)
				tMag++;

			//SetAlpha(dmgInfoData[DMGNUMFRAME * 2 + dmgInfo[i].frame]);

			if (dmgInfo[i].owner >= ENEMY)
				SetColor(0xFF0000);

			if (dmgInfo[i].owner < ENEMY) {
				dmgIndex = 0;
			}

			//SetAlpha(32);
			DrawImageNum(dmgInfo[i].dmg, -rx + dmgInfo[i].x, -ry + dmgInfo[i].y, j, CENTER, 0, MINUS, true, dmgInfo[i].zoom, false);

			SetColor(false);

			SetAlpha(32);
			UnSetBlend();
		}
	}
	*/

	y = STATUSWIN_Y + ROULETTECARDSIZE_Y + TSIZE;

	int gap;
	//전투메세지 텍스트
	for (i = 0; i < TOTALHITMARK; i++) {
		if (imgText[i].type) {
			if (imgText[i].frame < FPS * MOTIONDIV) {
				SetAlpha(32);
				j = Random(7) * _2X - 3 * _2X;
				y = Random(5) * _2X - 2 * _2X;
			}
			else {
				SetAlpha(32 - (imgText[i].frame - FPS * MOTIONDIV));
				imgText[i].zoom -= 0.5f / MOTIONDIV;

				if (imgText[i].zoom < 0)
					memset(&imgText[i], 0, sizeof(imgText[i]));

				j = 0;
				y = 0;

			}

			gap = 0;

			switch (imgText[i].type) {
			case EFFECT_TEXT_MISS:
				//ef.bmp
				//if (option.effect) {
				if (imgText[i].dmg < BULLET)
					DrawImage(33 * _2X, 12 * _2X, 164 * _2X, 223 * _2X, (float)(xOffset + imgText[i].x - (float)33 * _2X * imgText[i].zoom / 2 + j) * zoom, (float)(imgText[i].y + (float)12 * _2X * imgText[i].zoom / 2 + y) * zoom, false, false, false, false, false, imgText[i].zoom * zoom, sprite[EFFECT_IMG], EFFECT_IMG);
				else
					DrawImage(33 * _2X, 12 * _2X, 197 * _2X, 223 * _2X, (float)(xOffset + imgText[i].x - (float)33 * _2X * imgText[i].zoom / 2 + j) * zoom, (float)(imgText[i].y + (float)12 * _2X * imgText[i].zoom / 2 + y) * zoom, false, false, false, false, false, imgText[i].zoom * zoom, sprite[EFFECT_IMG], EFFECT_IMG);
				//}
				break;
			case EFFECT_TEXT_EVASION:
				//ef.bmp
				//if (option.effect)
				DrawImage(31 * _2X, 11 * _2X, 184 * _2X, 179 * _2X, (float)(xOffset + imgText[i].x - (float)(31 * _2X) * imgText[i].zoom / 2 + j) * zoom, (float)(imgText[i].y + (float)11 * _2X * imgText[i].zoom / 2 - y) * zoom, false, false, false, false, false, imgText[i].zoom * zoom, sprite[EFFECT_IMG], EFFECT_IMG);
				break;
			case EFFECT_TEXT_REGIST:
				//ef.bmp
				//if (option.effect)
				DrawImage(46 * _2X, 12 * _2X, 67 * _2X, 56 * _2X, (float)(xOffset + imgText[i].x - (float)(46 * _2X) * imgText[i].zoom / 2 + j) * zoom, (float)(imgText[i].y + (float)12 * _2X * imgText[i].zoom / 2 + y) * zoom, false, false, false, false, false, imgText[i].zoom * zoom, sprite[EFFECT_IMG], EFFECT_IMG);
				break;
			case EFFECT_TEXT_CRITICAL:
				if (imgText[i].dmg >= ENEMY) {
					SetBlend(8, 0x000000);
					//if (option.effect)
					DrawEffect(Min(3, imgText[i].frame) + EFFECT_CRITICAL_TEXT0, (float)(xOffset + imgText[i].x + j + gap) * zoom, (float)(imgText[i].y + (float)0 * _2X * imgText[i].zoom / 2 + y) * zoom, 0, false, imgText[i].zoom * zoom);
					UnSetBlend();
					break;
				}
			case EFFECT_TEXT_PIERCE:
			case EFFECT_TEXT_EXTRA:
			case EFFECT_TEXT_GUARD:
				//if (option.effect)
				DrawEffect(Min(3, imgText[i].frame) + EFFECT_CRITICAL_TEXT0 + (imgText[i].type - EFFECT_TEXT_CRITICAL) * 4, (float)(xOffset + imgText[i].x + gap) * zoom, (float)(imgText[i].y + (float)12 * _2X * imgText[i].zoom / 2 + y) * zoom, 0, false, imgText[i].zoom * zoom);
				break;
			}

			SetAlpha(32);
		}
	}

	//경험치 텍스트
	for (i = 0; i < TOTALHITMARK; i++) {
		if (imgText[i].type == EFFECT_TEXT_EXP) {
			SetBlend(12, 0xFFFFF00);
			//if (option.effect)
			DrawImageNum(imgText[i].dmg, (float)(xOffset + imgText[i].x - rx - 6 * _2X) * zoom, (float)(STATUSWIN_Y + (rh - 4) * TSIZE + imgText[i].y - ry) * zoom, NUM_FONT_NORMAL, RIGHT, 0, 0, true, zoom, false);
			UnSetBlend();

			if (imgText[i].frame > 4)
				SetAlpha(24 - (imgText[i].frame - 4) * 1);
			else
				SetAlpha(24);

			//ef.bmp
			//if (option.effect)
			DrawImage(31 * _2X, 11 * _2X, 184 * _2X, 179 * _2X, (float)(xOffset + imgText[i].x - rx - 4 * _2X) * zoom, (float)(STATUSWIN_Y + (rh - 4) * TSIZE + imgText[i].y - ry) * zoom, false, false, false, false, false, zoom, sprite[EFFECT_IMG], EFFECT_IMG);
			SetAlpha(32);
		}
	}

	//레벨업 텍스트
	for (j = 0; j < realPlayerCnt; j++) {
		pPlayer = &ao[PLAYER + j];
		if (pPlayer->levelUpFrame) {
			//if (option.effect)
			DrawEffect(EFFECT_LEVELUP_TEXT0 - 1 + (pPlayer->levelUpFrame < 11 ? pPlayer->levelUpFrame : Max(11, pPlayer->levelUpFrame - 5)), (float)(xOffset + pPlayer->x - rx) * zoom, (float)(STATUSWIN_Y + (rh - 4) * TSIZE - PxlUp(pPlayer) - ry + OBJIMGGAP + 20 * _2X) * zoom, 0, false, pPlayer->zoom * zoom);
		}
	}

	if (zoomFrame) {
		zoomFrame--;
		warpFrame += 2;

		ZoomImage((float)(xOffset + pPlayer->x - rx) * zoom, (float)(pPlayer->y - ry) * zoom, (float)(256 + zoomData[zoomFrame]) * zoom);
		GammaImage(warpFrame, 0, zoom);

		if (zoomFrame == 0) {
			if (drawHandle == MD_BATTLE)
				keyHandle = MK_BATTLE;
			else if (drawHandle == MD_RAID)
				keyHandle = MK_RAID;
			else if (drawHandle == MD_BOSSRAID)
				keyHandle = MK_BOSSRAID;
			else
				keyHandle = MK_PLAY;
			nameFrame = INFOFRAME;
			warpFrame = 0;
		}
	}

	if (fadeFrame) {
		//어두워짐
		if (fadeFrame > 0)
			SetAlpha((fadeFrame - 1));
		//밝아짐
		else if (fadeFrame < 0)
			SetAlpha(32 - (-fadeFrame + 1));

		MemRect(0, DY, DX, DY, fadeColor);

		SetAlpha(32);
	}

	if (heartFrame) {
		heartFrame--;
	}

	//보스전에서의 화면 특수 효과
}

void DrawTouchPoint(void)
{
	SetAlpha(20);
	DrawEffect(MAGNET_ACTIVE0 + touchFrame / MOTIONDIV % 5, touchX, touchY - 16 * _2X, RIGHT, false, 1.0f);

	SetAlpha(32);

	touchFrame--;
}


long long GetCurrentTimeMs()
{
	using namespace std::chrono;

	return duration_cast<milliseconds>(
		system_clock::now().time_since_epoch()
	).count();
}

namespace ProfilePhotos {
struct Entry {cocos2d::Texture2D* texture=nullptr;std::string key;double used=0,retry=0;bool pending=false;};
static std::map<std::string,Entry> cache;
static bool pending=false;static unsigned generation=0,serial=0;static long long owner=-1;
static double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
static void release(Entry& e){if(e.texture){cocos2d::Director::getInstance()->getTextureCache()->removeTextureForKey(e.key);e.texture->release();e.texture=nullptr;}}
static void resetOwner(){if(owner==gNetUserId)return;owner=gNetUserId;++generation;pending=false;for(auto& item:cache)release(item.second);cache.clear();}
}
void SocialProfilePhotoDraw(const std::string& url,int x,int top,int size){
 using namespace ProfilePhotos;resetOwner();
 SocialProfileImageDraw(0,x,top,(float)size);
 bool qa=false;
#ifdef GAMEDEBUG
 if(getenv("CS_PROFILE_PHOTO_REVIEW")&&getenv("CS_SOCIAL_REVIEW")){const char* configured=getenv("CS_SOCIAL_REVIEW_URL");const std::string base=configured?configured:"";qa=base.find("http://127.0.0.1:")==0&&url.find(base+"/qa-avatar")==0;}
#endif
 if(!ProfilePicturePolicy::allowed(url)&&!qa)return;
 auto found=cache.find(url);
 if(found!=cache.end()&&found->second.texture){
  found->second.used=now();auto* tex=found->second.texture;const auto d=tex->getContentSizeInPixels();const int edge=(int)std::min(d.width,d.height);
  DrawMenuBackdropCrop(tex,((int)d.width-edge)/2,((int)d.height-edge)/2,edge,edge,x,top,size,size);return;
 }
 if(pending||(found!=cache.end()&&found->second.retry>now()))return;
 if(found==cache.end()&&cache.size()>=24){auto oldest=cache.end();for(auto i=cache.begin();i!=cache.end();++i)if(!i->second.pending&&(oldest==cache.end()||i->second.used<oldest->second.used))oldest=i;if(oldest==cache.end())return;release(oldest->second);cache.erase(oldest);}
 auto* request=new(std::nothrow)cocos2d::network::HttpRequest();if(!request)return;
 auto& entry=cache[url];entry.used=now();entry.pending=true;pending=true;const unsigned gen=generation;
 request->setUrl(url);request->setRequestType(cocos2d::network::HttpRequest::Type::GET);
 // Public CDN image request: deliberately no game bearer/session headers.
 request->setResponseCallback([url,gen](cocos2d::network::HttpClient*,cocos2d::network::HttpResponse* reply){
  if(gen!=generation)return;pending=false;auto at=cache.find(url);if(at==cache.end())return;auto& e=at->second;e.pending=false;e.retry=now()+300;mustRefresh=true;
  const auto* bytes=reply?reply->getResponseData():nullptr;
  if(!reply||reply->getResponseCode()!=200||!bytes||bytes->empty()||bytes->size()>2*1024*1024)return;
  cocos2d::Image image;if(!image.initWithImageData((const unsigned char*)bytes->data(),bytes->size())||image.getWidth()<1||image.getHeight()<1||image.getWidth()>512||image.getHeight()>512)return;
  e.key="social-profile-photo-"+std::to_string(++serial);e.texture=cocos2d::Director::getInstance()->getTextureCache()->addImage(&image,e.key);if(e.texture)e.texture->retain();
 });
 cocos2d::network::HttpClient::getInstance()->sendImmediate(request);request->release();
}

int SocialProfilePhotoState(const std::string& url){auto i=ProfilePhotos::cache.find(url);if(i==ProfilePhotos::cache.end())return 0;return i->second.texture?1:i->second.pending?0:-1;}

#include "AccountUpgradePresentation.inc"

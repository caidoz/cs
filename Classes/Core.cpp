void RetroUiReviewDraw();
/*----------------------------------------------------------------------------
**			PRE-DEFINITIONS FOR MODULE
**--------------------------------------------------------------------------*/
#ifdef DEBUG
#undef DEBUG
#endif


#include "cocos2d.h"
#include "Mailbox.h"
#include "SocialAuth.h"
#include "NativeInterface.h"
#include "UiScrollKinetics.h"                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                
#include "ui/CocosGUI.h"
#include <iostream>
#include "ui/UIWebView.h"
#include "cocos-ext.h"
#include "json/document.h"
#include <vector>
#include <cstdlib>
#include "Data/MountedCannonSprites.h"
#ifdef SDKBOX_ENABLED
//#include "PluginAdMob/PluginAdMob.h"
#endif
//#include "jsoncpp/json.h

#define USE_AUDIO_ENGINE 1
//#define USE_SIMPLE_AUDIO_ENGINE 1

#ifdef USE_AUDIO_ENGINE
#include "audio/include/AudioEngine.h"
#else //USE_SIMPLE_AUDIO_ENGINE
#include "audio/include/SimpleAudioEngine.h"
using namespace CocosDenshion;
#endif
using namespace cocos2d::experimental;
using namespace std;
using namespace chrono;
USING_NS_CC;
USING_NS_CC_EXT;
//#include "jsoncpp/json.h"

#define GL_MAX                            0x8008

#define SIMULATOR
/*----------------------------------------------------------------------------
**			INCLUDE FILES FOR MODULE
**--------------------------------------------------------------------------*/
#include "Def.h"

#ifdef DEBUG
#define DEMOSKIP	DEMO_QUEST0
#endif


/*----------------------------------------------------------------------------
**			VARIABLES FOR MODULE
**--------------------------------------------------------------------------*/
#include "Data.h"

#include "Core.h"
#include "CoreClass.h"
#include "GameDetailSheet.h"
// 전역 변수 정의 (한 번만)

/*----------------------------------------------------------------------------
**			FUCTION PROTOTYPES
**--------------------------------------------------------------------------*/
#include "Func.h"
#include "AdaptiveLayout.h"
#include "Data/DataPack.h"
#include "Write.h"

//#include "SimpleAudioEngine.h"


//#include "AdmobLib/AdMob/AdMobCtrl.h"
//#include "AdmobLib/AdMob/AdMobPlugin.h"
//#include "AdmobLib/IOS/AdMob.h"


using namespace cocos2d;
using namespace rapidjson;

#ifdef SDKBOX_ENABLED

#endif



// Shared nickname layout keeps large text readable in preview and native editing.
#include "NicknameUi.inc"
#include "HeroFragmentPacing.h"
#include "GrowthJourneyRuntime.inc"
#include "AsyncSiegeUi.inc"
#include "SocialHubUi.inc"
#include "QAAccountSnapshot.h"
#include "GrowthJourneyReview.inc"
#include "AsyncSiegeReview.inc"
#include "SocialHubReview.inc"
#include "LiveOpsReadonlyReview.inc"

#include "AdaptiveLayoutRuntime.inc"

Scene* Core::createScene()
{
	int i;
	// 'scene' is an autorelease object

	curScene = Scene::create();

	// 'layer' is an autorelease object

	auto layer = Core::create();
	layer->retain();
	curScene->addChild(layer);

	for (i = 0; i < TOTALBUFFER; i++) {
		bufferLayer[i] = Layer::create();
		bufferLayer[i]->retain();
	}

	return curScene;
}

bool Core::onTouchBegan(Touch* touch, Event* unused_event)
{
 {auto p=touch->getLocation();if(AdaptiveUi::pointer(0,touch->getID(),p.x,p.y))return true;}

 EarlyProgressionActivity();

 {auto p=AdaptiveUi::controlPoint(touch);if(AccountUpgradeTouch(0,touch->getID(),p.x,p.y))return true;}

	{auto buttonPoint=AdaptiveUi::controlPoint(touch);UiButtonPointer(0,touch->getID(),buttonPoint.x,buttonPoint.y);}
 {auto p=AdaptiveUi::controlPoint(touch);if(SettingsOptionsTouch(0,touch->getID(),p.x,p.y))return true;}
	int i;
	auto touchPoint = AdaptiveUi::controlPoint(touch);
	if(SocialAuth::touch(0,touch->getID(),touchPoint.x,touchPoint.y))return true;
	if(Mailbox::touch(0,touch->getID(),touchPoint.x,touchPoint.y))return true;
	if(NicknameUi::touch(0,touch->getID(),touchPoint.x,touchPoint.y))return true;
 if(AsyncSiegeTouch(0,touch->getID(),touchPoint.x,touchPoint.y))return true;
 if(SocialHubTouch(0,touch->getID(),touchPoint.x,touchPoint.y))return true;
 if(GrowthJourneyTouch(0,touch->getID(),touchPoint.x,touchPoint.y))return true;
	if (RailStoryTouch(0,touch->getID(),touchPoint.x,touchPoint.y))return true;
	if (MergeRouletteTouch(0, touch->getID(), touchPoint.x, touchPoint.y)) return true;
	if (GameDetailTouch(0, touch->getID(), touchPoint.x, touchPoint.y)) return true;
	if (EquipmentSalvageTouch(0,touch->getID(),touchPoint.x,touchPoint.y)||EquipDetailStatsTouch(0, touch->getID(), touchPoint.x, touchPoint.y)) return true;
 if(CastleMenuTouch(0,touch->getID(),touchPoint.x,touchPoint.y))return true;
 if(EquipmentMenuV2Touch(0,touch->getID(),touchPoint.x,touchPoint.y))return true;
	//log("onTouchBegan id = %d, x = %f, y = %f", touch->getID(), touchPoint.x, touchPoint.y);

	//로비 성 카메라. 두 번째 손가락이면 핀치라 일반 터치로 넘기지 않는다.
	if (drawHandle == MD_LOBBY
		&& !AdaptiveUi::enabled() && LobbyCamTouchBegan(touch->getID(), touchPoint.x, touchPoint.y))
		return true;

	startTouchX = touchPoint.x;
	startTouchY = touchPoint.y;

	//스킬 모션 한 프레임 진행 테스트. 정상 전투에서는 터치를 가로채지 않는다.
	if (touch) {
		touchX = touchPoint.x;
		touchY = touchPoint.y;

		if (is_press_finished == true && autoScroll == false) {
			isTouchKey = TOUCH_PRESS;
			is_key_pressed = true;
			is_touchkey_pressed = true;
			is_press_finished = false;
			//touchFrame = MAXKEYPRESSED;
			touchFrame = TOUCHPOINTFRAME;
			touchedFrame = 1;

			for (i = MAXKEYPRESSED - 1; i > 0; i--)
				memcpy(touchPressedKey[i], touchPressedKey[i - 1], sizeof(touchPressedKey[i]));

			touchPressedKey[0][0] = (short)touchPoint.x;
			touchPressedKey[0][1] = (short)touchPoint.y;

			systemKey = 0;

			//새 터치가 시작됐으니 "무엇을 눌렀는가"를 비운다. ExecTouchFunc()이 건너뛰어지는
			//경로가 있어서 여기서 안 비우면 직전 터치의 결과가 남는다.
			gTouchHitFunc = TUTORIAL_TOUCH_NONE;

			if (touchModeOld == null) {
				startTouchCheck = true;

				// 보스레이드의 첫 화면 터치는 전투 시작만 담당한다. 같은 터치가
				// 일반 공격/메뉴 처리까지 관통하면 MD_PLAY로 복귀하거나 엉뚱한
				// UI가 열릴 수 있으므로 여기서 반드시 소비한다.
				if (!BossRaidNotifyControlInput())
					ExecTouchFunc(touchPressedKey[0][0], touchPressedKey[0][1]);

				startTouchCheck = false;

			}

			scDir = SCROLL_NOTHING;
			if (touchIdleFrame > TOUCHIDLEFRAME)
				idleHelpCnt++;

		}
	}
	return true;
}

void Core::onTouchMoved(Touch* touch, Event* unused_event)
{
 {auto p=touch->getLocation();if(AdaptiveUi::pointer(1,touch->getID(),p.x,p.y))return;}

 {auto p=AdaptiveUi::controlPoint(touch);if(AccountUpgradeTouch(1,touch->getID(),p.x,p.y))return;}

	{auto buttonPoint=AdaptiveUi::controlPoint(touch);UiButtonPointer(1,touch->getID(),buttonPoint.x,buttonPoint.y);}
 {auto p=AdaptiveUi::controlPoint(touch);if(SettingsOptionsTouch(1,touch->getID(),p.x,p.y))return;}
	{auto p=AdaptiveUi::controlPoint(touch);if(SocialAuth::touch(1,touch->getID(),p.x,p.y))return;}
	{auto p=AdaptiveUi::controlPoint(touch);if(Mailbox::touch(1,touch->getID(),p.x,p.y))return;}
	{auto p=AdaptiveUi::controlPoint(touch);if(NicknameUi::touch(1,touch->getID(),p.x,p.y))return;}
 {auto p=AdaptiveUi::controlPoint(touch);if(SocialHubTouch(1,touch->getID(),p.x,p.y))return;if(AsyncSiegeTouch(1,touch->getID(),p.x,p.y))return;if(GrowthJourneyTouch(1,touch->getID(),p.x,p.y))return;}
	int i;
	rapidSwipe = false;

	auto touchPoint = AdaptiveUi::controlPoint(touch);
	if (RailStoryTouch(1,touch->getID(),touchPoint.x,touchPoint.y))return;
	if (MergeRouletteTouch(1, touch->getID(), touchPoint.x, touchPoint.y)) return;
	if (GameDetailTouch(1, touch->getID(), touchPoint.x, touchPoint.y)) return;
	if (GameDetailOverlayOpen()) return;
	if (EquipmentSalvageTouch(1,touch->getID(),touchPoint.x,touchPoint.y)||EquipDetailStatsTouch(1, touch->getID(), touchPoint.x, touchPoint.y)) return;
 if(CastleMenuTouch(1,touch->getID(),touchPoint.x,touchPoint.y))return;
 if(EquipmentMenuV2Touch(1,touch->getID(),touchPoint.x,touchPoint.y))return;

	//로비 성 카메라. 핀치 중이면 여기서 끝낸다.
	if (drawHandle == MD_LOBBY
		&& LobbyCamTouchMoved(touch->getID(), touchPoint.x, touchPoint.y))
		return;

	//log("onTouchMoved id = %d, x = %f, y = %f", touch->getID(), touchPoint.x, touchPoint.y);
	if (touch) {
		touchX = touchPoint.x;
		touchY = touchPoint.y;
	}

    if(CastleMenuFinalDrag((int)startTouchX,(int)startTouchY,(int)touchPoint.x,(int)touchPoint.y,touchPressedKey[0][1])) {
        touchPressedKey[0][0]=(int)touchPoint.x;touchPressedKey[0][1]=(int)touchPoint.y;
        return;
    }
	if(EquipmentMenuV2Drag((int)startTouchX,(int)startTouchY,
        (int)touchPoint.x,(int)touchPoint.y,touchPressedKey[0][0],touchPressedKey[0][1])) {
        touchPressedKey[0][0]=(int)touchPoint.x;touchPressedKey[0][1]=(int)touchPoint.y;
        return;
    }

	if (joyPressed) {
		float dx = touchPoint.x - joyStartX;
		float dy = touchPoint.y - joyStartY;

		float len = sqrtf(dx * dx + dy * dy);

		if (len > JOYKNOBMAX) {
			dx = dx / len * JOYKNOBMAX;
			dy = dy / len * JOYKNOBMAX;
			len = JOYKNOBMAX;
		}

		joyDx = dx;
		joyDy = dy * 0.75;
		joyPower = len / JOYKNOBMAX;

		float angle = atan2f(dy, dx);

		// 8방향
		if (joyPower < 0.2f) joyDir = -1;
		// 오른쪽
		else if (angle >= -0.392f && angle < 0.392f) {
			joyDir = 0;
			systemKey = AVK_6;
		}
		// 위오른쪽
		else if (angle >= 0.392f && angle < 1.178f)
		{
			joyDir = 1;
			systemKey = AVK_3;
		}
		// 위
		else if (angle >= 1.178f && angle < 1.963f)
		{
			joyDir = 2;
			systemKey = AVK_2;
		}
		// 위왼쪽
		else if (angle >= 1.963f && angle < 2.748f)
		{
			joyDir = 3;
			systemKey = AVK_1;
		}
		// 왼쪽
		else if (angle >= 2.748f || angle < -2.748f)
		{
			joyDir = 4;
			systemKey = AVK_4;
		}
		// 아래왼쪽
		else if (angle >= -2.748f && angle < -1.963f)
		{
			joyDir = 5;
			systemKey = AVK_7;
		}
		// 아래
		else if (angle >= -1.963f && angle < -1.178f)
		{
			joyDir = 6;
			systemKey = AVK_8;
		}
		// 아래오른쪽
		else if (angle >= -1.178f && angle < -0.392f)
		{
			joyDir = 7;
			systemKey = AVK_9;
		}

		isTouchKey = TOUCH_DRAG;
		return;
	}

	if (touch && touchModeOld == NULL && autoScroll == false) {
		touchIdleFrame = 0;
		if (touchIdleFrame > TOUCHIDLEFRAME)
			idleHelpCnt++;
		if (touchPoint.y <= DY && ((Abs(touchPressedKey[0][0] - touchPoint.x) > SWIPE_DISTANCE_X) || (Abs(touchPressedKey[0][1] - touchPoint.y) > SWIPE_DISTANCE_Y))) {
			int oldKey = systemKey;

			if (touchFrame % TOUCHPOINTFRAME == 0)
				touchFrame = TOUCHPOINTFRAME;

			for (i = MAXKEYPRESSED - 1; i > 0; i--)
				memcpy(touchPressedKey[i], touchPressedKey[i - 1], sizeof(touchPressedKey[i]));

			touchPressedKey[0][0] = (short)touchPoint.x;
			touchPressedKey[0][1] = (short)touchPoint.y;

			if ((Abs(touchPressedKey[1][0] - touchPressedKey[0][0]) > RAPIDSWIPE_DX)) {
				rapidSwipe = RAPIDSWIPE_HORIZONTAL;
			}

			if ((Abs(touchPressedKey[1][1] - touchPressedKey[0][1]) > RAPIDSWIPE_DY))
			{
				if (touchPressedKey[1][1] - touchPressedKey[0][1] < -RAPIDSWIPE_DY)
					rapidSwipe = RAPIDSWIPE_VERTICAL_UP;
				else
					rapidSwipe = RAPIDSWIPE_VERTICAL_DOWN;
			}

			if (systemKey == AVK_7 || systemKey == AVK_9 || systemKey == AVK_0 || systemKey == AVK_STAR || systemKey == AVK_POUND)
				systemKey = oldKey;
			else {
				isTouchKey = TOUCH_DRAG;

				//튜토리얼 중에는 스와이프로 화면이 밀리면 안 된다. 안내하는 버튼이나 카드가
				//스팟라이트 밖으로 나가버려서 무엇을 눌러야 하는지 알 수 없게 된다.
				if (keyHandle == MK_PLAY && swipeLock == false && gTouchRectLocked == false
					&& IsTutorialPlaying() == false && scRecoveryFrameX == 0 && (curMenu == MENU_COLLECTIONS || curMenu == MENU_SHOP || curMenu == MENU_CREW || curMenu == MENU_CASTLE || curMenu == MENU_PLAY || (curMenu == MENU_SETTING && AdaptiveUi::centeredMenu()))) {
					touchFrame = TOUCHPOINTFRAME;

					if (scDir == SCROLL_NOTHING) {
						switch (curMenu) {
						case MENU_PLAY:
						case MENU_COLLECTIONS:
						case MENU_SHOP:
						case MENU_CREW:
						case MENU_CASTLE:
							//x축 이동값이 크면
							if (Abs(touchPressedKey[0][0] - touchPressedKey[1][0]) - Abs(touchPressedKey[0][1] - touchPressedKey[1][1]) > 0)
								scDir = SCROLL_HORIZONTAL;
							else
								scDir = SCROLL_VERTICAL;
							break;


						}
					}
					if (scDir == SCROLL_HORIZONTAL) {
						switch (curMenu) {
						default:
							scX += (touchPressedKey[0][0] - touchPressedKey[1][0]);
							
							if (scX > DX / 2) {
								if (curMenu == MENU_SHOP && menuX > 0) {
									menuX--;
									menuFrame = 0;
									systemKey = TOUCH_FUNC_HOME_LEFT;
									stageInfoDepth = 0;
									stageInfoFrame = 0;
									scX = -scX;
									scRecoveryFrameX = 0;
									scRecoveryFrameX = 1;
									gameMenuPop = false;

								}
							}
							else if (scX < -DX / 2) {

								if (curMenu == MENU_SHOP && menuX < TOTALPOPUPSTORE - 1) {
									menuX++;
									menuFrame = 0;
									systemKey = TOUCH_FUNC_HOME_LEFT;
									stageInfoDepth = 0;
									stageInfoFrame = 0;
									scX = -scX;
									scRecoveryFrameX = 0;
									scRecoveryFrameX = 1;
									gameMenuPop = false;

								}
							}
							break;
						}
						
					}
					else if (scDir == SCROLL_VERTICAL) {
						switch (curMenu) {
						//case MENU_PLAY:
						//	scY[curMenu] -= (touchPressedKey[0][1] - touchPressedKey[1][1]);
						//	break;
						default:
							scY[curMenu] += (touchPressedKey[0][1] - touchPressedKey[1][1]);
							break;
						}
					}

				}
				else {
					//x축 이동값이 크면
					if (Abs(touchPressedKey[0][0] - touchPressedKey[1][0]) - Abs(touchPressedKey[0][1] - touchPressedKey[1][1]) > 0)
						scDir = SCROLL_HORIZONTAL;
					else
						scDir = SCROLL_VERTICAL;
					if (scDir == SCROLL_VERTICAL) {
						switch (curMenu) {
						//case MENU_PLAY:
						//	scY[curMenu] -= (touchPressedKey[0][1] - touchPressedKey[1][1]);
						//	break;
						default:
						 scY[curMenu] += (touchPressedKey[0][1] - touchPressedKey[1][1]);
						 break;
						}
					}
				}
			}


		}
		else if (touchPoint.y > DY && is_press_finished == true) {

			int oldKey = systemKey;

			for (i = MAXKEYPRESSED; i > 0; i--)
				memcpy(touchPressedKey[i], touchPressedKey[i - 1], sizeof(touchPressedKey[i]));

			touchPressedKey[0][0] = (short)touchPoint.x;
			touchPressedKey[0][1] = (short)touchPoint.y;

			if (touchFrame % TOUCHPOINTFRAME == 0)
				touchFrame = TOUCHPOINTFRAME;

			ExecTouchFunc(touchPoint.x, touchPoint.y);

			if (oldKey != systemKey) {
				isTouchKey = TOUCH_PRESS;
				is_key_pressed = true;
				is_touchkey_pressed = true;
				is_press_finished = false;
				touchFrame = TOUCHPOINTFRAME;
			}
			else
				systemKey = oldKey;
		}
	}

}

void Core::onTouchCancelled(Touch* touch, Event* unused_event)
{
 {auto p=touch->getLocation();if(AdaptiveUi::pointer(3,touch->getID(),p.x,p.y))return;}

 // A menu press may open an overlay that owns its release/cancellation.
 // Always release the camera's matching finger before that overlay returns.
 const bool lobbyCameraConsumed=LobbyCamTouchEnded(touch->getID());
 {auto p=AdaptiveUi::controlPoint(touch);if(AccountUpgradeTouch(3,touch->getID(),p.x,p.y))return;}

	{auto buttonPoint=AdaptiveUi::controlPoint(touch);UiButtonPointer(3,touch->getID(),buttonPoint.x,buttonPoint.y);}
 {auto p=AdaptiveUi::controlPoint(touch);if(SettingsOptionsTouch(3,touch->getID(),p.x,p.y))return;}
	{auto p=AdaptiveUi::controlPoint(touch);if(SocialAuth::touch(3,touch->getID(),p.x,p.y))return;}
	{auto p=AdaptiveUi::controlPoint(touch);if(Mailbox::touch(3,touch->getID(),p.x,p.y))return;}
	{auto p=AdaptiveUi::controlPoint(touch);if(NicknameUi::touch(3,touch->getID(),p.x,p.y))return;}
 {auto p=AdaptiveUi::controlPoint(touch);if(SocialHubTouch(3,touch->getID(),p.x,p.y))return;if(AsyncSiegeTouch(3,touch->getID(),p.x,p.y))return;if(GrowthJourneyTouch(3,touch->getID(),p.x,p.y))return;}
	auto touchPoint = AdaptiveUi::controlPoint(touch);
	if (RailStoryTouch(3,touch->getID(),touchPoint.x,touchPoint.y))return;
	if (MergeRouletteTouch(3, touch->getID(), touchPoint.x, touchPoint.y)) return;
	if (GameDetailTouch(3, touch->getID(), touchPoint.x, touchPoint.y)) return;
	if (EquipmentSalvageTouch(3,touch->getID(),touchPoint.x,touchPoint.y)||EquipDetailStatsTouch(3, touch->getID(), touchPoint.x, touchPoint.y)) return;
 if(CastleMenuTouch(3,touch->getID(),touchPoint.x,touchPoint.y))return;
 if(EquipmentMenuV2Touch(3,touch->getID(),touchPoint.x,touchPoint.y))return;
	rapidSwipe = false;

	//두 번째 손가락을 뗀 것이면 일반 터치의 뗌으로 치지 않는다.
	if (lobbyCameraConsumed)
		return;

	endTouchX = touchPoint.x;
	endTouchY = touchPoint.y;

	//log("onTouchEnded id = %d, x = %f, y = %f", touch->getID(), touchPoint.x, touchPoint.y);

	if (touch) {
		if (touchModeOld == NULL && autoScroll == false) {
			if (touchIdleFrame >= TOUCHIDLEFRAME + idleHelpCnt * FPS && arenaStatus == STATUS_PLAY && attackSequence == ATTACKSEQUENCE_READY && tutorialMode == true) {
				if ((drawHandle == MD_PLAY && autoPlay == false) || (drawHandle == MD_BATTLE && autoPlay == false) || drawHandle == MD_RAID || drawHandle == MD_BOSSRAID)
				{
					touchIdleFrame = 0;
					isTouchKey = TOUCH_RELEASE;
					is_key_released = true;
					is_release_finished = false;

					systemRelease = systemKey = null;
					return;
				}
			}
			touchIdleFrame = 0;

			if ((Abs(touchPressedKey[1][0] - touchPressedKey[0][0]) > RAPIDSWIPE_DX) && touchedFrame > 0)
				rapidSwipe = RAPIDSWIPE_HORIZONTAL;

			if ((Abs(touchPressedKey[1][1] - touchPressedKey[0][1]) > RAPIDSWIPE_DY) && touchedFrame > 0)
			{
				if (touchPressedKey[1][1] - touchPressedKey[0][1] < -RAPIDSWIPE_DY)
					rapidSwipe = RAPIDSWIPE_VERTICAL_UP;
				else
					rapidSwipe = RAPIDSWIPE_VERTICAL_DOWN;
			}

			isTouchKey = TOUCH_RELEASE;
			is_key_released = true;
			is_release_finished = false;

			//격자 시험판의 끌기도 여기서 끝난다. 손을 떼는 자리가 둘이라
			//한쪽만 넣으면 스크롤로 끝난 터치에서 카드가 손에 붙어 남는다.
			GridTestRelease();
			LoadoutRelease(true);

			joyPressed = false;
			joyReturning = true;

			joyReturnSpeed = 0.22f;
			joyPower = 0;
			joyDir = -1;

			systemRelease = systemKey;

		}
	}

	//조이스틱을 일정시간 누르고 있으면
	int heldTouchFunc = GetTouchFunc(touchX, touchY);
	if (autoPlay == false && touchedFrame >= AUTOPLAYFRAME
		&& (heldTouchFunc == TOUCH_FUNC_USE_HEART || heldTouchFunc == TOUCH_FUNC_ATTACK)) {
		autoPlay = true;
		autoButtonText = false;
	}

	//---- 가방 칸을 길게 누르면 잠근다 ----
	//
	//짧게 누르면 상세보기가 열린다. 잠금은 그 길 위에 얹을 자리가 없어서
	//길게 누르기로 둔다. 잠근 것은 일괄 판매와 합성에서 빠진다.
	if (touchedFrame >= AUTOPLAYFRAME
		&& heldTouchFunc >= TOUCH_FUNC_ITEMDETAIL
		&& heldTouchFunc < TOUCH_FUNC_ITEMDETAIL + INVENTORY_COMMAND_RANGE) {
		ItemToggleLock(heldTouchFunc - TOUCH_FUNC_ITEMDETAIL);
		PlayMusic(M_BUTTON);

		//상세보기까지 같이 열리지 않게 이 터치는 여기서 끝낸다.
		systemKey = 0;
		is_key_released = false;
		is_release_finished = true;
	}
}

void Core::onTouchEnded(Touch* touch, Event *unused_event)
{
 {auto p=touch->getLocation();if(AdaptiveUi::pointer(2,touch->getID(),p.x,p.y))return;}

 // A menu press may open an overlay that owns its release/cancellation.
 // Always release the camera's matching finger before that overlay returns.
 const bool lobbyCameraConsumed=LobbyCamTouchEnded(touch->getID());
 {auto p=AdaptiveUi::controlPoint(touch);if(AccountUpgradeTouch(2,touch->getID(),p.x,p.y))return;}

	{auto buttonPoint=AdaptiveUi::controlPoint(touch);UiButtonPointer(2,touch->getID(),buttonPoint.x,buttonPoint.y);}
 {auto p=AdaptiveUi::controlPoint(touch);if(SettingsOptionsTouch(2,touch->getID(),p.x,p.y))return;}
	{auto p=AdaptiveUi::controlPoint(touch);if(SocialAuth::touch(2,touch->getID(),p.x,p.y))return;}
	{auto p=AdaptiveUi::controlPoint(touch);if(Mailbox::touch(2,touch->getID(),p.x,p.y))return;}
	{auto p=AdaptiveUi::controlPoint(touch);if(NicknameUi::touch(2,touch->getID(),p.x,p.y))return;}
 {auto p=AdaptiveUi::controlPoint(touch);if(SocialHubTouch(2,touch->getID(),p.x,p.y))return;if(AsyncSiegeTouch(2,touch->getID(),p.x,p.y))return;if(GrowthJourneyTouch(2,touch->getID(),p.x,p.y))return;}
	{auto p=AdaptiveUi::controlPoint(touch);if(RailStoryTouch(2,touch->getID(),p.x,p.y))return;}
	{auto p=AdaptiveUi::controlPoint(touch);if(MergeRouletteTouch(2,touch->getID(),p.x,p.y))return;}
	{auto p=AdaptiveUi::controlPoint(touch);if(EquipmentSalvageTouch(2,touch->getID(),p.x,p.y)||GameDetailTouch(2,touch->getID(),p.x,p.y)||EquipDetailStatsTouch(2,touch->getID(),p.x,p.y))return;}
 {auto p=AdaptiveUi::controlPoint(touch);if(CastleMenuTouch(2,touch->getID(),p.x,p.y))return;}
 {auto p=AdaptiveUi::controlPoint(touch);if(EquipmentMenuV2Touch(2,touch->getID(),p.x,p.y))return;}
	rapidSwipe = false;

	//두 번째 손가락을 뗀 것이면 일반 터치의 뗌으로 치지 않는다.
	if (lobbyCameraConsumed)
		return;

	auto touchPoint = AdaptiveUi::controlPoint(touch);

	endTouchX = touchPoint.x;
	endTouchY = touchPoint.y;
	if (CastleMenuSwipe(startTouchX,startTouchY,endTouchX,endTouchY)) {
		is_key_pressed=is_touchkey_pressed=is_key_released=false;
		is_press_finished=is_release_finished=true;
		return;
	}
	// A completed tap on the castle toggles the whole interior. UI controls,
	// camera drags and pinches keep their own input paths.
	if(!GetTouchFunc(startTouchX,startTouchY) && !GetTouchFunc(endTouchX,endTouchY)
		&& CastleRoomToggleTap(startTouchX,startTouchY,endTouchX,endTouchY)) {
		isTouchKey=TOUCH_RELEASE;
		is_key_pressed=is_touchkey_pressed=is_key_released=false;
		is_press_finished=is_release_finished=true;
		return;
	}

	if (touch) {
		if (touchModeOld == NULL && autoScroll == false) {

			if (touchIdleFrame >= TOUCHIDLEFRAME + idleHelpCnt * FPS && arenaStatus == STATUS_PLAY && attackSequence == ATTACKSEQUENCE_READY && tutorialMode == true) {
				if ((drawHandle == MD_PLAY && autoPlay == false) || drawHandle == MD_BATTLE || drawHandle == MD_RAID || drawHandle == MD_BOSSRAID)
				{
					touchIdleFrame = 0;
					isTouchKey = TOUCH_RELEASE;
					is_key_released = true;
					is_release_finished = false;

					systemRelease = systemKey = null;



					return;
				}
			}

			touchIdleFrame = 0;

			if ((Abs(touchPressedKey[1][0] - touchPressedKey[0][0]) > RAPIDSWIPE_DX) && touchedFrame > 0)
				rapidSwipe = RAPIDSWIPE_HORIZONTAL;

			if ((Abs(touchPressedKey[1][1] - touchPressedKey[0][1]) > RAPIDSWIPE_DY) && touchedFrame > 0)
			{
				if (touchPressedKey[1][1] - touchPressedKey[0][1] < -RAPIDSWIPE_DY)
					rapidSwipe = RAPIDSWIPE_VERTICAL_UP;
				else
					rapidSwipe = RAPIDSWIPE_VERTICAL_DOWN;
			}

				
				//curMenu == MENU_PLAY
				if (curMenu == MENU_CREW ||
					curMenu == MENU_COLLECTIONS ||
					curMenu == MENU_CASTLE ||
					curMenu == MENU_SHOP ||
					curMenu == MENU_STARSHOP ||
					curMenu == MENU_PLAY || (curMenu == MENU_SETTING && AdaptiveUi::centeredMenu())
					) {
					//튜토리얼 중에는 관성 스크롤도 걸리면 안 된다. 손을 뗀 뒤에 화면이
					//더 밀려서 안내 대상이 스팟라이트 밖으로 나가는 것을 막는다.
					if (rapidSwipe && !IsTutorialPlaying() && scDir == SCROLL_VERTICAL) {
						const int impulse = UiScrollKinetics::releaseImpulse(
							touchPressedKey[0][1] - touchPressedKey[1][1], TSIZE * 3);
						scAccelY = curMenu == MENU_PLAY ? impulse : -impulse;
					}
					switch (curMenu) {
					default:
						scT[curMenu] = GetScrollDy(curMenu) - DY + GNBHEIGHT + BOTTOMMENUHEIGHT;
						break;
					case MENU_SHOP:
						//상점은 전체 상품 목록의 실제 끝 좌표로 ShopIapDraw가
						//단말기별 스크롤 한계를 계산한다.
						break;
					case MENU_CREW:
						scT[curMenu] = GetScrollDy(curMenu) - DY + GNBHEIGHT + BOTTOMMENUHEIGHT + 406 - 112;
						break;
					case MENU_COLLECTIONS:
						if(curEquipTab!=EQUIPTAB_GEAR) scT[curMenu] = GetScrollDy(curMenu) - DY + GNBHEIGHT + BOTTOMMENUHEIGHT + 500;
						break;
					case MENU_CASTLE:
						// The castle body owns its measured scroll range, including facilities.
						break;
					case MENU_SETTING:
						// The centered settings body measures its own clipped content.
						break;
					}
					switch (curMenu) {
					default:
						if (scY[curMenu] < 0 || scY[curMenu] > scT[curMenu]) {
							scRecoveryFrameY = 1;
							scAccelY = 0;
						}
						break;
					//위로 스크롤
					case MENU_PLAY:
						if (scY[curMenu] > 0 || scY[curMenu] < -scT[curMenu]) {
							scRecoveryFrameY = 1;
							scAccelY = 0;
						}
						break;
					}

				}

			scRecoveryFrameX = 1;

			isTouchKey = TOUCH_RELEASE;
			is_key_released = true;
			is_release_finished = false;

			//격자 시험판의 끌기도 여기서 끝난다. 손을 떼는 자리가 둘이라
			//한쪽만 넣으면 스크롤로 끝난 터치에서 카드가 손에 붙어 남는다.
			GridTestRelease();
			LoadoutRelease();

			joyPressed = false;
			joyReturning = true;

			joyReturnSpeed = 0.22f;
			joyPower = 0;
			joyDir = -1;

			systemRelease = systemKey;
		}
	}
}

void Core::onEnter()
{
 auto* journeyKeys=cocos2d::EventListenerKeyboard::create();
 journeyKeys->onKeyPressed=[](cocos2d::EventKeyboard::KeyCode code,cocos2d::Event* event){if(GrowthJourneyKeyboard((int)code,true))event->stopPropagation();};
 journeyKeys->onKeyReleased=[](cocos2d::EventKeyboard::KeyCode code,cocos2d::Event* event){if(GrowthJourneyKeyboard((int)code,false))event->stopPropagation();};
 _eventDispatcher->addEventListenerWithSceneGraphPriority(journeyKeys,this);
	Layer::onEnter();

	auto listener = EventListenerTouchOneByOne::create();
	listener->setSwallowTouches(true);
	listener->onTouchBegan = CC_CALLBACK_2(Core::onTouchBegan, this);
	listener->onTouchMoved = CC_CALLBACK_2(Core::onTouchMoved, this);
	listener->onTouchEnded = CC_CALLBACK_2(Core::onTouchEnded, this);
	listener->onTouchCancelled = CC_CALLBACK_2(Core::onTouchCancelled, this);
	_eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);


}

void Core::onExit()
{
	_eventDispatcher->removeAllEventListeners();
	Layer::onExit();
}

//부팅(로그인 + 첫 로드)이 끝나서 robin 이 채워졌는가.
//init() 이 NetBootstrapBegin() 으로 띄우고, Run() 의 첫머리가 마무리한다.
static bool netBooted = false;
bool GrowthJourneyAccountReady(){return netBooted;}
//로고에서는 로컬 리소스만 준비한다. 약관/CDN/로그인/DB 로드는 리소스가
//전부 올라간 뒤 타이틀에 도착해서 시작한다.
static bool netBootStarted = false;

// on "init" you need to initialize your instance
bool Core::init()
{
	int i;
	std::string fileName;

	//////////////////////////////
	// 1. super init first
	if (!Layer::init())
	{
		return false;
	}

	renderer = Director::getInstance()->getRenderer();
	parentTransform = Director::getInstance()->getMatrix(MATRIX_STACK_TYPE::MATRIX_STACK_MODELVIEW);

	auto visibleSize = Director::getInstance()->getVisibleSize();
	Vec2 origin = Director::getInstance()->getVisibleOrigin();
	auto winSize = Director::getInstance()->getVisibleSize();


	//그레이스케일 쉐이더
	shader_gray = new GLProgram();
	shader_gray->initWithByteArrays(vsh_gray, fsh_gray);

	shader_gray->bindAttribLocation(GLProgram::ATTRIBUTE_NAME_COLOR, GLProgram::VERTEX_ATTRIB_COLOR);
	shader_gray->bindAttribLocation(GLProgram::ATTRIBUTE_NAME_POSITION, GLProgram::VERTEX_ATTRIB_POSITION);
	shader_gray->bindAttribLocation(GLProgram::ATTRIBUTE_NAME_TEX_COORD, GLProgram::VERTEX_ATTRIB_TEX_COORD);

	shader_gray->link();
	shader_gray->updateUniforms();
	shader_gray->retain();

	ShaderCache::getInstance()->addGLProgram(shader_gray, "grayscale");

	//호이트 쉐이더
	shader_white = new GLProgram();
	shader_white->initWithByteArrays(vsh_white, fsh_white);

	shader_white->bindAttribLocation(GLProgram::ATTRIBUTE_NAME_COLOR, GLProgram::VERTEX_ATTRIB_COLOR);
	shader_white->bindAttribLocation(GLProgram::ATTRIBUTE_NAME_POSITION, GLProgram::VERTEX_ATTRIB_POSITION);
	shader_white->bindAttribLocation(GLProgram::ATTRIBUTE_NAME_TEX_COORD, GLProgram::VERTEX_ATTRIB_TEX_COORD);

	shader_white->link();
	shader_white->updateUniforms();
	shader_white->retain();

	ShaderCache::getInstance()->addGLProgram(shader_white, "whitescale");

	//라이튼 쉐이더
	shader_lighten = new GLProgram();
	shader_lighten->initWithByteArrays(vsh_lighten, fsh_lighten);

	shader_lighten->bindAttribLocation(GLProgram::ATTRIBUTE_NAME_COLOR, GLProgram::VERTEX_ATTRIB_COLOR);
	shader_lighten->bindAttribLocation(GLProgram::ATTRIBUTE_NAME_POSITION, GLProgram::VERTEX_ATTRIB_POSITION);
	shader_lighten->bindAttribLocation(GLProgram::ATTRIBUTE_NAME_TEX_COORD, GLProgram::VERTEX_ATTRIB_TEX_COORD);

	shader_lighten->link();
	shader_lighten->updateUniforms();
	shader_lighten->retain();

	ShaderCache::getInstance()->addGLProgram(shader_lighten, "lighten");

	//스팟라이트 쉐이더. 화면버퍼 스프라이트에 걸어 쓴다.
	shader_spotlight = new GLProgram();
	shader_spotlight->initWithByteArrays(vsh_spotlight, fsh_spotlight);

	shader_spotlight->bindAttribLocation(GLProgram::ATTRIBUTE_NAME_COLOR, GLProgram::VERTEX_ATTRIB_COLOR);
	shader_spotlight->bindAttribLocation(GLProgram::ATTRIBUTE_NAME_POSITION, GLProgram::VERTEX_ATTRIB_POSITION);
	shader_spotlight->bindAttribLocation(GLProgram::ATTRIBUTE_NAME_TEX_COORD, GLProgram::VERTEX_ATTRIB_TEX_COORD);

	shader_spotlight->link();
	shader_spotlight->updateUniforms();
	shader_spotlight->retain();

	ShaderCache::getInstance()->addGLProgram(shader_spotlight, "spotlight");

	//블랜딩 기본값
	BLEND_ORIGIN.src = GL_SRC_ALPHA;
	BLEND_ORIGIN.dst = GL_ONE_MINUS_SRC_ALPHA;

	//블랜드
	BLEND_BLENDMODE.src = GL_SRC_ALPHA;
	BLEND_BLENDMODE.dst = GL_ONE_MINUS_SRC_ALPHA;

	//라이튼 그림자가 어두움
	BLEND_LIGHTEN.src = GL_ONE;
	BLEND_LIGHTEN.dst = GL_ONE;

	//그림자용
	BLEND_SHADOW.src = GL_DST_COLOR;
	BLEND_SHADOW.dst = GL_ONE_MINUS_SRC_ALPHA;

	glEnable(GL_BLEND);
	glBlendEquation(GL_FUNC_ADD);



	netLock = 0;

	offX = 0;
	offY = 0;

	DX = visibleSize.width;
	DY = visibleSize.height;

	SCREENRATIO = UpDiv(DY * 100 * 100 / DX, 100);

	REALDY = PLAYAREA_Y;
	STATUSWIN_Y = DY - REALDY;
	xOffset = (DX - PLAYAREA_X) / 2;
 AdaptiveUi::configure(true);

	//화면버퍼 렌더링. 모든 드로우를 gScreenBuffer에 모아 프레임당 한 번 화면에 표시한다.
	screenBuffer = true;

#ifdef DOUBLEBUFFERING
	doubleBuffer = true;
#else
	doubleBuffer = false;
#endif


	//Initialize
	loadedMap = -1;
	effect.sound = 0;


	thickColor = 0x000000;
	SetFontColor(COLOR_WHITE);
	SetColor(0x000000);

	isDemo = 0;
	curID = -1;
	tipIndex = -1;

	InitContext();
	InitScreenBuffer();//DX/DY가 확정된 뒤에 호출해야 한다.
	InitGraphics();

	touch = true;
	touchMode = TOUCH_OK;
	touchOK = false;
	touchYESNO = false;
	touchCount = 1;

	UnSectionClip(false);

	LoadImg(LOGO_IMG);
	LoadTexture(LOGO_IMG);

	LoadImg(COMMON_IMG);
	LoadTexture(COMMON_IMG);

	LoadImg(MEMRECT_IMG);
	LoadTexture(MEMRECT_IMG);

	LoadImg(TOUCH_IMG);
	LoadTexture(TOUCH_IMG);

	LoadImg(EFFECT_IMG);
	LoadTexture(EFFECT_IMG);
	// Artillery is outside the legacy loading range; register both caches.
	LoadImg(CASTLE_ARTILLERY_IMG);
	LoadTexture(CASTLE_ARTILLERY_IMG);
	// Map icons are beyond the legacy boot-loading range. Populate both caches.
	//상점 배너는 렌더용 BUFFER_* 이미지 뒤에 정의되어 있어 위 로딩 화면의
	//일괄 범위(BUFFER_CARDFRAME_IMG 미만)에 포함되지 않는다. ShopIapDraw가
	//처음 열릴 때 유효한 스프라이트를 쓰도록 실제 리소스인 배너만 여기서 읽는다.
	for (i = SHOP_BANNER_GOLD_IMG; i <= GACHA_PAID_BG_IMG; i++) {
		if(!RuntimeImageAvailable(i))continue;
		LoadImg(i);
		LoadTexture(i);
	}
	//로비 성. 로비가 첫 화면이라 처음부터 읽어 둔다.
	for (i = LOBBY_LANDSCAPE_IMG; i <= LOBBY_FOOTHILLS_IMG; i++) {
		if(!RuntimeImageAvailable(i))continue;
		LoadImg(i);
		LoadTexture(i);
	}
	for (i = LOBBY_NAV_SHOP_IMG; i <= LOBBY_NIGHT_IMG; i++) {
		if(!RuntimeImageAvailable(i))continue;
		LoadImg(i);
		LoadTexture(i);
	}

	LoadOption();
	LoadAiHouse();

	winSize.width = DX - 16 * 2 * _2X;
	winSize.height = DY - 16 * 2 * _2X;

#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS || CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	_webView = cocos2d::experimental::ui::WebView::create();
	_webView->setPosition(visibleSize / 2);
	_webView->setContentSize(winSize);
	_webView->loadURL("https://www.bigpixel.kr");
	_webView->setScalesPageToFit(true);
	this->addChild(_webView);
	_webView->setVisible(false);
#endif
#ifdef LOCALPUSH
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
	//_NativeInterface = new NativeInterface();
	//_NativeInterface->Noti_init();
	//_NativeInterface->Jni_callSpeakString("Oh, My God!", voiceType);
	NativeInterface::Noti_init();
#elif (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	Noti_init();
#endif
#endif


#ifdef SDKBOX_ENABLED
	/*
	// ui
	{
		Menu* menu = Menu::create(
								  MenuItemFont::create("load banner", [](Ref*) { sdkbox::PluginAdMob::cache(kHomeBanner); }),
								  MenuItemFont::create("show banner", [](Ref*) { sdkbox::PluginAdMob::show(kHomeBanner);  }),
								  MenuItemFont::create("hide banner", [](Ref*) { sdkbox::PluginAdMob::hide(kHomeBanner);  }),
								  MenuItemFont::create("is banner available", [=](Ref*) {
			showText(StringUtils::format("is %s available %d", kHomeBanner.c_str(), sdkbox::PluginAdMob::isAvailable(kHomeBanner)));
		}),

								  MenuItemFont::create("load interstitial", [](Ref*) { sdkbox::PluginAdMob::cache(kGameOverAd); }),
								  MenuItemFont::create("show interstitial", [](Ref*) { sdkbox::PluginAdMob::show(kGameOverAd);  }),
								  MenuItemFont::create("is interstital available", [=](Ref*) {
			showText(StringUtils::format("is %s available %d", kGameOverAd.c_str(), sdkbox::PluginAdMob::isAvailable(kGameOverAd)));
		}),
								  MenuItemFont::create("load rewarded video", [](Ref*) {
			sdkbox::PluginAdMob::cache(kRewardedAd);
		}),
								  MenuItemFont::create("show rewarded video", [](Ref*) {
			sdkbox::PluginAdMob::show(kRewardedAd);
		}),
								  NULL);
		menu->alignItemsVerticallyWithPadding(20);
		menu->setPosition(size.width/2, size.height/2);
		addChild(menu);
	}

	sdkbox::PluginAdMob::setListener(new IMListener());
	 */
#endif

	drawHandle = MD_LOGO;
	keyHandle = NULL;

	robinmap = -1;

	option.cutOff = CUTOFF2;
	effectOnlyPlayer = EFFECT_ONLY_PLAYER;
	focusOnPlayer = true;
	onlyPlayerDmgNumBig = false;

	frame = 0;

	SetScreenRatio();

	int gap = (DY - GNBHEIGHT - 640 * 133 / 100) / 2;

	if (gap > 0) {
		QUESTBARYGAP += gap;
		
		BAR_BOTTOMMENUGAP += gap;
		BOXPOSITION_Y += gap;
		
	}
	

	//---- 콘텐츠 준비 ----
	//
	//순서가 중요하다. 아래 셋은 이 차례로만 맞다.
	//
	//  1. 팩     : 데이터를 읽어 Data/*.h 의 포인터를 팩 안쪽으로 옮긴다.
	//  2. 표     : cmfOff 같은 표를 채운다.
	//  3. CmfRead: 그 표를 읽어 cmf를 메모리에 편다.
	//
	//예전에는 3이 1보다 먼저였다. 표가 헤더에 박힌 const 배열이라 언제
	//읽어도 같았기 때문이다. 지금은 표를 런타임에 채우므로, 2보다 먼저
	//3을 하면 빈 표를 읽어 죽는다.
	//
	//CDN 갱신은 여기서 안 한다. AppDelegate 가 부팅 맨 앞에서 "이미 받아둔
	//것"을 넣어줬고(ContentBoot), 새로 받는 일은 아래에서 딴 실에 맡긴다.
	//데이터를 다 읽은 뒤에 시작해야 한다. 팩 버퍼를 읽는 중에 파일이 바뀌면
	//안 되기 때문인데, 받는 쪽은 staging 에만 쓰므로 서로 안 부딪친다.

	//게임 데이터를 팩에서 읽는다. 읽으면 Data/*.h 의 포인터들이 팩 안쪽을
	//가리키게 되고, 못 읽으면 소스에 박힌 내장 기본값을 그대로 쓴다.
	//세이브를 읽기 전에 해야 한다. 세이브 복원이 이 데이터를 본다.
	DataPackLoad("data/content.pack");

	//cmf/지도 표를 채운다. 팩을 읽었으면 팩 안쪽을, 못 읽었으면 내장본을
	//가리키게 된다. 팩 읽기가 실패해도 반드시 불러야 한다. 표가 비어 있으면
	//바로 아래 CmfRead 가 죽는다.
	CmfRelink();
	MapRelink();

	for (i = MAXCMF - 1; i >= 0; i--) {
		cmfLoaded[i] = -1;
		CmfRead(i, i);
	}

	//서버에서 계정과 세이브를 받아온다.
	//지금은 서버가 없어서 클라이언트 안의 임시 서버가 파일로 처리한다(Func_Net.cpp).
	//
	//부팅만 지연 없이 즉시 처리한다. 게임이 아직 안 떠서 기다릴 화면이 없기
	//때문이다. 진짜 서버가 붙으면 여기가 로딩 화면을 띄우는 비동기 흐름이 된다.
	{
		//LoadGame()/NewGame()이 맨 앞에서 하는 일이다. 서버에서 받는 경로도
		//robin을 채우기 전에 런타임 상태를 세워 두어야 한다.
		InitGame();

		//띄우기만 하고 곧바로 돌아온다. 임시 서버면 이 한 줄로 끝나 있고,
		//진짜 서버면 답을 기다려야 한다. 마무리는 Run()의 첫머리가 한다.
		netBooted = false;
		netBootStarted = false;

		//대기 장부를 읽는다. 지난번에 돈은 나갔는데 못 받은 것이 있으면
		//여기서 되살아나고, 부팅이 끝나는 대로 다시 보낸다.
		IapInit();
	}

	for (i = 0; i < MAXRENDERCNT; i++)
		renderSpriteIndex[i] = -1;
	for (i = 0; i < TOTALIMG; i++)
		sameRenderSpriteMax[i] = 0;

	ResetLabel();


	//다음 판을 뒤에서 받기 시작한다. 곧바로 돌아온다.
	//받은 것은 staging 에만 쌓이고, 반영은 다음 부팅 때 한다. 그래서
	//지금 도는 게임이 쓰는 팩과 그림은 그대로다.
	ContentUpdateBegin();

	this->schedule(schedule_selector(Core::Run));

	/*
	_webView = cocos2d::experimental::ui::WebView::create();
	_webView->setPosition(DX / 2);
	_webView->setContentSize(DX * 0.5);
	_webView->loadURL("http://www.baidu.com");
	_webView->setScalesPageToFit(true);
	_webView->setOnShouldStartLoading(CC_CALLBACK_2(WebViewTest::onWebViewShouldStartLoading, this));
	_webView->setOnDidFinishLoading(CC_CALLBACK_2(WebViewTest::onWebViewDidFinishLoading, this));
	_webView->setOnDidFailLoading(CC_CALLBACK_2(WebViewTest::onWebViewDidFailLoading, this));

	this->addChild(_webView);
	*/

	return true;
}

#include "CastleMenuReview.inc" // Currency exchange, energy-free admission and shared menu review.

//======================================================================
// 힙 탐침 (임시)
//
// 깨진 뒤에 터지는 것이 힙이다. 터진 자리에는 범인이 없다. 한 프레임을
// 토막내 매번 검사해서, 멀쩡하다가 처음 깨진 그 토막을 적어 둔다.
//
// 지우는 법은 BalanceConfig.h 의 HEAP_PROBE_LOG 주석에 적었다.
//======================================================================
#if HEAP_PROBE_LOG && (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
#include <crtdbg.h>

void HeapProbe(const char* where)
{
	//한 번 깨지면 그 뒤로는 계속 깨져 있다. 처음 한 번만 적는다.
	static bool told = false;

	if (told)
		return;

	//매 프레임 보면 게임이 기어간다. 거르는 것은 프레임뿐이고, 보는
	//프레임에서는 네 토막을 다 본다.
	if (HEAP_PROBE_EVERY > 1 && (wholeFrame % HEAP_PROBE_EVERY) != 0)
		return;

	//둘 다 본다. 디버그 CRT 가 쓰는 힙과 윈도우가 주는 힙이 다르다.
	const bool crtOk = (_CrtCheckMemory() != 0);
	const bool winOk = (HeapValidate(GetProcessHeap(), 0, NULL) != 0);

	if (crtOk && winOk)
		return;

	told = true;

	FILE* fp = fopen("heap_probe.txt", "a");

	if (fp) {
		fprintf(fp, "처음 깨진 자리 : %s\n", where);
		fprintf(fp, "  프레임 %d / wholeFrame %d\n", (int)frame, (int)wholeFrame);
		fprintf(fp, "  drawHandle %d  curMenu %d  keyHandle %d\n",
			(int)drawHandle, (int)curMenu, (int)keyHandle);
		fprintf(fp, "  CRT %s  WIN %s\n",
			crtOk ? "멀쩡" : "깨짐", winOk ? "멀쩡" : "깨짐");
		fclose(fp);
	}

	CCLOG("HEAP BROKEN at %s (frame %d, drawHandle %d)",
		where, (int)frame, (int)drawHandle);
}
#else
void HeapProbe(const char*) {}
#endif

#include "UiFrameProfile.inc"
void Core::Run(float delta) {
 AdaptiveUi::inputCore=this;AdaptiveUi::beginFrame();
	UiFrameProfile::Sample uiFrameSample;
	HeapProbe("프레임 머리");
	LobbySkyUpdate(delta);RailDayUpdate(delta);
	StageBgUpdate(delta);
	if (drawHandle == MD_PLAY) {
		BattleMobileCastleUpdate(delta);
	}

	int i;
	//항상 현재 시간을 세팅해 준다.
	currentTimeStamp = MC_knlCurrentTimeStamp();


	//서버 통신을 한 칸 굴린다. 요청이 없으면 아무것도 안 한다.
	//SaveGame()이 표시해 둔 저장도 여기서 묶여 나간다.
	if (!netBootStarted && drawHandle == MD_TITLE && !getenv("CS_MERGE_REVIEW")) {
		netBootStarted = true;
		NetBootstrapBegin();
	}

	if (netBootStarted)
		NetUpdate();
        AsyncSiege::tick();
        SocialHub::tick();
	SocialAuth::tick();
	if(drawHandle==MD_TITLE&&SocialAuth::busy())netBooted=false;
	Mailbox::tick();
	static bool maintenanceDuringBoot=false;
	if(!netBooted&&Mailbox::maintenance())maintenanceDuringBoot=true;
	if(maintenanceDuringBoot&&!Mailbox::maintenance()){maintenanceDuringBoot=false;netBooted=false;NetBootstrapBegin();}

	HeapProbe("통신 뒤");

	//---- 부팅이 아직 안 끝났다 ----
	//
	//로그인과 첫 로드가 끝나야 robin 이 채워진다. 그 전에 아래를 돌리면
	//빈 robin 으로 한 판이 그려진다. 예전에는 init() 안에서 파일로 즉시
	//끝났으므로 이 자리가 필요 없었다.
	//
	//기다리는 동안은 그냥 돌아간다. 화면은 직전 그림 그대로다. 로딩 화면을
	//제대로 붙이는 것은 여기에 그리면 된다.
	if (netBootStarted && !netBooted) {
		int netResult = NetBootstrapPoll();

		if (netResult == NETRESULT_NONE) {
			//약관을 기다리는 동안에는 타이틀과 약관 UI를 계속 그리고 입력도
			//받는다. 그 밖의 화면으로는 아직 갈 수 없다.
			if (drawHandle != MD_TITLE)
				return;
		}
		else {

			netBooted = true;

		if (netResult == NETRESULT_OK) {
			//서버가 준 값이 robin에 이미 들어가 있다. 나머지를 세운다.
			LoadGameAfterNet();Funnel::Mark(Funnel::LoginReady);
		}
		else if (!SocialAuth::session&&LoadFile(SAVEFILE, saveMem, sizeof(ROBINDATA))) {
			//서버에는 없는데 예전 save.dat이 있다. 한 번만 옮겨 담는다.
			//다음 저장부터는 서버(=새 형식)로만 나간다. save.dat은 그대로
			//남겨두므로 문제가 생기면 되돌릴 수 있다.
			CCLOG("NetBootstrap: 서버에 없다. 예전 save.dat을 옮겨 담는다");
			LoadGame();
			NetMarkDirty();
			NetFlush();
		}
		else {
			NewGame();
			if(SocialAuth::session){NetMarkDirty();NetFlush();}
		}
		}
	}

#ifdef GAMEDEBUG
 if(getenv("CS_QA_MAINTENANCE_BOOT")&&Mailbox::maintenance()){
  static bool observed=false;
  const char* account=getenv("CS_QA_ACCOUNT_PATH");
  const char* maintenancePath=getenv("CS_CASTLE_REVIEW_PATH");
  if(!observed&&account&&maintenancePath&&std::string(account).find("/output/reward-restart/")!=std::string::npos){
   for(int i=0;i<touchIndex;++i)if(touchRect[i][4]==1900000805){
    observed=true;
    CastleReviewTrace(touchIndex==1&&Mailbox::modal()?"PASS real maintenance bootstrap exposes only retry and blocks gameplay":"FAIL maintenance bootstrap exposes gameplay");
    cocos2d::Touch pointer;pointer.setTouchInfo(982,touchRect[i][0]+touchRect[i][2]/2,DY-touchRect[i][1]+touchRect[i][3]/2);
    onTouchBegan(&pointer,nullptr);onTouchEnded(&pointer,nullptr);
    cocos2d::utils::captureScreen([](bool ok,const std::string&){const char* path=getenv("CS_CASTLE_REVIEW_PATH");if(path){std::ofstream f(std::string(path)+"maintenance-observed.txt");f<<(ok?"1":"0");}CastleReviewTrace(ok?"PASS maintenance bootstrap capture":"FAIL maintenance bootstrap capture");},std::string(maintenancePath)+"maintenance-boot.png");
    break;
   }
  }
 }
 if(getenv("CS_QA_NET_POINTER_BOOT")){
  static int bootReviewFrames=0;++bootReviewFrames;
  if(bootReviewFrames%120==0)CCLOG("QA transport boot draw=%d menu=%d pending=%d busy=%d targets=%d running=%d refresh=%d entrance=%.2f boot=%d disabled=%d",drawHandle,curMenu,NetLoginChoicePending(),TitleLoginBusy(),touchIndex,running,mustRefresh,titleEntranceClock,netBooted,touchDisable);
  if(bootReviewFrames==240&&drawHandle==MD_TITLE&&!netBooted)if(const char* path=getenv("CS_CASTLE_REVIEW_PATH"))cocos2d::utils::captureScreen([](bool,const std::string&){},std::string(path)+"transport-title.png");
 }
 if(getenv("CS_QA_NET_POINTER_BOOT")&&drawHandle==MD_TITLE&&NetLoginChoicePending()&&!TitleLoginBusy()){
  const char* account=getenv("CS_QA_ACCOUNT_PATH");
  if(account&&(std::string(account).find("/output/reward-restart/")!=std::string::npos||std::string(account).find("/output/rail-story/")!=std::string::npos||std::string(account).find("/output/growth-journey/")!=std::string::npos||std::string(account).find("/output/async-siege/")!=std::string::npos||std::string(account).find("/output/store-review/")!=std::string::npos||std::string(account).find("/output/social-hub/")!=std::string::npos)){
   for(int target=touchIndex-1;target>=0;--target)if(touchRect[target][4]==TOUCH_FUNC_TITLE_LOGIN_GUEST){
    static int attempts=0;if(attempts++<3)CCLOG("QA guest Core input disabled=%d key=%d target=%d",touchDisable,keyHandle,touchRect[target][4]);
    cocos2d::Touch pointer;pointer.setTouchInfo(981,touchRect[target][0]+touchRect[target][2]/2,DY-touchRect[target][1]+touchRect[target][3]/2);
    onTouchBegan(&pointer,nullptr);onTouchEnded(&pointer,nullptr);break;
   }
  }
 }
#endif
	TitleLoginStep(netBooted);
 if(netBooted){
  static int observedMenu=-1;const int displayed=popUpCnt>0?curMenu:-1;
  if(displayed!=observedMenu){observedMenu=displayed;
   if(displayed==MENU_SHOP)Funnel::Mark(Funnel::ShopOpen);
   if(displayed==MENU_CASTLE)Funnel::Mark(Funnel::CastleOpen);
   if(displayed==MENU_BOSSRAID||displayed==MENU_RAID)Funnel::Mark(Funnel::RaidOpen);
  }
 }
    UpdateGameBgm();
	if(netBooted&&!SocialHubIsOpen()){CastleTutorialUpdate();RailStoryUpdate();CastleConstructionUpdate();}
	// Opt-in QA drives real release dispatch and checks the deferred popup stack.
	if(netBooted)NicknameUi::qaStep(this);
 if(netBooted)AsyncSiegeReviewStep();
 if(netBooted)SocialHubReviewStep();
 if(netBooted)LiveOpsReadonlyReviewStep(this);
	//결제를 한 칸 굴린다. 스토어 답을 받고, 못 보낸 영수증을 다시 보낸다.
	//
	//부팅 뒤에 둔다. 그 전에는 토큰이 없어서 보내봐야 거절당하고, 무엇보다
	//robin 이 아직 안 채워져 있다. 서버가 준 판으로 덮는 것이 결제의 마무리라
	//그 전에 도착하면 빈 판을 덮게 된다.
	if (netBooted&&!SocialHub::holding())
		IapUpdate();
	if (!getenv("CS_SOCIAL_REVIEW") && !getenv("CS_MAILBOX_REVIEW") && (netBooted||(getenv("CS_CASTLE_INTERIOR_PARTS_REVIEW")&&drawHandle!=MD_LOGO)) && !getenv("CS_QUIET_CARD_REVIEW") && !getenv("CS_CURRENT_CANNON_ICON_REVIEW") && !getenv("CS_COMPACT_EQUIPMENT_REVIEW") && !getenv("CS_HERO_ALLIES_AUDIT")) CastleMenuReviewStep();


	//콘텐츠 갱신을 한 칸 굴린다. 네트워크는 HttpClient 가 자기 실에서 하므로
	//여기서 안 막힌다. 받은 것은 staging 에 쌓이고 반영은 다음 부팅 때 한다.
	ContentUpdateStep();

	//상태가 바뀔 때만 한 줄 남긴다. 매 프레임 찍으면 로그가 묻힌다.
	{
		static int sSeen = -1;
		int done = 0, total = 0;
		int now = ContentPoll(&done, &total);

		if (now != sSeen) {
			sSeen = now;

			if (now == CONTENT_DOWNLOADING)
				CCLOG("Content: 받는 중 %d/%d", done, total);
			else if (now == CONTENT_READY)
				CCLOG("Content: 다 받았다. 다음에 켜면 새 콘텐츠로 시작한다");
		}
	}

	if (wholeFrame % FRAMEPER == 0) {
		//프레임 정리.
		//풀 커서 초기화와 스프라이트 상태 복원은 렌더 방식과 무관하게 항상 해야 한다.
		//씬에서 떼어내는 작업(removeChild)만 레거시 직접 렌더일 때 필요하다.
		//화면버퍼 모드에서는 애초에 씬에 붙이지 않고 visit()으로 타겟에 기록하기 때문이다.
		{
			if (!screenBuffer) {
				for (i = 0; i < TOTALBUFFER; i++) {
					curScene->removeChild(bufferTexture[BUFFER_PLAY + i]);
				}
			}

			curBufferCnt = 0;
			memset(&curBufferSpriteArr, 0, sizeof(curBufferSpriteArr));
			memset(&sameBufferSpriteCur, 0, sizeof(sameBufferSpriteCur));
			// Unused legacy lookup table: no per-frame writes to its large storage.

			if (!screenBuffer) {
				for (i = 0; i < totalFontLabelCnt; i++) {
					curScene->removeChild(fontLabel[i]);
				}
			}
			BeginFontLabelFrame();
			curFontLabelCnt = 0;
			memset(&curFontLabelArr, 0, sizeof(curFontLabelArr));
			memset(&sameFontLabelCur, 0, sizeof(sameFontLabelCur));
			// Label history is bounded at frame boundaries; current-frame slots stay stable.

			if (!screenBuffer) {
				for (i = 0; i < curTextLabelCnt; i++) {
					curScene->removeChild(textLabel[curTextLabelArr[i]]);
				}
			}
			curTextLabelCnt = 0;
			memset(&curTextLabelArr, 0, sizeof(curTextLabelArr));
			memset(&sameTextLabelCur, 0, sizeof(sameTextLabelCur));
			// Unused legacy text lookup table.

			auto* defaultSpriteProgram=GLProgramCache::getInstance()->getGLProgram(GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP);
			for (i = 0; i < curRenderCnt; i++) {

				if (!screenBuffer)
					curScene->removeChild(renderSprite[curRenderSpriteArr[i]], false);

				auto* pooled=renderSprite[curRenderSpriteArr[i]];
				// Sprite setters invalidate transforms/colors even when unchanged.
				// Restore exactly the same defaults without rewriting every mesh.
				if(pooled->getScaleX()!=1.f||pooled->getScaleY()!=1.f)pooled->setScale(1.f);
				if(pooled->isFlippedX())pooled->setFlippedX(false);
				if(pooled->getRotationSkewX()!=0||pooled->getRotationSkewY()!=0)pooled->setRotation(0);
				if(pooled->getOpacity()!=EMPTY)pooled->setOpacity(EMPTY);
				if(pooled->getGLProgram()!=defaultSpriteProgram)pooled->setGLProgram(defaultSpriteProgram);
				pooled->setBlendFunc(BLEND_ORIGIN);
				if(pooled->getColor()!=Color3B::WHITE)pooled->setColor(Color3B::WHITE);
			}
			curRenderCnt = 0;
			memset(&curRenderSpriteArr, 0, sizeof(curRenderSpriteArr));
			memset(&sameRenderSpriteCur, 0, sizeof(sameRenderSpriteCur));
			// Append-only pool lookup survives frames; clear cursors, not the map.

		}


		//밀려 있는 뗌(release)을 먼저 비워낸다. 실제 동작은 RELEASEEXEC 빌드에서
		//ReleaseCore()가 하고(TalkKey/PlayKey/...), 누름은 KeyCore()가 상태만 정리한다.
		//예전에는 이 둘이 else로 묶여 있어 같은 프레임에 누름이 있으면 뗌이 밀렸는데,
		//밀린 뗌은 다음 누름 때 KeyCore() 첫 줄이 그냥 버려버린다(is_key_released = false).
		//그래서 연타하면 탭이 통째로 사라져 대사가 안 넘어가고 튜토리얼이 멈춰 보였다.
		//뗌과 누름은 서로 다른 사건이므로 한 프레임에 둘 다 처리해도 된다.
		if (!SocialHubIsOpen() && !Mailbox::modal() && !SocialAuth::modal() && is_release_finished == false && is_key_released == true && scDir == SCROLL_NOTHING)
			ReleaseCore();

		if (!SocialHubIsOpen() && !Mailbox::modal() && !SocialAuth::modal() && (isTouchKey == TOUCH_DRAG || (is_press_finished == false && is_key_pressed == true))) {

			KeyCore();

			if (isTouchKey == TOUCH_PRESS)
				is_touchkey_pressed = false;
			if (touchModeOld && (systemKey == AVK_5 || systemKey == AVK_CLR)) {
				touchMode = touchModeOld;
				touchModeOld = null;
			}
		}

		if(!SocialHubIsOpen()&&!Mailbox::modal()&&!SocialAuth::modal()){
		RefreshQuestTime();
        EarlyProgressionUpdate(delta);
        CastleRepairUpdate();
		RefreshHeartTime();
		if (!MergeRouletteActive()) RefreshEnemyTime();
		}

		bool drawThisFrame = (running == true);
		if(TitleLoginBusy())drawThisFrame=true;
#ifdef GAMEDEBUG
		//System dialogs can pause the normal game-running flag while the title
		//debug preview remains visible.  Its wheel animation still needs a frame.
		if (drawHandle == MD_TITLE && TitleCastleDebugActive())
			drawThisFrame = true;
#endif
		if (drawThisFrame) {
			uiFrameSample.Mark("update-reset");
			//한 프레임의 모든 드로우를 화면버퍼에 모은 뒤 한 번만 화면에 표시한다.
			HeapProbe("그리기 직전");
			BeginScreenBuffer();
			AdaptiveUi::drawBackdrop();
			PaintClet(0, DY, DX, DY);
			AdaptiveUi::drawSwitch();
			uiFrameSample.Mark("paint");
			EndScreenBuffer();
			uiFrameSample.Mark("end-buffer");
			HeapProbe("그린 뒤");
		}

	}

	wholeFrame++;
}


void DoubleBuffering(int drawHandleIdx)
{
	int temprx = rx;
	
	offX = 0;
	offY = 0;

	LoadingDraw();

	//배경/타일을 오프스크린 버퍼에 미리 그려 둔다.
	//화면버퍼가 열려 있는 중에 호출되므로 PushRenderTarget이 상위 타겟을 저장·복원한다.
	//doubleBuffer가 꺼진 빌드에서는 기존처럼 현재 타겟(화면)에 바로 그린다.
	if (doubleBuffer) {
		PushRenderTarget(bufferTexture[BUFFER_PLAY], bufferLayer[BUFFER_PLAY], true);
		DrawBg(robinmap, STATUSWIN_Y, 1.0f);
		PopRenderTarget();

		PushRenderTarget(bufferTexture[BUFFER_TILE], bufferLayer[BUFFER_TILE], true);
		DrawTile(robinmap, 0, 1.0f);
		PopRenderTarget();
	}
	else {
		DrawBg(robinmap, STATUSWIN_Y, 1.0f);
		DrawTile(robinmap, 0, 1.0f);
	}

	SetSectionClip(0, STATUSWIN_Y, DX, STATUSWIN_Y - STATUSWIN_Y2, false);
	rx = 0;
	
	rx = temprx;
	UnSectionClip(false);

}

bool PhoneViewportCaptureDraw();
void PaintClet(int x, int y, int w, int h)
{
    if(PhoneViewportCaptureDraw())return;
    if(TitleBrandReviewDraw())return;

	// Separate TURNRPG loop: never run Play()/GridTest or realtime combat beneath it.
	if (getenv("CS_MERGE_REVIEW") && !getenv("CS_ALL_MENU_REVIEW") && drawHandle==MD_TITLE && !MergeRouletteActive()) {
		if (getenv("CS_MERGE_SIEGE_REVIEW")) MergeRouletteBeginSiege();
		else if((getenv("CS_DEFENSE_REVIEW")||getenv("CS_DEFENSE_SAMPLE"))&&!getenv("CS_TURN_MODE")){
            MergeRouletteSetDefenseEventAvailable(0,true);MergeRouletteBeginDefenseEvent(0);
        }else MergeRouletteBeginMode(TURNRPG);
	}
    if(getenv("CS_MERGE_REVIEW")&&getenv("CS_EARLY_PROGRESSION_REVIEW")){MergeRouletteEarlyProgressionReview();return;}
	if (MergeRouletteActive()) { MergeRouletteDraw(); HitZoomPause();if(!MergeRouletteIsDefenseMode())CastleTutorialDraw();HitZoomResume(); return; }   //전투판 위에도 튜토리얼 안내를 그린다
	int i, j;
	//아래에서 MD_NEWCOLLECTION/MD_NEWCARD일 때만 값을 잡는데, MD_STAGECLEAR의
	//StageInfoDraw()도 이 값을 배율로 받는다. 그 경로에서는 초기화도 안 된 값이었다.
	float zoom = 1.0f;
	/*
	if (refreshRate < FPS) {
		Director::getInstance()->setAnimationInterval(1.0f / refreshRate);
		refreshRate = FPS;
	}
	else
		Director::getInstance()->setAnimationInterval(1.0f / refreshRate);
	*/
	clearFrame = Max(clearFrame - 1, 0);

	if (MC_knlCurrentTime() - clearFrame > 300 + touch * 100) {
		for (i = PLAYER; i < TOTALCHAR; i++)
			memset(ao[i].pressedKey, 0, sizeof(ao[i].pressedKey));
	}

	if (MC_knlCurrentTime() - releaseClearFrame > 300 + touch * 100)
		releasedKey = 0;

	if (scRecoveryFrameX > 0) {
		if (scX > 0) {
			scX -= Max(TSIZE * 2 * _2X - scRecoveryFrameX * 2 * _2X, 1 * _2X);
			scRecoveryFrameX++;
			if (scX < 0)
				scX = 0;
		}
		else if (scX < 0) {
			scX += Max(TSIZE * 2 * _2X - scRecoveryFrameX * 2 * _2X, 1 * _2X);
			scRecoveryFrameX++;
			if (scX > 0)
				scX = 0;
		}
		else
			scRecoveryFrameX--;

		if (scX == 0 && scY[curMenu] == 0)
			scRecoveryFrameX = 0;
	}

	if (scAccelY) {
		switch (curMenu) {
		default:
			scY[curMenu] -= scAccelY;
			scAccelY = scAccelY * 4 / 5;
			break;
		//위로 스크롤
		case MENU_PLAY:
			scY[curMenu] += scAccelY;

			scAccelY = scAccelY * 4 / 5;
			break;
		}


		if (scAccelY == 0) {
			scRecoveryFrameY = 1;

			// Only the reverse-scrolling castle list snaps to castle-sized pages.
			// Other menus own their scroll ranges and may report zero content height.
			if (curMenu == MENU_PLAY) {
				const int pages = gTotalCastle + 1;
				const int divisor = pages > 0 ? GetScrollDy(curMenu) / pages : 0;
				if (divisor > 0) {
					const float fIndex = -(float)scY[curMenu] / (float)divisor;
					const int maxCastleIndex = Max(0, scT[curMenu] / divisor);
					nearestIndex = Max(0, Min(maxCastleIndex, (int)floorf(fIndex + 0.5f)));
					snapTargetY[curMenu] = -nearestIndex * divisor;
				} else {
					nearestIndex = 0;
					snapTargetY[curMenu] = 0;
				}
			}
		}
	}

	if (scRecoveryFrameY > 0) {
		switch (curMenu) {
		default:
			if (scY[curMenu] < 0) {
				scY[curMenu] += Max(TSIZE * 2 - scRecoveryFrameY * _2X, 1 * _2X);
				scRecoveryFrameY++;
				if (scY[curMenu] > 0)
					scY[curMenu] = 0;
			}

			if (scY[curMenu] > scT[curMenu]) {
				scY[curMenu] -= Max(TSIZE * 2 - scRecoveryFrameY * _2X, 1 * _2X);
				scRecoveryFrameY++;
				if (scY[curMenu] < scT[curMenu])
					scY[curMenu] = scT[curMenu];
			}
			break;
		//위로 스크롤
		case MENU_PLAY:
			//이건 맨 하단
			if (scY[curMenu] > 0) {
				scY[curMenu] -= Max(TSIZE * 2 * _2X - scRecoveryFrameY * 2 * _2X, 1 * _2X);
				scRecoveryFrameY++;
				if (scY[curMenu] < 0)
					scY[curMenu] = 0;
			}
			//이건 맨 상단
			else if (scY[curMenu] < -scT[curMenu]) {
				scY[curMenu] += Max(TSIZE * 2 * _2X - scRecoveryFrameY * 2 * _2X, 1 * _2X);
				scRecoveryFrameY++;
				if (scY[curMenu] > -scT[curMenu])
					scY[curMenu] = -scT[curMenu];
			}
			//이건 중단으로 여기서 세팅을 해줘야 함
			else {
				int target = snapTargetY[curMenu];

				int dir = 0;
				if (target < scY[curMenu])      dir = -1; // 위로 올리기 (Y 감소)
				else if (target > scY[curMenu]) dir = 1;  // 아래로 내리기 (Y 증가)

				int step = Max(TSIZE * 2 * _2X - scRecoveryFrameY * 2 * _2X, 1 * _2X);
				int nextY = scY[curMenu] + dir * step;

				bool reached = false;
				if (dir < 0 && nextY <= target)       reached = true;
				else if (dir > 0 && nextY >= target)  reached = true;
				else if (dir == 0 || scY[curMenu] == target) reached = true;

				if (reached) {
					scY[curMenu] = target;
					scRecoveryFrameY = 0;  // 스냅 끝
				}
				else {
					scY[curMenu] = nextY;
					scRecoveryFrameY++;
				}
			}
			break;
		}

		if (scY[curMenu] == 0)
			scRecoveryFrameY = 0;
	}

	if (autoScroll) {
		autoScrollGap = autoScroll - scY[curMenu];
		if (autoScrollGap < 0)
			scY[curMenu] += Min(-TSIZE, autoScrollGap);
		else
			scY[curMenu] += Min(TSIZE, autoScrollGap);

		switch (curMenu) {
		default:
			if (Abs(autoScroll - scY[curMenu]) < TSIZE) {
				scY[curMenu] = autoScroll;
				autoScroll = 0;
			}
			break;
		}

	}

	if (effect.shake) {
		offX = (8 - effect.shake) * DIR(effect.shake % 2) * _2X;
		effect.shake++;

		if (effect.shake == 8) {
			effect.shake = 0;
			offX = 0;
		}
	}

	effect.sound = -1;
	touchIndex = 0;//인덱스 초기화
	swipeIndex = 0;

	//팝업이 걸어 둔 터치 잠금도 여기서 푼다. ResetRectPoint 를 부르지 않는
	//화면(타이틀 등)으로 넘어가면 잠금이 남아 아무것도 안 눌렸다.
	gTouchRectLocked = false;
 GameDetailBeginFrame();

	//동료 편성 안내(장착 -> 편성칸 연출 -> 뒤로가기 -> 성 위 등장)의 시간 진행.
	//터치 제한을 정하기 전에 돌려야 이번 프레임의 단계로 제한이 걸린다.
	TutorialCrewStepUpdate();
	TutorialEquipStepUpdate();

	//터치영역을 새로 쌓기 전에 튜토리얼 제한을 정해둔다. 이 프레임에 등록되는
	//모든 SetRectPoint()가 같은 기준으로 걸러진다.
	gTutorialTouchFunc = GetTutorialTouchFunc();

#if DUMP_CMF_PNG
	//캐릭터 그림 뽑기.
	//
	//로고 화면에서 텍스처를 단계별로 올린다(LogoDraw 의 case 1~40).
	//그 전에 그리면 sprite[] 가 비어 있어 죽는다. 로고를 벗어난 뒤부터
	//뽑고, 다 뽑을 때까지 게임은 돌리지 않는다.
	//
	//mustRefresh 안쪽에 두지 않는다. 그 조건은 화면이 바뀔 때만 참이라
	//한 장 뽑는 데 몇 초씩 걸릴 수 있다.
	//어디까지 왔는지 한 번씩 알려 준다. 안 뽑히면 이 줄로 원인을 안다.
	{
		static int lastHandle = -1;

		if (drawHandle != lastHandle) {
			lastHandle = drawHandle;
			CCLOG("[DUMP] 화면 %d (로고는 %d). netBooted=%d",
				drawHandle, (int)MD_LOGO, (int)netBooted);
		}
	}

	//return 하지 않는다.
	//
	//전에는 여기서 곧바로 돌아갔다. 그러면 아래에 있는 프레임 뒷정리를
	//건너뛴다. 그 자리가 스프라이트 풀(sameRenderSpriteCur, curRenderCnt)을
	//비우는 곳이라, 안 비우면 풀이 꽉 차서 그 뒤로는 그리라고 해도 아무
	//것도 안 그려진다. 판은 앞의 그림을 그대로 들고 있고, 그것이 다음
	//장으로 저장된다.
	//
	//실제로 492 장 중 서로 다른 그림이 355 장뿐이었다. 42 장이 똑같은
	//묶음도 있었는데, 서로 다른 몬스터인데도 한 장으로 나온 것이다.
	if (drawHandle != MD_LOGO)
		DumpCmfStep();
#endif

	//버튼 눌림/튀어오름을 한 칸 진행시킨다. 터치영역을 다시 등록하기 전에
	//돌려야 이번 프레임에 그리는 버튼이 지금 상태로 그려진다.
	UpdateButtonPress();
#if defined(_DEBUG)
    if(getenv("CS_QA_CASTLE_EFFECTS")&&netBooted){MergeRouletteCastleEffectsReview();return;}
#endif

#ifdef GAMEDEBUG
	//The title castle preview contains animated running gear.  Ordinary title
	//screens only redraw after input, so explicitly keep this debug preview
	//refreshing while it is open.
	if (drawHandle == MD_TITLE && TitleCastleDebugActive())
		mustRefresh = true;
#endif

	// Asset-only review uses loaded textures without requiring login/terms or
	// changing player progress. Draw after the previous frame has been cleared.
	if(getenv("CS_CASTLE_REVIEW_PATH") && (getenv("CS_QUIET_CARD_REVIEW") || getenv("CS_CURRENT_CANNON_ICON_REVIEW") || getenv("CS_COMPACT_EQUIPMENT_REVIEW") || getenv("CS_HERO_ALLIES_AUDIT"))
		&& (drawHandle==MD_TITLE || netBooted)) {
		CastleMenuReviewStep();
		return;
	}
	if(getenv("CS_MAILBOX_REVIEW")&&(drawHandle==MD_TITLE||netBooted)){Mailbox::review(0);return;}
	if(getenv("CS_SOCIAL_REVIEW")&&(drawHandle==MD_TITLE||netBooted)){SocialAuth::review(0);return;}
#ifdef GAMEDEBUG
 if(getenv("CS_QA_ACCOUNT_DELETE")&&netBooted){SocialAuth::reviewAccount();return;}
#endif
	// Render inside the normal screen-buffer/pool lifecycle. Simulation and
	// economic settlement resume after the modal closes, using real timestamps.
	if(NicknameUi::reviewing()&&NicknameUi::active()){NicknameUi::draw();return;}
	if(Mailbox::maintenance()&&drawHandle!=MD_LOGO){Mailbox::draw();return;}
	if(SocialAuth::modal()&&drawHandle!=MD_LOGO){SocialAuth::draw();return;}
	if(Mailbox::modal()&&drawHandle!=MD_LOGO){Mailbox::draw();return;}
	if(NicknameUi::active()){NicknameUi::draw();return;}
 if(SocialHubDraw())return;
 if(AsyncSiegeDraw()){
#ifdef GAMEDEBUG
  // Existing battle regressions now enter through the real menu and its
  // practice button, rather than bypassing the unified lobby entry.
  if(getenv("CS_RAIL_STORY_REVIEW")&&(getenv("CS_QA_MODE_HANDOFF")||getenv("CS_QA_PVP_CANNON")||getenv("CS_QA_PVP_GUIDE_EARLY")||getenv("CS_QA_PVP_PARTY")||getenv("CS_QA_PVP_MELEE")||getenv("CS_QA_PVP_FALLEN_PROFILE")||getenv("CS_QA_PVP_FORECAST_PROFILE")||getenv("CS_QA_PVP_PLAY")||getenv("CS_QA_PVP_CAPTAIN")))AsyncSiegeReviewPractice();
  if(getenv("CS_MERGE_REVIEW")&&getenv("CS_MODE_TUTORIAL_REVIEW"))AsyncSiegeReviewPractice();
#endif
  return;
 }
 if(GrowthJourneyDraw())return;
	if(TitleLoginBusy())mustRefresh=true;
	if (mustRefresh == true) {
		if (isScreenShot == false) {
			switch (drawHandle) {
			case MD_LOGO:
				LogoDraw();
				break;
			case MD_TITLE:
				TitleDraw();
				break;
			case MD_LOBBY:

				LobbyDraw();

				MergeRouletteLobbyDraw();
				break;
			case MD_PLAY:
			case MD_BATTLE:
				Play();

				//---- 성 격자 인벤토리 시험판 ----
				//
				//Play() 뒤에 부른다. 터치영역은 뒤에 등록한 것이 먼저
				//걸리므로(GetTouchFunc 가 끝에서부터 찾는다) 격자가
				//전투 버튼에 먹히지 않는다.
				//
				//시험이 끝나면 이 세 줄과 Func_Draw.cpp 의 블록을 지운다.
				HitZoomPause();
				GridTestDraw();
				StageBridgeHpDraw();
				StageFoeShotDraw();
				StageArtilleryDraw();
				StageRtDrawButton();
				HitZoomResume();

				//---- 출정 준비는 판 위에도 얹힌다 ----
				//
				//모험을 시작하면 판에 먼저 들어가고(GotoPlay) 그 위에 창을 열었다
				//(LoadoutSetOpen). 적과 적의 가방을 보고 짜라는 자리다. 그런데 그리는
				//손은 로비와 격돌에만 있었다 - 깃발만 서고 화면은 안 나왔다.
				//
				//그 바람에 기본 편성을 돌리는 LoadoutDefaultFill 이 영영 안 돌고(그
				//함수 안에 있다), 격자에 장비를 넣는 GridPlaceGear 는 "창이 닫히기"를
				//영원히 기다렸다. 가방이 비던 까닭이다.
				//
				//격자 뒤에 부른다 - 터치영역은 뒤에 등록한 것이 먼저 걸리므로, 창이
				//열려 있으면 그 손이 먼저 받아야 한다.
				LoadoutDraw();

				if (curMenu == MENU_PLAY) {
					for (i = 0; i < M_ROULETTEUP; i++)
						AudioEngine::setVolume(audioID[i], VOLUME_BGM);
				}
				else {
					for (i = 0; i < M_ROULETTEUP; i++)
						AudioEngine::setVolume(audioID[i], VOLUME_BGM_MUTE);
				}
				break;
			case MD_PVP:
				Play();
				break;
			case MD_RAID:
				Play();
				break;
			case MD_BOSSRAID:
				Play();
				break;
			case MD_DEMO:
				Demo();
				break;
			case MD_ALERT:
				AlertDraw();
				break;
			case MD_GACHA:
                ++frame;MemRect(0,DY,DX,DY,0x080716);
				GachaDraw();
				break;
			case MD_STAGECLEAR:
				Play();
				ResetRectPoint();
				effect.color2 = COLOR_BLACK;
				break;
			case MD_BATTLELOADING:
				BattleLoadingUpdate();
				BattleLoadingDraw();
				break;
			}
		}

		//mustRefresh = false;
	}


	//아이템 효과가 나오면
	for (i = 0; i < TOTALITEMMARK; i++) {
		if (itemMark[i].frame > 0) {
			GotoPosition(itemMark[i].targetX, itemMark[i].targetY, i, 16 * _2X, ICONMARK_ITEM);

			if (itemMark[i].alpha) {
				SetAlpha(Max(0, 32 - itemMark[i].alpha));

				if (itemMark[i].alpha < TRANSPARENCY_MAX)
					itemMark[i].alpha++;

				SetAlpha(32);
			}

			if ((itemMark[i].targetX - itemMark[i].x) * (itemMark[i].targetX - itemMark[i].x) + (itemMark[i].targetY - itemMark[i].y) * (itemMark[i].targetY - itemMark[i].y) < (16 * _2X) * (16 * _2X)) {
				PlayMusic(M_COIN);
				switch (itemMark[i].icon) {
				case ICON_GOLD:
					break;
				default:
					boxOpenFrame = 3;
					break;
				}
				memset(&itemMark[i], 0, sizeof(ICONMARK));
			}
			else {
				itemMark[i].frame++;
				if (itemMark[i].alpha < TRANSPARENCY_MAX)
					switch (itemMark[i].icon) {
					case ICON_GOLD:
						DrawIcon(ICON_GOLD + itemMark[i].frame % GOLDICONFRAME, itemMark[i].x, itemMark[i].y, _3X, false, false, false, true);
						DrawNeutral(OBJ_ITEM0 + itemMark[i].frame % 4, itemMark[i].x + 24 * _2X, itemMark[i].y - 36 * _2X, 0, 2);
						break;
					default:
						DrawImage(itemMark[i].imageDx, itemMark[i].imageDy, itemMark[i].imageOffX, itemMark[i].imageOffY, itemMark[i].x, itemMark[i].y, false, false, false, false, false, 2.0f, sprite[itemMark[i].resNum], itemMark[i].resNum);
						DrawNeutral(OBJ_ITEM0 + itemMark[i].frame % 4, itemMark[i].x + 16 * _2X, itemMark[i].y - 32 * _2X, 0, 2);
						break;
					}
			}

			SetAlpha(32);
		}
	}

	if (soulMark.frame2 > 0) {
		GotoPosition(soulMark.targetX2, soulMark.targetY2, false, soulMark.speed2, ICONMARK_SOUL);

		soulMark.speed2 += soulMark.speedIncrement2;
		soulMark.zoom2 += soulMark.zoomIncrement2;

		if (soulMark.speed2 < 8 * _2X)
			soulMark.speed2 = 8 * _2X;

		//만약 증가량이 0보다 크면
			//end보다 크면 end에서 멈춘다.
		if (soulMark.zoomIncrement2 > 0 && soulMark.zoom2 > soulMark.zoomEnd2)
			soulMark.zoom2 = soulMark.zoomEnd2;
		if (soulMark.zoomIncrement2 < 0 && soulMark.zoom2 < soulMark.zoomEnd2)
			soulMark.zoom2 = soulMark.zoomEnd2;

		if ((soulMark.targetX2 - soulMark.x) * (soulMark.targetX2 - soulMark.x) + (soulMark.targetY2 - soulMark.y) * (soulMark.targetY2 - soulMark.y) < 2 * soulMark.speed2 * soulMark.speed2 || soulMark.frame2 >= soulMark.waitingFrame2) {
		}
		else {
			soulMark.frame2++;
		}

		if (soulMark.attackStr > 0) {
			ao[ENEMY].x = xOffset + soulMark.x;
			ao[ENEMY].y = STATUSWIN_Y + (rh - 4) * TSIZE - (soulMark.y - 80 * _2X * ao[ENEMY].zoom) - ry;
			ao[ENEMY].defaultZoom = ao[ENEMY].zoom = soulMark.zoom;

			DrawCmfDetail(ao[ENEMY].cmf, ao[ENEMY].motion, ao[ENEMY].x, soulMark.y - 80 * _2X * ao[ENEMY].zoom, ao[ENEMY].dirF, ao[ENEMY].zoom, false, false);
		}

		DrawCmfDetail(CMF_NPC_HEART, soulMark.attackStr ? PO_C122_SPARK0 + robin.playtime / MOTIONDIV % 8 : 0, soulMark.x, soulMark.y, LEFT, soulMark.zoom2, false, false);


	}
	else if (soulMark.frame > 0) {
		GotoPosition(soulMark.targetX, soulMark.targetY, false, soulMark.speed, ICONMARK_SOUL);

		soulMark.speed += soulMark.speedIncrement;
		soulMark.zoom += soulMark.zoomIncrement;

		if (soulMark.speed < 8 * _2X)
			soulMark.speed = 8 * _2X;

		//만약 증가량이 0보다 크면
		//end보다 크면 end에서 멈춘다.
		if (soulMark.zoomIncrement > 0 && soulMark.zoom > soulMark.zoomEnd)
			soulMark.zoom = soulMark.zoomEnd;
		if (soulMark.zoomIncrement < 0 && soulMark.zoom < soulMark.zoomEnd)
			soulMark.zoom = soulMark.zoomEnd;

		if ((soulMark.targetX - soulMark.x) * (soulMark.targetX - soulMark.x) + (soulMark.targetY - soulMark.y) * (soulMark.targetY - soulMark.y) < 2 * soulMark.speed * soulMark.speed && soulMark.frame >= soulMark.waitingFrame) {
			//두번째 세팅이 있으면 
			if (soulMark.frame >= soulMark.waitingFrame) {
				soulMark.frame2 = 1;
			}
			else {
			}
		}
		else {
			soulMark.frame++;
		}

		if (soulMark.attackStr > 0) {
			ao[ENEMY].x = soulMark.x;
			ao[ENEMY].y = STATUSWIN_Y + (rh - 4) * TSIZE - (soulMark.y - 80 * _2X * ao[ENEMY].zoom) - ry;
			ao[ENEMY].defaultZoom = ao[ENEMY].zoom = soulMark.zoom;

			DrawCmfDetail(ao[ENEMY].cmf, ao[ENEMY].motion, ao[ENEMY].x, soulMark.y - 80 * _2X * ao[ENEMY].zoom, ao[ENEMY].dirF, ao[ENEMY].zoom, false, false);
		}

		DrawCmfDetail(CMF_NPC_HEART, soulMark.attackStr ? PO_C122_SPARK0 + robin.playtime / MOTIONDIV % 8 : 0, soulMark.x, soulMark.y, LEFT, soulMark.zoom, false, false);
	}

	//골드마크
	//커런시 효과가 나오면

	for (i = 0; i < TOTALGOLDALPHAMARK; i++) {
		//프레임2가 크면
		if (goldAlphaMark[i].frame2 > 0) {

			GotoPosition(goldAlphaMark[i].targetX2, goldAlphaMark[i].targetY2, i, goldAlphaMark[i].speed2, ICONMARK_GOLDALPHA);
			goldAlphaMark[i].speed2 += goldAlphaMark[i].speedIncrement2;
			goldAlphaMark[i].zoom2 += goldAlphaMark[i].zoomIncrement2;

			if (goldAlphaMark[i].speed2 < 8 * _2X)
				goldAlphaMark[i].speed2 = 8 * _2X;

			//만약 증가량이 0보다 크면
			//end보다 크면 end에서 멈춘다.
			if (goldAlphaMark[i].zoomIncrement2 > 0 && goldAlphaMark[i].zoom2 > goldAlphaMark[i].zoomEnd2)
				goldAlphaMark[i].zoom2 = goldAlphaMark[i].zoomEnd2;
			if (goldAlphaMark[i].zoomIncrement2 < 0 && goldAlphaMark[i].zoom2 < goldAlphaMark[i].zoomEnd2)
				goldAlphaMark[i].zoom2 = goldAlphaMark[i].zoomEnd2;

			if ((goldAlphaMark[i].targetX2 - goldAlphaMark[i].x) * (goldAlphaMark[i].targetX2 - goldAlphaMark[i].x) + (goldAlphaMark[i].targetY2 - goldAlphaMark[i].y) * (goldAlphaMark[i].targetY2 - goldAlphaMark[i].y) < 2 * goldAlphaMark[i].speed2 * goldAlphaMark[i].speed2 && goldAlphaMark[i].frame2 >= goldAlphaMark[i].waitingFrame2) {
				PlayMusic(M_COIN);
				switch (goldAlphaMark[i].icon) {
				case ICON_GOLD:
					break;
				default:
					boxOpenFrame = 3;
					break;
				}
				memset(&goldAlphaMark[i], 0, sizeof(ICONMARK));
			}
			else {
				goldAlphaMark[i].frame++;
				if (goldAlphaMark[i].alpha < TRANSPARENCY_MAX)
					switch (goldAlphaMark[i].icon) {
					case ICON_GOLD:
						DrawIcon(ICON_GOLD + goldAlphaMark[i].frame % GOLDICONFRAME, goldAlphaMark[i].x, goldAlphaMark[i].y, _3X, false, false, false, true);
						DrawNeutral(OBJ_ITEM0 + goldAlphaMark[i].frame % 4, goldAlphaMark[i].x + 24 * _2X, goldAlphaMark[i].y - 36 * _2X, 0, 2);
						break;
					default:
						DrawImage(goldAlphaMark[i].imageDx, goldAlphaMark[i].imageDy, goldAlphaMark[i].imageOffX, goldAlphaMark[i].imageOffY, goldAlphaMark[i].x, goldAlphaMark[i].y, false, false, false, false, false, 2.0f, sprite[goldAlphaMark[i].resNum], goldAlphaMark[i].resNum);
						DrawNeutral(OBJ_ITEM0 + goldAlphaMark[i].frame % 4, goldAlphaMark[i].x + 16 * _2X, goldAlphaMark[i].y - 32 * _2X, 0, 2);
						break;
					}
			}

			SetAlpha(32);
		}
		else if (goldAlphaMark[i].frame > 0) {
			GotoPosition(goldAlphaMark[i].targetX, goldAlphaMark[i].targetY, i, goldAlphaMark[i].speed, ICONMARK_GOLDALPHA);
			goldAlphaMark[i].speed += goldAlphaMark[i].speedIncrement;
			goldAlphaMark[i].zoom += goldAlphaMark[i].zoomIncrement;

			if (goldAlphaMark[i].speed < 8 * _2X)
				goldAlphaMark[i].speed = 8 * _2X;

			//만약 증가량이 0보다 크면
			//end보다 크면 end에서 멈춘다.
			if (goldAlphaMark[i].zoomIncrement > 0 && goldAlphaMark[i].zoom > goldAlphaMark[i].zoomEnd)
				goldAlphaMark[i].zoom = goldAlphaMark[i].zoomEnd;
			if (goldAlphaMark[i].zoomIncrement < 0 && goldAlphaMark[i].zoom < goldAlphaMark[i].zoomEnd)
				goldAlphaMark[i].zoom = goldAlphaMark[i].zoomEnd;

			if ((goldAlphaMark[i].targetX - goldAlphaMark[i].x) * (goldAlphaMark[i].targetX - goldAlphaMark[i].x) + (goldAlphaMark[i].targetY - goldAlphaMark[i].y) * (goldAlphaMark[i].targetY - goldAlphaMark[i].y) < 2 * goldAlphaMark[i].speed * goldAlphaMark[i].speed && goldAlphaMark[i].frame >= goldAlphaMark[i].waitingFrame) {
				//두번째 세팅이 있으면 
				if (goldAlphaMark[i].targetX2 != 0 || goldAlphaMark[i].targetY2 != 0) {
					goldAlphaMark[i].frame2 = 1;
				}
			}
			else {
				goldAlphaMark[i].frame++;
			}

			DrawGoldAlpha(goldAlphaMark[i].x, goldAlphaMark[i].y, goldAlphaMark[i].icon, FONT_GOLD_LARGE, goldAlphaMark[i].zoom, CENTER, false, false);
		}
	}

	
	//커런시 효과를 생성하는 함수
	for (i = 0; i < TOTALCURRENCYMARKARR; i++) {
		if (currencyMarkArr[i].frame > 0) {
			//amount는 총액이고 코인 iconMarkCnt개로 쪼개 뿌린다. 도착한 코인마다
			//자기 몫을 바에 더하므로(Core.cpp의 AddBar 호출) 몫의 합이 총액과 같아야 한다.
			//총액/개수로 나누면 2골드를 10개로 쪼갤 때 2/10 = 0이 되어 한 푼도 안 들어간다.
			//누적값의 차이로 구하면 나머지가 앞쪽 코인들에 실려 합이 정확히 총액이 된다.
			long long markTotal = currencyMarkArr[i].amount;
			int markCnt = currencyMarkArr[i].iconMarkCnt;
			int markIdx = currencyMarkArr[i].frame;	//1부터 iconMarkCnt까지
			long long markShare = markTotal;

			if (markCnt > 1)
				markShare = markTotal * markIdx / markCnt - markTotal * (markIdx - 1) / markCnt;

			SetCurrencyMark(currencyMarkArr[i].x, currencyMarkArr[i].y, currencyMarkArr[i].targetX, currencyMarkArr[i].targetY, currencyMarkArr[i].targetX2, currencyMarkArr[i].targetY2, currencyMarkArr[i].speed, currencyMarkArr[i].speedIncrement, currencyMarkArr[i].speed2, currencyMarkArr[i].speedIncrement2, currencyMarkArr[i].waitingFrame, currencyMarkArr[i].waitingFrame2, currencyMarkArr[i].icon, currencyMarkArr[i].moveAngle, markShare, currencyMarkArr[i].type, currencyMarkArr[i].zoom, currencyMarkArr[i].zoomEnd, currencyMarkArr[i].zoomIncrement, currencyMarkArr[i].zoom2, currencyMarkArr[i].zoomEnd2, currencyMarkArr[i].zoomIncrement2, currencyMarkArr[i].bar);

			if (currencyMarkArr[i].frame == currencyMarkArr[i].iconMarkCnt) {
				memset(&currencyMarkArr[i], 0, sizeof(currencyMarkArr[i]));
			}
			else
				currencyMarkArr[i].frame++;
		}
	}

	//카드가 나오면
	for (i = 0; i < TOTALREWARDMARK; i++) {
		if (rewardMark[i].frame2 > 0) {
			GotoPosition(rewardMark[i].targetX2, rewardMark[i].targetY2, i, rewardMark[i].speed2, ICONMARK_REWARD);
			rewardMark[i].speed2 += rewardMark[i].speedIncrement2;
			rewardMark[i].zoom2 += rewardMark[i].zoomIncrement2;


			//만약 증가량이 0보다 크면
			//end보다 크면 end에서 멈춘다.
			if (rewardMark[i].zoomIncrement2 > 0 && rewardMark[i].zoom2 > rewardMark[i].zoomEnd2)
				rewardMark[i].zoom2 = rewardMark[i].zoomEnd2;
			if (rewardMark[i].zoomIncrement2 < 0 && rewardMark[i].zoom2 < rewardMark[i].zoomEnd2)
				rewardMark[i].zoom2 = rewardMark[i].zoomEnd2;

			if ((rewardMark[i].targetX2 - rewardMark[i].x) * (rewardMark[i].targetX2 - rewardMark[i].x) + (rewardMark[i].targetY2 - rewardMark[i].y) * (rewardMark[i].targetY2 - rewardMark[i].y) < 2 * rewardMark[i].speed2 * rewardMark[i].speed2 && rewardMark[i].frame2 >= rewardMark[i].waitingFrame2) {
				rewardMark[i].x = rewardMark[i].targetX2;
				rewardMark[i].y = rewardMark[i].targetY2;
				

			}
			else {
				rewardMark[i].frame2++;
			}

			if (rewardMark[i].type == ITEM_CREW) {
				curStar = maxStar = enemyData[crewData[rewardMark[i].detail * CREWDATASIZE + CREWDATA_TYPE] * ENEMYDATASIZE + ENEMYDATA_STAR] + 1;
			}
			else {
				curStar = maxStar = GetItemStar(rewardMark[i].type, rewardMark[i].detail, rewardMark[i].grade);
			}

			DrawRewardCard(rewardMark[i].type, rewardMark[i].detail, rewardMark[i].grade, rewardMark[i].cooldown, rewardMark[i].amount, xOffset + rewardMark[i].x - (float)(REWARDCARDSIZE_X) / 2 * rewardMark[i].zoom2, rewardMark[i].y + (float)(REWARDCARDSIZE_Y) / 2 * rewardMark[i].zoom2, false, rewardMark[i].zoom2, rewardMark[i].cardFrame, rewardMark[i].newItem, true, curStar, maxStar, true, rewardMark[i].openFrame);

		}
		else if (rewardMark[i].frame > 0) {
			GotoPosition(rewardMark[i].targetX, rewardMark[i].targetY, i, rewardMark[i].speed, ICONMARK_REWARD);

			rewardMark[i].speed += rewardMark[i].speedIncrement;
			rewardMark[i].zoom += rewardMark[i].zoomIncrement;

			//만약 증가량이 0보다 크면
			//end보다 크면 end에서 멈춘다.
			if (rewardMark[i].zoomIncrement > 0 && rewardMark[i].zoom > rewardMark[i].zoomEnd)
				rewardMark[i].zoom = rewardMark[i].zoomEnd;
			if (rewardMark[i].zoomIncrement < 0 && rewardMark[i].zoom < rewardMark[i].zoomEnd)
				rewardMark[i].zoom = rewardMark[i].zoomEnd;

			if ((rewardMark[i].targetX - rewardMark[i].x) * (rewardMark[i].targetX - rewardMark[i].x) + (rewardMark[i].targetY - rewardMark[i].y) * (rewardMark[i].targetY - rewardMark[i].y) < 2 * rewardMark[i].speed * rewardMark[i].speed && rewardMark[i].frame >= rewardMark[i].waitingFrame) {
				rewardMark[i].x = rewardMark[i].targetX;
				rewardMark[i].y = rewardMark[i].targetY;

				if (rewardMark[i].targetX2 != 0 || rewardMark[i].targetY2 != 0) {
					rewardMark[i].frame2 = 1;
				}
				else {
					currencyEffect[rewardMark[i].type].iconFrame += CURRENCYMARKEFFECTFRAME;

					if (currencyEffect[rewardMark[i].type].endValue - currencyEffect[rewardMark[i].type].startValue <= 10)
						currencyEffect[rewardMark[i].type].totalFrame = currencyEffect[rewardMark[i].type].frame = 1;
					else if (currencyEffect[rewardMark[i].type].endValue - currencyEffect[rewardMark[i].type].startValue <= 100)
						currencyEffect[rewardMark[i].type].totalFrame = currencyEffect[rewardMark[i].type].frame = FPS;
					else if (currencyEffect[rewardMark[i].type].endValue - currencyEffect[rewardMark[i].type].startValue <= 1000)
						currencyEffect[rewardMark[i].type].totalFrame = currencyEffect[rewardMark[i].type].frame = FPS * 2;
					else if (currencyEffect[rewardMark[i].type].endValue - currencyEffect[rewardMark[i].type].startValue <= 10000)
						currencyEffect[rewardMark[i].type].totalFrame = currencyEffect[rewardMark[i].type].frame = FPS * 3;
					else if (currencyEffect[rewardMark[i].type].endValue - currencyEffect[rewardMark[i].type].startValue <= 100000)
						currencyEffect[rewardMark[i].type].totalFrame = currencyEffect[rewardMark[i].type].frame = FPS * 4;
					else
						currencyEffect[rewardMark[i].type].totalFrame = currencyEffect[rewardMark[i].type].frame = FPS * 5;

					//memset(&rewardMark[i], 0, sizeof(ICONMARK));
				}
			}
			else {
				rewardMark[i].frame++;
			}

			if (rewardMark[i].type == ITEM_CREW) {
				curStar = maxStar = enemyData[crewData[rewardMark[i].detail * CREWDATASIZE + CREWDATA_TYPE] * ENEMYDATASIZE + ENEMYDATA_STAR] + 1;
			}
			else {
				curStar = maxStar = GetItemStar(rewardMark[i].type, rewardMark[i].detail, rewardMark[i].grade);
			}

			DrawRewardCard(rewardMark[i].type, rewardMark[i].detail, rewardMark[i].grade, rewardMark[i].cooldown, rewardMark[i].amount, xOffset + rewardMark[i].x - (float)(REWARDCARDSIZE_X) / 2 * rewardMark[i].zoom, rewardMark[i].y + (float)(REWARDCARDSIZE_Y) / 2 * rewardMark[i].zoom, false, rewardMark[i].zoom, rewardMark[i].cardFrame, rewardMark[i].newItem, true, curStar, maxStar, true, rewardMark[i].openFrame);


		}
	}


	//커런시 효과가 나오면
	for (i = 0; i < TOTALCURRENCYMARK; i++) {
		//프레임2가 크면
		if (currencyMark[i].frame2 > 0) {

			GotoPosition(currencyMark[i].targetX2, currencyMark[i].targetY2, i, currencyMark[i].speed2, ICONMARK_CURRENCY);
			currencyMark[i].speed2 += currencyMark[i].speedIncrement2;
			currencyMark[i].zoom2 += currencyMark[i].zoomIncrement2;

			//만약 증가량이 0보다 크면
			//end보다 크면 end에서 멈춘다.
			if (currencyMark[i].zoomIncrement2 > 0 && currencyMark[i].zoom2 > currencyMark[i].zoomEnd2)
				currencyMark[i].zoom2 = currencyMark[i].zoomEnd2;
			if (currencyMark[i].zoomIncrement2 < 0 && currencyMark[i].zoom2 < currencyMark[i].zoomEnd2)
				currencyMark[i].zoom2 = currencyMark[i].zoomEnd2;

			if ((currencyMark[i].targetX2 - currencyMark[i].x) * (currencyMark[i].targetX2 - currencyMark[i].x) + (currencyMark[i].targetY2 - currencyMark[i].y) * (currencyMark[i].targetY2 - currencyMark[i].y) < 2 * currencyMark[i].speed2 * currencyMark[i].speed2 && currencyMark[i].frame2 >= currencyMark[i].waitingFrame2) {

				currencyEffect[currencyMark[i].type].iconFrame += CURRENCYMARKEFFECTFRAME;

				if (currencyEffect[currencyMark[i].type].endValue - currencyEffect[currencyMark[i].type].startValue <= 10)
					currencyEffect[currencyMark[i].type].totalFrame = currencyEffect[currencyMark[i].type].frame = 1;
				else if (currencyEffect[currencyMark[i].type].endValue - currencyEffect[currencyMark[i].type].startValue <= 100)
					currencyEffect[currencyMark[i].type].totalFrame = currencyEffect[currencyMark[i].type].frame = FPS;
				else if (currencyEffect[currencyMark[i].type].endValue - currencyEffect[currencyMark[i].type].startValue <= 1000)
					currencyEffect[currencyMark[i].type].totalFrame = currencyEffect[currencyMark[i].type].frame = FPS * 2;
				else if (currencyEffect[currencyMark[i].type].endValue - currencyEffect[currencyMark[i].type].startValue <= 10000)
					currencyEffect[currencyMark[i].type].totalFrame = currencyEffect[currencyMark[i].type].frame = FPS * 3;
				else if (currencyEffect[currencyMark[i].type].endValue - currencyEffect[currencyMark[i].type].startValue <= 100000)
					currencyEffect[currencyMark[i].type].totalFrame = currencyEffect[currencyMark[i].type].frame = FPS * 4;
				else
					currencyEffect[currencyMark[i].type].totalFrame = currencyEffect[currencyMark[i].type].frame = FPS * 5;

				if (currencyMark[i].type == CURRENCY_EXP)
					AddBar(&bar[BAR_CROWN], 1, BARFRAME);
				else if (currencyMark[i].type == CURRENCY_GOLD) {
					
				}
				memset(&currencyMark[i], 0, sizeof(ICONMARK));
				currencyMarkCnt--;
				//if (currencyMarkCnt == 0 && attackSequence == ATTACKSEQUENCE_ACTION)
				//	WhoIsNextTurn();
			}
			else {
				currencyMark[i].frame2++;
			}
			if (currencyMark[i].frame2 > 0) {
				//전투 코인은 디오라마 위의 오브젝트 사이를 이동한다. 월드가 먼저
				//그려진 뒤 처리되는 마크라서, 그리는 동안만 같은 줌 카메라 변환을 건다.
				bool currencyWorldDrawing = (currencyMark[i].bar == BAR_BATTLECOIN
					&& (drawHandle == MD_PLAY || drawHandle == MD_BATTLE));
				bool worldDrawingBefore = worldDrawing;
				if (currencyWorldDrawing)
					worldDrawing = true;

				if (currencyMark[i].icon == ICON_CROWN || currencyMark[i].icon == ICON_STAR) {
					if (currencyMark[i].amount > 0) {
						DrawStarNum(currencyMark[i].icon, currencyMark[i].amount, currencyMark[i].x - (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom2, currencyMark[i].y + (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom2, currencyMark[i].zoom2);
					}
					else
						DrawIcon(currencyMark[i].icon + (currencyMark[i].icon == ICON_GOLD ? currencyMark[i].frame2 % GOLDICONFRAME : 0), currencyMark[i].x - (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom2, currencyMark[i].y + (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom2, currencyMark[i].zoom2, COLOR_WHITE, false, false, true);
				}
				else if (currencyMark[i].icon == ICON_SHIELD) {
					if (currencyMark[i].amount > 0) {
						DrawNumTTF(currencyMark[i].amount, currencyMark[i].x, currencyMark[i].y - (float)(ITEMICONSIZE + 2 * _2X) / 2 * currencyMark[i].zoom2, NUM_FONT_LARGE, CENTER, false, PLUS, true, currencyMark[i].zoom2 / 2, false);
					}
					DrawIcon(currencyMark[i].icon + (currencyMark[i].icon == ICON_GOLD ? currencyMark[i].frame2 % GOLDICONFRAME : 0), currencyMark[i].x - (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom2, currencyMark[i].y + (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom2, currencyMark[i].zoom2, COLOR_WHITE, false, false, true);
				}
				else
					DrawIcon(currencyMark[i].icon + (currencyMark[i].icon == ICON_GOLD ? currencyMark[i].frame2 % GOLDICONFRAME : 0), currencyMark[i].x - (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom2, currencyMark[i].y + (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom2, currencyMark[i].zoom2, COLOR_WHITE, false, false, true);

				worldDrawing = worldDrawingBefore;

			}
		}
		else if (currencyMark[i].frame > 0) {
			GotoPosition(currencyMark[i].targetX, currencyMark[i].targetY, i, currencyMark[i].speed, ICONMARK_CURRENCY);
			currencyMark[i].speed += currencyMark[i].speedIncrement;
			currencyMark[i].zoom += currencyMark[i].zoomIncrement;

			//만약 증가량이 0보다 크면
			//end보다 크면 end에서 멈춘다.
			if (currencyMark[i].zoomIncrement > 0 && currencyMark[i].zoom > currencyMark[i].zoomEnd)
				currencyMark[i].zoom = currencyMark[i].zoomEnd;
			if (currencyMark[i].zoomIncrement < 0 && currencyMark[i].zoom < currencyMark[i].zoomEnd)
				currencyMark[i].zoom = currencyMark[i].zoomEnd;

			bool currencyReachedTarget =
				(currencyMark[i].targetX - currencyMark[i].x) * (currencyMark[i].targetX - currencyMark[i].x) +
				(currencyMark[i].targetY - currencyMark[i].y) * (currencyMark[i].targetY - currencyMark[i].y) <
				2 * currencyMark[i].speed * currencyMark[i].speed;

			//전투 동전이 상자 위치에 닿은 순간부터 상자를 연다. 이전에는 대기시간이
			//끝난 뒤 두 번째 축소 구간으로 넘어갈 때 열어서, 멈춰 있는 동안 닫혀 보였다.
			if (currencyReachedTarget &&
				currencyMark[i].bar == BAR_BATTLECOIN &&
				(drawHandle == MD_PLAY || drawHandle == MD_BATTLE) &&
				currencyMark[i].amount > 0) {
				OBJECT* battleBox = &ao[NEUTRAL];
				battleBox->levelUpFrame = FPS / 3;

				//닫히는 중 새 동전이 오면 닫힌 그림을 거치지 않고 바로 다시 연다.
				if (battleBox->motion == BOXSTATUS_CLOSING) {
					battleBox->motion = BOXSTATUS_OPENED;
					battleBox->status = BOXSTATUS_OPENED;
					battleBox->frame = 0;
				}
				else if (battleBox->motion != BOXSTATUS_OPENING &&
					battleBox->motion != BOXSTATUS_OPENED) {
					battleBox->motion = BOXSTATUS_OPENING;
					battleBox->status = BOXSTATUS_OPENING;
					battleBox->frame = 0;
				}
			}

			if (currencyReachedTarget && currencyMark[i].frame >= currencyMark[i].waitingFrame) {
				//if (currencyMark[i].frame >= currencyMark[i].waitingFrame) {
					PlayMusic(M_COIN);
					//두번째 세팅이 있으면 
				if (currencyMark[i].targetX2 != 0 || currencyMark[i].targetY2 != 0) {
					currencyMark[i].frame2 = 1;
					//도착한 화면이 아니라 마크에 기록된 실제 목적 바를 갱신한다.
					//기존 default는 MD_GACHA의 하트까지 BAR_GOLD로 보내고 있었다.
					switch (currencyMark[i].bar) {
					case BAR_HEART:
						AddBar(&bar[BAR_HEART], currencyMark[i].amount, BARFRAME);
						break;
					case BAR_BATTLECOIN:
						AddBar(&bar[BAR_BATTLECOIN], currencyMark[i].amount, BARFRAME);
						break;
					case BAR_GOLD:
					default:
						AddBar(&bar[BAR_GOLD], currencyMark[i].amount, BARFRAME);
						break;
					}
				}
				else {
					currencyEffect[currencyMark[i].type].iconFrame += CURRENCYMARKEFFECTFRAME;

					if (currencyEffect[currencyMark[i].type].endValue - currencyEffect[currencyMark[i].type].startValue <= 10)
						currencyEffect[currencyMark[i].type].totalFrame = currencyEffect[currencyMark[i].type].frame = 1;
					else if (currencyEffect[currencyMark[i].type].endValue - currencyEffect[currencyMark[i].type].startValue <= 100)
						currencyEffect[currencyMark[i].type].totalFrame = currencyEffect[currencyMark[i].type].frame = FPS;
					else if (currencyEffect[currencyMark[i].type].endValue - currencyEffect[currencyMark[i].type].startValue <= 1000)
						currencyEffect[currencyMark[i].type].totalFrame = currencyEffect[currencyMark[i].type].frame = FPS * 2;
					else if (currencyEffect[currencyMark[i].type].endValue - currencyEffect[currencyMark[i].type].startValue <= 10000)
						currencyEffect[currencyMark[i].type].totalFrame = currencyEffect[currencyMark[i].type].frame = FPS * 3;
					else if (currencyEffect[currencyMark[i].type].endValue - currencyEffect[currencyMark[i].type].startValue <= 100000)
						currencyEffect[currencyMark[i].type].totalFrame = currencyEffect[currencyMark[i].type].frame = FPS * 4;
					else
						currencyEffect[currencyMark[i].type].totalFrame = currencyEffect[currencyMark[i].type].frame = FPS * 5;

					memset(&currencyMark[i], 0, sizeof(ICONMARK));
					currencyMarkCnt--;
				}
			}
			else {
				currencyMark[i].frame++;
			}

			if (currencyMark[i].frame > 0) {
				//첫 이동 단계도 디오라마와 동일한 줌/카메라 X 이동을 적용한다.
				bool currencyWorldDrawing = (currencyMark[i].bar == BAR_BATTLECOIN
					&& (drawHandle == MD_PLAY || drawHandle == MD_BATTLE));
				bool worldDrawingBefore = worldDrawing;
				if (currencyWorldDrawing)
					worldDrawing = true;

				if (currencyMark[i].icon == ICON_CROWN || currencyMark[i].icon == ICON_STAR) {
					if (currencyMark[i].amount > 0) {
						DrawStarNum(currencyMark[i].icon, currencyMark[i].amount, currencyMark[i].x - (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom, currencyMark[i].y + (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom, currencyMark[i].zoom);
					}
					else
						DrawIcon(currencyMark[i].icon + (currencyMark[i].icon == ICON_GOLD ? currencyMark[i].frame % GOLDICONFRAME : 0), currencyMark[i].x - (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom, currencyMark[i].y + (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom, currencyMark[i].zoom, COLOR_WHITE, false, false, true);
				}
				else if (currencyMark[i].icon == ICON_SHIELD) {
					if (currencyMark[i].amount > 0 && currencyMark[i].targetX == currencyMark[i].x && currencyMark[i].targetY == currencyMark[i].y) {
						DrawNumTTF(currencyMark[i].amount, currencyMark[i].x, currencyMark[i].y - (float)(ITEMICONSIZE + 2 * _2X) / 2 * currencyMark[i].zoom2, NUM_FONT_LARGE, CENTER, false, PLUS, true, currencyMark[i].zoom2 / 2, false);
					}
					DrawIcon(currencyMark[i].icon + (currencyMark[i].icon == ICON_GOLD ? currencyMark[i].frame2 % GOLDICONFRAME : 0), currencyMark[i].x - (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom2, currencyMark[i].y + (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom2, currencyMark[i].zoom2, COLOR_WHITE, false, false, true);
				}
				else
					DrawIcon(currencyMark[i].icon + (currencyMark[i].icon == ICON_GOLD ? currencyMark[i].frame % GOLDICONFRAME : 0), currencyMark[i].x - (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom, currencyMark[i].y + (float)(ITEMICONSIZE) / 2 * currencyMark[i].zoom, currencyMark[i].zoom, COLOR_WHITE, false, false, true);

				worldDrawing = worldDrawingBefore;

			}
		}
	}

	// Title metadata belongs to the scene, beneath modal dimming and popup frames.
	VersionDraw();
	//가챠는 자체 전체화면 입력을 쓴다. 상점에서 진입하면 아래쪽
	//SHOPINFO 팝업이 스택에 남아 있는데, 이를 여기서 그리면 GachaDraw가
	//등록한 카드 터치 영역을 ResetRectPoint로 모두 지워버린다.
	//스택 자체는 보존해 가챠 종료 뒤 원래 상점으로 자연스럽게 돌아간다.
	// AlertDraw already paints its background and then owns the foreground and
	// input. Repainting the saved equipment/shop popup here hides the alert.
	if (popUpCnt > 0 && drawHandle != MD_GACHA && drawHandle != MD_ALERT) {
		const int topPopupType = popUp[popUpCnt - 1].type;
		// These are persistent lobby sections, not modal dialogs. LobbyDraw has
		// already rendered them inside the area above BOTTOMMENUHEIGHT and then
		// drawn the navigation bar. Running the generic popup pass here used to
		// darken that bar, erase its hit areas, and draw the same window twice.
		// These section renderers also own their menuDepth detail modal. Drawing
		// it here again doubled the entire equipment screen and its hit setup.
		const bool lobbySection = LobbySectionOwnsPopups() || (drawHandle == MD_LOBBY && popUpCnt == 1
			&& (topPopupType == POPUPTYPE_SHOPINFO
				|| topPopupType == POPUPTYPE_COLLECTIONS
				|| topPopupType == POPUPTYPE_CREWLIST
				|| topPopupType == POPUPTYPE_CASTLEMENU));

		if (!lobbySection) {
			ScreenDarken(SCREENDARKEN);
			ResetRectPoint();
			DrawPopUp(popUpCnt - 1);
		}
	}

 GameDetailOverlayDraw();
#ifdef GAMEDEBUG
 RetroUiReviewDraw();
#endif
	int boxMotion = OBJ_BOX0;
	//박스가 나오면
	for (i = 0; i < TOTALBOXMARK; i++) {
		if (boxMark[i].frame2 > 0) {
			GotoPosition(boxMark[i].targetX2, boxMark[i].targetY2, i, boxMark[i].speed2, ICONMARK_BOX);
			boxMark[i].speed2 += boxMark[i].speedIncrement2;
			boxMark[i].zoom2 += boxMark[i].zoomIncrement2;


			//만약 증가량이 0보다 크면
			//end보다 크면 end에서 멈춘다.
			if (boxMark[i].zoomIncrement2 > 0 && boxMark[i].zoom2 > boxMark[i].zoomEnd2)
				boxMark[i].zoom2 = boxMark[i].zoomEnd2;
			if (boxMark[i].zoomIncrement2 < 0 && boxMark[i].zoom2 < boxMark[i].zoomEnd2)
				boxMark[i].zoom2 = boxMark[i].zoomEnd2;

			if ((boxMark[i].targetX2 - boxMark[i].x) * (boxMark[i].targetX2 - boxMark[i].x) + (boxMark[i].targetY2 - boxMark[i].y) * (boxMark[i].targetY2 - boxMark[i].y) < 2 * boxMark[i].speed2 * boxMark[i].speed2 && boxMark[i].frame2 >= boxMark[i].waitingFrame2) {
				boxMark[i].x = boxMark[i].targetX2;
				boxMark[i].y = boxMark[i].targetY2;
			}
			else {
				boxMark[i].frame2++;
			}

			//if (boxMark[i].openFrame > 0) {
			//	boxMotion = OBJ_BOX0 + Min(3 + (boxMark[i].openFrame / MOTIONDIV / MOTIONDIV) % 4, (boxMark[i].openFrame / MOTIONDIV));

			//	boxMark[i].openFrame++;
			//}

			DrawBox(boxMark[i].detail, xOffset + boxMark[i].x, boxMark[i].y, drawHandle==MD_GACHA?1-boxMark[i].dirX:boxMark[i].dirX, boxMark[i].motion, itemColor[frame % 6], true, boxMark[i].openFrame, false, boxMark[i].zoom2);

			//if (boxMark[i].detail == BOX_INGAME)
			//	DrawNeutral(boxMotion, xOffset + boxMark[i].x, boxMark[i].y - (float)BOXSIZE_Y * boxMark[i].zoom2 / 2, LEFT, boxMark[i].zoom2, gScreenBuffer, gScreenLayer, false);
			//else
			//	DrawCastleBoxXY(boxMark[i].detail, true, RIGHT, xOffset + boxMark[i].x, boxMark[i].y - (float)BOXSIZE_Y * boxMark[i].zoom2 / 2, itemColor[frame % 6], boxMark[i].zoom2, gScreenBuffer, gScreenLayer, false);

			if (boxMark[i].openFrame == true && boxMark[i].detail != BOX_INGAME)
				DrawEffect(EFFECT_HOLY0 + (frame / MOTIONDIV % 10), xOffset + boxMark[i].x, boxMark[i].y - (float)BOXSIZE_Y / 2 * boxMark[i].zoom2, LEFT, false, 1.2f * boxMark[i].zoom2);

		}
		else if (boxMark[i].frame > 0) {
			GotoPosition(boxMark[i].targetX, boxMark[i].targetY, i, boxMark[i].speed, ICONMARK_BOX);

			boxMark[i].speed += boxMark[i].speedIncrement;
			boxMark[i].zoom += boxMark[i].zoomIncrement;

			//만약 증가량이 0보다 크면
			//end보다 크면 end에서 멈춘다.
			if (boxMark[i].zoomIncrement > 0 && boxMark[i].zoom > boxMark[i].zoomEnd)
				boxMark[i].zoom = boxMark[i].zoomEnd;
			if (boxMark[i].zoomIncrement < 0 && boxMark[i].zoom < boxMark[i].zoomEnd)
				boxMark[i].zoom = boxMark[i].zoomEnd;

			if ((boxMark[i].targetX - boxMark[i].x) * (boxMark[i].targetX - boxMark[i].x) + (boxMark[i].targetY - boxMark[i].y) * (boxMark[i].targetY - boxMark[i].y) < 2 * boxMark[i].speed * boxMark[i].speed && boxMark[i].frame >= boxMark[i].waitingFrame) {

					//두번째 세팅이 있으면 
				boxMark[i].x = boxMark[i].targetX;
				boxMark[i].y = boxMark[i].targetY;

				if (boxMark[i].targetX2 != 0 || boxMark[i].targetY2 != 0) {
					boxMark[i].frame2 = 1;
				}
				else {
					currencyEffect[boxMark[i].type].iconFrame += CURRENCYMARKEFFECTFRAME;

					if (currencyEffect[boxMark[i].type].endValue - currencyEffect[boxMark[i].type].startValue <= 10)
						currencyEffect[boxMark[i].type].totalFrame = currencyEffect[boxMark[i].type].frame = 1;
					else if (currencyEffect[boxMark[i].type].endValue - currencyEffect[boxMark[i].type].startValue <= 100)
						currencyEffect[boxMark[i].type].totalFrame = currencyEffect[boxMark[i].type].frame = FPS;
					else if (currencyEffect[boxMark[i].type].endValue - currencyEffect[boxMark[i].type].startValue <= 1000)
						currencyEffect[boxMark[i].type].totalFrame = currencyEffect[boxMark[i].type].frame = FPS * 2;
					else if (currencyEffect[boxMark[i].type].endValue - currencyEffect[boxMark[i].type].startValue <= 10000)
						currencyEffect[boxMark[i].type].totalFrame = currencyEffect[boxMark[i].type].frame = FPS * 3;
					else if (currencyEffect[boxMark[i].type].endValue - currencyEffect[boxMark[i].type].startValue <= 100000)
						currencyEffect[boxMark[i].type].totalFrame = currencyEffect[boxMark[i].type].frame = FPS * 4;
					else
						currencyEffect[boxMark[i].type].totalFrame = currencyEffect[boxMark[i].type].frame = FPS * 5;

				}
			}
			else {
				boxMark[i].frame++;
			}

			//if (boxMark[i].openFrame > 0) {
			//	boxMotion = OBJ_BOX0 + Min(3 + (boxMark[i].openFrame / MOTIONDIV / MOTIONDIV) % 4, (boxMark[i].openFrame / MOTIONDIV));

			//	boxMark[i].openFrame++;
			//}

			DrawBox(boxMark[i].detail, xOffset + boxMark[i].x, boxMark[i].y, drawHandle==MD_GACHA?1-boxMark[i].dirX:boxMark[i].dirX, false, itemColor[frame % 6], true, boxMark[i].motion, false, boxMark[i].zoom);

			//if (boxMark[i].detail == BOX_INGAME)
			//	DrawNeutral(boxMotion, xOffset + boxMark[i].x, boxMark[i].y - (float)BOXSIZE_Y * boxMark[i].zoom / 2, LEFT, boxMark[i].zoom, gScreenBuffer, gScreenLayer, false);
			//else
			//	DrawCastleBoxXY(boxMark[i].detail, true, RIGHT, xOffset + boxMark[i].x, boxMark[i].y - (float)BOXSIZE_Y * boxMark[i].zoom / 2, itemColor[frame % 6], boxMark[i].zoom, gScreenBuffer, gScreenLayer, false);

			if (boxMark[i].openFrame == true && boxMark[i].detail != BOX_INGAME)
				DrawEffect(EFFECT_HOLY0 + (frame / MOTIONDIV % 10), xOffset + boxMark[i].x, boxMark[i].y - (float)BOXSIZE_Y / 2 * boxMark[i].zoom, LEFT, false, 1.2f * boxMark[i].zoom);


		}
	}

	//박스가 나오면
	for (i = 0; i < TOTALCARDMARK; i++) {
		if (boxCardMark[i].frame2 > 0) {
			if (boxCardMark[i].manual == false) {
				GotoPosition(boxCardMark[i].targetX2, boxCardMark[i].targetY2, i, boxCardMark[i].speed2, ICONMARK_BOXCARD);
				boxCardMark[i].speed2 += boxCardMark[i].speedIncrement2;
				boxCardMark[i].zoom2 += boxCardMark[i].zoomIncrement2;


				//만약 증가량이 0보다 크면
				//end보다 크면 end에서 멈춘다.
				if (boxCardMark[i].zoomIncrement2 > 0 && boxCardMark[i].zoom2 > boxCardMark[i].zoomEnd2)
					boxCardMark[i].zoom2 = boxCardMark[i].zoomEnd2;
				if (boxCardMark[i].zoomIncrement2 < 0 && boxCardMark[i].zoom2 < boxCardMark[i].zoomEnd2)
					boxCardMark[i].zoom2 = boxCardMark[i].zoomEnd2;

				if ((boxCardMark[i].targetX2 - boxCardMark[i].x) * (boxCardMark[i].targetX2 - boxCardMark[i].x) + (boxCardMark[i].targetY2 - boxCardMark[i].y) * (boxCardMark[i].targetY2 - boxCardMark[i].y) < 2 * boxCardMark[i].speed2 * boxCardMark[i].speed2 && boxCardMark[i].frame2 >= boxCardMark[i].waitingFrame2) {
					boxCardMark[i].x = boxCardMark[i].targetX2;
					boxCardMark[i].y = boxCardMark[i].targetY2;
				}
				else {
					boxCardMark[i].frame2++;
				}
			}
			if (boxCardMark[i].type == ITEM_CREW) {
				curStar = maxStar = enemyData[crewData[boxCardMark[i].detail * CREWDATASIZE + CREWDATA_TYPE] * ENEMYDATASIZE + ENEMYDATA_STAR] + 1;
			}
			else {
				//curStar = maxStar = GetItemStar(boxCardMark[i].type, boxCardMark[i].detail, boxCardMark[i].grade);
				curStar = boxCardMark[i].cooldown;
				maxStar = ITEMMAXLEVEL;
			}

			DrawRewardCard(boxCardMark[i].type, boxCardMark[i].detail, boxCardMark[i].grade, boxCardMark[i].cooldown, boxCardMark[i].amount, xOffset + boxCardMark[i].x - (float)(REWARDCARDSIZE_X) / 2 * boxCardMark[i].zoom2, boxCardMark[i].y + (float)(REWARDCARDSIZE_Y) / 2 * boxCardMark[i].zoom2, false, boxCardMark[i].zoom2, boxCardMark[i].cardFrame, boxCardMark[i].newItem, true, curStar, maxStar, true, boxCardMark[i].openFrame);

		}
		else if (boxCardMark[i].frame > 0) {
			if (boxCardMark[i].manual == false) {
				GotoPosition(boxCardMark[i].targetX, boxCardMark[i].targetY, i, boxCardMark[i].speed, ICONMARK_BOXCARD);

				boxCardMark[i].speed += boxCardMark[i].speedIncrement;
				boxCardMark[i].zoom += boxCardMark[i].zoomIncrement;

				//만약 증가량이 0보다 크면
				//end보다 크면 end에서 멈춘다.
				if (boxCardMark[i].zoomIncrement > 0 && boxCardMark[i].zoom > boxCardMark[i].zoomEnd)
					boxCardMark[i].zoom = boxCardMark[i].zoomEnd;
				if (boxCardMark[i].zoomIncrement < 0 && boxCardMark[i].zoom < boxCardMark[i].zoomEnd)
					boxCardMark[i].zoom = boxCardMark[i].zoomEnd;

				if ((boxCardMark[i].targetX - boxCardMark[i].x) * (boxCardMark[i].targetX - boxCardMark[i].x) + (boxCardMark[i].targetY - boxCardMark[i].y) * (boxCardMark[i].targetY - boxCardMark[i].y) < 2 * boxCardMark[i].speed * boxCardMark[i].speed && boxCardMark[i].frame >= boxCardMark[i].waitingFrame) {
					//if (boxCardMark[i].frame >= boxCardMark[i].waitingFrame) {
						PlayMusic(M_COIN);
						//두번째 세팅이 있으면 
					boxCardMark[i].x = boxCardMark[i].targetX;
					boxCardMark[i].y = boxCardMark[i].targetY;

					if (boxCardMark[i].targetX2 != 0 || boxCardMark[i].targetY2 != 0) {
						boxCardMark[i].frame2 = 1;
					}
					else {
						currencyEffect[boxCardMark[i].type].iconFrame += CURRENCYMARKEFFECTFRAME;

						if (currencyEffect[boxCardMark[i].type].endValue - currencyEffect[boxCardMark[i].type].startValue <= 10)
							currencyEffect[boxCardMark[i].type].totalFrame = currencyEffect[boxCardMark[i].type].frame = 1;
						else if (currencyEffect[boxCardMark[i].type].endValue - currencyEffect[boxCardMark[i].type].startValue <= 100)
							currencyEffect[boxCardMark[i].type].totalFrame = currencyEffect[boxCardMark[i].type].frame = FPS;
						else if (currencyEffect[boxCardMark[i].type].endValue - currencyEffect[boxCardMark[i].type].startValue <= 1000)
							currencyEffect[boxCardMark[i].type].totalFrame = currencyEffect[boxCardMark[i].type].frame = FPS * 2;
						else if (currencyEffect[boxCardMark[i].type].endValue - currencyEffect[boxCardMark[i].type].startValue <= 10000)
							currencyEffect[boxCardMark[i].type].totalFrame = currencyEffect[boxCardMark[i].type].frame = FPS * 3;
						else if (currencyEffect[boxCardMark[i].type].endValue - currencyEffect[boxCardMark[i].type].startValue <= 100000)
							currencyEffect[boxCardMark[i].type].totalFrame = currencyEffect[boxCardMark[i].type].frame = FPS * 4;
						else
							currencyEffect[boxCardMark[i].type].totalFrame = currencyEffect[boxCardMark[i].type].frame = FPS * 5;
					}
				}
				else {
					boxCardMark[i].frame++;
				}
			}

			if (boxCardMark[i].type == ITEM_CREW) {
				curStar = maxStar = enemyData[crewData[boxCardMark[i].detail * CREWDATASIZE + CREWDATA_TYPE] * ENEMYDATASIZE + ENEMYDATA_STAR] + 1;
			}
			else {
				//curStar = maxStar = GetItemStar(boxCardMark[i].type, boxCardMark[i].detail, boxCardMark[i].grade);
				curStar = boxCardMark[i].cooldown;
				maxStar = ITEMMAXLEVEL;
			}

			DrawRewardCard(boxCardMark[i].type, boxCardMark[i].detail, boxCardMark[i].grade, boxCardMark[i].cooldown, boxCardMark[i].amount, xOffset + boxCardMark[i].x - (float)(REWARDCARDSIZE_X) / 2 * boxCardMark[i].zoom, boxCardMark[i].y + (float)(REWARDCARDSIZE_Y) / 2 * boxCardMark[i].zoom, false, boxCardMark[i].zoom, boxCardMark[i].cardFrame, boxCardMark[i].newItem, true, curStar, maxStar, true, boxCardMark[i].openFrame);

		}
	}

	//카드 위에 얹는 문구(처음 얻은 것 / 5성 이상). GachaDraw()가 세워 둔다.
	//카드를 다 그린 다음이라야 글자가 카드에 안 덮인다.


	//커런시 효과를 생성하는 함수
	for (i = 0; i < TOTALCURRENCYMARKARR; i++) {
		if (currencyMarkArr_PopUp[i].frame > 0) {
			SetCurrencyMark_PopUp(currencyMarkArr_PopUp[i].x, currencyMarkArr_PopUp[i].y, currencyMarkArr_PopUp[i].targetX, currencyMarkArr_PopUp[i].targetY, currencyMarkArr_PopUp[i].targetX2, currencyMarkArr_PopUp[i].targetY2, currencyMarkArr_PopUp[i].speed, currencyMarkArr_PopUp[i].speedIncrement, currencyMarkArr_PopUp[i].speed2, currencyMarkArr_PopUp[i].speedIncrement2, currencyMarkArr_PopUp[i].waitingFrame, currencyMarkArr_PopUp[i].waitingFrame2, currencyMarkArr_PopUp[i].icon, currencyMarkArr_PopUp[i].moveAngle, currencyMarkArr_PopUp[i].amount, currencyMarkArr_PopUp[i].type, currencyMarkArr_PopUp[i].zoom, currencyMarkArr_PopUp[i].zoomEnd, currencyMarkArr_PopUp[i].zoomIncrement, currencyMarkArr_PopUp[i].zoom2, currencyMarkArr_PopUp[i].zoomEnd2, currencyMarkArr_PopUp[i].zoomIncrement2);

			if (currencyMarkArr_PopUp[i].frame == currencyMarkArr_PopUp[i].iconMarkCnt) {
				memset(&currencyMarkArr_PopUp[i], 0, sizeof(currencyMarkArr_PopUp[i]));
			}
			else
				currencyMarkArr_PopUp[i].frame++;
		}
	}

	//커런시 효과가 나오면
	for (i = 0; i < TOTALCURRENCYMARK; i++) {
		//프레임2가 크면
		if (currencyMark_PopUp[i].frame2 > 0) {
			GotoPosition(currencyMark_PopUp[i].targetX2, currencyMark_PopUp[i].targetY2, i, currencyMark_PopUp[i].speed2, ICONMARK_CURRENCY_POPUP);
			currencyMark_PopUp[i].speed2 += currencyMark_PopUp[i].speedIncrement2;
			currencyMark_PopUp[i].zoom2 += currencyMark_PopUp[i].zoomIncrement2;

			//만약 증가량이 0보다 크면
			//end보다 크면 end에서 멈춘다.
			if (currencyMark_PopUp[i].zoomIncrement2 > 0 && currencyMark_PopUp[i].zoom2 > currencyMark_PopUp[i].zoomEnd2)
				currencyMark_PopUp[i].zoom2 = currencyMark_PopUp[i].zoomEnd2;
			if (currencyMark_PopUp[i].zoomIncrement2 < 0 && currencyMark_PopUp[i].zoom2 < currencyMark_PopUp[i].zoomEnd2)
				currencyMark_PopUp[i].zoom2 = currencyMark_PopUp[i].zoomEnd2;

			if ((currencyMark_PopUp[i].targetX2 - currencyMark_PopUp[i].x) * (currencyMark_PopUp[i].targetX2 - currencyMark_PopUp[i].x) + (currencyMark_PopUp[i].targetY2 - currencyMark_PopUp[i].y) * (currencyMark_PopUp[i].targetY2 - currencyMark_PopUp[i].y) < 2 * currencyMark_PopUp[i].speed2 * currencyMark_PopUp[i].speed2 && currencyMark_PopUp[i].frame2 >= currencyMark_PopUp[i].waitingFrame2 && currencyMark_PopUp[i].waitingFrame2 != CURRENCYDONTERASE) {
				//if (currencyMark_PopUp[i].frame2 >= currencyMark_PopUp[i].waitingFrame2) {
					PlayMusic(M_COIN);
				currencyEffect[currencyMark_PopUp[i].type].iconFrame += CURRENCYMARKEFFECTFRAME;

				if (currencyEffect[currencyMark_PopUp[i].type].endValue - currencyEffect[currencyMark_PopUp[i].type].startValue <= 10)
					currencyEffect[currencyMark_PopUp[i].type].totalFrame = currencyEffect[currencyMark_PopUp[i].type].frame = 1;
				else if (currencyEffect[currencyMark_PopUp[i].type].endValue - currencyEffect[currencyMark_PopUp[i].type].startValue <= 100)
					currencyEffect[currencyMark_PopUp[i].type].totalFrame = currencyEffect[currencyMark_PopUp[i].type].frame = FPS;
				else if (currencyEffect[currencyMark_PopUp[i].type].endValue - currencyEffect[currencyMark_PopUp[i].type].startValue <= 1000)
					currencyEffect[currencyMark_PopUp[i].type].totalFrame = currencyEffect[currencyMark_PopUp[i].type].frame = FPS * 2;
				else if (currencyEffect[currencyMark_PopUp[i].type].endValue - currencyEffect[currencyMark_PopUp[i].type].startValue <= 10000)
					currencyEffect[currencyMark_PopUp[i].type].totalFrame = currencyEffect[currencyMark_PopUp[i].type].frame = FPS * 3;
				else if (currencyEffect[currencyMark_PopUp[i].type].endValue - currencyEffect[currencyMark_PopUp[i].type].startValue <= 100000)
					currencyEffect[currencyMark_PopUp[i].type].totalFrame = currencyEffect[currencyMark_PopUp[i].type].frame = FPS * 4;
				else
					currencyEffect[currencyMark_PopUp[i].type].totalFrame = currencyEffect[currencyMark_PopUp[i].type].frame = FPS * 5;

				if (currencyMark[i].type == CURRENCY_EXP)
					AddBar(&bar[BAR_CROWN], 1, BARFRAME);

				memset(&currencyMark_PopUp[i], 0, sizeof(ICONMARK));

			}
			else {
				currencyMark_PopUp[i].frame2++;
			}
			if (currencyMark_PopUp[i].frame2 > 0) {

				if (currencyMark_PopUp[i].icon == ICON_CROWN || currencyMark_PopUp[i].icon == ICON_STAR) {
					if (currencyMark_PopUp[i].amount > 0) {
						DrawStarNum(currencyMark_PopUp[i].icon, currencyMark_PopUp[i].amount, currencyMark_PopUp[i].x - (float)(ITEMICONSIZE) / 2 * currencyMark_PopUp[i].zoom2, currencyMark_PopUp[i].y + (float)(ITEMICONSIZE) / 2 * currencyMark_PopUp[i].zoom2, currencyMark_PopUp[i].zoom2);
					}
					else
						DrawIcon(currencyMark_PopUp[i].icon + (currencyMark_PopUp[i].icon == ICON_GOLD ? currencyMark_PopUp[i].frame2 % GOLDICONFRAME : 0), currencyMark_PopUp[i].x - (float)(ITEMICONSIZE) / 2 * currencyMark_PopUp[i].zoom2, currencyMark_PopUp[i].y + (float)(ITEMICONSIZE) / 2 * currencyMark_PopUp[i].zoom2, currencyMark_PopUp[i].zoom2, COLOR_WHITE, false, false, true);
				}
				else
					DrawIcon(currencyMark_PopUp[i].icon + (currencyMark_PopUp[i].icon == ICON_GOLD ? currencyMark_PopUp[i].frame2 % GOLDICONFRAME : 0), currencyMark_PopUp[i].x - (float)(ITEMICONSIZE) / 2 * currencyMark_PopUp[i].zoom2, currencyMark_PopUp[i].y + (float)(ITEMICONSIZE) / 2 * currencyMark_PopUp[i].zoom2, currencyMark_PopUp[i].zoom2, COLOR_WHITE, false, false, true);

			}
		}
		else if (currencyMark_PopUp[i].frame > 0) {
			GotoPosition(currencyMark_PopUp[i].targetX, currencyMark_PopUp[i].targetY, i, currencyMark_PopUp[i].speed, ICONMARK_CURRENCY_POPUP);
			currencyMark_PopUp[i].speed += currencyMark_PopUp[i].speedIncrement;
			currencyMark_PopUp[i].zoom += currencyMark_PopUp[i].zoomIncrement;

			//만약 증가량이 0보다 크면
			//end보다 크면 end에서 멈춘다.
			if (currencyMark_PopUp[i].zoomIncrement > 0 && currencyMark_PopUp[i].zoom > currencyMark_PopUp[i].zoomEnd)
				currencyMark_PopUp[i].zoom = currencyMark_PopUp[i].zoomEnd;
			if (currencyMark_PopUp[i].zoomIncrement < 0 && currencyMark_PopUp[i].zoom < currencyMark_PopUp[i].zoomEnd)
				currencyMark_PopUp[i].zoom = currencyMark_PopUp[i].zoomEnd;

			if ((currencyMark_PopUp[i].targetX - currencyMark_PopUp[i].x) * (currencyMark_PopUp[i].targetX - currencyMark_PopUp[i].x) + (currencyMark_PopUp[i].targetY - currencyMark_PopUp[i].y) * (currencyMark_PopUp[i].targetY - currencyMark_PopUp[i].y) < 2 * currencyMark_PopUp[i].speed * currencyMark_PopUp[i].speed && currencyMark_PopUp[i].frame >= currencyMark_PopUp[i].waitingFrame) {
				//if (currencyMark_PopUp[i].frame >= currencyMark_PopUp[i].waitingFrame) {
					PlayMusic(M_COIN);
					//두번째 세팅이 있으면 
				if (currencyMark_PopUp[i].targetX2 != 0 || currencyMark_PopUp[i].targetY2 != 0) {
					currencyMark_PopUp[i].frame2 = 1;
				}
				else {
					currencyEffect[currencyMark_PopUp[i].type].iconFrame += CURRENCYMARKEFFECTFRAME;

					if (currencyEffect[currencyMark_PopUp[i].type].endValue - currencyEffect[currencyMark_PopUp[i].type].startValue <= 10)
						currencyEffect[currencyMark_PopUp[i].type].totalFrame = currencyEffect[currencyMark_PopUp[i].type].frame = 1;
					else if (currencyEffect[currencyMark_PopUp[i].type].endValue - currencyEffect[currencyMark_PopUp[i].type].startValue <= 100)
						currencyEffect[currencyMark_PopUp[i].type].totalFrame = currencyEffect[currencyMark_PopUp[i].type].frame = FPS;
					else if (currencyEffect[currencyMark_PopUp[i].type].endValue - currencyEffect[currencyMark_PopUp[i].type].startValue <= 1000)
						currencyEffect[currencyMark_PopUp[i].type].totalFrame = currencyEffect[currencyMark_PopUp[i].type].frame = FPS * 2;
					else if (currencyEffect[currencyMark_PopUp[i].type].endValue - currencyEffect[currencyMark_PopUp[i].type].startValue <= 10000)
						currencyEffect[currencyMark_PopUp[i].type].totalFrame = currencyEffect[currencyMark_PopUp[i].type].frame = FPS * 3;
					else if (currencyEffect[currencyMark_PopUp[i].type].endValue - currencyEffect[currencyMark_PopUp[i].type].startValue <= 100000)
						currencyEffect[currencyMark_PopUp[i].type].totalFrame = currencyEffect[currencyMark_PopUp[i].type].frame = FPS * 4;
					else
						currencyEffect[currencyMark_PopUp[i].type].totalFrame = currencyEffect[currencyMark_PopUp[i].type].frame = FPS * 5;

					memset(&currencyMark_PopUp[i], 0, sizeof(ICONMARK));
				}
			}
			else {
				currencyMark_PopUp[i].frame++;
			}

			if (currencyMark_PopUp[i].frame > 0) {
				if (currencyMark_PopUp[i].icon == ICON_CROWN || currencyMark_PopUp[i].icon == ICON_STAR) {
					if (currencyMark_PopUp[i].amount > 0) {
						DrawStarNum(currencyMark_PopUp[i].icon, currencyMark_PopUp[i].amount, currencyMark_PopUp[i].x - (float)(ITEMICONSIZE) / 2 * currencyMark_PopUp[i].zoom, currencyMark_PopUp[i].y + (float)(ITEMICONSIZE) / 2 * currencyMark_PopUp[i].zoom, currencyMark_PopUp[i].zoom);
					}
					else
						DrawIcon(currencyMark_PopUp[i].icon + (currencyMark_PopUp[i].icon == ICON_GOLD ? currencyMark_PopUp[i].frame % GOLDICONFRAME : 0), currencyMark_PopUp[i].x - (float)(ITEMICONSIZE) / 2 * currencyMark_PopUp[i].zoom, currencyMark_PopUp[i].y + (float)(ITEMICONSIZE) / 2 * currencyMark_PopUp[i].zoom, currencyMark_PopUp[i].zoom, COLOR_WHITE, false, false, true);

				}
				else
					DrawIcon(currencyMark_PopUp[i].icon + (currencyMark_PopUp[i].icon == ICON_GOLD ? currencyMark_PopUp[i].frame % GOLDICONFRAME : 0), currencyMark_PopUp[i].x - (float)(ITEMICONSIZE) / 2 * currencyMark_PopUp[i].zoom, currencyMark_PopUp[i].y + (float)(ITEMICONSIZE) / 2 * currencyMark_PopUp[i].zoom, currencyMark_PopUp[i].zoom, COLOR_WHITE, false, false, true);

			}
		}
	}

	for (i = 0; i < MAXLOG; i++) {
		if (gameLog[i].frame2 > 0) {
			GotoPositionLog(gameLog[i].targetX2, gameLog[i].targetY2, i, gameLog[i].speed2, ICONMARK_CURRENCY);
			gameLog[i].speed2 += gameLog[i].speedIncrement2;
			gameLog[i].zoom2 += gameLog[i].zoomIncrement2;

			//만약 증가량이 0보다 크면
			//end보다 크면 end에서 멈춘다.
			if (gameLog[i].zoomIncrement2 > 0 && gameLog[i].zoom2 > gameLog[i].zoomEnd2)
				gameLog[i].zoom2 = gameLog[i].zoomEnd2;
			if (gameLog[i].zoomIncrement2 < 0 && gameLog[i].zoom2 < gameLog[i].zoomEnd2)
				gameLog[i].zoom2 = gameLog[i].zoomEnd2;

			if ((gameLog[i].targetX2 - gameLog[i].x) * (gameLog[i].targetX2 - gameLog[i].x) + (gameLog[i].targetY2 - gameLog[i].y) * (gameLog[i].targetY2 - gameLog[i].y) < 2 * gameLog[i].speed2 * gameLog[i].speed2 && gameLog[i].frame2 >= gameLog[i].waitingFrame2) {
				memset(&gameLog[i], 0, sizeof(ICONMARK));

				for (j = 0; j < MAXLOG; j++) {
					if (gameLog[j].active == true && gameLog[j].frame == 0 && gameLog[j].frame2 == 0) {
						gameLog[j].frame = 1;
						break;
					}
				}

			}
			else {
				gameLog[i].frame2++;
			}
			if (gameLog[i].frame2 > 0)
				LogDraw(&gameLog[i]);
			KeepLogFromDarken(&gameLog[i]);

		}
		else if (gameLog[i].frame > 0) {
			GotoPositionLog(gameLog[i].targetX, gameLog[i].targetY, i, gameLog[i].speed, ICONMARK_CURRENCY);
			gameLog[i].speed += gameLog[i].speedIncrement;
			gameLog[i].zoom += gameLog[i].zoomIncrement;

			//if (gameLog[i].speed < 4 * _2X)
			//	gameLog[i].speed = 4 * _2X;

			//만약 증가량이 0보다 크면
			//end보다 크면 end에서 멈춘다.
			if (gameLog[i].zoomIncrement > 0 && gameLog[i].zoom > gameLog[i].zoomEnd)
				gameLog[i].zoom = gameLog[i].zoomEnd;
			if (gameLog[i].zoomIncrement < 0 && gameLog[i].zoom < gameLog[i].zoomEnd)
				gameLog[i].zoom = gameLog[i].zoomEnd;

			if ((gameLog[i].targetX - gameLog[i].x) * (gameLog[i].targetX - gameLog[i].x) + (gameLog[i].targetY - gameLog[i].y) * (gameLog[i].targetY - gameLog[i].y) < 2 * gameLog[i].speed * gameLog[i].speed && gameLog[i].frame >= gameLog[i].waitingFrame) {
				//if (gameLog[i].frame >= gameLog[i].waitingFrame) {
					PlayMusic(M_COIN);
					//두번째 세팅이 있으면 
				if (gameLog[i].targetX2 != 0 || gameLog[i].targetY2 != 0) {
					gameLog[i].frame2 = 1;
				}
				else {
					memset(&gameLog[i], 0, sizeof(LOG));

					for (j = 0; j < MAXLOG; j++) {
						if (gameLog[j].active == true && gameLog[j].frame == 0 && gameLog[j].frame2 == 0) {
							gameLog[j].frame = 1;
							break;
						}
					}

				}
			}
			else {
				gameLog[i].frame++;
			}

			if (gameLog[i].frame > 0)
				LogDraw(&gameLog[i]);
			KeepLogFromDarken(&gameLog[i]);

		}
	}
	//popMenu
	if (drawHandle == MD_NEWCOLLECTION || drawHandle == MD_NEWCARD) {
		if (popUpFrame == 0)
			zoom = 1.0f;
		else if (popUpFrame > 0)
			zoom = popUpFrameData[popUpFrame];

		if (popUpFrame > 0)
			popUpFrame++;

		if (popUpFrame == 8)
			popUpFrame = 0;
	}

	//얘네들은 최상위단에 별도로 그려줘야 한다.
	switch (drawHandle) {
	case MD_NEWCOLLECTION:
		NewCollectionDraw(DX / 2 - (float)(DX / 2) * zoom, DY / 2 + (float)(236 * _2X) * zoom, zoom);
		break;
	case MD_NEWCARD:
		NewCardDraw();
		break;
	case MD_STAGECLEAR:
		StageInfoDraw(robin.stage, robin.room, false, false, xOffset + DX / 2 - (float)(POPUPWINDOWSIZE_X / 2), POPUPPOSITION_Y + (float)POPUPWINDOWSIZE_Y / 2, zoom);
		break;
	}
	
	//여기서 튜토리얼 팝업을 띄워준다.

	//여기서 캐릭터 선택 팝업을 띄워준다.

	if (touch && touchFrame)
		DrawTouchPoint();

	if (vibrationFrame)
		vibrationFrame--;

	if (resumeFlag == true)
		resumeFlag = false;

#ifdef GUIDELINE
	int iStart = 0;
	int iEnd = rh - 4;
	int jStart = 0;
	int jEnd = rw - 4;

	//for (i = 0; i < rw + 2; i++)
	//	for (j = 0; j < rh + 2; j++)
	//		if (mapInfoArray[i * (rw + 2) + j] == TILE_BLOCK)
	//			MemRect(TSIZE * j, STATUSWIN_Y + (rh - 4) * TSIZE - TSIZE * i, TSIZE, TSIZE, COLOR_BLACK, gScreenBuffer, gScreenLayer, false);

	if (touchDisable == false) {
		for (i = 0; i < touchIndex; i++)
			MemRectFrame(touchRect[i][0], touchRect[i][1], touchRect[i][2], touchRect[i][3], 0xFF0000);
		for (i = 0; i < swipeIndex; i++)
			MemRectFrame(swipeRect[i][0], swipeRect[i][1], swipeRect[i][2], swipeRect[i][3], 0xFFFF00);

		for (i = 0; i < TOTALRAIDBOX; i++)
			MemRectFrame(xOffset + raidBox[i].x + raidBox[i].cpx, raidBox[i].y + raidBox[i].cpy, raidBox[i].cx, raidBox[i].cy, 0xFFFF00);

		MemRectFrame(xOffset + ao[NPC].x + ao[NPC].cpx, ao[NPC].y + ao[NPC].cpy, ao[NPC].cx, ao[NPC].cy, 0xFFFF00);
	}
		
#endif

	MemRectFrame(0, DY, 1, 1, 0x000000);

	//줌을 돌려주는 화면(Play()/DemoPlay())을 벗어나면 줌 상태를 놓는다.
	//hitStopFrame이 홀수로 남아 있으면 아래에서 frame이 영영 멈춘다.
	if (drawHandle != MD_PLAY && drawHandle != MD_BATTLE && drawHandle != MD_DEMO) {
		hitStopFrame = 0;
		hitZoomFrame = 0;
		hitZoom = 1.0f;
		ClearFocusZoom();
		//쌓여 있던 연출 요청도 버린다. 메뉴를 한참 돌다 돌아왔을 때
		//그동안의 이벤트가 몰아서 터지면 안 된다.
		ClearFocusZoomRequest();
	}

	//절반 속도로 월드 갱신을 건너뛴 프레임에는 frame도 멈춘다.
	//frame / 4 % n 으로 모션을 고르는 대기동작들이 혼자 계속 돌면 안 된다.
	if (!(hitStopFrame & 1))
		frame++;
	if (touchedFrame > 0)
		touchedFrame++;

	//통신 중이라는 표시. 가장 마지막에 그려서 무엇에도 가리지 않게 한다.
	AccountUpgradeDraw(cocos2d::Director::getInstance()->getDeltaTime());
	NetIndicatorDraw();

#ifdef GAMEDEBUG
	if (popUpCnt == 0 && !MenuRenewalDungeonOpen() && !RailStoryOverlayActive()) StageBgDebugDrawButton();
#endif
	HitZoomPause();CastleTutorialDraw();RailStoryDraw();HitZoomResume();
}

long MC_knlCurrentTime()
{
	timeval tv;
	gettimeofday(&tv, NULL);
	long lMillisec = tv.tv_usec / 1000 + tv.tv_sec * 1000;
	return lMillisec;
}

//기기 시계 그대로. 2000-01-01 부터의 초.
long MC_knlRawTimeStamp()
{
	time_t timer;
	struct tm y2k = { 0 };
	double seconds;

	y2k.tm_hour = 0;   y2k.tm_min = 0; y2k.tm_sec = 0;
	y2k.tm_year = 100; y2k.tm_mon = 0; y2k.tm_mday = 1;

	time(&timer);  /* get current time; same as: timer = time(NULL)  */

	seconds = difftime(timer, mktime(&y2k));


	return seconds;
}

//게임이 쓰는 시각.
//
//기기 시계에 서버 오프셋을 더한다. 이 한 줄 덕분에 시간을 보는 곳 서른몇
//군데가 전부 서버와 같은 시각을 본다. 기기 시계를 앞으로 돌려 일일 초기화나
//쿨타임을 건너뛰는 일이 안 생긴다.
//
//서버에 못 붙었으면 오프셋이 0이라 기기 시계를 그대로 쓴다. 그때는 예전과
//똑같이 동작한다.
long MC_knlCurrentTimeStamp()
{
	return MC_knlRawTimeStamp() + gNetTimeOffset;
}






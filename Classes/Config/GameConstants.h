#pragma once
// =============================================================
// AUTO GENERATED - DO NOT EDIT
// Source : Definitions.xlsx
// Sheet  : GameConstants
// Date   : 2026-02-26 17:21
// =============================================================


// ---
#define PLAYERCNT                  1              // 플레이어 수
#ifndef NULL
#define NULL                       0              // 널 값
#endif
#define EMPTY                      0xFF           // 빈 슬롯 (unsigned char)
#define EMPTYINT                   0xFFFFFF       // 빈 슬롯 (int)
#define MAXLV                      65535          // 최대 레벨
#define SOLDOUT                    1              // 매진 상태
#define SLOTEMPTY                  -1             // 슬롯 비어있음
#define SKILLPER                   1              // 스킬 퍼센트 단위
#define TOTALWARPCAVE              234            // 전체 워프 동굴 수

// ---
#define _1X                        1              // 1배율
#define _2X                        2              // 2배율
#define _3X                        3              // 3배율
#define _4X                        4              // 4배율
#define _5X                        5              // 5배율
#define _6X                        6              // 6배율
#define _7X                        7              // 7배율
#define _8X                        8              // 8배율

// ---
#define JOYSTICK                   0              // 조이스틱 입력 모드
#define PUSHBUTTON                 1              // 버튼 입력 모드

// ---
#define CUTOFF0                    0              // 컷오프 없음
#define CUTOFF2                    1              // 컷오프 2단계
#define CUTOFF5                    2              // 컷오프 5단계
#define MINMUMCUTOFFPLAYER         6              // 최소 컷오프 플레이어 수

// ---
#define SWIPE_DISTANCE_X           4 * _2X                  // 스와이프 X 거리
#define SWIPE_DISTANCE_Y           4 * _2X                  // 스와이프 Y 거리
#define CONCENTRATE_Y              -36 * _2X                // 집중 Y 오프셋

// ---
#define STARTFROMTENPLAYER         0              // 10명부터 시작
#define STARTFROMONEPLAYER         1              // 1명부터 시작

// ---
#define EFFECT_ONLY_PLAYER         false          // 플레이어만 이펙트 적용
#define LOCALSAVE                      // 로컬 저장 활성화

#define MAXTURN						3//전투시 맥스턴				
// ---

#pragma once

//이 파일은 content/balance.tsv 에서 자동으로 났다.
//손으로 고치지 마라 - 다음 생성에서 지워진다.
//값을 고칠 곳은 content/balance.tsv (또는 content/balance.xlsx) 다.
//    python tools/content/make_balance.py


#ifndef _CONFIG_BALANCE_GENERATED_H_
#define _CONFIG_BALANCE_GENERATED_H_

//Hero fragment training maximum; retain legacy levels
#define HERO_GROWTH_MAX_LEVEL                99

//Fragments per level before twenty-level bands
#define HERO_GROWTH_BASE_FRAGMENTS           2

//Add one fragment cost per twenty current levels
#define HERO_GROWTH_FRAGMENT_BAND            20

//Gold cost times current hero level
#define HERO_GROWTH_GOLD_PER_LEVEL           250

//Attack and HP percent added per trained level
#define HERO_GROWTH_POWER_PER_LEVEL_PCT      1

//Daily chest amount after hero ownership
#define HERO_GROWTH_DAILY_FRAGMENTS          6

//Region clear amount after hero ownership
#define HERO_GROWTH_REGION_FRAGMENTS         3

//Extra captain fragments on a valid other-hero regional receipt
#define HERO_GROWTH_CAPTAIN_REGION_FRAGMENTS 2

//PVP 영웅 체력: 자기 실제 장비 체력의 100%. 상대 공격/뽑기로 역산하지 않음
#define SIEGE_HERO_HEALTH_PCT                100

//PVP 성 기본 내구도. 성 단계별 고유 성장
#define SIEGE_CASTLE_HEALTH_BASE             80

//PVP 성 단계당 기본 내구도 성장률
#define SIEGE_CASTLE_HEALTH_GROWTH_PCT       116

//PVP 성 내구도에 자기 체력 장비의 25% 반영
#define SIEGE_CASTLE_GEAR_HEALTH_PCT         25

//PVP 착용/배치 방어구 보호막 효율. 상한 없이 장비 성장 반영
#define SIEGE_PROTECTION_PCT                 35

//PVP 초기 포탑 무기 계수. 원본 포탑/시설 강화 배율은 유지
#define SIEGE_CANNON_ENTRY_PCT               225

//PVP 포탑 기본 계수의 성 단계별 성장. 장비/시설 배율과 합성되며 상대 체력과 독립
#define SIEGE_CANNON_STAGE_PCT               1

//초기 투석기 무기 계수(%). 검 한 장 300%보다 강하고 검 두 장·합성보다 약한 초반 포격 선택지
#define MERGE_STARTER_CANNON_PCT             350

//장비 별1 판매 골드. 구 상점 평가액과 분리
#define EQUIPMENT_SALE_BASE_GOLD             5

//별 하나 상승 시 판매 단가 배수. 상자 환금 반복 수익 방지
#define EQUIPMENT_SALE_STAR_FACTOR           3

//첫 몬스터의 체력. 보통 공격 열 대
#define WAVE_HP_BASE                         330

//계단 하나마다 체력 배수(100 분). 35자루로 얻는 배수 270의 35제곱근
#define WAVE_HP_TIER_MUL                     117

//계단 상한. 넘으면 long long 이 넘친다
#define WAVE_HP_MAX_TIER                     120

//소보스 체력 배수
#define WAVE_HP_SUBBOSS_MUL                  5

//중보스 체력 배수
#define WAVE_HP_MIDBOSS_MUL                  10

//대보스 체력 배수
#define WAVE_HP_BIGBOSS_MUL                  100

//합성 전투 적 체력 배율(%). 룰렛 후 반격과 기본 방어막을 포함한 100개 시드 측정 기준의 1차 조정. 2026-12-03
#define MERGE_WAVE_HP_PCT                    175

//합성 전투 전력 기준(★1 검 블록 = 공격 27 × 300%). 로스터 최강 블록값 ÷ 이 값의 제곱근만큼 적 체력이 는다(★4 동료 400 → ×2.2, ★6 1400 → ×4.2)
#define MERGE_POWER_BASE                     81

//합성 전투 성 하나마다 적 체력 배수(100 분). 검 값이 별 안 x1.25 · 별이 바뀔 때 x2 로 오르는 장비표(content/equip_value.tsv)에 맞춰 WAVE_HP_TIER_MUL 과 따로 둔다. 2026-12-27
#define MERGE_HP_TIER_MUL                    140

//합성 전투 성 하나마다 적 공격 배수(100 분). 히어로 체력은 장비 값만큼 오르지 않아 체력 곡선과 따로 옛 값(1.17)을 지킨다. 2026-12-27
#define MERGE_ATK_TIER_MUL                   117

//소보스 크기(%). 체력 배수와 짝이다
#define WAVE_SIZE_SUBBOSS_PCT                120

//중보스 크기(%)
#define WAVE_SIZE_MIDBOSS_PCT                145

//대보스 크기(%). 넘으면 머리가 화면 밖으로 나간다
#define WAVE_SIZE_BIGBOSS_PCT                180

//처치 기본 골드
#define STAGE_KILL_GOLD                      20

//체력 몇 점이 금화 하나인가. 올리면 전체 보상이 내려간다
#define STAGE_KILL_GOLD_HP_DIV               25

//출정 점수의 바닥값. 한 점이 한 칸이다
#define LOADOUT_BASE                         10

//성 한 단계가 더 주는 점수
#define LOADOUT_PER_CASTLE                   2

//창고 장비 크기값의 첫 품목
#define GEAR_UNIT_BASE                       4

//부위 안 번호 하나당
#define GEAR_UNIT_STEP                       2

//크기값 상한
#define GEAR_UNIT_MAX                        40

//적 방어막 바닥값
#define STAGE_FOE_ARMOR_BASE                 60

//적 방어 스탯 1 당 방어막
#define STAGE_FOE_ARMOR_PER                  3

//방어구가 이만큼 쌓이면 피해가 절반
#define STAGE_ARMOR_SOFT                     400

//에너지 상한의 바닥
#define HEART_MAX_BASE                       35

//성 한 단계마다 에너지 상한
#define HEART_MAX_PER_CASTLE                 5

//주기마다 차는 에너지
#define HEART_REGEN_BASE                     1

//디버그 빌드의 에너지 상한
#define HEART_TEST_MAX                       0

//방 안 사람의 화면 키(640 기준 픽셀)
#define CASTLE_ROOM_CREW_SCREEN_H            35.0f

//방 높이 중 사람 키(%)
#define CASTLE_ROOM_CREW_FILL_H              0.82f

//방 폭 중 사람들이 쓰는 몫(%)
#define CASTLE_ROOM_CREW_FILL_W              0.86f

//한 방에 설 수 있는 최대 인원
#define CASTLE_ROOM_CREW_PER_ROOM            7

//앞줄 뒷줄 몇 줄까지
#define CASTLE_ROOM_CREW_RANKS               2

//출정 준비 위로 성을 더 띄우는 몫(_2X 배)
#define STAGE_LOADOUT_HEADROOM               10

//가방에 올릴 수 있는 동료 수
#define PVP_GRID_CREW_MAX                    3

//시작 성의 방/포탑 자재 계수(%). 3~4시간 초반 성장용이며 골드·공사 시간·이후 성 비용은 유지
#define CASTLE_STARTER_MATERIAL_PCT          40

//공병 별당 포격 증가율
#define STRAT_CANNON_STAR_PCT                8

//가장 강한 공병 하나의 최대 포격 증가율
#define STRAT_CANNON_CAP_PCT                 50

//일반 전투 행동당 치유 합산 상한
#define STRAT_HEAL_CAP_PCT                   12

//일반 전투 지원 방어막 회복 합산 상한
#define STRAT_SHIELD_CAP_PCT                 18

//치유 방어 공병 동료 직접 공격 비율
#define STRAT_UTILITY_HIT_PCT                55

//일반 전투 광역의 증원별 추가 피해 비율
#define STRAT_SPLASH_PCT                     55

//레이드 광역의 대상별 피해 비율
#define STRAT_RAID_AREA_PCT                  65

//레이드 치유 동료 전체 초당 최대 체력 회복률
#define STRAT_RAID_HEAL_RATE_PCT             .5

//레이드 방어 동료 피해 감소 상한
#define STRAT_RAID_GUARD_CAP_PCT             20

//레이드 빙결 동료 피해 감소 상한
#define STRAT_RAID_CHILL_CAP_PCT             15

//Flat room energy capacity bonus limit; saved effect 11 remains compatible
#define HEART_ROOM_CAPACITY_MAX              60

//Fogra native laser damage versus reduced boss basic budget; sync boss-attack-patterns.tsv
#define FOGRA_LASER_DAMAGE_PCT               1000

//Fogra native body fan damage versus reduced boss basic budget; sync boss-attack-patterns.tsv
#define FOGRA_FAN_DAMAGE_PCT                 125

//Fogra native satellite barrage versus reduced boss basic budget; sync boss-attack-patterns.tsv
#define FOGRA_SATELLITE_DAMAGE_PCT           300

//Native three-shot satellite bursts per satellite in its dedicated barrage turn
#define FOGRA_SATELLITE_VOLLEYS              6

//Native boss basic attack budget; special pattern multipliers apply relative to this
#define BOSS_NATIVE_BASIC_PCT                35

//Account growth stars per successful equipment enhancement
#define ACCOUNT_STAR_EQUIPMENT_BASE          3

//Additional stars per equipment rarity
#define ACCOUNT_STAR_EQUIPMENT_RARITY        2

//Account growth stars per successful hero training
#define ACCOUNT_STAR_HERO_BASE               10

//Account growth stars per completed room or turret upgrade
#define ACCOUNT_STAR_CASTLE_ROOM             8

//Base stars per completed castle expansion
#define ACCOUNT_STAR_CASTLE_EXPANSION        30

//Growth stars for the first account level; three times the previous curve
#define ACCOUNT_STAR_LEVEL_BASE              300

//Additional growth stars required per account level
#define ACCOUNT_STAR_LEVEL_STEP              75

//Growth stars per completed 15-encounter normal stage
#define ACCOUNT_STAR_REGION_CLEAR_BASE       300

//Additional clear stars per authored castle stage, zero based
#define ACCOUNT_STAR_REGION_CLEAR_STEP       60

//Free basic material production interval in seconds (previously 600)
#define MATERIAL_PRODUCTION_SECONDS          3600

//Free basic material storage cap in production intervals; retain eight hours
#define MATERIAL_PRODUCTION_TICKS            8

#endif

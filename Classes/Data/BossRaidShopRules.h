#pragma once
//---- 보스 습격의 3칸 룰렛 상점 수치 ----
//
//히어로 혼자 시작해 맞힐 때마다 코인을 벌고, 자동으로 도는 3칸 룰렛에 나온
//동료·장비 가운데 하나를 산다. 상점·전투 수치를 고칠 곳은 여기 한 곳이다.
//규칙은 BossRaidShop.h, 전투 기본값은 BossRaidRules.h.
//
//적은 BalancePacing.h의 지역별 기준, 아군은 실제 계정 화력을 사용한다.
//아래 배수는 해당 기준 전력에서의 5~10분 전투/상점 템포를 정한다.
namespace BossRaidShopRules {

//---- 코인 ----
enum { StartCoins = 60 };          //★1 하나 값. 비싼 것은 모아야 산다.
enum { HeroHitCoins = 4 };         //히어로가 한 번 맞힐 때(셋이 함께 친다)
enum { AllyHitCoins = 2 };         //동료가 한 번 맞힐 때
enum { KillCoins = 3 };            //졸병 하나 쓰러질 때
enum { ProductionCoins = 1 };      //성의 생산: 전투 중 설비가 최대로 돌아 초당 만드는 코인. 히어로가 쓰러져도 막히지 않는다.

//---- 값 ----
constexpr int Price[6] = { 60, 120, 240, 440, 800, 1400 };   //★1 ~ ★6
enum { PriceRisePct = 4 };         //하나 살 때마다 모든 값이 이만큼 오른다
enum { GearPricePct = 55 };        //장비 값 = 같은 별 동료의 이 비율. 다시 돌리기에도 돈이 들어 장비는 싸게 둔다.
enum { TrialPricePct = 100 };      //보유하지 않은 것(이번 전투만)의 값 비율
enum { RerollBase = 20, RerollStep = 5 };

//---- 룰렛 ----
enum { LuckyPerMille = 20 };       //한 번 돌 때 미획득 고급품이 끼어들 확률(‰). 전투당 한 번.
enum { LuckyMinStar = 4 };
enum { AllyChancePct = 65, AllyChanceFullPct = 35 };   //동료 칸이 날 확률(빈 자리 있음 / 가득 참)
constexpr float LateAt = 300.f;    //이때까지 별 비중이 초반에서 후반으로 옮겨 간다
constexpr int EarlyWeight[6] = { 52, 30, 12, 4, 2, 1 };
constexpr int LateWeight[6]  = { 6, 12, 24, 30, 18, 10 };

//---- 동료 ----
enum { AllyUnitPct = 35 };         //★1 동료의 초당 화력 = 히어로의 35%
constexpr int StarPowerPct[6] = { 100, 165, 270, 440, 720, 1150 };
enum { AllyLevelPct = 3 };         //보유 동료 레벨 1 당

//---- 히어로 셋 (총력전) : 0 검사 · 1 거너 · 2 부메랑 ----
constexpr int HeroHpPct[3] = { 260, 120, 160 };         //기준 체력의 %. 앞에서 맞는 검사가 가장 튼튼하다.
//한 사람의 초당 화력은 기준(히어로 하나)의 HeroSharePct % 다.
enum { HeroCount = 3, HeroSharePct = 55 };
constexpr float HeroEveryOf[3] = { 1.2f, 1.0f, 1.5f };
constexpr float HeroReachOf[3] = { .09f, .36f, .28f };   //기본 공격이 닿는 거리. 검사는 붙어야 한다.
constexpr float HeroHomeOf[3] = { .12f, -.02f, .05f };   //칠 것이 없을 때 서는 자리
constexpr float HeroDelayOf[3] = { .28f, .42f, .45f };   //맞는 순간(화면이 실제 동작에서 다시 잰다)
constexpr float HeroLastsOf[3] = { .38f, 2.18f, .70f };  //기본 공격 한 번의 길이

//---- 장비 (부위마다 하나만 걸치고 더 높은 별로 갈아 낀다) ----
//투구·하체는 성에 주는 효과라 세 히어로의 몫을 3 으로 나눠 더한다.
constexpr int WeaponPct[6] = { 40, 90, 160, 250, 380, 560 };   //히어로 공격력 +
constexpr int GlovePct[6]  = { 8, 14, 20, 27, 34, 42 };        //히어로 공격 간격 -
constexpr int ArmorPct[6]  = { 30, 60, 100, 150, 220, 320 };   //히어로 최대 체력 + (사면 가득 차고 일어선다)
constexpr int HelmPct[6]   = { 8, 15, 24, 35, 48, 65 };        //성 최대 체력 +
constexpr float HelmRepairPct[6] = { .04f, .07f, .11f, .16f, .22f, .30f };  //(투구) 성 초당 수리 %
constexpr int PantsPct[6]  = { 8, 14, 20, 27, 35, 45 };        //보스가 성에 주는 피해 -
constexpr int BootsPct[6]  = { 30, 60, 100, 150, 220, 300 };   //히어로 타격 코인 +
constexpr int NeckPct[6]   = { 5, 9, 14, 20, 28, 38 };         //동료 피해 +
constexpr int RingPct[6]   = { 6, 11, 17, 24, 32, 42 };        //모든 코인 +

//---- 긴 전투 (짧으면 5분, 길면 10분) ----
constexpr float BossHpSeconds = 2400.f;   //보스 체력 = 히어로 초당 화력 × 이 값
constexpr float MinionHpHits = 1.5f;       //첫 차수 졸병 체력 = 기준 히어로 한 방 × 0.8 × 밀도 보정
enum { MinionCountBase = 20 };            //밀도 보정 = 20 / 한 차수의 졸병 수
//한 판은 보스 하나 + 졸병 99 = 100 마리의 한 웨이브다. 모두 잡으면 끝난다.
//졸병은 몰려오지 않고 SpawnSeconds 에 걸쳐 하나씩 온다.
enum { Minions = 99 };
constexpr float SpawnSeconds = 330.f;
//보스는 화면 밖에서 와서 성까지 앞으로만 걷는다. BossStopX 는 앞면이 성에 닿는 자리(규칙 좌표)이고
//거기까지 BossArriveSeconds 가 걸린다. 자리를 지키는 보스(바하무트·기계)는 걷지 않는다.
constexpr float BossStopX = .30f;
constexpr float BossArriveSeconds = 360.f;
constexpr float MinionCrowdLow = .3f, MinionCrowdHigh = 1.5f;
constexpr float CycleSeconds = 75.f;      //증원 목록이 이 간격으로 다시 온다
constexpr float CycleHpGrowth = .8f;      //차수마다 졸병 체력 +80%
//성의 대포: CannonFirst 초에 첫 발. 타격 연출 종료 뒤 CannonEvery 초 동안 재장전하고 발사한다.
//한 발 = 히어로 초당 화력 × CannonSeconds.
constexpr float CannonFirst = 8.f, CannonEvery = 16.f, CannonSeconds = 3.f;
constexpr float BossEvery = 6.f;
constexpr float BossPct = 1.3f;           //내려치기 한 번 = 성 최대 체력의 %
constexpr float MinionHeroPct = .3f;
constexpr float MinionCastlePct = .2f;
constexpr float EnrageAt = 420.f;         //광폭: 여기부터 내려치기가 점점 세진다
constexpr float EnrageStep = 18.f;        //이만큼 지날 때마다 +100%
constexpr float AutoSaveSeconds = 2.f;    //중간 저장 간격(구매·다시 돌리기는 즉시)
}

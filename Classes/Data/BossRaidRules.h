#pragma once
//---- 보스 습격 (3일마다 성을 치러 오는 거대 보스) 의 수치 ----
//
//수치를 고칠 곳은 여기 한 곳이다. 규칙은 BossRaidModel.h.
//
//실전 지역별 적 기준은 BalancePacing.h에 있다. 계정 강화에 맞춰 적이 커지지 않는다.
//지역을 지정하지 않는 독립 모델 검증만 예전 팀 DPS 기준을 사용한다.
namespace BossRaidRules {

enum { PeriodDays = 3 };
// Debug and release both obey the invasion calendar. Isolated explicit review
// fixtures may enter their prepared scene without changing this gameplay rule.
constexpr bool TestAlwaysOpen = false;
//epochDay = 1970-01-01 부터 센 날. 0 이면 오늘 온다.
inline int daysLeft(long long epochDay) { return (int)((PeriodDays - epochDay % PeriodDays) % PeriodDays); }
inline bool open(long long epochDay) { return TestAlwaysOpen || daysLeft(epochDay) == 0; }
// The icon and entry gate share the same three-day calendar boundary.
// A scheduled invasion remains open for its existing calendar day.
inline long long secondsUntilInvasion(long long epochSeconds) {
    const long long day = epochSeconds / 86400;
    if (open(day)) return 0;
    return daysLeft(day) * 86400LL - epochSeconds % 86400;
}

//---- 체력 (초당 화력의 몇 초어치) ----
constexpr float BossSeconds = 45.f;
constexpr float MinionSeconds = .75f;
enum { CastleHealthMul = 10 };   //성 체력 = 히어로 체력 × 10 × (100 + 성 방어 보너스)%

//---- 자리 (0 = 히어로가 선 곳, 1 = 화면 오른쪽 끝) ----
constexpr float SpawnX = 1.02f;
constexpr float MeleeX = .07f;     //졸병이 히어로를 치는 자리
constexpr float CastleX = -.14f;   //히어로가 쓰러지면 여기까지 와서 성을 친다
constexpr float BossStartX = 1.35f;
constexpr float BossStandX = .80f;

//---- 졸병 ----
constexpr float SpawnFirst = 2.f;
constexpr float SpawnEvery = 2.4f;     //처음 간격
constexpr float SpawnFastest = 1.5f;   //SpawnRamp 초 뒤의 간격
constexpr float SpawnRamp = 90.f;
enum { MaxMinions = 100, MaxFrontliners = 4 };
//돌격: RushEvery 초마다 셋이 한꺼번에 몰려온다. 그중 일부가 히어로 앞까지 닿는다.
constexpr float RushFirst = 14.f;
constexpr float RushEvery = 18.f;
enum { RushCount = 3, RushHpPct = 30 };   //동료가 둘보다 적으면 수를 줄인다
constexpr float RushSpeed = .26f;
constexpr float MinionSpeed = .12f;
constexpr float MinionFirstHit = .5f;
constexpr float MinionWindup = .40f;
constexpr float MinionHitEvery = 1.6f;
enum { MinionHeroPct = 4, MinionCastlePct = 1 };

//---- 보스 ----
constexpr float BossSpeed = .008f;
constexpr float BossFirstHit = 3.f;
constexpr float BossHitEvery = 6.f;
constexpr float BossWindup = 1.4f;   //내려치기 전에 알리는 시간
enum { BossHitPct = 4 };

//---- 아군 ----
constexpr float HeroEvery = 1.2f;
enum { HeroDamagePct = 300 };      //무기 공격력의 몇 % (검 블록 한 방과 같다)
constexpr float HeroReach = .35f;  //이 안의 졸병을 먼저 친다. 없으면 보스에게 검기를 날린다
constexpr float GuardX = .28f;     //이 안으로 들어온 졸병은 동료도 먼저 친다. 없으면 보스
constexpr float ShotFlight = .45f;
constexpr float HeroFlightNear = .12f;
constexpr float HeroFlightFar = .35f;
}

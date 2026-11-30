#pragma once
// 거리 눈금 전투의 수치 전부. 근거: castle-survivor-combat-spec.md (v0.1, 모두 초안).
// 고칠 때는 여기 한 곳만 고친다. 전투 식은 FieldBattleModel.h.
namespace FieldRules {
enum { MapLength = 8, Rows = MapLength + 1, Knockback = 1, MaxEnemies = 40 };
enum Kind { Grunt, Swarm, Shield, Brute, Splitter, Mini, Catapult, Summoner, Drummer, Boss, KindCount };
struct Def {
	const char* name;
	int hp;			// 사양서의 baseHP. 졸병 4 가 기준이다.
	int castleDmg;		// 성문 피해. 히어로가 살아 있으면 히어로가 (이 값 x 잡몹 공격력) 만큼 맞는다.
	int cooldown;		// 고정형 능력 주기(턴). 0 이면 능력 없음.
	bool stationary, knockbackImmune;
	int spawnRow;
};
static const Def Defs[KindCount] = {
	{ u8"졸병",   4,  1, 0, false, false, MapLength },
	{ u8"떼거리", 1,  1, 0, false, false, MapLength },
	{ u8"방패병", 6,  1, 0, false, false, MapLength },
	{ u8"거구",   15, 3, 0, false, true,  MapLength },
	{ u8"분열체", 6,  1, 0, false, false, MapLength },
	{ u8"분열 조각", 2, 1, 0, false, false, MapLength },
	{ u8"투석병", 5,  0, 2, true,  true,  7 },
	{ u8"소환사", 8,  0, 3, true,  true,  7 },
	{ u8"북잡이", 6,  0, 0, true,  true,  MapLength },
	// 보스 특수 능력은 다음 단계. 지금은 넉백을 안 받는 큰 전진형이다. 체력은 지금 웨이브 곡선의 보스 값.
	{ u8"보스",   0,  5, 0, false, true,  MapLength },
};
enum {
	CastleBaseHp = 20,		// 성문 기본 HP. 방어 관련 방 강화 %만큼 는다.
	FinalBossCastleDmg = 10,
	CatapultDamage = 1,		// 투석병 한 번에 깎는 성문 HP
	ShieldGridPct = 50,		// 방패가 있는 동안 그리드 공격이 받는 비율
	DrummerCutQuarters = 1,		// 북잡이: 전진형이 받는 피해를 (졸병 체력 / 4) x 이 값만큼 줄인다
	SplitCount = 2,
	// 졸병 체력 = 그 웨이브의 옛 단일 몬스터 체력 x GruntHpNum / GruntHpDen
	GruntHpNum = 4, GruntHpDen = 15,
};
// 빙결 동료: 적 턴 삭제 대신 추가 피해(%). 합성 별 기준.
inline int ChillBonusPct(int level) { return level >= 5 ? 60 : level >= 3 ? 30 : 10; }

struct Spawn { int turn, kind, count, row; };	// row 0 = 그 적의 기본 자리
enum { MaxSpawns = 6 };
struct Wave { int count; Spawn spawns[MaxSpawns]; };
// 15 웨이브. 6 웨이브부터는 전진형 위협 1 + 고정형 위협 1 이 기본이다(사양서 5.2).
static const Wave Waves[15] = {
	{ 3, { {1,Grunt,1,0}, {2,Grunt,1,0}, {4,Grunt,1,0} } },
	{ 3, { {1,Grunt,2,0}, {3,Grunt,2,0}, {5,Grunt,1,0} } },
	{ 3, { {1,Grunt,1,0}, {2,Swarm,5,0}, {4,Grunt,2,0} } },
	{ 3, { {1,Shield,1,0}, {2,Grunt,2,0}, {4,Shield,1,0} } },
	{ 3, { {1,Boss,1,0}, {2,Grunt,2,0}, {5,Grunt,2,0} } },
	{ 3, { {1,Grunt,2,0}, {1,Catapult,1,0}, {3,Grunt,2,0} } },
	{ 3, { {1,Brute,1,0}, {2,Grunt,2,0}, {4,Grunt,1,0} } },
	{ 3, { {1,Summoner,1,0}, {2,Swarm,5,0}, {4,Grunt,1,0} } },
	{ 3, { {1,Splitter,1,0}, {2,Shield,1,0}, {4,Splitter,1,0} } },
	{ 4, { {1,Boss,1,0}, {1,Drummer,1,0}, {3,Grunt,2,0}, {5,Shield,1,0} } },
	{ 4, { {1,Drummer,1,0}, {2,Shield,1,0}, {3,Grunt,2,0}, {5,Shield,1,0} } },
	{ 3, { {1,Brute,1,0}, {2,Catapult,1,0}, {4,Brute,1,0} } },
	{ 3, { {1,Summoner,1,0}, {2,Swarm,5,0}, {5,Swarm,5,0} } },
	{ 3, { {1,Splitter,2,0}, {2,Drummer,1,0}, {3,Brute,1,0} } },
	{ 3, { {1,Boss,1,0}, {3,Catapult,1,0}, {5,Grunt,2,0} } },
};
}

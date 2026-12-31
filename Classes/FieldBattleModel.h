#pragma once
// 거리 눈금 전투(0 = 성문, 8 = 등장). 엔진을 모르는 순수 로직이라 시험과 시뮬레이터가 그대로 돌린다.
// 수치는 Data/FieldRules.h.
#include <algorithm>
#include <sstream>
#include <vector>
#include "Data/FieldRules.h"
#include "Def/EnemyDef.h"

#pragma pack(push, 8)
namespace FieldBattle {
using namespace FieldRules;

struct Enemy {
	int npc=-1; // Exact palette for independently targetable boss summons.
	int id = 0, kind = Grunt, row = MapLength;
	long long hp = 0, maxHp = 0;
	bool shield = false, fresh = true;	// fresh: 이번 턴에 나왔다(고정형 능력은 아직 안 센다)
	int cooldown = 0;
	long long dot = 0;
	int dotTurns = 0;
};
// 화면이 재생할 일. 모델은 한 번에 계산하고, 그리는 쪽이 차례로 보여 준다.
enum EventType { Hit, Death, Knock, Advance, Attack, CastleHit, Summon, SpawnIn };
struct Event { int type; int id; int from, to; long long amount; bool onHero; long long displayDamage=0; };

struct State {
	bool active = false;
	// killMark: 번개를 이미 채워 준 처치 수. kills 가 이보다 크면 이번 행동에서 잡은 것이 있다.
	int wave = 0, turn = 1, nextId = 1, kills = 0, killMark = 0;
	long long castle = 0, castleMax = 0;
	long long gruntHp = 1, bossHp = 1, heroUnit = 1;
	std::vector<Enemy> enemies;
	std::vector<Event> events;
	int bossNpc=-1;

	static bool stationary(int kind) { return Defs[kind].stationary; }
	long long hpOf(int kind) const {
		if (kind == Boss) return std::max(1LL, bossHp);
		return std::max(1LL, gruntHp * Defs[kind].hp / Defs[Grunt].hp);
	}
	int castleDamageOf(int kind) const {
		return kind == Boss && wave == 14 ? FinalBossCastleDmg : Defs[kind].castleDmg;
	}
	static long long castleFor(int defenseBonusPct) {
		return std::max(1LL, (long long)CastleBaseHp * (100 + std::max(0, std::min(1000, defenseBonusPct))) / 100);
	}
	Enemy* find(int id) { for (auto& e : enemies) if (e.id == id) return &e; return nullptr; }
	const Enemy* find(int id) const { for (const auto& e : enemies) if (e.id == id) return &e; return nullptr; }
	void spawn(int kind, int row, bool fresh = true) {
		if ((int)enemies.size() >= MaxEnemies) return;
		Enemy e;
		e.id = nextId++; e.kind = kind;
		if(kind==Boss)e.npc=bossNpc;
		e.row = std::max(0, std::min((int)MapLength, row > 0 ? row : Defs[kind].spawnRow));
		e.hp = e.maxHp = hpOf(kind);
		e.shield = kind == Shield; e.fresh = fresh; e.cooldown = Defs[kind].cooldown;
		enemies.push_back(e);
		events.push_back({ SpawnIn, e.id, e.row, e.row, 0, false });
	}
	void spawnTurn() {
		const Wave& w = FieldRules::Waves[std::max(0, std::min(14, wave))];
		for (int i = 0; i < w.count; ++i)
			if (w.spawns[i].turn == turn)
				for (int n = 0; n < w.spawns[i].count; ++n) spawn(w.spawns[i].kind, w.spawns[i].row);
	}
	// 새 웨이브. 성문 HP 는 웨이브 사이에 회복되지 않으므로 여기서 건드리지 않는다.
	void begin(int waveIndex, long long monsterHp, long long boss, long long attack) {
		active = true; wave = std::max(0, std::min(14, waveIndex)); turn = 1; nextId = 1; kills = killMark = 0;
		gruntHp = std::max(1LL, monsterHp * GruntHpNum / GruntHpDen); bossHp = std::max(1LL, boss); heroUnit = std::max(1LL, attack);
		enemies.clear(); events.clear();
		spawnTurn();
	}
	long long pendingHp() const {
		const Wave& w = FieldRules::Waves[std::max(0, std::min(14, wave))];
		long long sum = 0;
		for (int i = 0; i < w.count; ++i) if (w.spawns[i].turn > turn) sum += hpOf(w.spawns[i].kind) * w.spawns[i].count;
		return sum;
	}
	bool pending() const { return pendingHp() > 0; }
	long long totalHp() const { long long sum = pendingHp(); for (const auto& e : enemies) sum += std::max(0LL, e.hp); return sum; }
	bool cleared() const { return enemies.empty() && !pending(); }
	// 그리드 공격의 대상: 성문에 가장 가까운 줄, 같은 줄에서는 먼저 나온 적.
	const Enemy* front() const {
		const Enemy* best = nullptr;
		for (const auto& e : enemies)
			if (e.hp > 0 && (!best || e.row < best->row || (e.row == best->row && e.id < best->id))) best = &e;
		return best;
	}
	const Enemy* frontOfRow(int row) const {
		const Enemy* best = nullptr;
		for (const auto& e : enemies) if (e.hp > 0 && e.row == row && (!best || e.id < best->id)) best = &e;
		return best;
	}
	bool drummerAlive() const { for (const auto& e : enemies) if (e.kind == Drummer && e.hp > 0) return true; return false; }
	long long hurt(Enemy& e, long long damage, bool cannon) {
		if (damage <= 0 || e.hp <= 0) return 0;
		if (e.shield && !cannon) damage = std::max(1LL, damage * ShieldGridPct / 100);
		if (!stationary(e.kind) && drummerAlive()) damage = std::max(1LL, damage - gruntHp * DrummerCutQuarters / 4);
		const long long dealt = std::min(e.hp, damage);
		e.hp -= dealt;
		if (cannon) e.shield = false;		// 방패 파괴: 피해는 그대로 들어가고 방패가 풀린다
		events.push_back({ Hit, e.id, e.row, e.row, dealt, false, damage });
		return dealt;
	}
	// 죽은 적을 치운다. 분열체는 같은 줄에 조각 둘을 남긴다. 잡은 수를 돌려준다.
	int cleanup() {
		int dead = 0;
		std::vector<int> splitRows;
		for (const auto& e : enemies) if (e.hp <= 0) {
			++dead; events.push_back({ Death, e.id, e.row, e.row, 0, false });
			if (e.kind == Splitter) splitRows.push_back(e.row);
		}
		enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](const Enemy& e) { return e.hp <= 0; }), enemies.end());
		for (int row : splitRows) for (int n = 0; n < SplitCount; ++n) {
			spawn(Mini, row == 0 ? -1 : row, true);
			if (row == 0 && !enemies.empty()) { enemies.back().row = 0; events.back().from = events.back().to = 0; }
		}
		kills += dead;
		return dead;
	}
	long long gridHit(long long damage, long long dot = 0, int dotTurns = 0) {
		const Enemy* t = front();
		if (!t) return 0;
		Enemy* e = find(t->id);
		const long long dealt = hurt(*e, damage, false);
		if (dot > 0 && e->hp > 0) { e->dot = std::max(e->dot, dot); e->dotTurns = std::max(e->dotTurns, dotTurns); }
		cleanup();
		return dealt;
	}
	// 포 한 발. 광역(area)은 그 줄 전체를 치고 밀지 않는다. 직사는 그 줄 맨 앞 하나를 치고 살아남으면 한 칸 민다.
	long long cannon(int row, long long damage, bool area) {
		std::vector<int> targets;
		if (area) { for (const auto& e : enemies) if (e.hp > 0 && e.row == row) targets.push_back(e.id); }
		else if (const Enemy* e = frontOfRow(row)) targets.push_back(e->id);
		long long total = 0;
		for (int id : targets) total += hurt(*find(id), damage, true);
		if (!area) for (int id : targets) {
			Enemy* e = find(id);
			if (e && e->hp > 0 && !Defs[e->kind].knockbackImmune && !stationary(e->kind)) {
				const int to = std::min((int)MapLength, e->row + Knockback);
				if (to != e->row) events.push_back({ Knock, e->id, e->row, to, 0, false });
				e->row = to;
			}
		}
		cleanup();
		return total;
	}
	void hitCastle(long long amount, int id, int row) {
		const long long dealt = std::min(castle, std::max(0LL, amount));
		castle -= dealt;
		events.push_back({ CastleHit, id, row, row, dealt, false });
	}
	// 플레이어 행동 뒤의 적 차례: 전진 -> 성문 공격 -> 고정형 능력 -> 지속 피해 -> 다음 턴 등장.
	// 성문 앞에는 히어로가 서 있다. 살아 있으면 방어막, 체력 순으로 히어로가 맞고, 쓰러진 뒤에는 성문이 맞는다.
	// halve: 방어구가 이번 턴 히어로가 받는 몫을 반으로 줄인다. 성문 몫은 그대로다.
	void enemyPhase(long long& guard, long long& heroHp, bool halve = false) {
		for (auto& e : enemies) if (!stationary(e.kind) && e.row > 0) {
			events.push_back({ Advance, e.id, e.row, e.row - 1, 0, false });
			--e.row;
		}
		for (const auto& e : enemies) {
			if (stationary(e.kind) || e.row != 0 || e.hp <= 0) continue;
			if (heroHp > 0) {
				long long amount = heroUnit * castleDamageOf(e.kind);
				if (halve) amount = (amount + 1) / 2;
				const long long blocked = std::max(0LL, std::min(guard, amount));
				guard -= blocked; amount -= blocked;
				const long long dealt = std::min(heroHp, amount);
				heroHp -= dealt;
				events.push_back({ Attack, e.id, 0, 0, dealt + blocked, true });
			} else hitCastle(castleDamageOf(e.kind), e.id, 0);
		}
		std::vector<int> summonRows;
		for (auto& e : enemies) {
			if (!stationary(e.kind) || !Defs[e.kind].cooldown || e.hp <= 0) continue;
			if (e.fresh) continue;		// 나온 턴에는 세지 않는다
			if (--e.cooldown > 0) continue;
			e.cooldown = Defs[e.kind].cooldown;
			if (e.kind == Catapult) hitCastle(CatapultDamage, e.id, e.row);
			else if (e.kind == Summoner) { summonRows.push_back(e.row - 1); events.push_back({ Summon, e.id, e.row, e.row - 1, 0, false }); }
		}
		for (int row : summonRows) spawn(Grunt, std::max(1, row));
		int source=-1,row=0;long long health=1;
		for(const auto& e:enemies)if(e.kind==Boss&&e.npc>=3&&3+(e.npc-3)%51==ENEMY_CASTLE_BOSS3&&e.hp>0&&turn%2==0){source=e.npc;row=std::max(1,e.row-1);health=std::max(1LL,e.maxHp/7);break;}
		int bugs=0;for(const auto& e:enemies)bugs+=e.kind==Mini&&e.npc>=3;
		if(source>=0&&bugs<4&&(int)enemies.size()<MaxEnemies){spawn(Mini,row);enemies.back().npc=source;enemies.back().hp=enemies.back().maxHp=health;}
		for (auto& e : enemies) if (e.dotTurns > 0) { hurt(e, e.dot, false); --e.dotTurns; }
		cleanup();
		++turn;
		for (auto& e : enemies) e.fresh = false;
		spawnTurn();
	}
	void encode(std::ostringstream& o) const {
		o << ' ' << active;
		if (!active) return;
		o << ' ' << wave << ' ' << turn << ' ' << nextId << ' ' << kills << ' ' << killMark << ' ' << castle << ' ' << castleMax
		  << ' ' << gruntHp << ' ' << bossHp << ' ' << heroUnit << ' ' << enemies.size();
		o << ' ' << bossNpc;
		for (const auto& e : enemies){
			o << ' ' << e.id << ' ' << e.kind << ' ' << e.row << ' ' << e.hp << ' ' << e.maxHp << ' ' << e.shield << ' ' << e.fresh
			  << ' ' << e.cooldown << ' ' << e.dot << ' ' << e.dotTurns;
			o << ' ' << e.npc;
		}
	}
	bool decode(std::istringstream& in,bool exactNpc=true) {
		State s;
		if (!(in >> s.active)) return false;
		if (!s.active) { *this = s; return true; }
		int count = 0;
		if (!(in >> s.wave >> s.turn >> s.nextId >> s.kills >> s.killMark >> s.castle >> s.castleMax >> s.gruntHp >> s.bossHp >> s.heroUnit >> count)
			|| s.wave < 0 || s.wave > 14 || s.turn < 1 || s.turn > 100000 || s.nextId < 1 || s.kills < 0 || s.killMark < 0 || s.killMark > s.kills
			|| s.castleMax < 1 || s.castle < 0 || s.castle > s.castleMax || s.gruntHp < 1 || s.bossHp < 1 || s.heroUnit < 1
			|| count < 0 || count > MaxEnemies) return false;
		if(exactNpc&&(!(in>>s.bossNpc)||s.bossNpc < -1||s.bossNpc>=360))return false;
		for (int i = 0; i < count; ++i) {
			Enemy e;
			if (!(in >> e.id >> e.kind >> e.row >> e.hp >> e.maxHp >> e.shield >> e.fresh >> e.cooldown >> e.dot >> e.dotTurns)
				|| e.id < 1 || e.id >= s.nextId || e.kind < 0 || e.kind >= KindCount || e.row < 0 || e.row > MapLength
				|| e.maxHp < 1 || e.hp < 0 || e.hp > e.maxHp || e.cooldown < 0 || e.cooldown > 100 || e.dot < 0 || e.dotTurns < 0 || e.dotTurns > 100) return false;
			if(exactNpc&&(!(in>>e.npc)||e.npc < -1||e.npc>=360))return false;
			s.enemies.push_back(e);
		}
		*this = s;
		return true;
	}
};
}
#pragma pack(pop)

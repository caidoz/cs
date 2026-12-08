// 거리 눈금 전투(FieldBattleModel.h + Run 의 눈금 경로) 시험. tools/merge_roulette/test_field.cmd 로 돌린다.
#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/Data/MergeTreeData.h"
#include <cstdio>
#include <iostream>
using namespace MergeRoulette;
using FieldBattle::State;
namespace F = FieldRules;

static int failures = 0;
#define CHECK(x) do { if (!(x)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #x); } } while (0)

// 눈금만 비운 채 켠 상태. 졸병 체력 100.
static State empty() {
	State s; s.active = true; s.wave = 0; s.turn = 100; s.gruntHp = 100; s.bossHp = 1000; s.heroUnit = 10;
	s.castle = s.castleMax = 20; return s;
}
static Block block(int f, int lv, int x, int y, int crew = -1) {
	Block b; b.family = f; b.level = lv; b.x = x; b.y = y;
	b.crew = f < Roles ? (crew >= 0 ? crew : MergeTrees::CrewAt(f, lv, 0)) : -1; return b;
}
static Run fieldRun(int wave = 0) {
	Run r; r.choosing = false; r.wave = wave; r.setVitals(200, 0); r.lives = r.maxLives; r.guard = r.guardMax;
	r.beginField(165, 165, 12, 0); return r;
}
static void playOut(Run& r) { while (r.step()) {} r.fieldTurn(); r.finish(); }

int main() {
	{	// 전진: 눈금을 한 턴에 한 칸. 0 에 닿은 턴부터 때린다.
		State s = empty(); s.spawn(F::Grunt, 2);
		long long guard = 5, hp = 100;
		s.enemyPhase(guard, hp); CHECK(s.enemies[0].row == 1 && hp == 100 && guard == 5);
		s.enemyPhase(guard, hp); CHECK(s.enemies[0].row == 0 && guard == 0 && hp == 95);
		s.enemyPhase(guard, hp); CHECK(s.enemies[0].row == 0 && hp == 85 && s.castle == 20);
	}
	{	// 히어로가 쓰러지면 성문이 맞는다. 넘친 피해는 성문으로 넘어가지 않는다.
		State s = empty(); s.spawn(F::Brute, 1);
		long long guard = 0, hp = 5;
		s.enemyPhase(guard, hp); CHECK(hp == 0 && s.castle == 20);
		s.enemyPhase(guard, hp); CHECK(s.castle == 17);
	}
	{	// 방어구의 반감은 히어로 몫에만.
		State s = empty(); s.spawn(F::Grunt, 1); long long guard = 0, hp = 100;
		s.enemyPhase(guard, hp, true); CHECK(hp == 95);
	}
	{	// 그리드 공격: 가장 가까운 줄, 같은 줄은 먼저 나온 적. 넘친 피해는 버린다.
		State s = empty(); s.spawn(F::Grunt, 5); s.spawn(F::Grunt, 3); s.spawn(F::Grunt, 3);
		const int first = s.enemies[1].id, second = s.enemies[2].id;
		s.gridHit(30); CHECK(s.find(first)->hp == 70 && s.find(second)->hp == 100);
		s.gridHit(500); CHECK(!s.find(first) && s.find(second)->hp == 100 && s.enemies.size() == 2 && s.kills == 1);
	}
	{	// 방패: 그리드 피해 절반, 대포는 그대로 넣고 방패를 깬다.
		State s = empty(); s.spawn(F::Shield, 4); const int id = s.enemies[0].id;
		CHECK(s.hpOf(F::Shield) == 150);
		s.gridHit(40); CHECK(s.find(id)->hp == 130 && s.find(id)->shield);
		s.cannon(4, 40, true); CHECK(s.find(id)->hp == 90 && !s.find(id)->shield && s.find(id)->row == 4);
		s.gridHit(40); CHECK(s.find(id)->hp == 50);
	}
	{	// 직사: 맨 앞 하나만, 살아남으면 한 칸 밀린다. 광역: 줄 전체, 밀지 않는다.
		State s = empty(); s.spawn(F::Grunt, 3); s.spawn(F::Grunt, 3);
		const int a = s.enemies[0].id, b = s.enemies[1].id;
		s.cannon(3, 40, false); CHECK(s.find(a)->row == 4 && s.find(a)->hp == 60 && s.find(b)->row == 3 && s.find(b)->hp == 100);
		State t = empty(); t.spawn(F::Grunt, 3); t.spawn(F::Grunt, 3); t.spawn(F::Grunt, 4);
		t.cannon(3, 40, true); CHECK(t.enemies[0].hp == 60 && t.enemies[1].hp == 60 && t.enemies[2].hp == 100);
		CHECK(t.enemies[0].row == 3 && t.enemies[1].row == 3);
		State u = empty(); u.spawn(F::Grunt, F::MapLength); u.cannon(F::MapLength, 1, false); CHECK(u.enemies[0].row == F::MapLength);
	}
	{	// 넉백 면역: 거구, 고정형, 보스.
		for (int kind : { (int)F::Brute, (int)F::Catapult, (int)F::Summoner, (int)F::Drummer, (int)F::Boss }) {
			State s = empty(); s.spawn(kind, 5); s.cannon(5, 1, false); CHECK(s.enemies[0].row == 5);
		}
	}
	{	// 분열: 같은 줄에 조각 둘. 죽인 수는 분열체 하나.
		State s = empty(); s.spawn(F::Splitter, 3); s.cannon(3, 1000, false);
		CHECK(s.enemies.size() == 2 && s.enemies[0].kind == F::Mini && s.enemies[0].row == 3 && s.enemies[1].row == 3 && s.kills == 1);
		CHECK(s.enemies[0].hp == 50);
		State z = empty(); z.spawn(F::Splitter, 1); z.enemies[0].row = 0; z.cannon(0, 1000, true);
		CHECK(z.enemies.size() == 2 && z.enemies[0].row == 0 && z.enemies[1].row == 0);
	}
	{	// 북잡이: 전진형만 (졸병 체력 / 4) 덜 받는다. 최소 1.
		State s = empty(); s.spawn(F::Grunt, 3); s.spawn(F::Drummer, F::MapLength);
		s.gridHit(40); CHECK(s.enemies[0].hp == 85);
		s.gridHit(5); CHECK(s.enemies[0].hp == 84);
		s.cannon(F::MapLength, 40, true); CHECK(s.enemies[1].hp == 110);
	}
	{	// 고정형: 나온 턴에는 세지 않고, 주기마다 한 번.
		State s = empty(); s.spawn(F::Catapult, 0); s.spawn(F::Summoner, 0);
		CHECK(s.enemies[0].row == 7 && s.enemies[1].row == 7);
		long long guard = 0, hp = 100;
		s.enemyPhase(guard, hp); CHECK(s.castle == 20 && s.enemies.size() == 2);	// 나온 턴
		s.enemyPhase(guard, hp); CHECK(s.castle == 20);
		s.enemyPhase(guard, hp); CHECK(s.castle == 19 && s.enemies.size() == 2 && hp == 100);	// 투석 2턴
		s.enemyPhase(guard, hp); CHECK(s.enemies.size() == 3 && s.enemies[2].kind == F::Grunt && s.enemies[2].row == 6);	// 소환 3턴
	}
	{	// 웨이브 등장표: 턴이 돌며 나온다. 남은 적과 나올 적의 합이 체력.
		State s; s.castle = s.castleMax = 20; s.begin(0, 150, 165, 12);
		CHECK(s.enemies.size() == 1 && s.gruntHp == 40 && s.totalHp() == 120 && !s.cleared());
		s.cannon(F::MapLength, 1000, true); CHECK(s.enemies.empty() && !s.cleared() && s.totalHp() == 80);
		long long guard = 0, hp = 100;
		s.enemyPhase(guard, hp); CHECK(s.enemies.size() == 1 && s.turn == 2);
		for (int w = 0; w < 15; ++w) {
			State t; t.begin(w, 165, 600, 12); CHECK(!t.enemies.empty() && t.totalHp() > 0);
			const bool boss = (w == 4 || w == 9 || w == 14);
			bool found = false; for (const auto& e : t.enemies) if (e.kind == F::Boss) found = true;
			CHECK(found == boss);
		}
		State last; last.begin(14, 165, 600, 12); CHECK(last.castleDamageOf(F::Boss) == F::FinalBossCastleDmg);
		CHECK(State::castleFor(0) == 20 && State::castleFor(50) == 30 && State::castleFor(-10) == 20);
	}
	{	// Run: 공격은 맨 앞 하나씩. 처치하면 번개가 찬다.
		Run r = fieldRun(); CHECK(r.field.active && r.enemyHp == r.field.totalHp() && r.enemyHp == r.enemyMax && r.field.castle == 20);
		Stats st; st.weapon = 1000; st.realVitals = true;
		r.board = { block(Sword, 1, 0, 0) };
		CHECK(r.attack(st)); r.spendBattleEnergy(); CHECK(r.battleEnergy == 4);
		playOut(r); CHECK(r.battleEnergy == 5 && !r.attacking && r.field.turn == 2 && r.field.enemies.size() == 1 && r.wave == 0);
		CHECK(r.field.enemies[0].row == F::MapLength);	// 2턴 등장분. 앞의 적은 잡혔다.
	}
	{	// 헛턴: 잡지 못하면 번개가 그대로이고, 다 쓰면 패배.
		Run r = fieldRun(); Stats st; st.realVitals = true;
		for (int i = 0; i < 5; ++i) { CHECK(r.passTurn(st)); r.spendBattleEnergy(); playOut(r); }
		CHECK(r.battleEnergy == 0 && r.finishSupplies() && r.lost);
		Run copy; CHECK(copy.decode(r.encode()) && copy.lost && copy.field.active);
	}
	{	// 대포: 고른 줄에만, 빈 줄은 거절. 날아가는 중에도 저장이 돌아온다.
		Run r = fieldRun(); Stats st; st.realVitals = true;
		CHECK(!r.fireCannon(st, 10, 0, false) && !r.attacking);
		CHECK(r.fireCannon(st, 10, F::MapLength, false) && r.attacking);
		Run flying; CHECK(flying.decode(r.encode()) && flying.attacking && flying.shots.size() == 1 && flying.shots[0].block.x == F::MapLength);
		const long long before = r.enemyHp;
		CHECK(r.step() && r.enemyHp == before - 10 && r.field.enemies[0].row == F::MapLength);
	}
	{	// 쓰러진 히어로: 장비는 멈추고 동료는 친다. 판은 이어지고 성문이 무너지면 진다.
		Run r = fieldRun(); Stats st; st.weapon = 50; st.realVitals = true; st.armor[Armor - Sword][0] = 30;
		for (int c = 0; c < 64; ++c) st.crew[c].power = 7;
		r.lives = 0; r.guard = 0; r.families[0] = 0;
		r.board = { block(Sword, 1, 0, 0), block(Armor, 1, 2, 0), block(0, 1, 4, 0) };
		st.crew[r.board[2].crew].trait = Strike;
		Effects e; CHECK(r.evaluate(r.board[0], st, e).damage == 0 && r.evaluate(r.board[1], st, e).damage == 0 && e.charge == 0);
		CHECK(r.evaluate(r.board[2], st, e).damage > 0);
		CHECK(r.attack(st)); playOut(r); CHECK(!r.lost && r.heroDown());
		Run saved; CHECK(saved.decode(r.encode()) && saved.heroDown() && !saved.lost);
		r.field.enemies.clear(); r.field.spawn(F::Brute, 1); r.syncField(); r.field.castle = 2;
		CHECK(r.passTurn(st)); playOut(r); CHECK(r.field.castle == 0 && r.lost);
		Run dead; CHECK(dead.decode(r.encode()) && dead.lost);
	}
	{	// 웨이브를 비우면 다음 웨이브로. 성문은 회복되지 않고, 성을 넘기면 다 찬다.
		Run r = fieldRun(); Stats st; st.realVitals = true;
		r.field.castle = 7; r.field.turn = 50; r.field.enemies.clear(); r.field.spawn(F::Grunt, 3); r.syncField();
		CHECK(r.fireCannon(st, 1000000, 3, true)); playOut(r);
		CHECK(r.wave == 1 && r.enemyHp == 0 && r.field.castle == 7 && r.battleEnergy == 5);
		r.beginField(200, 200, 14, 100); CHECK(r.field.castle == 7 && r.field.castleMax == 20 && r.enemyHp > 0);
		r.wave = 14; r.beginField(200, 600, 30, 0); r.field.turn = 50; r.field.enemies.clear(); r.field.spawn(F::Grunt, 3); r.syncField(); r.lives = 0;
		CHECK(r.fireCannon(st, 1000000, 3, true)); playOut(r);
		CHECK(r.stage == 1 && r.wave == 0 && r.lives == r.maxLives && r.field.castle == r.field.castleMax && !r.lost);
	}
	{	// 빙결·방어구: 눈금 전투에는 적 턴 삭제가 없다. 빙결은 더 아프다.
		Run r = fieldRun(); Stats st; st.realVitals = true;
		Block crew = block(0, 3, 0, 0); st.crew[crew.crew].power = 100; st.crew[crew.crew].trait = Chill;
		Effects e; const long long chill = r.evaluate(crew, st, e).damage; CHECK(e.skip == 0);
		st.crew[crew.crew].trait = Strike; Run plain = r; plain.field.active = false; Effects p;
		st.crew[crew.crew].trait = Chill; const long long old = plain.evaluate(crew, st, p).damage;
		CHECK(chill == old * 130 / 100 && p.skip > 0);
		Effects a; r.evaluate(block(Armor, 6, 2, 0), st, a); CHECK(a.skip == 0);
	}
	{	// 눈금 전투 저장 왕복과 옛 저장.
		Run r = fieldRun(9); Stats st; st.realVitals = true;
		r.board = { block(Sword, 1, 0, 0) }; CHECK(r.attack(st));
		Run copy; CHECK(copy.decode(r.encode()) && copy.encode() == r.encode() && copy.field.enemies.size() == r.field.enemies.size());
		Run legacy; legacy.choosing = false; std::string text = legacy.encode(); Run back;
		CHECK(back.decode(text) && !back.field.active);
        // This fresh fixture has empty field/durable/reward/contact/spin journals.
        // Remove every post-v16 suffix, rather than relabeling current bytes.
        const int suffix=(SaveVersion>=17?1:0)+(SaveVersion>=18?1:0)+(SaveVersion>=19?3:0)+(SaveVersion>=21?3:0)+(SaveVersion>=22?1:0)+(SaveVersion>=23?2:0);
        for(int i=0;i<suffix;++i)text.erase(text.find_last_of(' '));
        text.replace(4, 2, "16"); CHECK(back.decode(text) && !back.field.active);
		std::string broken = r.encode(); broken.erase(broken.find_last_of(' ')); CHECK(!back.decode(broken));
	}
	{	// 무작위 행동으로 웨이브를 여러 번. 행동 도중 어느 순간에 저장해도 그대로 돌아오고, 판은 막히지 않는다.
		unsigned seed = 7; const auto pick = [&](int n) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return (int)(seed % n); };
		int cleared = 0, lost = 0, fell = 0, saves = 0, bad = 0, stuck = 0;
		for (int game = 0; game < 600; ++game) {
			Run r = fieldRun(pick(15)); r.lives = 1 + pick(40); r.guard = pick(20); Stats st; st.weapon = 20 + pick(200); st.realVitals = true; r.families[0] = 0;
			for (int c = 0; c < 64; ++c) { st.crew[c].power = 20 + pick(150); st.crew[c].trait = (Trait)pick(6); }
			st.armor[Armor - Sword][0] = pick(40);
			r.setBattleShape(18,4);	// 9x4: 아래 다섯 블록이 모두 판 안에 선다
			r.board = { block(Sword, 1 + pick(3), 0, 0), block(Armor, 1, 4, 0), block(0, 1 + pick(3), 6, 0), block(0, 1, 7, 0), block(Boots, 1, 5, 3) };
			const auto same = [&]() { ++saves; Run c; if (!c.decode(r.encode()) || c.encode() != r.encode()) { if (!bad++) std::printf("DETAIL save %s\n", r.encode().c_str()); } };
			const int wave = r.wave;
			for (int turn = 0; turn < 120 && !r.lost && r.wave == wave && r.stage == 0; ++turn) {
				const int choice = pick(5);
				bool ok = false;
				if (choice == 0) ok = r.attack(st);
				else if (choice == 1 && r.field.front()) { const int row = r.field.enemies[pick((int)r.field.enemies.size())].row; ok = r.fireCannon(st, 20 + pick(400), row, pick(2) == 1); }
				if (!ok) ok = r.passTurn(st);
				if (!ok) { ++stuck; break; }
				r.spendBattleEnergy(); same();
				while (r.step()) { same(); if (r.enemyHp <= 0) break; }
				const bool alive = r.lives > 0;
				if (r.fieldTurn()) same();
				if (alive && r.lives <= 0) ++fell;
				r.finish(); if (r.attacking) { ++stuck; break; }
				if (!r.lost) r.finishSupplies();
				same();
				if (r.enemyHp > r.enemyMax || r.field.castle < 0 || (r.wave == wave && r.stage == 0 && r.enemyHp != r.field.totalHp())) ++bad;
			}
			if (r.lost) ++lost; else if (r.wave != wave || r.stage) ++cleared; else ++stuck;
		}
		std::printf("INFO fuzz cleared=%d lost=%d hero_down=%d saves=%d bad=%d stuck=%d\n", cleared, lost, fell, saves, bad, stuck);
		CHECK(bad == 0 && stuck == 0 && cleared > 0 && lost > 0 && fell > 0);
	}
	std::printf(failures ? "%d FAIL\n" : "PASS field battle rules, run integration and save round trip\n", failures);
	return failures ? 1 : 0;
}

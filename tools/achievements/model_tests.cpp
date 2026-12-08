#include <cstdio>
#include "../../Classes/AchievementModel.h"

using namespace Achievements;

static int failures = 0;

#define CHECK(cond) do { if (!(cond)) { std::printf("FAIL line %d: %s\n", __LINE__, #cond); ++failures; } } while (0)

static const Update* find(const std::vector<Update>& u, int id)
{
	for (size_t i = 0; i < u.size(); ++i)
		if (u[i].id == id) return &u[i];
	return nullptr;
}

int main()
{
	// Catalog limits shared with the store consoles.
	int total = 0;
	for (int i = 0; i < COUNT; ++i) {
		total += def(i).points;
		CHECK(def(i).points % 5 == 0 && def(i).points >= 5 && def(i).points <= 100);
	}
	CHECK(COUNT == 40);
	CHECK(total == 820 && total <= 1000);

	// Nothing happened yet.
	State st;
	Signals s;
	CHECK(Evaluate(s, st).empty());

	// First clear unlocks only the first victory, and progress steps 1/19.
	s.stageCleared = 1;
	std::vector<Update> u = Evaluate(s, st);
	const Update* a = find(u, FIRST_VICTORY);
	CHECK(a && a->unlocked && a->percent == 100);
	const Update* c = find(u, STAGE_CONQUEROR);
	CHECK(c && !c->unlocked && c->percent == 5);
	CHECK(Steps(STAGE_CONQUEROR, 5) == 1);
	CHECK(!find(u, STAGE_10));

	// Same signals again report nothing.
	CHECK(Evaluate(s, st).empty());

	// Percent never goes down even if a signal drops (e.g. save reset).
	s.stageCleared = 0;
	CHECK(Evaluate(s, st).empty());
	CHECK(st.percent[FIRST_VICTORY] == 100);

	// Reaching the end unlocks the incremental one exactly once.
	s.stageCleared = 19;
	u = Evaluate(s, st);
	CHECK(find(u, STAGE_CONQUEROR) && find(u, STAGE_CONQUEROR)->unlocked);
	CHECK(find(u, STAGE_10) && find(u, STAGE_19));
	CHECK(Evaluate(s, st).empty());

	// Role mask needs all four roles.
	Signals r;
	State rs;
	r.crewRoleMask = 7;
	CHECK(!find(Evaluate(r, rs), CREW_ROLES));
	r.crewRoleMask = 15;
	CHECK(find(Evaluate(r, rs), CREW_ROLES));

	// Attendance steps are whole days, not every percent.
	Signals d;
	State ds;
	d.attendanceDays = 3;
	u = Evaluate(d, ds);
	CHECK(find(u, ATTENDANCE_7) && find(u, ATTENDANCE_7)->percent == (3 * 100 / 7));
	CHECK(Steps(ATTENDANCE_7, 3 * 100 / 7) == 3);
	for (int k = 1; k <= 19; ++k) CHECK(Steps(STAGE_CONQUEROR, pct(k, 19)) == k);
	CHECK(!find(u, ATTENDANCE_7)->unlocked);
	d.attendanceDays = 7;
	CHECK(find(Evaluate(d, ds), ATTENDANCE_7)->unlocked);

	// Totals.
	CHECK(UnlockedCount(st) >= 4);
	CHECK(PointsEarned(st) >= 5 + 40 + 15 + 50);

	// Every achievement can be completed by some signal set.
	Signals all;
	all.stageCleared = 19; all.flawlessGateClear = true; all.fallenHeroClear = true;
	all.castleLevel = 19; all.maxRoomLevel = 5; all.maxTurretLevel = 5; all.castlePerfect = true;
	all.merges = 100; all.topTierMerge = true; all.wave15BossDown = true; all.lightningUsed = true;
	all.bestAreaKills = 5; all.kills = 10000; all.crewOwned = 64; all.crewRoleMask = 15;
	all.crewStar6 = true; all.synergyTriggered = true; all.heroesUnlocked = 3; all.bestGearStar = 5;
	all.gemAmplified = true; all.raidWins = 10; all.raidPartyWin = true; all.raidSwarmCleared = true;
	all.siegeWins = 10; all.siegeBestStreak = 5; all.tutorialDone = true; all.attendanceDays = 30;
	all.goldEarned = 1000000; all.accountLinked = true;
	State full;
	Evaluate(all, full);
	CHECK(UnlockedCount(full) == COUNT);
	CHECK(PointsEarned(full) == total);

	if (failures) {
		std::printf("%d FAILED\n", failures);
		return 1;
	}

	std::printf("PASS achievement model (%d achievements, %d points)\n", COUNT, total);
	return 0;
}

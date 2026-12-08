#pragma once
// Achievement progress model. It does not know the engine or any platform SDK.
//
//   Signals   what the game currently knows (filled by the game each time something changes)
//   State     the last percent reported per achievement (saved with the account)
//   Evaluate  compares signals with state and lists what changed; the caller reports
//             exactly that list to Game Center / Play Games and shows unlock banners
//
// Percent only ever rises, so reporting the same list twice is safe (both platforms keep
// the highest value). Catalog: Data/AchievementCatalog.h (generated from the CSV).
#include <algorithm>
#include <cstdint>
#include <vector>
#include "Data/AchievementCatalog.h"

namespace Achievements {

struct Signals {
	// Expedition and castle
	int stageCleared = 0;			// highest cleared stage, 0..19
	bool flawlessGateClear = false;	// a stage was cleared without losing gate HP
	bool fallenHeroClear = false;	// a stage was cleared after the hero had fallen
	int castleLevel = 0;			// castles owned, 1..19 (robin.castle + 1)
	int maxRoomLevel = 0;			// highest room level of any castle, 0..5
	int maxTurretLevel = 0;			// highest turret level, 0..5
	bool castlePerfect = false;		// one castle with every room and the turret at Lv.5
	// Battle
	int merges = 0;					// lifetime merge count
	bool topTierMerge = false;
	bool wave15BossDown = false;
	bool lightningUsed = false;
	int bestAreaKills = 0;			// most enemies defeated by one area barrage
	int kills = 0;					// lifetime kills
	// Collection
	int crewOwned = 0;				// distinct companions owned, 0..64
	int crewRoleMask = 0;			// bit0 command, bit1 artillery, bit2 support, bit3 attack
	bool crewStar6 = false;
	bool synergyTriggered = false;
	int heroesUnlocked = 0;			// 1..3
	int bestGearStar = 0;
	bool gemAmplified = false;
	// Boss raid and siege
	int raidWins = 0;
	bool raidPartyWin = false;
	bool raidSwarmCleared = false;
	int siegeWins = 0;
	int siegeBestStreak = 0;
	// Daily and account
	bool tutorialDone = false;
	int attendanceDays = 0;
	long long goldEarned = 0;
	bool accountLinked = false;
};

struct State {
	uint8_t percent[COUNT] = {};	// last reported percent, 0..100
};

struct Update {
	int id;			// Achievements::Id
	int percent;	// new percent, 0..100
	bool unlocked;	// reached 100 with this update
};

inline int pct(long long value, long long goal)
{
	if (goal <= 0 || value <= 0)
		return 0;

	return value >= goal ? 100 : (int)(value * 100 / goal);
}

inline int flag(bool v) { return v ? 100 : 0; }

// Current percent of one achievement for the given signals.
inline int Percent(int id, const Signals& s)
{
	switch (id) {
	case FIRST_VICTORY:			return flag(s.stageCleared >= 1);
	case STAGE_CONQUEROR:		return pct(s.stageCleared, 19);
	case STAGE_10:				return flag(s.stageCleared >= 10);
	case STAGE_19:				return flag(s.stageCleared >= 19);
	case FLAWLESS_GATE:			return flag(s.flawlessGateClear);
	case FALLEN_HERO_VICTORY:	return flag(s.fallenHeroClear);
	case CASTLE_05:				return flag(s.castleLevel >= 5);
	case CASTLE_10:				return flag(s.castleLevel >= 10);
	case CASTLE_15:				return flag(s.castleLevel >= 15);
	case CASTLE_19:				return flag(s.castleLevel >= 19);
	case ROOM_MAX:				return flag(s.maxRoomLevel >= 5);
	case TURRET_MAX:			return flag(s.maxTurretLevel >= 5);
	case CASTLE_PERFECT:		return flag(s.castlePerfect);
	case FIRST_MERGE:			return flag(s.merges >= 1);
	case MERGE_MASTER:			return pct(s.merges, 100);
	case TOP_TIER:				return flag(s.topTierMerge);
	case WAVE_15:				return flag(s.wave15BossDown);
	case LIGHTNING_STRIKE:		return flag(s.lightningUsed);
	case VOLLEY_FIVE:			return flag(s.bestAreaKills >= 5);
	case MONSTER_SLAYER:		return pct(s.kills, 10000);
	case FIRST_CREW:			return flag(s.crewOwned >= 1);
	case CREW_COLLECTOR:		return pct(s.crewOwned, 64);
	case CREW_ROLES:			return flag((s.crewRoleMask & 15) == 15);
	case CREW_LEGEND:			return flag(s.crewStar6);
	case ADJACENT_SYNERGY:		return flag(s.synergyTriggered);
	case THREE_HEROES:			return flag(s.heroesUnlocked >= 3);
	case GEAR_STAR5:			return flag(s.bestGearStar >= 5);
	case GEM_SOCKET:			return flag(s.gemAmplified);
	case RAID_FIRST:			return flag(s.raidWins >= 1);
	case RAID_VETERAN:			return pct(s.raidWins, 10);
	case RAID_PARTY:			return flag(s.raidPartyWin);
	case RAID_SWARM:			return flag(s.raidSwarmCleared);
	case SIEGE_FIRST:			return flag(s.siegeWins >= 1);
	case SIEGE_VETERAN:			return pct(s.siegeWins, 10);
	case SIEGE_STREAK:			return flag(s.siegeBestStreak >= 5);
	case TUTORIAL_DONE:			return flag(s.tutorialDone);
	case ATTENDANCE_7:			return pct(s.attendanceDays, 7);
	case ATTENDANCE_30:			return pct(s.attendanceDays, 30);
	case GOLD_MILLION:			return flag(s.goldEarned >= 1000000);
	case ACCOUNT_LINKED:		return flag(s.accountLinked);
	}

	return 0;
}

// Raises state to match the signals and returns only what changed.
inline std::vector<Update> Evaluate(const Signals& s, State& state)
{
	std::vector<Update> out;

	for (int id = 0; id < COUNT; ++id) {
		const int now = Percent(id, s);

		if (now <= state.percent[id])
			continue;

		state.percent[id] = (uint8_t)now;
		out.push_back(Update{ id, now, now >= 100 });
	}

	return out;
}

// Google Play Games counts incremental achievements in steps. Apple takes the percent
// as is. For goals up to 100 the step count is exact; larger goals (kills) lose
// precision below 1% and should be reported through the percent value instead.
inline int Steps(int id, int percent)
{
	const int steps = def(id).steps;

	return steps > 0 ? std::min(steps, (percent * steps + 99) / 100) : 0;
}

inline int UnlockedCount(const State& state)
{
	int n = 0;

	for (int i = 0; i < COUNT; ++i)
		n += state.percent[i] >= 100 ? 1 : 0;

	return n;
}

inline int PointsEarned(const State& state)
{
	int n = 0;

	for (int i = 0; i < COUNT; ++i)
		n += state.percent[i] >= 100 ? def(i).points : 0;

	return n;
}

}

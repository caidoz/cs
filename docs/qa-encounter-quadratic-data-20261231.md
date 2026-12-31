# Stronger within-stage encounter data

User asks for a larger convex/quadratic-like rise from first to last encounter, especially health, with short stages covering the same strength span as 15 encounters. This is an authored data revision, not a new runtime formula.

Revision 3 adds explicit health/attack percentage arrays for lengths 3/5/12/15 in content/adventure-encounter-tuning.json. The generator reads those entries directly and expands 1500 stages / 13480 encounters into content/adventure-encounters.json and Classes/Data/AdventureEncounters.h. It no longer assigns the former common 100+2*wave progression. No quadratic evaluator, interpolation or new coefficient calculation runs in the game or the generator.

The one-time authoring reference uses positions 0..14: health shape 2x^2 + 2x + 100; attack shape 0.5x^2 + 2x + 100. Short-stage values sample the full 0..14 reference span offline, rounded half up, and are stored as literal data. Health quadratic weight is four times attack's. The normal first-encounter baseline remains 100%; endpoints are health 520%, attack 226% for every length. Intermediate examples: 3 encounters H=[100,212,520], A=[100,139,226]; 5 encounters H=[100,132,212,342,520], A=[100,113,139,176,226].

Existing flagged bosses still receive their separate 5x multiplier: an equivalent final boss is 26x health / 11.3x attack of the ordinary first-encounter baseline, before integer rounding and species/group rules. This replaces former final factors of 6.4x / 6.4x at length 15 and 5.2x / 5.2x at length 3. Existing tutorial health caps and its real-contact teaching skill are retained; the newly authored first boss has 2600 base planned health, and the teaching-skill test still defeats it at its actual contact.

Stage base health/attack, lengths, difficulty, group members, species IDs, boss masks, loot and rewards are unchanged. A deep comparison against preserved original data verifies this across all 1500 stages. Existing ENCOUNTERPLAN1 paid snapshots remain authoritative; new tables apply at new admission. No manual account, journal, clocks or STOP is changed. Continuous balance QA remains stopped; no natural-play balance outcome is claimed.

Validation: generated data audit; monotonic accelerating health/attack entries and shared endpoints for all lengths; all 1500 model spawns, native boss multipliers, save/legacy/paid-contact roundtrips; explicit old linear-plan paid save preservation; old-phone boss and new 2600-HP teaching-skill contact checks. Build/static checks only, without launching simulators or continuous QA. Evidence including original data and profiles.csv: output/encounter-ramp-20261231. Runtime executable: proj.win32/Debug.win32/cs-encounter-ramp-20261231.exe.

| Encounter | Health % | Attack % |
|---:|---:|---:|
| 1 | 100 | 100 |
| 2 | 104 | 103 |
| 3 | 112 | 106 |
| 4 | 124 | 111 |
| 5 | 140 | 116 |
| 6 | 160 | 123 |
| 7 | 184 | 130 |
| 8 | 212 | 139 |
| 9 | 244 | 148 |
| 10 | 280 | 159 |
| 11 | 320 | 170 |
| 12 | 364 | 183 |
| 13 | 412 | 196 |
| 14 | 464 | 211 |
| 15 | 520 | 226 |

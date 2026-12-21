# Monster approach stays in front of hero

Cause: normal groups draw escorts at leader origin minus 86 pixels per seat, but beginEnemyTurn previously stopped only the leader at hero origin + native range * zoom. A three-member formation could therefore place its front escort 172 pixels closer, beyond the hero. Native monster origins are also not their body centres.

The approach guard now includes all living seats, their original neutral CMF forward extents and a 24 logical pixel hero clearance. Formation spacing uses the same shared constant in drawing and stopping. A group already overlapping that clearance at home shifts right only by the missing distance; no actor is scaled, fitted or individually repositioned. Native ranged distance remains a lower bound and stationary patterns retain their home origin.

Native approach/return frame counts remain based on the original movement requirement, including when the corrected formation is already close enough to hold position. No damage, contact schedule, hit count, AI, rewards, saves or paid clocks change. Siege/field/defense and controller-driven Fogra retain their separate paths.

Regression fixtures: one snail, two mixed monsters, three mixed monsters and two tree-led monsters, each at approach, attack and return. Checks use actual rendered leader/escort coordinates, neutral body bounds, unchanged model/account snapshots and original phase durations. Unit tests cover front-seat clearance, an already-near home, stationary patterns and 2x coordinates.

Targeted native approach fixtures passed at640x850 and640x1408:24 captures,24 no-crossing assertions,24 unchanged model/account assertions and8 native phase-duration assertions. tools/merge_roulette/test_combat.cmd passed presentation and turn-model tests, including exact damage, turn order and resume behavior. Final rail-boss bypass is retained explicitly in both home selection and walk timing.

Final Windows executable: proj.win32/Debug.win32/cs-enemy-front-20261221.exe. Final native evidence: output/item-series/runtime/enemy-front-850-1797837025403481100 and enemy-front-1408-1797837039494254900. Three-monster attack capture was visually inspected. Android delivery: output/android-test-20261221-enemy-front; real device installation is not performed here.

An older all-roster pattern review fails at npc309 with `enemy pattern order or encounter reset` on both the prior cs-reward-gear-20261221.exe and this revision: its sequential pattern expectation predates the part-weapon selector. Evidence is preserved in output/enemy-front-pattern-baseline.log and output/enemy-front-pattern-check.log; no runtime pattern changes were made to satisfy this unrelated fixture.

Source scope baseline: output/release-reward-gear-20261221/source-manifest.json. Authorized runtime files: MergeCombatPresentation.h, MergeMonsterAttack.inc and Func_MergeRoulette.cpp. EnemyApproachReview.inc is isolated QA only. Continuous F2P remains stopped.

# Confirmed preparation initializes the reel display

Normal admission starts its paid journal before equipment preparation. If its initial formation has only one weapon, `captureReelDisplay` repeats that one card in all three windows. Later preparation checkpoints update the board/tray but previously retained those admission-time reel symbols. Thus three swords after placing support gear were an obsolete initial display, not a paid roulette draw or three awarded weapons.

At confirmed preparation only, refresh the display snapshot from the confirmed board/tray if the admitted run still has its initial spin count and no paid spin pending. Save this presentation snapshot in the same existing receipt before resuming it. Ordinary preparation checkpoints retain their existing behavior; after a real spin, the existing last-result persistence remains authoritative. No random draw, placement, merge, supply debit, energy change, damage or reward is added.

Runtime scope: `BattleSupplyRuntime.inc` adds the explicit initial-display checkpoint option; `Func_MergeRoulette.cpp` requests it only at admitted preparation confirmation. `SupplyTransitionReview.inc` compares the visible symbols to the confirmed formation and, under isolated `CS_SETUP_REELS_REVIEW`, adds real owned armor/glove cards through existing drop validation before the actual Core confirmation.

Evidence is under `output/setup-reel-display-20261231`. Continuous play remains stopped, with existing account and saved in-flight combat preserved.

Validation passed:

- Debug and Release Win32 builds and protected-art/staging validation.
- Native Debug 640x1408 and Release 640x850 reviews in `debug-1408-r2` and `release-850-r2`: real Core lobby admission/confirmation, existing validated support placement, exact unchanged paid admission/RNG/spins, no automatic roulette, hidden enemies during preparation, normal enemy arrival, populated windows and exact confirmed-card identity checks.
- Viewed `07-combat-ready.png`: the three windows show the confirmed club, tunic and glove, matching the battle deck.
- Existing `variable_encounter_tests.cpp` passed, including reel snapshot preservation through partial tray transfer, encode/decode and paid-contact persistence. No continuous balance run was executed.
- First fixture failures are retained in `debug-1408` and `release-850`: test equipment lacked actual inventory identity/range validation. The corrected fixture uses empty in-range slots and explicit fixture IDs; runtime eligibility was not relaxed.
- `git diff --check` passed. Existing active combat snapshots remain intact; the refresh applies at subsequent preparation confirmation.

# Manual merge target lost at an irregular footprint hole — 2026-12-19

The all-day paid account reached a board with a1x2 owned sword and a3x3, five-cell tree sword at the same canonical origin. Both were merge tier2. The1x2 sword occupied the tree's usable hole; dragging its occupied cell onto the tree's occupied cell was a valid merge, confirmed by `mergedPreview`.

`Run::drop` correctly selected the tree using actual occupied overlap. It then called `place` at the tree's bounding origin. `place` discarded the selected target and scanned again using origin-aligned overlap. Because that origin was a hole, it found no target and accepted a move to the original location. Reordering the unchanged pair let QA repeat it until its120-action limit. Thus this was a game-model bug amplified by the automatic input policy, not a real defeat, insufficient player power or a requirement to grind.

The fix passes the selected target from `drop` into the shared `place` merge path. A failed targeted merge rejects instead of turning into an overlapping placement. Ordinary free placement still uses its existing overlap behavior. Original images, occupied holes, rotations, actor scales, item identities, saves, cooldowns, stats and paid-action timing are unchanged.

## Verification

- Same frozen native MR3 checkpoint, standalone old committed model versus fixed model: old accepted the drop with mergeSeq0→0; fixed accepts with0→1. Evidence: `output/merge-stall-analysis/original-result.txt` and `fixed-result.txt`. Account/item identifiers remain in private output, not this document.
-128 regression cases: four orientations for each card, board/tray, both board orders, another item occupying a hole. Assert exactly one merge, retained owned identity/power, unaffected neighboring gear, unchanged RNG/resources/cooldowns and MR3 roundtrip. Also assert terminal-tier rejection preserves the run. `tools/merge_roulette/test_irregular_footprints.cmd` passes, including the existing225 authored-shape tests.
- `tools/merge_roulette/test_model.cmd` passes, including5,000 random operations, legacy saves and reward ledgers.
- `tools/merge_roulette/test_combat.cmd` passes, including native-turn model, one-hit resume and committed chest receipts.
- Visual Studio Windows Debug build passes and produces `proj.win32/Debug.win32/cs.exe`; log: `output/merge-stall-analysis/windows-debug-build.log`.
- `tools/balance/verify_merge_target_replay.py` copies the exact stalled paid checkpoint, runs the actual Windows game with the original growth policy, uses a real Core drag, and verifies `PASS actual Core battle gear merge family=4 star=3 inventory_unchanged=1`. Wave7 then wins with spins0 / merges1 / attacks1 / cannon0 in5.6 wall seconds; actual contact and final reward acknowledgement are recorded. No account funding, assumed victory or direct model mutation. Original live test account hash unchanged. Evidence: `output/merge-stall-analysis/native-replay.json` and its linked native trace.

The QA controller retains rejected-pair protection as a diagnostic fallback, not as the model fix. The main paid account resumes using `growth`, not an attack-only workaround. The original natural F2P account remains preserved.

# One basic attack then return ? 2026-12-22

Runtime scope: Classes/Func_MergeRoulette.cpp (normal action playlist only), Classes/NativeSkillReplay.inc (one normal Robin contact), Classes/MergeRouletteModel.h (approved 300 -> 100). Authored potency source content/crew-skill-turns.tsv crew 3 changes 75 -> 100 and regenerates Classes/Data/CrewSkillTurns.h. QA-only scope: Classes/CombatFeelReview.inc adds an isolated normal-attack fixture reusing physical-contact/damage checks.

Robin replays native first slash rows 0..4, then native STOP0..STOP3 recovery/end; middle combo/jump finisher rows 5..17 are skipped. Existing 12-frame approach and return each receive a neutral interval so the short attack occurs at the enemy, before returning. Native melee contact is limited to one only for Robin ATTACK_NORMAL. Diana skips A4 through A22 of the normal combo, retaining its first muzzle/recoil cycle and original STOP recovery. Native authored arrays, source art, Maxx, skills and held scale are unchanged.

## Native same-scene comparison

Isolated QA accounts, 640x850, weapon power 100, one actual snail target. Both motion comparison builds already use the approved 100% base, to isolate animation changes.

|Hero|Before contacts|After contacts|Before HP loss|After HP loss|
|---|---:|---:|---:|---:|
|Robin|4|1|99|99|
|Diana|6|1|99|99|
|Maxx|6|6|99|99|

Evidence: output/robin-skill-balance-20261222/basic-before and basic-after. All three assert no HP loss before contact, cumulative visible damage matches actual contact shares, all shares conserve total damage, and exactly one model resolution. Ready/contact/done screenshots were captured; Robin and Diana contact captures were visually inspected. Maxx contact times remain 45..55 in both runs. Rejected initial shortened approach is kept separately in basic-after-rejected-short-approach and is not acceptance evidence.

Standalone model_check.cpp independently checks attack powers 20, 30, 100, 10000 across all three basic weapon paths: each returns 100%. Crew 3 direct damage returns full power and Inspire gives +100% to the next hit, retaining its 3-turn interval.

19 actual native skill calls were compared in isolated accounts. First Robin call delivered 74 -> 99 at power 100; all other direct payloads stayed equal. Those skill results precede the final normal-only approach padding, which does not enter skill requests. Native contact counts are not nominal hit_max. skill-review.md separately lists all 19 proposed hit counts, per-hit coefficients and totals; that proposal has NOT been installed.

## Neighbor checks / limits

Native HIT atlas, outdoor companion scale, button contract, generated turn table, approved resource manifest and exact release-scope checks pass. Build passes with existing warnings. An additional historical costume review fixture fails costume selection/upgrade/landing assertions identically on the unmodified-motion baseline and final build (costume-baseline/850 and costume/850). It is retained as a pre-existing fixture failure, not claimed as a passed check; no unrelated costume changes were made.

The continuous F2P STOP remains present. No user process was terminated, no production save reset, no Android package generated. Default cs.exe and test-pc-lobby.cmd now launch the tested final Windows executable; an already running process requires a normal relaunch to load it.

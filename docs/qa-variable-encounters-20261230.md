# Variable encounter campaign / 2026-12-30

User authorizes continuing natural F2P testing until STOP, and a fresh isolated account from the beginning after every balance revision. Previous manual-test account and STOP remain preserved.

## Authored arrays

`content/adventure-encounter-tuning.json` generates all 1500 stages in `content/adventure-encounters.json` and `Classes/Data/AdventureEncounters.h`.
Lengths 3/5 have their final boss; length 12 has bosses 4/8/12; length 15 has bosses 5/10/15. Every body carries its own boss bit; only flagged bodies receive 5x base health and attack. Ordinary groups use the minimal regional pair. Bosses use native upper-colour variants or native dedicated boss identities; large, dedicated and object-generating bosses are solo.
First five lengths: 3,5,3,5,5. Then alternating hard/easy stages, using 12,5,15,5,12,3,15,5. These are proposed settings, not a claim of playtest success.

## Persistence and tests

New admissions freeze the complete current stage plan into ENCOUNTERPLAN1 in the existing Run journal. Saved legacy runs without a plan preserve their 15-wave semantics. Native paid contacts and all costs/rewards remain authoritative. Tutorial stage commits its terminal boss and stage receipt together, once.
Standalone C++ audit passed all 1500 stages, per-body multipliers, boss positions, save roundtrips, partial paid contacts, legacy wire roundtrips and combined tutorial/clear receipts. Actual native onboarding and progression remain to be observed.

## Continuous balance

Outer supervisor: `output/balance/variable-encounters-20261230-11/supervisor.json`. It builds reviewed frozen native QA plus normal executable, launches visible 640x1408 real-time F2P, adventure only, and records scenario evidence. No ads, purchases, funding, forced wins or clock shortening.
An easy opening stage needs five actual losses and three observed growth visits before a reduction; later stages require twenty losses and three growth visits. A hard stage whose three bosses each fall in one action at full health receives a small increase. Each change preserves its full prior account/evidence, records before/after tuning, rebuilds and starts from the beginning. Native/harness failures do not justify changing balance.
STOP: write the outer directory STOP and current campaign STOP. Never delete STOP or reset old accounts without fresh authorization.

Initial native audit evidence is retained under session -01. Its strict first-monster less-than assertion rejected an already-low authored HP; new audit accepts HP equal to its authored maximum. Native plan identity setup also preserves an already-committed tutorial HP cap. Session -02 revalidates from the beginning.

Session -02 actual native evidence: tutorial first boss ENEMY_TREE_RED has HP 520 and base attack 100; the third enemy commits both boss reward and first stage receipt once. Remaining onboarding originally skipped equipment/facility/shop because CrewFeatureUnlocked now becomes true at this earlier clear. Fixed AfterBattle to continue Equipment when its guided facility target remains unfinished. Session -03 revalidates full onboarding and subsequent campaign. Native sampled rendering/update measured about 60 FPS, with occasional longer frames; this is not a claim that every scene has completed performance QA.

Session -03 completed the first boss and reached equipment guidance. QA attempted an equipment tap before the shared 0.7-second guide gate, recording a false failure before its next successful tap. QA overlay now waits for RailStory::guideReady before target actions. Session -05 uses the reviewed session -04 QA build and retains and resumes the SAME -03 account and original wall clock after this QA-only repair. No game balance changed and no rewards were replayed. Its internal review STOP is archived; original user STOP accounts remain untouched.

The initial QA-only handoff reuses the unchanged installed session -03 normal executable. Subsequent actual balance revisions rebuild/install normal executables as well as QA. Supervisor decision checks passed; opening easy stages are excluded from trivial-boss buffs, later reductions require 20 actual losses plus three growth visits.

Session -05 same-account QA repair passed the complete remaining onboarding: equipment, actual facility construction deadline/reveal, free chest, companion gate and no duplicated starter receipt. Phase 00003-day001-opening is complete with no errors and sampled 59.996 FPS, 300 render frames / 300 ordinary native updates. Natural campaign maintenance and subsequent adventure stages are now running; the first-five scenario has not yet been fully observed.

After onboarding, actual stage 2 binds a frozen five-encounter plan (ordinary HP 125/attack 24, final boss upper-colour snail). Normal-combat QA attempted a cannon during production turn-announcement input lock. QA now also waits for touchDisable/IsTurnPhaseAnnouncementActive, preserving game timing and mechanics. Session -06 resumes the same -03 account and paid run; no balance change/reset or reward replay.

A further normal-action denial was the native equipment/companion-link lesson during its 0.65-second caption delay: the production guide intentionally blocks action buttons before visible=true, while QA handled visible lessons only. QA now waits for an eligible pending guide, then follows its actual acknowledgement/drag/action inputs. Session -07 retains the same -03 account/paid five-encounter plan. Runtime guide, combat, costs and clocks remain unchanged.

Session -07 production Core input now completed actual stage 2 encounter 1 and reward confirmation (00011-day001-combat), with the frozen count=5 plan, ordinary HP125/attack24. The native pending link guide was acknowledged and performed, then combat proceeded. No HP loss (137/137); guard 129/137 before reward. Subsequent combat phases are running; initial five-stage pacing and later sawtooth remain under observation.

Actual stage 2 completed all five encounters without defeat (00011 through 00015-day001-combat). Its fifth enemy is a flagged native upper-colour snail boss, HP675/base attack125; four actual cannon actions, 25.0 seconds to reward, 137/137 pre-settlement hero HP. The fifth reward returned to lobby exactly once, with the next stage admitted only through the next real entry. Initial five-stage scenario is still being tested. Active supervisor -07 continues natural progression and conditional fresh-account balance revisions until user STOP.

Session -07 reached stage 6; its three hard-stage bosses all died in one action at full HP, triggering the recorded 115% health/108% attack stage-6 adjustment (tuning revision 2). The old cmd /c quoting prevented the subsequent standalone audit launch. Fixed supervisor to write and call a real model-tests.cmd; the exact generated command passed all 1500 stages in -08/model-validation.log. Session -08 starts the already-authorized fresh balance-revision account and includes the user-requested expedition amount presentation fix. All -07 account/STOP/failure/adjustment evidence remains preserved.

Session -09 retains/resumes the same -08 account after the user-requested preparation entrance presentation update. No balance numbers changed. Internal QA STOP archived; paid encounter plan and wall clock preserved. See qa-preparation-entry-motion-20261230.md for native verification.

Session -10 retains/resumes -08 after the requested action-hand and lower combat-HUD presentation update, with no balance/stat change or reset. The original wall clock, paid plan, accounts and all previous STOP/evidence remain preserved. See qa-action-hand-combat-hud-20261230.md.

Session -11 retains/resumes -08 after the requested centred fixed-pitch progress row and native boss portraits. No balance/stat change or reset. Previous internal QA STOP and interrupted build evidence remain preserved.

Session -12 rebuilds and resumes the same -08 account after persistent reel presentation/save metadata changes. No balance change/reset. See qa-persistent-reels-20261230.md; -11 interrupted-build and internal STOP evidence remain preserved.

Session -13 retains/resumes the same -08 account after lowering hero equipment feedback. -12 build was internally stopped before editing; no balance change/reset. See qa-lower-gear-feedback-20261230.md.

Session -14 rebuilds reviewed QA/Release and resumes the same -08 account after restoring illustrated companion card backgrounds. No balance change/reset. Native Debug verification is in qa-crew-card-backgrounds-20261230.md; previous internal STOPs and accounts remain preserved.

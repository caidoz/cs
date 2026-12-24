# Three-encounter tutorial and defensive equipment activation

User clarification: the tutorial starts immediately as before and ends after three encounters, rather than moving the lesson to encounter three. The opening order is one snail, one snail, then one tree. The third tree is the tutorial's first boss. A defensive equipment activation displays its own nominal value even when guard is already full.

Runtime scope: `Classes/CastleTutorialModel.h`, `Classes/RegionalEncounterPlan.h`, `Classes/CombatSkillRuntime.inc`, `Classes/Func_MergeRoulette.cpp`, `Classes/CombatFocusRuntime.inc`. `MergeTutorialRuntime.inc` updates QA captures and wording; `CombatTextReview.inc` adds isolated contact regression coverage. No source artwork, save format, ownership, receipt, cooldown, contact timing, normal regional completion or continuous campaign changes are authorized by this task.

The unchanged tutorial lesson sequence still teaches spin, counter, merge, attack, energy and cannon. The third win commits the terminal lesson reward, and closing its chest completes the guide and leaves battle. Existing committed rewards and completed lessons retain their existing paths. Older lessons already at encounters four or five can complete on their next win. The normal fifteen-encounter regional receipt remains separate. The tutorial header shows three encounters; other runs retain fifteen.

The tree receives the existing boss sprite zoom, a brief BOSS / 늪의 주인 entrance caption, a smooth entrance camera focus and a persistent BOSS header marker. Its source art, authored attack/return poses and combat model remain unchanged. The dying second snail does not inherit the incoming tree's boss zoom.

Defensive equipment reports `run.armorOf(block, stats)` once at its actual presentation contact. Display does not increase the model's guard or its cap. Existing turn-end recovery remains a separate model event. The recovery-display bridge is synchronized at the contact to avoid a duplicate contact amount. Other modes retain their old contact reporting.

The reported attack-number drop had a separate concrete cause: the HUD calls `Run::preview`, whose tactical probe calls `attack`; that call rejects an already attacking run and returns zero. The normal-combat HUD now holds the last idle forecast through the committed attack, then samples again when idle. A restored attack without a cached forecast quotes a copy with its busy flag cleared. No model or damage value is changed by this display cache.

Verification tools:

- `tools/lobby/test_five_tutorial.cmd`: lesson/event ordering, third-win terminal condition, historical tutorial version migration.
- `tools/lobby/test_three_encounters.cmd`: exact opening roster and formation sizes, older advanced lessons, all three armor families and unchanged capped turn-end recovery.
- `tools/merge_roulette/verify_armor_support.py`: native contact execution at full, one-missing and empty guard; nine exact amounts and repeated-contact duplicate checks at 640x850 and 640x1408. Also checks that the busy tactical forecast remains displayed without mutating the committed run. `--before` reconstructs the old +0 contact presentation in the QA feed only; these are comparison captures, not screenshots from an old binary.
- `tools/lobby/verify_castle_tutorial.ps1`: actual Core input from fresh tutorial through terminal reward and lobby, plus break/resume in the same isolated account.

Release evidence lives under `output/three-tutorial-20261223`. The pre-edit source/resource baseline is `scope-before.json`; it must never be refreshed to excuse other changes. Both native builds passed. The first tutorial capture attempt exposed a QA-only deadlock: the generic delayed capture waits for a tutorial spotlight, but free practice deliberately has no spotlight. Boss snapshots now use direct native capture instead.

The existing full regional tactics suite stops at its obsolete version-27 save fixture, which strips fields from a current version-35 record using a version-29-specific heuristic. This failing case uses encounter five, whose roster/count did not change. The same failure was reproduced with the pre-edit encounter header in an isolated copy (`baseline-repro/stderr.log`). Targeted opening, current-save/native reward and armor checks are recorded separately; the old fixture is not silently weakened or reported as passing.

Release scope checking detected concurrent changes outside this task, including CMF/crew source removal, other input/menu/progression sources and staged content/resources. These files are not added to the allowlist or restored over someone else's work. A successful local test executable is not a scope-approved release; Android packaging and replacing the default executable remain blocked by that failed scope check. The continuous F2P STOP remains untouched.

Final native evidence: `final-850/fresh.log` and `final-1408/fresh.log` pass the full guide through the third victory, saved terminal chest, reward acknowledgement and completion. Both boss entrance and ready frames were visually inspected. Armor reviews pass 18 real contact cases across the two heights, 18 duplicate checks and six read-only busy-forecast checks. Full-guard screenshots visibly retain the full pool while showing the individual +64 / +32 / +32 activations. The complete-to-break sequence in one reused account retains completed tutorial state, so break/resume is invoked separately with a fresh isolated flow, then resumes that same flow's account.

The frozen local test executable is `proj.win32/Debug.win32/cs-three-tutorial-final-20261223.exe`, SHA256 `5ca4ec7deb76711f80e0fbf44e084f87d9ed384fd60c3d24f2e66852ff859c78`. `tested-build.json` records the tested source/resource hashes; `scope-result.json` separately retains the rejected release scope. `runtime-changes.patch` contains only this task's seven allowed files. `index.html` provides the visual review.

Final continuation result: `resume-1408/break.log` and `resume-1408/resume.log` both pass; the interrupted merge lesson resumes its existing account and finishes after the third tree victory. `verification-results.json` records all targeted native checks and confirms the frozen tested source/resource hashes did not drift during verification. Release scope remains blocked; no default executable replacement or Android delivery was performed.

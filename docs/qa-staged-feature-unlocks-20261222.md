# Equipment first, companion recruitment after the first regular clear

The user's latest clarification is authoritative: clear the first regular stage without companions, receive ONE first companion, then introduce the companion menu. The five-encounter opening lesson is separate from the regular fifteen-encounter stage. No clock, total-wave-win count, or repeated tutorial clear substitutes for the regular boss receipt.

Initial preparation teaches a manual equipment drag only. Initial combat teaches equipment merge, attack and cannon, then free practice through the fifth enemy. Companion catalogue entries, new normal roulette families, newly generated encounter loot and newly generated shop-chest candidates remain unavailable before the first regular clear. Published shop probabilities are renormalized over eligible equipment and their cache includes the unlock state. Already committed rewards, existing inventory, restored runs and paid receipts remain intact.

The first real region-clear receipt (`mergeStageCleared >= 1`) unlocks the lobby features. On returning after the stage reward and its existing growth confirmation, the story grants CREW_UNCLE once, opens the actual companion slot/card registration guide, then returns to the lobby without repeating equipment/facility lessons. Waiting for the growth confirmation prevents the two modal guides from overlapping and swallowing the crew-entry tap. The next normal sortie teaches companion merge and the actual resolved companion skill. Completing that lesson does not terminate the sortie or create another five-enemy completion receipt. Legacy version-8 early companion steps migrate to gear practice; established completed accounts keep their completed guidance.

Version 9 uses three additional tutorial hint bits (19–21) in the existing byte-safe tutorial table row. Existing progression/season-pass fields, raw layouts and tables are unchanged. Serialization retains six bits in the high hint byte, preserving tactical hints and once-only recruitment/menu/skill acknowledgements across restart.

Expedition defaults to the same first regular clear. Locked taps show a brief readable notice in the lobby and never open preparation or spend energy. The unlocked expedition popup contains material rewards, power/reward information and the shared raised 304x72 action; the three noninteractive hero cards have been removed. Its 460px logical height and shared upper-left back action fit both checked phone aspect ratios. Normal entry dialog geometry and existing expedition costs/rewards remain unchanged.

Allowed runtime scope:

- `BattleSupplyRuntime.inc`, `BattleSupplySceneUi.inc`: initial gear drag and crew stock/default gating.
- `CastleTutorialModel.h`, `CastleTutorialRuntime.inc`, `MergeTutorialRuntime.inc`: split lesson phases, migration and persisted acknowledgements.
- `RailStoryRuntime.inc`, `RailStorySupplies.inc`: delayed one-companion receipt and registration sequence.
- `EarlyProgression.h`, `Func_System.cpp`: shared predicates and short requirements.
- `Func_Gacha.cpp`: eligibility for new draws only.
- `Func_Input.cpp`, `CrewPresetMenu.inc`: locked entry/mutation guards, preserving unlocked 1/10/30 slot behavior.
- `Func_MergeRoulette.h`, `Func_MergeRoulette.cpp`, `MergeCastleLobbyRebuild.inc`: fresh normal roulette gate, lobby lock presentation/notices and compact expedition dialog.
- `Func_Net.cpp`: existing tutorial high-byte mask only.

QA-only changes: `RailStoryReview.inc`, `tools/lobby/five_tutorial_tests.cpp`, `tools/lobby/verify_castle_tutorial.ps1`. The native staged fixture uses separate local QA accounts and explicitly prepared terminal native encounter receipts; it is functional verification, not evidence of natural F2P acquisition or balance. Initial five-encounter playback uses actual Core drags, merges, attacks and reward confirmations. Continuous F2P remains stopped.

Evidence and immutable baseline: `output/staged-feature-unlocks-20261222/`. Failed intermediate captures/logs remain available separately. Final `captures.json`, `validated-source.json` and `validated-build.json` identify the tested executable, exact source and full resource hashes. The baseline is the prior validated expedition action build and is never refreshed to excuse unrelated changes.

The full initial five-enemy Core playback passed in v4, and the tall-phone initial manual supply/merge check passed in v5. Subsequent runtime corrections concern the post-clear growth-modal ordering, legacy locked-menu navigation and return caption; the initial five-enemy combat/supply path is unchanged. The final v7 native review repeats the complete feature-unlock, one-companion grant, registration, late combat lesson and table roundtrip at both 640x850 and 640x1408. A separate final v7 expedition review covers cancel, expanded-edge confirmation, duplicate-pointer protection and insufficient energy at both sizes. Original HIT and outdoor companion-scale guards pass; resources match the previous validated build byte for byte.

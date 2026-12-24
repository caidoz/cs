# Five-encounter tutorial and actual companion skill lesson

The old lesson marked its cannon kill as a terminal chest, returned after two enemies, and opened the recruitment guide. Latest user direction replaces that boundary with the fifth encounter's miniboss, adds companion merge/skill teaching, and removes the final Adventure Continue action.

Runtime scope: CastleTutorialModel.h, Func_MergeRoulette.cpp, MergeTutorialRuntime.inc and RailStoryRuntime.inc. CastleMenuReview.inc and RailStoryReview.inc contain isolated QA-only changes.

Flow: supply preparation, actual roulette spin and counter, manual weapon merge, actual weapon kill/chest, energy refill and cannon kill/chest, a teaching spin supplying two battle-only Uncle cards, manual companion merge, actual active companion skill resolution, unrestricted practice through enemy five, miniboss chest confirmation and return. Automatic merging remains off through the manual lessons and resumes its ordinary configured behavior afterward. The temporary teaching cards do not grant inventory ownership or change ordinary roulette/chest probabilities. Only the existing first two training enemies retain their prior HP calibration; remaining enemies, contacts, damage, energy costs and ordinary loot remain authored.

CompletionWave is zero-based 4. The fifth chest uses its existing miniboss rarity floor and grants normal encounter rewards exactly once. This is not a region clear: stage/clear receipt, region fragments and region-clear growth stars are not falsely advanced. Existing already-committed legacy terminal chests are still honored.

Tutorial version 8 adds CrewSupply/CrewMerge/CrewSkill before Goal. Versions 6/7 old Goal=8 maps to the new Goal; old Done=9 stays completed. Current in-progress new steps roundtrip unchanged. No account reset, inventory rewrite, raw-save layout change, paid-clock adjustment or actor/resource scale change.

After the free shop chest is acknowledged, the story now goes directly to Complete. Saved Finish states also advance automatically. The obsolete final card, its Adventure Continue button and its Later button do not render.

Validation:

- Immutable baseline: output/tutorial-five-20261222/scope-before.json, inherited from the tested intro-HUD fix.
- Before: cs-intro-level-hide-20261222.exe; before-850/fresh.log confirms the old cannon reward immediately returned to lobby.
- Pure model: tools/lobby/test_five_tutorial.cmd; actual-action event order, fifth-enemy-only completion, active-skill gate and version migration pass. An initial attempt to use the old combined castle test hit its already-retired Progress::serialize API; that legacy file remains unchanged and the focused tutorial test avoids unrelated serializers.
- 640x850: cs-tutorial-five-20261222.exe, after-850/fresh.log and screenshots. Actual Core inputs complete all lessons and defeat five enemies without funding, forced kills or extra HP edits.
- Final executable: cs-tutorial-five-final-20261222.exe. Adds the explicit skillActive guard to the completed-shot check. final-1408/fresh.log completes all lessons and five enemies through actual inputs, validates the saved terminal chest and confirms no region clear.
- final-guide-captures.json: before/after start from disposable copies of the same completed QA account with only its story phase set to Finish. Before stays at 17 with the Adventure Continue card; after advances to Complete=18 without input and shows the lobby. Source account SHA remains unchanged.
- Native HIT and outdoor companion guards pass. Exact per-file release scope and tested executable/source/resource hashes are retained in this output folder.

The continuous F2P campaign remains stopped. These are bounded isolated tutorial tests, not balance certification or physical Android/iOS device certification.

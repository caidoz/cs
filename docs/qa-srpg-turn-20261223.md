# Dedicated SRPG turn transition

The user rejected the fast combat-effect lettering used for turn changes and requested a new presentation inspired by Japanese turn-based SRPGs. This change creates an original command pennant rather than reusing a skill, status, damage or critical effect.

Runtime scope is `CombatTextPresentation.h`, `CombatTextRuntime.inc`, `CombatWordFeed.inc` and the final turn-overlay submission in `Func_MergeRoulette.cpp`. `CombatTextReview.inc` adds native timeline coverage. No source art, shared font adapter, actor/item scale, combat model, save layout, account, contact, paid receipt or progression clock changes.

HERO TURN uses teal/steel, an original diamond/forward command mark and ALLIED COMMAND copy. ENEMY TURN uses rust/brass, the opposing command mark and HOSTILE ADVANCE copy. Both have a clipped machined frame, quiet horizontal engraving and a clear UI-font title. Geometry is submitted through the existing batched solid-rectangle renderer; it has no effect atlas dependency or new texture assets. Hero enters from the left and enemy from the right. The pennant is anchored in the combat viewport independently of the combat camera and submitted above world effects. Existing modal, entry, defeat, region travel, siege and defense exclusions remain.

Duration changes from 0.50 seconds to 1.60 seconds: 0.22 entry, 1.10 full hold, 0.28 exit. A visual-only queue preserves a short enemy phase followed immediately by the hero phase instead of overwriting the first title. Duplicate samples of the current observed side never restart it. The queue is bounded to the nearest opposing/latest phase under an artificial burst so obsolete visual work cannot accumulate indefinitely. This queue neither reserves nor delays actual actions.

Validation:

- `tools/merge_roulette/test_combat.cmd` passes the new minimum reading duration, duplicate suppression, short-phase sequencing, bounded burst behavior and reset cases, together with existing impact/contact/handoff, native HP/shield, save/resume, reward and fifteen-wave model checks.
- `tools/merge_roulette/verify_srpg_turn.py` captures 26 native timeline frames per viewport at 640x850 and 640x1408, and seven frames from the preceding binary for each comparison. Both timelines preserve encoded battle state and semantic owned assets. The renderer contract check rejects combat-effect atlas, `drawCombatText`, `DrawEffect` and actor drawing calls in the turn renderer.
- Both hero and enemy hold frames were visually inspected at the two aspect ratios. Animated previews are assembled from the native PNG frames with the 1.60-second per-side timing; original PNGs remain available.
- `tools/merge_roulette/verify_armor_support.py --exe cs-srpg-turn-20261223.exe` passes the prior full/partial/empty armor contact, duplicate amount and frozen attack forecast checks at both heights.
- Windows Debug build passes, including native HIT and fixed outdoor companion guards.

Evidence: `output/srpg-turn-20261223/index.html`, `native-results.json`, `srpg-turn-850.gif`, `srpg-turn-1408.gif`, `runtime-changes.patch` and `tested-build.json`. Native captures are under `output/item-series/runtime/srpg-turn-20261223-{850,1408}-{before,after}`.

Frozen test executable: `proj.win32/Debug.win32/cs-srpg-turn-20261223.exe`, SHA256 `e357e7fa96d8c521206c14335ba1ea01cdfde461136e91161dc0b22353f3afb2`.

The new task's pre-edit change guard (`task-before.json`, five explicit files) passes and all source/resource hashes are frozen. This does not replace or refresh the preceding release baseline. Comparing the combined authorized fixes against `output/three-tutorial-20261223/scope-before.json` still rejects the same 54 unrelated external paths; `release-scope-result.json` records this failure. The default executable and Android delivery are not replaced or published. The continuous F2P campaign remains stopped.

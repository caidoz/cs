# Approved A turn banner installation

User selected the gold heraldic blue/red A concept and explicitly requested
removal of the previous turn presentation. Only drawTurnCallout in
Classes/CombatTextRuntime.inc changes runtime behavior. The former solid panel,
command mark and three auxiliary captions are deleted, with no old-art fallback.
Stat/support lettering above this function is unchanged. Both existing callers
continue through the same renderer, with no new mode dispatch or timing logic.

Built-in imagegen removes the concept's environmental backdrop; the generated
RGBA atlas is copied without pixel edits. One new approved runtime image is
registered in content/runtime-assets.json, Classes/ApprovedRuntimeImages.h and
Resources/manifest.tsv. Production source and runtime PNG hashes are identical.
All existing resources remain unchanged.

Allowed runtime/registration scope: Classes/CombatTextRuntime.inc,
Classes/ApprovedRuntimeImages.h, content/runtime-assets.json,
Resources/manifest.tsv and Resources/res/turn-heraldic-v1.png. The task-input
scope guard passes with exactly these allowances. This investigation checkpoint
does not supersede the earlier release baseline.

Windows Debug build succeeds, including native HIT/outdoor companion guards.
tools/assets/runtime_assets.py check passes 1459 files. The isolated native
tools/merge_roulette/verify_heraldic_turn.py records 26 presentation frames at
each of 640x850 and 640x1408; both preserve encoded combat and semantic owned
assets. Fourteen frames from the preceding executable preserve the comparison.
Both HERO and ENEMY hold frames are visually inspected. Old caption strings
are absent from Classes; no combat effect or status-atlas path exists in the
new turn renderer. The original 1.6-second presentation model is untouched.

Evidence: output/heraldic-turn-20261223/index.html, native-results.json,
before-results.json, runtime-changes.patch and tested-build.json. The latter
freezes all source/resource hashes and executable SHA256. Its compiler include
revision was checked against the actual workspace after testing.

Executable: proj.win32/Debug.win32/cs-heraldic-turn-20261223.exe.
The prior release-scope rejection remains unresolved; this task does not widen
or replace that baseline. Default executable and Android delivery are not
replaced. Continuous F2P remains stopped; only isolated accounts were used.

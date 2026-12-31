# Remove only the overlap text badge

The user explicitly clarified `겹침글자만 없애`. Remove the small red-backed `겹침` text badge drawn on each colliding battle-deck card. Keep the existing red footprint outline, translucent red fill and diagonal hatching, central placement guidance, actual collision/merge rules, action blocking, sounds and all account/paid state.

Runtime scope is two removed drawing statements in `Classes/Func_MergeRoulette.cpp`; no model, placement, stat, save or resource change. Evidence belongs to `output/overlap-label-remove-20261231`. Continuous play remains stopped.

Debug and Release builds passed protected-art validation. Native overlapping-card captures passed at Debug 640x1408 and Release 640x850 using the existing four-overlapping-card trash fixture, stopping after its initial capture. Visually confirmed the red hatch/rim remains and the label/backing is absent. This is a bounded visual check, not a claim that the full discard sequence ran. The older portrait overlap input test failed its timed rotation check while the initial HERO TURN gate was active; its evidence remains in `debug-1408`/`release-850`, and no combat/input rule was changed to satisfy that old fixture. `git diff --check` passed.

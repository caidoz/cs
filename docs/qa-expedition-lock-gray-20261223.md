# Locked expedition artwork — 2026-12-23

User request: when expedition is unavailable, grayscale the button and artwork
behind its existing padlock.

Allowed runtime scope: Classes/MergeCastleLobbyRebuild.inc,
Classes/UiActionButton.h and Classes/UiButtonControls.inc. The lobby sets the
new optional visual lock from its existing EarlyModeUnlocked(Expedition) gate.
The shared renderer uses its existing disabled palette and grayscale icon path
for this presentation, independently of enabled input. Defaults leave other
actions unchanged. The padlock is still drawn afterwards in its original colors.
No unlock rules, coordinates, energy costs, grants or save fields change.

QA-only scope: Classes/PortraitGameReview.inc and
tools/lobby/verify_expedition_lock_gray.py. Two isolated viewports, 640x850 and
640x1408, capture the same locked lobby before/after and the unlocked neighbor.
Native MergeRouletteTouch taps still show the locked requirement and open/cancel
unlocked expedition preparation without spending gold or energy. The fixture
uses actual mergeStageCleared 0/1 gates, not historical wave-count assumptions.

Final native executable: proj.win32/Debug.win32/cs-expedition-gray-final-20261223.exe.
Both final Windows Debug builds passed, including native HIT and outdoor actor
guards. check_button_contract.py passed. The first fixture stopped after changing
out of the battle renderer; it was corrected to restore the review render state.
That failed attempt remains in the build/test history and is not passing evidence.

Review: output/expedition-lock-gray-20261223/index.html.
native-pixel-results.json records 2808/2811 colored sampled artwork pixels before,
zero after locking, and restored color after unlock. Adjacent start-button pixels
and resource-face pixels match before/after. The native animated chest glint is
excluded from exact pixel comparisons. Six final native captures were inspected
or checked across the two viewports; four are before/after locked scenes.

tested-build.json freezes source/resource hashes, executable hash and compiler
include revision. The revision matched the current includes after final testing.
task-before.json is an investigation checkpoint, not a replacement release
baseline. Scope checking with precisely the four allowed Classes files reports
unrelated changes in CrewStrategyTutorialRuntime.inc and QAPvpPlay.inc; neither
was modified or allowed by this task. The existing release baseline stays intact.
The default executable and Android delivery were not replaced. Continuous F2P
remains stopped; only isolated presentation QA accounts were used.

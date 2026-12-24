# Restore the tutorial across grid preparation

Runtime fix scope: `Classes/MergeTutorialRuntime.inc`,
`Classes/BattleSupplyRuntime.inc`, `Classes/BattleSupplySceneUi.inc`.

The tutorial explicitly returned zero focus targets whenever grid preparation
was open. Fresh accounts have only their protected starting weapon, so the
generic instruction to drag additional stock had no useful next action. Previous
review automation concealed this gap by directly pressing preparation's confirm
target without requiring a visible lesson.

Preparation now focuses its actual enabled confirm action and supplies a readable
caption. Starter-only accounts are told that the basic weapon is already loaded;
accounts with eligible additional stock may optionally load it. The tutorial
footer points to setup completion. Existing notices still take precedence. No
new tutorial save step/version, grant, forced loading, budget, energy, receipt,
gear size, actor size or combat balance is introduced. Completed tutorials stay
completed.

Review driving must now see the actual focus and readable caption before it
captures or clicks that focused action through Core input. The PowerShell
fresh-account verifier requires these new checks, plus the existing real spin,
merge, attack, cannon, two reward chests and final return-to-lobby completion.

Before reproduction and capture:
`output/tutorial-preparation-20261222/before-850/`.
After: `output/tutorial-preparation-20261222/after-850/` and `after-1408/`.
Compare `fresh-tutorial-supply-preparation.png` at the same 640x850 scene.
Executable: `cs-tutorial-preparation-20261222.exe`.
Source/resource scope freeze: `output/tutorial-preparation-20261222/`.
Only isolated QA accounts were used; continuous F2P remains stopped.

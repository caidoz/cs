# Prepared battle UI remains visible during departure

Reported: after loading tutorial equipment, status plates and the prepared grid disappeared until the first enemy arrived, when the reel and three actions appeared.

Cause: the start-event draw branch returned before all battle HUD rendering. Its update branch also paused the entry clock, delaying controls and grid assembly until the event ended.

Allowed runtime file: Classes/Func_MergeRoulette.cpp only. Let the start-event captions continue into the existing HUD renderer and advance the existing entry presentation clock during the event, retaining native tile landing sounds. Move the travel caption and its dim strip into the upper empty sky so the newly visible actions remain unobstructed. Combat and tutorial input remain gated by the existing event. No changes to the run, costs, equipment, rewards, accounts or continuous testing controls.

Evidence: output/tutorial-ui-continuity-20261224 contains the pre-edit baseline and source copy, Windows build log, and isolated before/after 640x1408 native playback. Validation results are recorded there after completion.

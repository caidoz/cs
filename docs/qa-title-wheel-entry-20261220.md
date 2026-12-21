# Title entrance wheel rotation ? 2026-12-20

The title moved the hull through `uiSceneMotionX` while wheel rotation only sampled battle travel (`castleScrollSeconds`). The result was a sliding castle with stationary wheels.

`drawCastleHull` now derives title wheel travel from the exact eased entrance displacement: `(hull.x + hull.w + 20 * scale) * TitleEntranceEase(0, 2.4)`. Both near and far wheels use the resulting shared travel. The final title phase remains in the shared baseline after arrival, avoiding an orientation reset on lobby handoff. Battle travel continues to add its existing distance; rail clocks and gameplay clocks are unchanged.

Native checks: `python tools/merge_roulette/verify_title_wheels.py`. Runs in fresh QA accounts at 640x850 and 640x1408, captures 25 entrance frames and the four title/lobby transition states per size, checks moving wheel travel against hull displacement and confirms parked title/lobby behavior.

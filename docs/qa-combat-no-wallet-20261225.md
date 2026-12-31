# Remove account gold from the battle header

User correction: ordinary combat does not spend account gold; gold is delivered as a reward. Account wallet balance does not belong in the in-game header. Boss raid keeps its separate live combat gold UI.

Allowed runtime file: Classes/Func_MergeRoulette.cpp only. Remove exactly the gold icon and robin.gold label statements from drawWaveHeader. Preserve the wave caption, encounter progress, pause, layout, battle state and rewards. SupplyScene's shared header automatically inherits this removal. Boss raid uses its separate MergeBossRaid/Shop HUD and remains unchanged.

Evidence directory: output/combat-no-wallet-20261225. baseline.json and Func_MergeRoulette.before.cpp preserve the pre-edit 910-file source state. verify.py drives isolated before/after native 640x1408 supply preparation, exact final-point loading, confirmation and actual combat entry, including ownership/currency, paid admission and save checks. Native captures 01-supply-board.png and 04-prepared-monster-battle.png cover both affected render routes. No existing user account or continuous QA STOP is modified.

Final validation: both native before/after fixtures passed. Visually inspected both after captures: the gold icon and account balance are absent while wave progression and pause remain. Windows build passed its existing native HIT/outdoor-scale/resource-boundary guards; scope-final.log passes with only Func_MergeRoulette.cpp allowed. The source delta is exactly the two wallet drawing statements. tested-build.json freezes source, content pack and executable hashes.

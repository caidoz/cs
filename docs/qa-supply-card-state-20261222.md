# Loaded supply cards and protected return feedback

Runtime scope: `Classes/BattleSupplySceneUi.inc` and
`Classes/BattleSupplyRuntime.inc`. Isolated native assertions:
`Classes/BattleSupplyReview.inc`.

Warehouse artwork uses actual grayscale when its source is loaded onto the
formation or is a protected starting card. Additional equipment returns to color
when unloaded. Undiscovered catalogue entries retain their grayscale treatment.
This changes presentation only; ownership quantities, supply costs, models,
source images, native artwork zoom and footprints stay unchanged.

Dragging a protected formation card into the warehouse now reaches the existing
protected-removal guard and displays the shared rejection notice instead of
silently dropping the request. The board, sources and supply total remain exact.
Drops outside both surfaces also explain the valid drop destinations.

Before: `output/supply-five-20261222/850/warehouse-scene.png`.
After: `output/supply-card-state-20261222/850/warehouse-scene.png`.
Native drag/load/return/entry checks:
`output/battle-supply-20261220/native-850-1797900320250557800/`.
Build and frozen scope: `output/supply-card-state-20261222/`.
Executable: `cs-supply-card-state-20261222.exe`.
Continuous F2P remains stopped.

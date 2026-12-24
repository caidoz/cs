# Full-width preparation warehouse catalogue

Runtime fix scope: `Classes/BattleSupplyRuntime.inc` and
`Classes/BattleSupplySceneUi.inc`. Isolated native QA assertions are in
`Classes/BattleSupplyReview.inc`.

The warehouse incorrectly inherited the formation's narrow width and enumerated
physical inventory copies. It now reserves the phone width minus 16 logical
pixels on either side, leaving board geometry, native cell/artwork zoom and the
shared world translation unchanged.

One candidate per type/detail selects the highest equipment enhancement, breaking
ties by equipment power; companion duplicates select the highest owned level.
The star-ordered catalogue includes all 225 equipment designs and 64 companions.
Ever-acquired history preserves discovered color; undiscovered artwork uses the
existing grayscale renderer at the exact authored footprint and native zoom.
Unavailable entries have no inventory source and cannot be loaded. Protected
defaults remain visible but cannot be added again. Additional loading still uses
physical ownership and the existing supply allowance; no inventory, save or
balance migration occurs.

Windows: `cs-warehouse-catalogue-20261222.exe`.
Native captures: `output/warehouse-catalogue-20261222/{850,1408}/warehouse-scene.png`.
Full preparation input/entry/save checks:
`output/battle-supply-20261220/native-850-1797873779711556100/`.
Model supply tests and native HIT/outdoor scale guards pass. Scope and frozen
hashes: `output/warehouse-catalogue-20261222/`.
Continuous F2P testing remains stopped.

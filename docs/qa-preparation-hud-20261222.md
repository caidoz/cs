# Preparation debug visibility and stat symbols

Runtime scope: `Classes/Func_Graphics.cpp`, `Classes/PortraitGameUi.inc`.

Hide the debug button and its panel while grid preparation is open. The shared
debug drawing entry returns before registering any controls on this screen.
Debug access in other scenes is unchanged.

Preparation's sword, shield, heart and castle symbols use the same nominal 39px
box as the demon heart at 640px width (48px in the existing adaptive mode).
Expansion stays centered on the old icon anchor; numeric insets, labels, gauges
and pulses keep their prior geometry and values. Normal combat and other modes
keep their previous symbol sizing. Original image proportions/assets are intact.

Windows: `cs-preparation-hud-20261222.exe`.
Native captures: `output/preparation-hud-20261222/{850,1408}/warehouse-scene.png`.
Both were visually checked: no debug button; larger symbols; full HP/castle
amounts remain readable without icon/text overlap. Existing isolated capture
checks, native HIT/outdoor scale guards and exact release scope checks pass.
Before comparison: `output/supply-card-state-20261222/850/warehouse-scene.png`.
Source/resource hashes: `output/preparation-hud-20261222/`.
No balances, owned items, saves, receipts, clocks or actor/gear scales changed.
Continuous F2P remains stopped.

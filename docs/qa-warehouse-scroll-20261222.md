# Warehouse scroll response

Runtime scope: `Classes/BattleSupplySceneUi.inc`. Native regression assertions:
`Classes/BattleSupplyReview.inc`.

The catalogue previously repacked all 289 entries every draw, stopped immediately
on release and allowed a horizontal movement after a 220ms hold to become an
equipment drag. Packing is now cached until catalogue, cell size, row count,
viewport width or upright orientation changes. Ordinary scroll updates translate
existing boxes; unchanged frames do no layout work. Load/grayscale state remains
live and does not require rebuilding geometry.

Horizontal movement takes priority when it dominates the vertical movement.
Upward equipment dragging remains available. Direct scrolling follows the finger
one-to-one. Release continues with bounded, time-based exponential deceleration;
a new touch or pointer cancellation stops momentum. The scrollbar remains direct.

Native checks verify cache reuse, translated hit boxes, horizontal movement after
a hold, glide without loading a card, equal travel at 30/120fps, stopping at both
edges, actual scrolling and existing load/unload/paid-entry/save behavior.
No artwork, scales, item footprints, effects, supply limits or save format changes.
The proposed 1x1 body-equipment change is still pending the user's balance choice.

Windows executable: `cs-warehouse-scroll-20261222.exe`.
Scope/source hashes: `output/warehouse-scroll-20261222/`.
Native 850 account: `output/battle-supply-20261220/native-850-1797900966918276600/`.
Native 1408 account: `output/battle-supply-20261220/native-1408-1797900966917514400/`.
Continuous F2P remains stopped.

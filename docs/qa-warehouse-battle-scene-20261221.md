# Warehouse in the battle scene — 2026-12-21

The latest supplied screenshot supersedes the separate preparation-screen layout.
Keep the battle scene, wave/gold header, party, enemy, allied stats and enemy/castle
HP. Place the warehouse below the battle board, in the lower controls region.

- Both rectangles use the battle renderer's cell size, displayed column/row count,
  `portraitSkin(0)` frame and `portraitTile` cells. Warehouse content width and
  height equal the upper board's content width and height.
- Pack native item masks into finite pages of those exact dimensions. Overflow
  continues onto another page; individual rarity groups never widen a rectangle.
  Yellow star artwork plus the number identifies a page, without extra wording.
- Keep the chest decoration fixed above the warehouse's upper-left corner.
  Remove rotate/unload buttons, the lobby resource header and the hero picker.
  Dragging a removable card back to the warehouse still unloads it.
- The preview uses copied run/actor/stats state and shared combat renderers.
  It does not start combat, charge admission or modify the confirmed formation.
  Normal board capacity still comes from owned expansions; no production
  entitlement, equipment art, actor zoom, save or pending paid-action change.

Validation: Windows Debug build and a direct warehouse-scene capture on an
isolated account, using `tools/merge_roulette/capture_warehouse.py`. The screenshot
fixture has eight columns to match the user's supplied reference; that override
is guarded by `CS_WAREHOUSE_SCENE_CAPTURE` and never applies to normal accounts.
The full supply/combat progression suite was not run for this presentation edit.

Capture: `output/warehouse-restored-20261221/warehouse-scene.png`.
Build log: `output/warehouse-restored-20261221/build.log`.


Neighbor follow-up: all three-star guns11..15 paint128.3/139.5/142.1/143.0/144.3px
at64px cells, preserving1x3 masks and common source-pixel scale. Independent
asset/atlas verifier passed; native same-scale comparison is
`output/warehouse-restored-20261221/gun-neighbors.png`. Four-star16 is shown
with its existing2x2 envelope for context; only the three-star stage changed.

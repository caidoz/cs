# Three-star gun neighbor calibration — 2026-12-21

The user identified gun14 in the actual battle board: its three-cell card
contained only 96.2px of visible artwork, about 1.50 of the native 64px cells.
The user requested at least two cells of actual visible height and slightly
smaller companion card artwork to stop spear overhang.

Neighbor review found that merely growing gun14 left an abrupt jump from gun13.
The complete three-star sequence11..15 is now 128.3,139.5,142.1,143.0,144.3px
at64px cells (2.00..2.25 cells). ID16 retains its approved four-cell artwork.
All five retain1?3 footprints, individual identities/barrel counts, native aspect,
shared runtime gear zoom and legacy held-alias dimensions. The connected barrels
were reauthored; no per-item runtime zoom, stretching or card fitting is added.
All35 guns retain strict painted-area growth and same-ID sword-area ceilings.

Built-in `image_gen` edited existing sprites. `source-11.png` through
`source-15.png` retain selected transparent outputs; `generation.json` records
prompts and provenance. `art-*.png` are native-density exports. Originals and
previous manifest are archived under `before/`.

Only grid45..49 and their five existing i8 icon cells are republished. Every
other atlas pixel and gun record is independently verified unchanged. Grip
registration selects opaque pixels while keeping alias sizes and CMF contacts.
All225 bounds are regenerated. Statistics, ownership, save footprints, payment
receipts and clocks are unchanged.

Companions use one fixed card/reel zoom of 1.0, formerly 1.215 (17.7% smaller).
This retains every identity's relative size and neutral pose/foot anchors.
Outdoor, indoor and battle-world companion scales are separate and unchanged.

Reproduce the selected exports and asset integrity checks:

```powershell
python tools/items/build_gun_visible_length.py --apply
python tools/items/verify_gun_visible_length.py
python tools/merge_roulette/capture_warehouse.py --neighbors
python tools/merge_roulette/capture_warehouse.py --sizes
```

Native capture: `output/warehouse-restored-20261221/warehouse-card-sizes.png`.
Asset metrics: `manifest.json`. Build/installation evidence:
`output/gun-visible-length-20261221/`.

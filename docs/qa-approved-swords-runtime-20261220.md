# Approved B35 swords installed in runtime

## Result and scope

The user explicitly approved the final full35-sword catalog and requested its
images and authored grid data in actual source. All35 `grid_items-grid0..34`
runtime targets now use `content/swords/approved-b-v10-20261220`. This includes
the newly approved tree21, superseding its former exact-old-runtime exception.
Original masters and the pre-install runtime/catalog/headers remain archived in
`output/sword-approved-runtime-20261220/before`.

The exact approved footprints are:

- IDs01..10:1×2, IDs11..15:1×3.
- IDs16/17/19/20/22:2×2; ID18:1×4.
- ID21:T, upper3×1 plus centered1×2 handle, five usable occupied cells.
- IDs23/24/25/27/28/29:2×3; ID26:1×5.
- IDs30..35:2×4.

Canonical declarations are `Classes/Data/SwordSprites.h` and `SwordCells.inc`.
The same textures serve board/inventory and native held/mirrored actor routes.
Actual detail IDs and native rarity are unchanged. Presentation order is ID order.
The runtime manifest master is `content/swords/remodel/manifest.json`; export
masters live in `approved-b-v10-20261220/runtime` and the production library.

## Compatibility and scale

The64px review canvases are uniformly exported at the existing148px-per-cell
source density. `NativeArtworkScaleReference.h` is unchanged. No per-window or
per-identity runtime fit/zoom is introduced. Grip pivots land on opaque pixels.

MR3 remainsv35. The existing zero/full-rectangle mask supports1×5 and its5×1
rotation without truncating a17-bit irregular mask or changing serialization.
2×2 swords retain explicit0x33 masks so manual artwork rotation remains four-way.
T-tree uses0x722; its lower side holes remain usable. Existing idle footprint
migration retains identities and rotations and keeps overflow in the tray;
pending paid actions finish under their frozen saved geometry before migration.

The old cooldown-row array is unchanged, including the1×5 spear's legacy
four-row cooldown. No equipment power, paid clock, board capacity, expansion,
payment, discard protection, gun, boomerang, companion or natural account reset.
The model and generic rendering code themselves are unchanged.

## Verification

- `python tools/swords/verify_approved_sword_runtime.py`: exact pixel equality
  for35 lossless runtime textures, approved source/export equality, masks, grips,
 140 alpha rotations, existing-zoom containment, unchanged gameplay code and
 1417 unchanged non-sword catalog entries.
- `tools/swords/test_approved_runtime.cmd`:35 exact authored shapes,140 actual
  pending attack/save/settlement/idle migrations, retained item IDs/grade/power,
 5-cell rotations/MR3 roundtrips, square four-way rotation, usable T holes,
 preserved cooldowns and20/24/28/32/36 capacity; native hand-transform tests.
- `tools/merge_roulette/test_model.cmd`: passes, including discard protection,
  opening hero weapon identity, paid receipts/contact recovery, exact owned
  gear merges/saves and5000 randomized operations.
- `tools/merge_roulette/test_irregular_footprints.cmd`: passes225 catalog
  shapes,128 targeted drops, interlocking holes, rotations and paid saves.
  Its former4-cell dimension ceiling was extended only for the approved1×5
  sword. A stale boomerang32 cross expectation was corrected to the already
  established3×3/9-cell runtime shape; synthetic cross-hole coverage remains.
- `python tools/swords/verify_weapon_cell_stages.py`: approved sword checks
  plus all35 unchanged seven-stage gun checks pass.
- Final Windows Debug build passes. Native renderer captures18 pages covering
  all35 board/idle/attack swords and7 pages covering inventory/held/mirrored
  texture sharing; all25 captures pass. Accounts are isolated QA fixtures.

Build: `proj.win32/Debug.win32/cs-swords-approved-20261220.exe`.
The ordinary launcher target `proj.win32/Debug.win32/cs.exe` was also rebuilt
from the same final source, and all35 inventory/held/mirrored texture routes were
rechecked there in7 isolated native captures. See `standard-build-review.json`.
Logs and final executable hash: `output/sword-approved-runtime-20261220/`.
`native-review.json` links exact capture folders and their executable hash.

## Reproducibility

```powershell
python tools/swords/install_approved_sword_catalog.py --apply
cmd /c tools\swords\test_approved_runtime.cmd
python tools/swords/verify_approved_sword_runtime.py --native
```

Former sword growth/grandeur entrypoints now dispatch to this approved installer
when the installed manifest exists, preventing an old authoring run from silently
restoring a discarded image proposal. Their historical source masters remain.

# Approved right/B sword catalog: all35 completed

2026-12-20. The user selected the RIGHT/B design from the comparison, requested
the full sword catalog, then explicitly requested all remaining adjustments.

## Completed scope

- IDs16/17/19/20/22 use the exact approved source `approved-five-source.png`,
  copied unchanged from v9 `compact-five-broad-source.png`.
- All other30 swords are newly reauthored using the approved source as the
  style reference: coarse crisp pixel clusters, broad flat material shades,
  dark plum outlines, restrained palettes and simple readable ornaments.
- Stable IDs, native1..6-star labels and individual material/design identities
  remain. This is35 swords, not an extra catalog of alternatives.
- A shared largest-member physical calibration per ordinary footprint band
  preserves natural aspect and smaller early members. Explicit polearm/tree
  shapes are calibrated separately. There is no per-window/runtime fitting.
- Within ordinary bands, both final visible height and painted opaque area
  increase with ID. The separately requested footprint shapes can cause changes
  at shape/rarity boundaries; universal monotonic growth across all35 is not
  claimed. See actual dimensions and opacity in `measurements.csv`.

## Exact footprints

| IDs | Stars | Shape | Occupied cells |
| --- | --- | --- | --- |
| 01–10 | 1–2 | 1×2 | 2 |
| 11–15 | 3 | 1×3 | 3 |
| 16,17,19,20,22 | 4 | 2×2 | 4 |
| 18 | 4 | 1×4 | 4 |
| 21 | 4 | top3×1 plus centered1×2 handle | 5 |
| 23,24,25,27,28,29 | 5 | 2×3 | 6 |
| 26 | 5 | 1×5 | 5 |
| 30–35 | 6 | 2×4 | 8 |

Tree21 preserves transparent lower side holes, and all artwork stays inside
its authored cells. These are authoritative masks, not alpha-derived sizes.

## Tool, prompts and source evidence

Mode: **built-in image_gen**. No CLI/API generation was used.

- `generation-prompts.json`: exact final prompt set, references and ID mapping.
- `generation-results.json`: original generated paths and copied project files.
- `source-early.png`: IDs01..15, five columns/three rows.
- `source-special.png`: IDs18/21, two columns/one row.
- `source-five.png`: IDs23..29, seven columns/one row.
- `source-six.png`: IDs30..35, six columns/one row.
- `approved-five-source.png`: user-approved original right/B five-sword source.
- `source-provenance.json`: all35 IDs mapped to their actual selected source.
- `extracted/`, `art/`, `grid/`: source sprites, final physical artwork and
  byte-identical artwork with transparent grid padding.

```powershell
python tools/swords/build_approved_sword_catalog.py
```

Final review: `output/sword-approved-b-20261220/index.html` from repository root.
`swords-grid.png` is the full35 in ID order, seven columns/five rows, with grid,
native star icons/numeric rarity, exact occupied-cell count and artwork size.
`swords-by-star.png` arranges those SAME35 final images by rarity.

## Runtime installation authorized and completed

After approving this full catalog, the user explicitly requested installation of
ALL sword images and grid data into the actual source. The35 runtime targets now
use these approved images, including the new T-tree21. This latest authorization
supersedes the previous instruction to keep the old runtime tree pixels.
Original source/history and pre-install runtime files are archived under
`output/sword-approved-runtime-20261220/before`.

```powershell
python tools/swords/install_approved_sword_catalog.py --apply
cmd /c tools\swords\test_approved_runtime.cmd
python tools/swords/verify_approved_sword_runtime.py --native
```

The source review uses64px/cell. Runtime exports use the existing148-source-pixel
cell density with the unchanged common gear zoom. Board, inventory and held
swords share the same35 grid textures. Each grip is an actual opaque handle
pixel. Rectangles can use the existing zero/full mask, safely preserving1×5 in
MR3v35;2×2 masks remain explicit to retain four artwork rotations. Native attack
cooldowns remain independent of the new authored row counts.

Only sword textures and metadata are promoted. Guns, boomerangs, other catalog
entries, battle-board capacity, expansion/payment rules, owned identities,
pending-action settlement, saved accounts and combat clocks remain unchanged.
Native QA uses separate isolated accounts and does not access the natural run.

# Open boomerangs: approved volume and star counts

The user continued the approved sword/gun material pass to boomerangs, then explicitly selected the same occupied-cell progression: **1/2 stars2 cells,3 stars3,4 stars4,5 stars6,6 stars8; bent forms retain usable holes**.

All35 designs now use the user's previously specified open two-arm identities: nearly straight or smoothly bent, with angles more open than a right angle. The old ring, disk and many-arm runtime shapes are superseded. The body blades gain thickness and rich material volume without swollen elbow jewels, hairline limbs or noisy disconnected ornament. Palette/identity order remains the prior open-boomerang study. The shading reference is the currently approved modeled swords and gun in `approved-volume-reference.png`.

Built-in **imagegen** created all five seven-item source strips. Exact prompts, references and copied generator provenance: [generation.json](generation.json). Source artwork is stored locally in `source-row-1.png` through `5.png`, never only in the generator output folder. Python extracts, uniformly authors physical pixel sizes, optionally rotates the source within its front-facing plane, registers it in valid occupied cells and exports; it does not paint replacement shading. All exported art retains natural proportions.

`author-path.json` records the physical size/angle/placement path. Real opaque area increases at every ID. Height increases inside consecutive equal envelopes; different vertical/bent shapes can change height while material grows. A lookahead path avoids making a broad successor look weaker. For sparse shapes, placement is as close to centre as the occupied cells permit, with pixel clearance at holes. This supersedes centering in the entire outer rectangle for these sparse boomerangs: that would push blades into usable empty cells. Runtime scale is the existing shared scale; there is no per-window or per-item runtime fitting.

Examples of stage envelopes:1/2-star1×2;3-star1×3 or three cells in2×2;4-star four cells in2×3;5-star2×3 or six cells in3×3;6-star2×4 or eight cells in3×3. Masks are original four-bit rows; zero remains the existing full-rectangle sentinel. Every sparse bounding envelope is tight and connected. The standard native half-turn and four synchronized board rotations are preserved.

35 runtime textures and35 menu icon cells are installed through37 selected targets (35 textures, atlases `i8`/`i9`). Native board, held and flight routes share the same textures. Icons use the same source with the native half-turn. Only icon bounds547–581 in `ItemSeriesArt.h` change. `InventoryBoomerangShapes.h` contains authored masks; only boomerang grip coordinates in `RangedWeaponGrowth.h` change, with real opaque interior grips and unchanged gun orders. Legacy alias canvases, costume scale/hand lowering, CMF contacts, actor scale, stats and paid clocks are unchanged.

`before/` archives the previous textures, whole atlases, source headers and approval catalog. Existing paid actions finish with their frozen old geometry before idle migration; ownership, grades, power and progress remain. The same20-cell base/four paid expansions to36 remain.

Reproduce:

```powershell
python tools/items/build_boomerang_volume.py --apply
python tools/items/verify_boomerang_volume.py
cmd /c tools\items\test_boomerang_volume.cmd
python tools/items/export_boomerang_volume.py
python tools/items/capture_boomerang_volume.py
```

Apply this final boomerang catalog after rebuilding earlier base/material catalogs. The read-only `boomerang_volume_pass.py` resolver lets older validators account for this independently verified later authorization.

[Full35 grids and stars / before-after](../../../output/boomerang-volume-v3-20261220/index.html) · [QA record](../../../docs/qa-boomerang-volume-20261220.md).

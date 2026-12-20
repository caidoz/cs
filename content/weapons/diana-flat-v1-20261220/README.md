# Diana guns: star envelopes and approved sword tone

The user authorized all35 gun footprints to follow the approved sword rarity progression, with less painted material than the same-ID sword and the same flat coarse pixel tone. The later explicit choice is **retain original artwork for IDs01–10; install new grids for all35 and repaint IDs11–35 first**. Do not describe the first10 as newly repainted.

| Native stars | Detail IDs | Grid | Occupied cells |
|---|---|---|---|
| 1 | 01–05 | 1×2 | 2 |
| 2 | 06–10 | 1×2 | 2 |
| 3 | 11–15 | 1×3 | 3 |
| 4 | 16–22 | 2×2 | 4 |
| 5 | 23–29 | 2×3 | 6 |
| 6 | 30–35 | 2×4 | 8 |

No sword-specific polearm or T-tree exceptions are transferred to unrelated gun identities. Square2×2 masks are explicit0x33 to preserve four visual rotations; other rectangles use the existing full-rectangle zero sentinel. Stable native IDs and rarity values are unchanged.

Built-in **imagegen** repainted four source sheets (`source-three/four/five/six.png`) against the exact user-approved B sword source. All25 retain their original distinctive colors, ornaments and barrel counts, including the final triple/five barrels. Exact prompts and generated-file provenance: [generation.json](generation.json). The early10 batch was rejected twice by the tool's automatic output filter. No CLI/API fallback was used; the user explicitly selected retaining these original designs. `before/grid35.png` through `grid44.png` are their actual sources.

Python separates the generated artwork and uniformly exports physical sizes without drawing replacement weapon art. A lookahead path chooses actual painted pixel area and height before adding padding. Area increases at every ID; height increases within each fixed envelope. Height may reset at a shape transition (notably vertical3-star to square4-star). Every gun has35–90% of the same-ID approved sword's opaque pixels. Aspect remains natural; no per-item runtime zoom is introduced.

`grid/` uses64px cells for review. `runtime/` exports at the established148px/cell density, retaining the shared gear zoom. All35 menu icons use the same per-ID source, registered into existing icon cells512–546 in atlas `i8`; every other atlas pixel is retained. Costume/held rendering shares the grid texture through the established legacy alias. Legacy alias dimensions and animated CMF hand contacts stay unchanged; grip coordinates are registered to real opaque pixels on the new lower-right grips.

Original selected assets, header versions and approval catalog are archived in `before/`. Explicit selected runtime targets:35 gun textures plus one patched icon atlas. Swords, boomerangs, body gear, common scale, combat timing, stats, ownership, board capacity and save format are preserved. Existing pending actions finish using frozen old geometry before idle migration.

Reproduce:

```powershell
python tools/items/build_diana_flat.py --apply --allow-original-early
python tools/items/export_diana_flat.py
python tools/items/verify_diana_flat.py --native
cmd /c tools\items\test_diana_flat.cmd
```

The early-original authorization persists in the install record. Historical `build_ranged_refinement.py` dispatches to this active authoring once installed, preserving the current boomerang catalog. Generated board alpha bounds are refreshed during installation.

[Whole35 grid and stars](../../../output/diana-flat-v1-20261220/index.html) · [QA evidence](../../../docs/qa-diana-flat-20261220.md).

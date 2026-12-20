# Weapon material volume, 2026-12-20

The user corrected the flat pass: guns had lost detail and body volume. Use the richest CURRENT sword paint as the shading benchmark, make gun material masses coherent, raise their depth/detail, and improve overly flat swords. This explicitly supersedes the prior deliberately flat two/three-tone treatment.

The material reference is the current sword20 layered steel scales,28 gold/silver fang and30 curved metal blade, archived in `current-sword-shading-reference.png`. Built-in **imagegen** repainted material colors on25 guns (IDs11–35) and23 selected flat swords. Exact prompts, reference paths and generator output provenance: [generation.json](generation.json). Generated sources are copied locally as `source-*.png`. Initial guns01–10 retain their earlier user-approved original-source exception; other swords, boomerangs and body equipment are unchanged.

Changes describe large connected forms: cylindrical barrels, thicker collars/rims, rounded gemstones/grips, metal bevels, recessed blade grooves, coherent upper-left light and right/underside/contact shadows. Details are conveyed by value planes rather than new fragments or tiny surface noise.

`tools/items/build_weapon_volume.py` uniformly registers the generated paint, samples at native art density and preserves the old alpha channel byte-for-byte. No procedural highlights, gradients or shadows are drawn. Pixels not painted by the generated source retain the original material color. Existing silhouettes, dimensions, painted area/growth, holes, pivots, grip contacts, grid masks, stars, common scale and board alignment are exact. No silhouette is widened to fake bulk.

The48 grid/held textures plus48 corresponding menu icon cells are installed through51 explicit lossless-approved resources:48 textures and three physical atlases (`i3`,`i6`,`i8`). Every nonselected atlas pixel remains unchanged; selected icon alpha remains exact. Archive: `before/`. Active masters: `asset_library/production/weapon-volume-v2-20261220`. The frozen earlier catalogs remain the physical-art base; `weapon_material_pass.py` resolves the separately verified authorized material layer for existing catalog validators.

Reproduce:

```powershell
python tools/items/build_weapon_volume.py --apply
python tools/items/verify_weapon_volume.py
python tools/items/export_weapon_volume_review.py
python tools/items/capture_weapon_volume.py
```

If rebuilding an earlier base-art installer, reapply this final material layer afterwards. Neither base generation nor this material pass grants inventory or touches paid clocks, saves, combat stats or pending action geometry.

[Before/after and both full catalogs](../../../output/weapon-volume-v2-20261220/index.html) · [QA](../../../docs/qa-weapon-volume-20261220.md).

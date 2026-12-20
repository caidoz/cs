# Three-hero body equipment, 2026-12-20

The user requested all equipment for the three heroes, excluding weapons, in the approved swords' tone. This installs 120 repainted designs: five slots × eight detail IDs × three heroes. Slots are head, torso, hands/wrist, lower body and footwear. Existing forms, palette families and identity order remain the references.

Art was repainted with **built-in imagegen**, using the active grid designs in `reference-*.png` and the user-selected sword B source `../../swords/approved-b-v10-20261220/approved-five-source.png` as the style reference. Exact prompts and original tool output paths are retained in [generation.json](generation.json). All five generated atlases are copied here as `source-*.png`; the project has no dependency on the generator's external save directory. `art/` contains the separated painted items. Python only separates, cleans alpha fringes, registers and exports that generated art; it does not draw replacement equipment.

Runtime masters are `asset_library/production/body-flat-20261220`. Each generated item is registered uniformly inside its prior authored source extent, retaining original canvas dimensions, natural new-art aspect and fixed export density. No per-item runtime scale was added. The existing shared gear zoom, nonweapon zoom 0.59, clipping and all 1×2 footprints remain unchanged. No weapon, companion, actor costume/size, item balance, ownership, board capacity, save layout or paid clock was edited.

120 grid textures and 120 menu icon cells use the same generated item source. Icons are separate 256px exports registered into four existing physical atlases (`i3`, `i4`, `i5`, `i9`); every pixel outside the selected cells is preserved. `manifest.json` records all source/cell mappings. `before/` retains original selected images, atlas pixels, catalog and protected header hashes.

Reproduce and validate:

```powershell
python tools/items/build_body_tone.py --apply
python tools/items/verify_body_tone.py --native
python tools/swords/verify_approved_sword_runtime.py
```

The installer selects only 124 runtime targets in `content/runtime-assets.json`, encodes them losslessly and stages approved resources. It does not globally re-encode other assets. See `output/body-flat-20261220/encoding-proof.json`, `verification.json` and `native-review.json`.

Review: [three hero sheets](../../../output/body-flat-20261220/index.html), [QA record](../../../docs/qa-body-flat-20261220.md).

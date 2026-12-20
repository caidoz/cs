# Body equipment material volume, 2026-12-20

Latest user authorization: match the remaining equipment to the approved richer sword/gun/boomerang material tone. This replaces the earlier deliberately flat body coloring.

120 existing identities:40 each for Robin, Diana and Maxx; five slots with eight designs each. All prior silhouettes, transparency, dimensions, native palettes, ordering and1x2 footprints remain. Metal bevels, rounded highlights, contact shadows, leather thickness and cloth folds receive richer imagegen paint. Previous artwork remains under `before/`.

`generation.json` records exact built-in imagegen prompts and original generated paths. Inputs are the five `reference-*.png` sheets and `approved-weapon-volume-reference.png`; outputs are `source-*.png`. No image API or procedural replacement painting was used. External generated originals are preserved and copied here.

`tools/items/build_body_volume.py` extracts24 generated items per atlas and registers their material colors inside exact old alpha masks. Shared source density and presentation scale remain frozen. Original pixels survive where generated registration has no paint. All120 items change over86% of opaque color pixels. Only120 grid textures and120 icon cells in four atlases are published, through124 selected targets. Other atlas pixels, including approved sword/boomerang icons, remain exact in decoded RGBA.

Apply this material layer LAST after rebuilding earlier body, sword, gun or boomerang catalogs. Historical validators independently verify this layer before accepting selected target overrides. `body_volume_pass.py` resolves approved colors without weakening frozen geometry checks.

Build: `python tools/items/build_body_volume.py --apply`

Validate: `python tools/items/verify_body_volume.py`

Native capture: `python tools/items/capture_body_volume.py` (isolated QA accounts).

Review: `output/body-volume-v2-20261220/index.html`; equal-scale before/after samples and three ID-ordered40-item sheets. Masters: `asset_library/production/body-volume-v2-20261220`.

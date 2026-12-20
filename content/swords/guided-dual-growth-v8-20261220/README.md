# Sword image study: increasing painted area and height

Latest user requirements:

- Start from the very old 35 original identities, displayed in ID order.
- Actual visible height and painted area both increase at every adjacent ID.
- Painted area means opaque artwork pixels; transparent padding does not count.
  Minimum bounding rectangles are also recorded for visual review.
- Rarity changes may have larger steps. Polearms keep long shafts.
- Chicken → rune sword and holy → dark → lion king must not regress.
- ID33 must use a compact wing accent and a substantial blue blade body.
- Author artwork first. Infer occupied cells afterwards without changing art.
- This is an image/grid proposal only. The running game is not modified.

The redraws were made with built-in image_gen using the old catalog and physical
silhouette guides. Exact prompts are in `prompt.md`,
`seven-solid-body-prompt.md`, and `wing-reduction-prompt.md`.

`source-atlas.png` is the full redraw. `seven-solid-body-source.png` and
`wing-reduction-source.png` reauthor the highlighted blade bodies and wings.
Their physical-reference calibrations are recorded in
`seven-source-provenance.json` and `wing-reduction-measurements.json`.

Final image authoring uses uniform resampling of the actual revised designs to
meet **both** height and alpha-area requirements, preserving each revised native
aspect. This is explicit physical asset sizing, not per-card or per-window
fitting. The final comparison draws every exported pixel at one common 1:1 scale.
Earlier height-only and area-only methods were rejected.

Build the study:

```text
python tools/swords/build_dual_growth_swords.py
```

Outputs: `output/sword-guided-dual-growth-20261220/index.html`, including the
focused comparison, all 35 images, one-baseline strip, inferred grid and CSV.

`manifest.json` and `dual-measurements.json` contain individual measurements.
There are no height or painted-area regressions across the 34 adjacent pairs.
Both opaque pixel count (alpha > 160) and alpha-weighted area are checked.
The grid PNG contains the exact artwork bytes plus transparent padding only.

The final 96px starter and 629px last sword deliberately remain within the old
source catalog's height growth (48px → 381px). This is not a claim of a 2.5x cap.
The actual full measurements are exposed in `measurements.csv`; proposed cells
are not constrained to the game's existing board size. No runtime assets,
footprints, geometry headers, saves, prices or paid actions are updated here.

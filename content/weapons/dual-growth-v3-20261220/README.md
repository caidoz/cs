# Ranged artwork study: height, painted area and open boomerangs

Image-only authoring proposal, 2026-12-20. No runtime assets or battle-board,
expansion, payment, ownership, simulation or pending-action rules are changed.

## Agreed criteria

- All 35 guns and all 35 boomerangs remain in actual ID order, with native stars.
- Actual visible height AND opaque painted area increase at every adjacent ID.
- Area counts alpha >160 pixels; alpha-weighted coverage is also verified.
  Transparent canvas and bounding rectangle padding never count as material.
- Each gun has less painted area than the sword with the same ID. Current range
  is 35.2–82.9%; the original compact starter pistols occupy the smaller end.
- Boomerangs use two open arms, either nearly straight/vertical or gently bent.
  A stronger bend is more open than a right angle; it leaves a usable empty
  quadrant. This user instruction supersedes the old ring/star blade counts.
- Keep the bend smooth and unobtrusive. Broaden real blade surfaces rather than
  enlarging an elbow jewel or growing only thin arms. Preserve palette/material
  identity. Do not substitute a catalog of recolors.
- Author the images before deriving sparse 64px grid cells. The sword reference
  starter remains 1×2. All three weapon families use the same display zoom in the
  interactive review. No per-card fitting or aspect distortion.

## Files and reproducibility

Review: [interactive comparison](../../../output/ranged-dual-growth-20261220/index.html).
It includes all three families, a shared zoom, grid toggle, same-ID comparison,
native stars, actual height, opaque area and CSV downloads. Hatched cells are
unoccupied. Art is preserved byte-for-byte when grid padding is added.

Run from the repository root:

```powershell
python tools/swords/build_ranged_dual_study.py
```

Sources were generated/edited with the **built-in image_gen tool**, never the API
CLI. Exact prompts, reference paths and generated output provenance:

- `generation-prompts.json` and `generation-results.json`: four new gun strips
  and initial five boomerang strips.
- `boomerangs/refined/final-generation-prompts.json` and
  `boomerangs/refined/generation-results.json`: final five boomerang strips with
  fuller blade material, subdued elbows and no ring/star bodies.
- `guns/extracted/1.png` through `7.png` retain the established original-source
  refinements from `ranged-refine-v2-20261219`: the tool's automatic output safety
  filter rejected the first-gun-strip generation, so no new generated first
  strip is claimed. Their physical size progression is reauthored in this study.
- `*/art/`: final physical-size transparent per-ID images.
- `*/grid/`: identical artwork with transparent padding, proposed cells only.
- `*/manifest.json` and combined `manifest.json`: actual measured dimensions,
  opacity, inferred cells and file identities.

The authoring diagrams are diagnostic references, not runtime artwork. Source
resampling is uniform in both axes; physical authored sizes are chosen before
any cell inference. Gun sizes use lookahead to preserve natural source aspects
without forcing a broad successor above its corresponding sword's area. Cells
do not participate in this calculation.

Final ranges: guns 47→501px tall, 1,182→66,032 opaque pixels; boomerangs
90→435px tall, 1,852→49,630 opaque pixels. Both families pass all 34 adjacent
height, opaque-area and alpha-coverage comparisons. This proposal has no claim
that every inferred footprint fits the current runtime board. Runtime geometry
is deliberately unchanged; the final bent boomerang's proposed footprint is
larger than the old 3×3 stage cap.

`boomerang-blade-thickness-proof.png` compares IDs10/22/29/34 at the same 230px
height solely to isolate blade material, with 33–40% more painted area after
redrawing. This diagnostic comparison does not determine final per-ID sizes.

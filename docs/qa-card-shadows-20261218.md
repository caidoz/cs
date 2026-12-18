# Battle board card shadows - 2026-12-18

User correction: elongated upright cards need a vertical lower-left shadow; horizontal cards need a thin shadow beneath. Audit companions and every equipment design as well as the selected sword. Restore the existing native header shield rather than substituting new artwork.

## Findings and changes

The shared board icon path always selected a horizontal oval and scaled both axes by the card width. For a long horizontal weapon this made the oval taller than the card, then its inside-baseline adjustment lifted it through the art. Upright weapons received only a small oval at the short bottom edge. Companion rotation likewise retained the old horizontal ground shadow.

- `cardGround` uses displayed card width/height for orientation and bounds each axis independently. Upright elongated cards place the thin long shadow near the lower left; wide and square cards place it beneath the artwork. Selected, ordinary, held and discarded cards share this path through the existing `drawBlock`/`icon` renderers.
- Gear calls the shared `boardGearArtwork` path. Companion sprite size, clockwise rotation, foot origin and native body rendering remain unchanged. Raid shop cards use the same bounded shadow.
- `ShadowImageAxes` retains the existing shadow texture/blend and screen-to-source clipping, with separate X/Y scales. All existing uniform `ShadowImage` callers delegate with equal scales.
- The settings-adjacent shield uses the original `ICON_SHIELD` at 36 logical pixels, with its additional white outline disabled (`solid=0`). The rejected procedural rainbow shield has been removed. The 56-pixel input area and command are unchanged.
- No inventory grants, costs, board footprints, saves, combat payments or account resets.

## Validation

- Windows Debug build passed: `output/card-shadow-build.log`.
- `tools/merge_roulette/verify_card_shadows.py` runs serial isolated local native fixtures, comparing full renders against shadow-hidden renders. At 640x850 it covers every 225 gear artwork and 64 companions in both orientations (578 cases). Every case has visible shadow pixels, matching the expected bounded shadow rectangle. Tall viewport sampling covers 16 additional orientations at 640x1408.
- Evidence: `output/card-shadows-1797557141214922100/pixels.json` and corresponding full/no-shadow native screenshots; `output/card-shadow-review.log`. These catalog fixtures are not natural campaign rewards or player inventory claims.
- Existing scaled shadow clipping/reel fixtures passed, six live captures: `output/card-shadow-clip.log` and `output/item-series/runtime/board-shadow-clip-20261218/`.
- Account header/page native fixtures passed at two heights: `output/original-shield-review.log`, `output/account-level/850/account-lv1.png`.
- F2P executable rebuild and same-account phase handoff: `output/card-shadow-f2p-build.log`, `output/card-shadow-campaign-handoff.log`. Current campaign stays in its existing account and evidence directory.

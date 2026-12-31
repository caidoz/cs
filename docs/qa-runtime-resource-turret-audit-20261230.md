# Runtime resource overlap and turret-level audit — 2026-12-30

This is a read-only product audit. No production asset, renderer, economy, save or account is changed, and no continuous playtest is resumed. Detailed inventory and inspection sheets are under `output/runtime-resource-audit-20261230`.

## Runtime inventory

- 1,502 approved runtime assets; 1,369 image files, 181,704,208 bytes (about 173.3 MiB).
- No unapproved extra files in `Resources/res`.
- Three byte-identical/RGBA-identical groups, seven redundant file copies totaling 32,094 bytes: six transparent 1x1 `h*_0`/`w*_0` placeholders, `p0_0`/`p2_0`, and `t17`/`t18`. These have separate legacy resource identities; do not delete them solely by hash.
- Same-purpose coexistence is a different issue: the approved package retains the old 60-frame mounted cannon atlas alongside all 19 current portrait-turret images. Older and newer room families also coexist and retain renderer references. Exact-byte deduplication cannot decide which generation is actually required.
- The existing retirement script proposes zero additional files because its predefined rules do not cover these remaining mixed call paths. A passing allowlist/hash check does not prove the absence of semantic overlap or obsolete-but-approved resources.

## Turret completeness

| System | Sources/frames | Level-specific appearance |
| --- | --- | --- |
| Old 10-castle `cannon_upgrades_v3` | All 60 original files exist; six distinct RGBA sources per castle | Six distinct images per old castle |
| Old mounted runtime atlas | All 60 rectangles are in bounds and nonidentical within each castle | Six distinct old frames |
| Current 19-castle portrait renderer | 19 approved `portrait-turret-01..19.png` files | One selected appearance per castle for all six upgrade levels |
| Current gameplay stats | `CastleTurrets::Percent`, six growth points and saved turret levels 0..5 | Numeric progression exists |

`DrawInventoryCannonIcon` in `Classes/Func_Graphics.cpp` explicitly discards `level` and selects `PORTRAIT_TURRET_FIRST_IMG + castle`; it also accepts only the old first ten castles. Current management preview functions in `Func_MergeRoulette.cpp` and the world/preview rendering in `MergeCastleLobbyRebuild.inc` / `PortraitGameUi.inc` select the turret image by castle, without an upgrade-level image selector. Thus current 19-castle six-stage visual progression is **not complete**: the visible routing uses 19 appearances, not 114.

Legacy grid rendering is internally mixed: the rotated cannon path still uses `MountedCannons::Get(detail,grade)` from the old atlas, while its unrotated path calls the level-ignoring current icon function. Old first-ten themes also differ from the current nineteen-stage weapon lineup. Blindly wiring the old 60 frames into current castle indices would change weapon identities and does not fill the nine later castles.

The older `CS_CURRENT_CANNONS_REVIEW` check validates the old atlas rectangle bounds but calls the newer level-ignoring icon renderer. Its label and `PASS ... sixty registered frames` statement do not verify six different on-screen appearances. The audit explicitly records this gap instead of treating old metadata as proof of current visual completeness.

## Evidence

- `audit.json`: exact runtime duplicate groups, approved image families, original-file completeness, atlas frame uniqueness and current per-castle routing.
- `old-ten-castles-six-levels.png`: inspection-only sheet of all 60 old mounted frames, visually inspected.
- `current-nineteen-castles-level-routing.png`: static illustration of the current code's castle-only resource selection across all upgrade levels; this is not a native gameplay capture.
- `catalog-check.log`: existing allowlist/source consistency check, independent of the completeness finding above.

No broad asset deletion or replacement-generation job is performed on the basis of this audit question. Remaining live/legacy references and the current weapon identities must be resolved before retiring their approved resources.

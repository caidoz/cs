# Shared native artwork scale, 2026-12-18

Latest user correction: fixed companion zoom1.215, five-cell tree, boomerang180-degree base orientation and native-rarity rims supersede the corresponding older results below. See qa-card-followup-20261218.md.

User-approved calibration (equipment density correction below): one common authored-cell scale for ALL equipment; one common 1x2 companion reference; one common interior scale per castle based on its lowest room. Future discretionary recalibration requires explicit permission.

Authored constants: Classes/Data/NativeArtworkScaleReference.h. Runtime never recalibrates from catalog, actor identity, pose, population or viewport. Resolution scaling remains the existing logical-pixel transform.

- Gear: the earlier raw 52/448 PNG-pixel scale was incorrect because source exports use different densities. Superseded by the fixed common 0.433333333 scale after authored-cell density normalization, recorded for all 225 designs in NativeArtworkScaleReference.h. No per-window or individual fitting occurs. Restored 24 native armor grid sources replace icon-baked square masters. See qa-irregular-equipment-restoration-20261218.md.
- Board companions: catalog reference 128 x128, identity43; canonical 1x2 card clearance52 x95, common scale0.40625. Rotation retains that scale.
- Battle companions: established MergeCombat::companionZoom(heroZoom), 0.8 of hero zoom. Removed population/available-width multiplier. PVP retains its existing hero-scale policy.
- Interior: frozen native neutral/walk catalog reference704 x316, shared across heroes and companions. Each castle uses its frozen lowest room height and existing floor/rear-row clearance. All rows and identities share that castle scale.

Removed automatic per-member fitting routes: individual board crew bounds and rotation clamps; individual equipment width/height fitting; battle crowd multiplier; individual room actor bounds and row/density shrink; guild room per-row and per-actor fit; preset-seat per-actor fit; companion detail per-actor fit; menu portrait per-actor height normalization. Generic uniform sprite rendering now snaps translation without independently rounding X/Y scale. Explicitly stretched UI tiles retain seam closure.

Recharge presentation remains separate from gameplay: first use immediately ready; bottom-to-top fill, rotated left-to-right, animated intermediate fill and completion glow. No turn labels. Paid-action clocks, duplicate sharing, saves and rewards are unchanged.

Validation is isolated Windows native rendering, not natural F2P progression evidence. The existing natural campaign account must be retained during executable handoff.

Validation results:
- Debug Win32 MSBuild succeeded: output/shared-scale-frozen-build.log.
- Two viewport heights850/1408: all225 equipment +64 companions, upright/rotated, frozen catalog references and19 castle lowest-room clearance checks. 38 native captures: output/item-series/runtime/shared-scale-{850,1408}/.
- Native recharge thirds/direction checks passed at850/1408: output/shared-scale-recharge-final.log.
- Core-input paid-turn fixture passed first ready, duplicate shared wait, forecast/contact save and fixed battle companion scale: output/shared-scale-cooldowns-final.log; output/crew-preset-1797561808601296100/.
- QA executable built from matching Classes sources: cs.f2p-shared-scale-recharge-20261218.exe. Existing natural campaign paused after day56 merge05707 reached actual DONE, then resumed same account/state with new executable. No grants, resets or save edits.

Final follow-up:
- Original aspect / shared legacy-weapon rendering:225 equipment upright/rotated and105 weapon aliases mirrored, both850/1408 passed,58 captures. output/shared-scale-aspect-final.log.
- Updated the old review assertion that required matching each footprint height; it now checks the approved common source-pixel scale. The obsolete assertion failure is retained in previous tool output; no production geometry was changed to satisfy it.
- Final Debug build: output/shared-scale-audit-build.log. Matching QA build: output/shared-scale-verified-f2p-build.log, cs.f2p-shared-scale-recharge-verified-20261218.exe.

Final handoff: day56 loadout05712 reached real DONE, inspected all owned heroes and restored original selected hero. Final verified QA executable resumed the same natural account. Evidence: output/shared-scale-verified-handoff.log.

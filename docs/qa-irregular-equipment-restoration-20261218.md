# Authored equipment restoration ? 2026-12-18

Latest user correction: fixed companion zoom1.215, five-cell tree, boomerang180-degree base orientation and native-rarity rims supersede the corresponding older results below. See qa-card-followup-20261218.md.

The October 25 simplification removed authored equipment masks and collapsed equipment into rectangles. This restoration uses the retained original sword, gun and boomerang data and original body-equipment geometry. See qa-board-shape-history-20261218.md for historical commits.

## Result

- All 225 equipment identities use the shared EquipmentFootprint source. Boots retain the 2x2 L mask; boomerangs retain individual 2x2/2x3/3x3 shapes and holes. Cell occupancy, selection, drag overlap, merges, auto-placement, opening packing and outlines use actual occupied cells.
- Gear rotates through four quarter turns, including asymmetric square masks. Image angle, mask and MR3 v35 persistence agree. Crew retains its existing two orientations and scale.
- Dedicated GRID_ITEM artwork is used. Twenty-four armor masters that had been baked from square icons were restored byte-for-byte from retained native sources. The receipt is content/equipment/restored-grid-artwork-20261218.json; runtime encodings are lossless.
- The previous raw PNG zoom made different-density exports tiny. All equipment now shares the fixed 0.433333333 authored-cell scale after fixed export-density normalization. Rendering keeps uniform axes, native grip pivots and complete silhouettes. Cardinal rotations use a common centre anchor and inverse-rotated source clipping, preserving scroll clipping without stretching.
- Existing paid attacks keep frozen old geometry until completion. At safe idle, authored shapes are restored while retaining every card, tier, RNG, HP, wallet and entitlement; items without room stay in the existing tray. No capacity grants or save resets. Old maximum-footprint preset proof no longer applies.
- A real Core drag exposed an unpaid enemy turn when placing a free tray card. endSpinTurn now requires an already pending paid spin. Existing paid spin/counter behavior remains intact.
- Native asynchronous defense keeps conservative non-overlapping bounding rectangles for the existing server protocol; combat receives authored masks. No server deployment or economic changes.

## Reproducible checks

- tools/merge_roulette/test_irregular_footprints.cmd: every identity, rotations, usable holes, picking/dragging/auto-placement, square rotations, migration and pending action serialization.
- tools/merge_roulette/verify_irregular_combat.py: real Core drag and rotation, interlocked boots, free-arrangement clock, one paid attack, exact native physical damage and boot supply restoration, queued-contact save round trip; 850/1408 heights.
- tools/items/verify_irregular_artwork.py: 225 identities at 0/90/180/270 and projected -90/0, two viewport heights; actual native screenshot raster comparison, no source edits.
- Remaining client regressions and actual earned-account copy proof are recorded below after completion. Prepared fixtures are isolated; they are not natural F2P progression evidence.

Evidence directory: output/irregular-restore-baseline/. Shipping Windows executable: proj.win32/Debug.win32/cs.exe. Isolated F2P QA executable: cs.f2p-irregular-restore-20261218.exe.

The first catalog shadow test failed sample53 because its old 16-per-page layout reduced card rectangles while drawing the restored fixed-scale art. The diagnostic now uses real 64px cells, four cards per page, and the production companion scale. Production sprite scale was not changed to satisfy the test.

The native cooldown suite exposed an additional runtime save edge: implicit rectangular blocks could emit v34 and decode through legacy-geometry freezing into v35, changing a pending-contact round trip. Runtime saves now always emit v35 once the legacy geometry registry is configured. A model regression covers implicit blocks with queued attacks and cooldowns; old standalone legacy wire tests retain their original compatibility behavior.

## Completed validation

- Debug Win32 shipping build and separate fixed-clock F2P QA build succeeded. QA executable hashes match every current client/harness source (final-build-source-proof.json).
- Eight main model suites, three additional combat/catalog suites and the legacy board suite passed; shared button layout/render-source tests passed. Old wire fixtures and 5,000 randomized model operations remain covered.
- All 225 designs passed native raster comparisons across normal, projected and half-turn pairs at 850/1408 heights: 678 captures. Board/held native-aspect checks passed all 225 equipment and 105 held weapon designs at both heights.
- Real Core interlock/rotation/contact/save tests passed again after the runtime save fix at both heights. Forecast and actual native damage were both 59; attack charged one action and existing boots restored supply afterwards.
- Shadow pixel audit passed 578 equipment/crew orientations at 850 plus 16 samples at 1408, using actual cell size; recharge thirds/direction passed both heights. Four native paid cooldown turns passed with exact contact damage and pending save equality.
- All 35 guns in both directions across 864 native motions passed: 58,730 actual part draws and 70 captures; grip anchors and texture bounds checked.
- Runtime-assets check passed all 1,448 approved files, 189.5 MiB, flat res/no extras. All runtime source blobs exist in the Git index; historical reference archives remain external as before.

- Actual Core menu navigation passed all 40 cases at both 640x850 and 640x1408 (80 total); no findings/failures. Shared-scale native review passed both heights, all catalog references and 19 castle lowest-room references (38 captures).

- Shared-button native pixel/input checks passed both heights (fixed widths/heights, colors, disabled grayscale, currency limits and ink centering). Account/header level review and expanded neutral-motion audit passed on the final build.

- Final native combat-turn suite passed both viewport heights, including neutral loops, allied/enemy/end sequencing and actual bosses at waves 5/10/15.
- Earned-account copy proof: output/rail-story/f2p-native-irregular-probe-1797571994341063300. The preserved day56 account migrated at idle, arranged real cards through Core input, performed three formation attacks (no cannon), recorded physical contacts for all three heroes and confirmed wave8 victory plus the real 925-gold/card reward. HP5112/5112 and entry energy197 were preserved. Source account was not replaced or funded. A first growth-policy copy also won through an actual cannon, but did not satisfy the intended formation-contact proof; the final copy explicitly selected ordinary formation attacks instead. Both evidence directories remain intact.

- Original natural campaign resumed without reset on cs.f2p-irregular-restore-20261218.exe. Phase05742-day056-combat completed three real formation attacks, native hero contacts, wave8 victory and reward acknowledgement; the controller recorded completion and continued. This is original-account evidence, separate from the isolated copy proof. Its prior journals and earned inventory remain in place.

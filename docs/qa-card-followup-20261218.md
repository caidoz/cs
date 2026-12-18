# Board presentation follow-up ? 2026-12-18

User corrections supersede the earlier smaller companion reference and seven-cell tree restoration.

- Companions use the immediately previous common native zoom1.215, found in b9c5291d's grid renderer. The common board/reel/menu presentation helper returns that fixed value without fitting to viewport, pose, identity or card size. Sprite overflow is allowed; world formation and castle-room scales remain their separate established policies.
- Whole-tree sword detail20 is3x3 with five occupied cells, OOO/.O./.O. (0x722), leaving four usable holes. SwordSprites and the historical fallback mask agree. The image and source aspect remain intact.
- Every boomerang's base grid artwork and mask turn180 degrees together; user rotations remain four quarter turns. Held native texture aliases apply the same half turn inside the existing attachment canvas, retaining node/native contact coordinates and uniform scale. Sprite reuse explicitly resets vertical flipping for other art.
- Board rims use the native catalog rarity shown on inventory cards (GetItemStar for equipment, MergeTrees::Star for companions), independent of the board merge tier. The badge still shows merge tier. The top rail uses the requested rim tint and an uninterrupted outline follows actual occupied-cell boundaries.

Validation: eight model suites passed, including five-cell tree use of all four holes and all35 boomerang base masks. Native correction fixture passed at850/1408: fixed1.215 board/reel zoom and six independent rarity rim pixel colors. Further native rotation, held, recharge and combat checks are recorded after completion.

Evidence: output/irregular-restore-baseline/correction-*.log; output/item-series/runtime/card-correction-{850,1408}/.

The sword generator emits the five-cell board mask while retaining the unchanged original tree image and its seven-cell alpha/art metadata. Regeneration must not cut the canopy to force it into the occupancy mask.

Completed final validation:
- Debug Win32 and separate cs.f2p-card-correction-20261218 QA builds succeeded; QA input hashes were verified at validation; the final edit only clarifies the rim comment.
- Native225-design 0/90/180/270 image comparisons passed at850/1408 (452 captures). All225 board and105 mirrored held designs passed uniform aspect checks. Boomerang aliases also passed flip-state checks in every cardinal native attachment rotation, without changing native anchors.
- Common scale audit passed both heights and all19 room references. Recharge thirds/direction and actual Core interlock/rotation/queued-contact save/physical damage/payment tests passed both heights.
- Original earned-account COPY output/rail-story/f2p-native-irregular-probe-1797575393784528800 resumed ordinary combat, won wave0 with one real formation attack, retained5555/5555HP and confirmed actual925gold/card receipt. Original account was never replaced or funded.
- Companion preset menu at850 and detail at1408 passed real input/capture reviews. Full original campaign resumed on the new QA executable, preserving day57/account/journals.

# Castle icon direction

Final user approval (2026-12-15): **V29 is the approved master**, `castle-icon-gray-pixel-sd-v29-source.png`. The SD pixel-art castle uses gray masonry, a prominent dark cannon with a golden lion statue above it, gold wheels, a rail and a moon. The large central lion medallion is removed. Apply this source to all active Android/iOS/Windows/macOS and Google/Apple/ONE store icons using `python tools/store/sync_app_icons.py`. Nearest scaling preserves the pixel-art edges. See `reference/icon-sync.json` for output hashes and verification. Earlier directions below are historical and superseded.

Final handoff update (2026-12-13): V24 is now installed in both Android launcher assets and the iOS AppIcon catalog. Final upload exports and provenance are listed in README.md / manifest.json. The prompts below are historical review notes; rejected candidate source images are not required for the final build.

Approved by user: V24 golden lion relief icon. `app-icon-512.png` is its 512x512 RGBA export, mechanically resized from `castle-icon-lion-relief-v24-source.png`. This approves the store icon direction; runtime platform icon replacement has not been performed.

Latest review: `castle-icon-lion-relief-v24-source.png`, built-in image generation edit of V23.

V24 prompt: Remove crimson banner and hanging rod. Replace with approximately 35 percent larger golden crowned lion head relief mounted directly on lavender wall beneath window, without cloth, plaque or frame. Match chunky pixel shading with broad gold/ochre relief planes and restrained lavender contact shadow. Preserve all other castle/cannon/background geometry. Opaque square, no text. Runtime assets remain unchanged.

Latest review: `castle-icon-iron-cannon-v23-source.png`, built-in image generation edit of V22.

V23 prompt: Retain the banner below window and all castle geometry. Replace the cannon's gold/brown coupling-like treatment with a short thick blue-gray iron side-profile barrel, three broad flat cool shades, small flush dark-lavender collar and a gold muzzle band only. Remove oversized brown mount, pivot mark and middle band. Keep coarse pixel grammar and front-end attachment. Opaque square, no text. Runtime assets remain unchanged.

Latest review: `castle-icon-cannon-style-v22-source.png`, built-in image generation edit of V21.

V22 prompt: Correct only the cannon's inconsistent rendering style while retaining size, side orientation and placement. Match the wheels' coarse stepped silhouettes, flat golden-yellow/ochre palette and broad simple highlights. Remove fine black outlines, tiny bevels and metallic facets. Render collar, square pivot mark, reinforcing stripe and muzzle lip as broad flat pixel shapes. Preserve castle/banner/background. Opaque square, no text. Runtime assets remain unchanged.

Latest review: `castle-icon-cannon-detail-v21-source.png`, built-in image generation edit of V20.

V21 prompt: Preserve all castle/banner/background geometry. Enlarge only the front-mounted side-profile cannon moderately (approximately 30 percent diameter, 20 percent exposed length). Retain short thick proportions and edge-on muzzle; add a bronze mounting collar, one large pivot bolt, one reinforcing band and a thicker gold muzzle lip with broad pixel highlights/shadows. No circular forward-facing bore, fine textures or new ornament. Opaque square. Runtime assets remain unchanged.

Latest review: `castle-icon-lion-banner-v20-source.png`, built-in image generation edit of V19.

V20 prompt: Preserve castle geometry, wheels, moon, rail and palette. Show the right-front short gold cannon strictly in side profile with a narrow vertical muzzle lip and no visible circular bore. Add a crimson pointed heraldic banner centered below the amber window, containing a bold original golden crowned lion head emblem. Keep chunky pixel-pictogram shading, no lettering or extra details. Opaque square. Runtime assets remain unchanged.

Latest review: `castle-icon-cannon-shift-v19-source.png`, built-in image generation edit directly from V16, as explicitly selected by the user.

V19 prompt: Preserve the entire V16 castle geometry, viewing angle, battlements, window, wheels, rail, moon and colors. Translate only the existing short cannon horizontally right approximately 300 pixels, keeping size/orientation/height, attaching its collar at the right front edge. Restore old gun location to uninterrupted lavender wall and add a snug shadow only at new attachment. No castle rotation or redesign. Opaque square, no text. Runtime assets remain unchanged.

Latest review: `castle-icon-side-v18-source.png`, built-in image generation edit of V17.

V18 prompt: Convert the existing pixel-pictogram train castle to strict orthographic side view facing right. Preserve lavender/gold palette, crenellations, amber window, navy moonlit background and short thick cannon attached to the right leading end, viewed edge-on. Horizontal chassis/rail and equal circular near-side wheels on one baseline; opposite wheels naturally occluded in exact side view. No perspective diagonals, textures, text or borders. Opaque square. Runtime assets remain unchanged.

Latest review: `castle-icon-nose-cannon-v17-source.png`, built-in image generation edit of V16.

V17 prompt: Remove the gun from the broad side wall and mount the short thick cannon on the locomotive's rightmost leading END wall. Show a clear vertical corner separating the left receding side/window plane from the right front/gun plane. Barrel points forward along the track direction and protrudes beyond the front silhouette, below battlements. Preserve lavender/gold pixel-pictogram palette, moon and simple chassis/rail forms. Opaque square, no text/frame. Runtime assets remain unchanged.

Latest review: `castle-icon-short-cannon-v16-source.png`, built-in image generation edit of V15.

V16 prompt: Preserve pixel-pictogram castle, front-wall gun mounting, palette, moon, wheels and rail. Replace the long tapered cannon tube with a short thick stub barrel and broad gold muzzle close to the wall; exposed neck approximately half the muzzle diameter, total cannon approximately 30 percent of canvas width. Keep castle dominant, no other redesign or added detail. Opaque square, no text/frame. Runtime assets remain unchanged.

Latest review: `castle-icon-front-cannon-v15-source.png`, built-in image generation edit of V14.

V15 prompt: Keep the pixel-pictogram palette, train castle, wheels and moon. Move the huge cannon off the roof onto the front wall at mid-body height above the chassis, with a dark wall embrasure and mounting collar. Keep battlements visibly rising behind and above the projecting barrel. Preserve simple flat pixel shapes, square opaque composition and no text/frame. Runtime assets remain unchanged.

Latest exploratory direction: `castle-icon-pictogram-v14-source.png`, generated with the built-in image tool without in-game artwork references.

V14 prompt: Original near-pictogram app icon combining a huge gold cannon, compact crenellated train castle, stout railway wheels and simple track. Use a few broad connected pixel shapes, limited navy/lavender/gold palette, a small pale moon and strong silhouette legibility at small sizes. Avoid authored cottage/palace details, fine textures, ornaments, lion heads, gems, text, borders and rounded clipping. Opaque square. Runtime assets remain unchanged.

Latest review: `castle-icon-starter-v13-source.png` (built-in image generation).

V13 prompt: Use V5 as the chunky pixel-art style/moonlit background reference and actual `portrait-castle-01.png` / `portrait-turret-01.png` as design references. Replace the palace with the first red-roof timber/stone starter castle, gray roof bracing, green sprout sign, wooden ring-handled door, warm window, lantern, crate and starter wooden spoon-arm catapult. Retain simple shade ramps, bold pixels, a moving four-wheel chassis, navy sky and simple moon. No advanced palace domes, lion cannon or purple gems. Runtime assets remain unchanged.

Latest selected base is again the simple purple/gold V5 pixel icon. Latest angle review: `castle-icon-pixel-angle-v12-source.png`, created with the built-in image tool.

V11/V12 prompts: Preserve V5's coarse pixel clusters, simple purple/gold castle, lion emblem, huge cannon, flat moonlit background and detail level. Change only the camera to a low three-quarter perspective with visible wall sides, barrel length and wheel thickness. Keep a four-wheel chassis with front and rear axle pairs. Follow-up removes an erroneous third near-side wheel, retaining two near-side wheels, the far-front wheel and a partially occluded far-rear arc. No added detailed architecture or scenery. Runtime assets remain unchanged.

Latest review: `castle-icon-four-wheels-v10-source.png`, built-in image generation edit of V9 correcting the user's four-wheel requirement.

V10 prompt: Retain the original orange-roof castle, oversized cannon and moonlit palette. Rebuild the undercarriage with four visibly countable wheels: front/rear transverse axles, a near and far wheel on each axle, each longitudinal wheel pair on its respective rail. Expose the far-side wheels below the raised chassis rather than hiding them. Keep coherent perspective, two rails, ties and pixel-art materials. No extra wheels or four-wheel single-side row. Runtime icons remain unchanged.

Latest review: `castle-icon-rail-v9-source.png`, built-in image generation edit of V8.

V9 prompt: Preserve castle, cannon, moonlit palette and wheel perspective. Add exactly two running steel rails and simple wooden cross ties beneath the vehicle. Align both visible near-side wheel contact points with the same near rail and match the chassis vanishing direction; keep the far rail behind the near-side wheels. Use restrained blue-silver rail highlights and minimal ground texture, preserving the square app-icon composition. Runtime icons remain unchanged.

Latest review: `castle-icon-wheel-fix-v8-source.png`, built-in image generation targeted edit of V7.

V8 prompt: Preserve the upper original castle, roof, cannon and moonlit background. Correct the undercarriage perspective with a larger nearer front wheel at lower right and smaller receding rear wheel at left, both mounted on the same longitudinal side, aligned parallel wheel planes and coherent chassis rail/ground perspective. Hide opposite-side wheels. Preserve the original palette and pixel-art treatment. Runtime icons remain unchanged.

Latest user-selected direction: original compact orange-roof castle, superseding the maximum-palace direction. Latest review: `castle-icon-original-polish-v7-source.png`, generated using the built-in image tool from the original castle candidate.

V7 prompt: Carefully polish the original compact orange-roof moving castle. Preserve its exact low three-quarter camera, timber/stone architecture, red banner, huge simple golden cannon and two large wheels. Refine stepped pixel contours, material shading and coherent wheel bearings/rigid chassis without coarse simplification. Replace turquoise daylight/burst with subdued midnight-indigo sky, a small pale moon and a quiet distant castle silhouette. Preserve bright warm windows and cannon with cool moonlit edges. No purple palace redesign, text, borders or rounded clipping. Runtime icons remain unchanged.

Latest review candidate: `castle-icon-perspective-v6-source.png` (built-in image generation edit directly from V4, superseding V5).

V6 prompt: Lock V4's low three-quarter camera, receding diagonal chassis, nearest large right wheel and smaller left wheels, visible wheel thickness and projecting foreshortened cannon. Restore the maximum castle's layered architecture and lion cannon detail. Apply moderate detail reduction only: remove micro-bricks, fine roof marks and excessive rivets while retaining substantial forms. Use medium-detail crisp pixel clusters, stepped contours and broad material shade planes. Simplify only the background to navy, a pixel moon, a distant ridge and snowy railway. No frontal flattening, symmetrical wheel arrangement or coarse toy-like simplification. Opaque square, no text or rounded corners. Review only; runtime icons remain unchanged.

Latest review candidate: `castle-icon-pixel-v5-source.png` (built-in image generation edit of V4).

V5 prompt: Simplify the maximum purple/gold moving castle into a chunky pixel-art app icon with a 128px sprite-like level of detail. Preserve low three-quarter composition, oversized gold lion cannon and two massive coherent chassis wheels. Use deliberate square clusters, stepped outlines, limited shade ramps and a compact palette. Reduce architecture to one central dome and two subordinate towers, a handful of warm windows, one lion emblem and one purple cannon inset. Remove fine masonry, houses, furnishings, smoke and rivets. Simplify the moonlit background to midnight navy, one pale pixel moon, one distant indigo ridge and a snowy ground strip, without trees, particles or detailed mountains. Opaque square, no text or rounded clipping. Review only; runtime icons remain unchanged.

Latest review candidate: `castle-icon-moon-v4-source.png` (built-in image generation edit).

V4 prompt: Retain the maximum castle design from V3. Adopt the original cottage candidate's low three-quarter worm's-eye perspective, dramatically oversized projecting lion cannon and massive wheels below a coherent rigid chassis. Replace turquoise daylight/starburst with a subdued midnight-indigo moonlit winter sky, soft silver moon, snowy mountains and railway, sparse drifting snow, warm amber windows and cool moon rim light. Use crisp chunky pixel clusters and stepped outlines. Opaque square, no text, border, rounded corners or human portrait. This remains a review candidate, without runtime icon replacement.

Review candidate: `castle-icon-max-v3-source.png`.

Created with the built-in image generation tool. This is a marketing review candidate; runtime icons have not been replaced.

References: the preceding teal-and-gold castle icon candidate and `../pixel-launch-v1/inputs/lion-castle-assembly.png` (the game's maximum castle assembly).

Prompt: Preserve the preceding icon's low three-quarter view and teal/gold contrast. Replace its cottage with the maximum-level lavender-stone castle, purple/gold domes, glowing windows and golden lion cannon from the actual castle reference. Strengthen crisp pixel clusters, stepped outlines and limited shade ramps. Place four evenly spaced wheels below one rigid chassis, with coherent axle height, perspective and ground contact. Keep an opaque square composition without text or rounded corners.

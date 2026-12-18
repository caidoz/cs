# Siege formation, death and escalation (2026-12-17)

Both physical sides share one living-hero calculation for targeting, rendering, equipment/hero-call attacks and mirrored formation seats. The existing total hero HP budget is preserved and divided into front-to-back segments for the participating hero mask. Fallen heroes cannot return through ordinary healing. Existing total castle HP and economic settlement are unchanged.

Each front death compacts the living hero seats and advances companions. Once every hero falls, the native target is the visible castle, including the mirrored friendly castle on opponent turns. Cannon fire and living companion attacks continue; fallen captain armor cannot refresh guards.

Five complete rounds share one multiplier: rounds 1..5 x1, 6..10 x2, 11..15 x3, continuing linearly. Both sides' attacks, hero calls and cannon quotes use the multiplier. A persistent round/damage badge and boundary pulse expose the escalation. No extra paid actions or fees. Siege context is reconstructed at battle entry; interrupted remote battles still restart the frozen defense from its beginning.

Validation:
- Pure formation/model regression passed: segment boundaries, sparse hero masks, dead casters, compact seats, 5/10-round boundaries, physical attack totals, castle artillery after all heroes die.
- Existing merge roulette regression passed, including 5,000 random operations and save roundtrips.
- Actual native isolated fixtures passed at 640x850 and 640x1408: both-side actor visibility, replacement front seats, symmetric multipliers, actual castle target and physical cannon castle HP reduction. Six captures per viewport; final rerun additionally proves native melee contacts reduce castle HP using the actual castle hull collider. Fixtures grant hero fragments only in explicitly isolated debug-siege-account directories and are not natural F2P evidence.
- Evidence: output/item-series/runtime/siege-formation/850/1797499212551067600 and output/item-series/runtime/siege-formation/1408/1797499270703122800.

The natural campaign remains output/rail-story/f2p-native-full-20261215, stopped at day 42 for executable replacement. Intentional interrupted phases are harness interruptions, not losses or required grind time.

Debug cs.exe and cs.f2p-formation-castle-20261217.exe rebuilt successfully. Final native fixture log: output/siege-formation-castle-native.log.

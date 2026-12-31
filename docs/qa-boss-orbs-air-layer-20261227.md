# Boss orb contacts, foreground callouts and airborne Debrion — 2026-12-27

User corrections: boss orb attacks should produce multiple real hits; turn callouts belong above combat numbers/effects. Debrion is airborne, should move across the arena without tile-driven limb planting, and should render behind the castle.

Changes:
- Native enemy projectile contact planning no longer clamps a whole volley to the boss-pattern table's nominal hit count (Death summons was 1). Preserve each actual projectile contact and its original time. Existing journal has a 120-entry bound; overlarge barrages use the existing evenly distributed contact selection across the full real interval, preserving total budget and avoiding rejected settlements. No contact is invented on a miss.
- Turn callout and skill-title rendering occur after combat numbers, HIT, particles and siege profiles; modal confirmations/guides retain their overlay priority. Existing timing and visibility gates are unchanged.
- Original DebrionArmMove neutral state contained a TileCrash-based transition to wall planting even during borrowed arena replay. Disable that transition only for native arena replay. Legacy room behavior remains.
- Arena Debrion transit now moves the root and all four arm origins together through approach/return air waypoints; native body/arm attack controllers and projectile functions remain. Neutral motion still advances during flight. This explicitly supersedes the earlier requested four-leg ground gait for this boss.
- Debrion body/arms draw before the castle shell/cannon. Projectiles, heroes, actual contact geometry, damage numbers and turn overlays retain their own foreground paths. No second body renderer or baked boss image added.

Evidence retained:
- v37 Death native pattern audit: six cases pass; summons now 4 contacts at frames 72/74 instead of one. Power 100 produces 19+18+18+18 = 73, power 300 produces 56+56+55+55 = 222, exactly matching each attack quote.
- v38 visible airborne review and screenshot: output/boss-parts-20261227/realtime-v38. Correct rear-castle composition inspected. Its regression exposed four failed cases because 194/245 real contacts exceeded the existing 120-entry journal; preserved and stopped. Do not report this intermediate build as passing.
- v39 adds sampled DEBRION_FLIGHT telemetry of root/arm attachment and advancing idle poses. v40 additionally enforces the existing journal bound across the full contact interval.

All reviews use isolated accounts; no natural F2P reset, funding, forced win or clock manipulation.

v40 verification:
- Verified native SHA256 16c5d7be920eb7a8d1e9af7183d961c8f504aff2ceaa946dd26a560da688e962.
- Full selected boss attack regression: 68/68 pass; Death alternate wave seed: 6/6 pass. Evidence under output/boss-parts-20261227/native-patterns-v40 and death-wave4-v40.
- All 36 sampled Debrion flight records have attached=1. Each pattern moves in X and Y, remains attached through attack, and returns to recorded home coordinates by frame335. Existing boss half-speed transforms these frames and contacts together.
- Actual 1x visible review: output/boss-parts-20261227/realtime-v40. First two completed turns have no simultaneous hero/boss action or pace violations. Screenshots inspected; rear castle composition works. Hero attack zoom still brings foot artwork too close to overhanging HUD icons.
- v41 increases the common focus/boss downward-pan guard from barTop+12 to barTop+32 logical px to include those painted extents. No actor size or combat geometry change.

Final v41:
- Verified build SHA256 68dc3d3dcca52fc1a5c4b190df4bdeb8e9d99d60b94db264c6641020df407b71.
- Final native Debrion pattern regression 6/6 passes: output/boss-parts-20261227/debrion-v41/results.json.
- Visible 1x 640x1408 playback: output/boss-parts-20261227/realtime-v41, launch PID 27828. Previous intermediate review STOP files remain preserved; natural F2P account untouched. The full 19-boss run is not claimed complete.

Latest status follow-up: realtime-v41 completed bosses 14..19 (zero-based 13..18), 162 turns, no recorded action overlap/order issues, 114.6 wall minutes. The analyzer's all_bosses_finished flag means all bosses from that run's begin index, not all 19. It must not be used as proof of bosses 1..13. Full latest-build visible review restarted from boss 1 under output/boss-parts-20261227/realtime-all-v41; this is an isolated diagnostic fixture, not a natural F2P reset. Visual correctness and campaign balance are not established by event-order checks alone.

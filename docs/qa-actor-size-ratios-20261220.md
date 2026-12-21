# Native actor size ratios — 2026-12-20

The user corrected equal-height normalization: decide a shared scale once, then preserve the source artwork's relative sizes. Do not resize the dog or individual humans separately.

- Outdoor companions formerly used `requestedHeight / individualStandHeight`, making every identity 63px tall. They now share `requestedHeight / 128`, using the existing frozen neutral companion catalog reference. Larger and smaller native bodies retain their relative sizes.
- Outdoor heroes retain the captain's existing 88px baseline, applying its one neutral reference to all three heroes. Animation frames do not change that reference.
- Boarding computes its existing indoor-scale floor using these same shared denominators; no individual denominator cancels out a companion's natural size.
- Indoor residents already use one source-pixel scale per castle. Its 316px neutral/walk catalog reference and lowest-room calibration remain unchanged; they are not replaced with per-person height fitting. This change does not claim to resolve the separate report that indoor people look too small.
- Equipment, board cards, battle actor scales, ownership, saves and paid clocks are unchanged.

Native reviews: `verify_outdoor_actor_scale.py --exe cs_actor_ratio_review.exe` checks three heroes and 64 companions at two viewport heights and three pose families. Each capture displays a human companion and dog at identical source-pixel zoom. `verify_boarding_scale.py --exe cs_actor_ratio_review.exe` checks the shared-reference room floor across all 19 castles.

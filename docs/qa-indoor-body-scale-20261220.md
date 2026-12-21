# Indoor body scale — 2026-12-20

User authorized fixing the small indoor actors while preserving one source-pixel scale per castle and native relative sizes.

Root cause: the indoor reference audit included captain sword image faces 108/109. One neutral/walk tween contains source image 108 at y=-308 with a 290px source face. That yielded an apparent 316px actor height and 704px width even though the captain body is about 82px high. This weapon source is transformed separately by the held-equipment renderer; it is not a body size reference.

The body audit now excludes these two captain weapon faces. The frozen indoor reference is 128x128, matching the largest live neutral/walk body in the companion/hero catalog. Each castle still uses its own lowest authored room, the existing 80% clearance and fixed floor allowance. Thus the shared indoor source-pixel zoom increases by 316/128 (2.46875), equally for all identities and poses. No per-person normalization, population fitting, outdoor resize or artwork edits are introduced.

Boarding retains its existing floor against this shared indoor zoom. Guild room illustrations that already use the common indoor reference also receive the corrected body calibration. Equipment, accounts, saves, costs and paid timers are unchanged.

Validation commands:

```
python tools/castles/verify_facility_completion.py --exe cs_indoor_body_review.exe --castle 0 --part 0 --body-scale
python tools/merge_roulette/verify_boarding_scale.py --exe cs_indoor_body_review.exe
```

The facility fixture owns four companions only in an isolated QA account, ensuring residents are actually visible in the first room upgrade. It audits live catalog dimensions, captures entrance/focus/return at both viewport heights and verifies completion does not spend or replay.


Follow-up: the user clarified that castle boarding also looked too small. The whole boarding party now uses one common source-pixel zoom: 1.25 times the maximum of the captain outdoor baseline, crew outdoor baseline and this castle room zoom. Companion size is no longer limited by its smaller outdoor baseline while heroes use a larger one. Native body ratios remain unchanged, the multiplier is constant through run/jump/doorway phases, and idle exterior rendering is unaffected. The boarding review checks identical enlarged pixel zoom for every hero and companion at 1,001 path samples per phase across 19 castles.

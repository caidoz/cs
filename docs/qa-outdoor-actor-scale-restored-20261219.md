# Outdoor actor scale restoration - 2026-12-19

The shared indoor catalog height (316 source pixels) had also become the denominator for outdoor heroes and companions. It made the exterior captain far smaller than its established presentation. Exterior and room references are separate.

Outdoor heroes now retain the existing 88px presentation based on each hero's fixed neutral reference. Exterior companions retain their existing 63px presentation based on their own fixed standing reference. Animated frames do not recalculate either reference. Room residents continue to use the existing common per-castle room zoom. The boarding helper receives the relevant exterior reference explicitly and compares actual zoom against the room zoom only while boarding; it never changes idle outdoor scale.

Native validation commands:

```
python tools/merge_roulette/verify_outdoor_actor_scale.py --exe cs.local-nickname.exe
python tools/merge_roulette/verify_boarding_scale.py --exe cs.local-nickname.exe
```

The outdoor review exercises actual draw paths for three heroes and 64 companions across pose choices at 640x850 and 640x1408. Three hero comparison captures per viewport are isolated fixtures; the additional heroes are not account grants. Boarding checks all 19 castles, all three hero references and 64 companion references against the room floor over 1,001 path samples per phase. No ownership, receipts, battle clocks or saves are edited for this restoration. The existing manual account is reopened without resetting it.

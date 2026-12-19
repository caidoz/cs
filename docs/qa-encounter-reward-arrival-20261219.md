# Encounter reward acknowledgement and enemy arrival - 2026-12-19

The committed reward receipt now holds wave presentation even if the popup is temporarily absent. The popup is restored from the same receipt without granting anything again. Next-wave health stays empty until acknowledgement and fills with the existing arrival progress. The same progress drives the portrait gauge, responsive health panel and individual overhead bars. New group escorts cannot be drawn during the defeated leader phase. The floating regional strategy hint has been removed.

Actual HP, rewards, saved wave IDs, paid actions, actor geometry and equipment artwork are unchanged. Region-end acknowledgement still returns to the lobby; the transition fixture samples ordinary, boss and later encounters within a region.

Validation command:

```
python tools/merge_roulette/verify_wave_transition.py --exe cs.reward-sequence.exe --label reward-sequence-verified-20261219
```

The isolated native renderer checks three kills at 640x850 and 640x1408. Each reward waits ninety ready frames before acknowledgement; next-wave health must remain zero and transition age must remain at the defeat boundary. Arrival health follows arrival progress. Existing movement, input locks, board preservation and layer ordering remain checked. Each ratio records 17 real captures under output/item-series/runtime/reward-sequence-verified-20261219-*.

The test does not establish a complete natural campaign playthrough or device certification. The existing manual account and ongoing F2P campaign are retained.

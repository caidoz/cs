# Boarding actor scale - 2026-12-19

User correction: characters boarding the castle must not become smaller than the actors in that castle's rooms.

Removed the additional eight-percent size reduction during the doorway phase. Boarding heroes, support heroes and companions use the larger of their established outdoor size and the existing room reference height for that castle. This uses NativeArtworkScale::room with the same castle artwork density as room residents; it does not recalibrate room, equipment or combat scales. Door masking, opacity, paths, contact points, sequence timing, entry costs and saves retain their existing behavior.

Native regression command:

```
python tools/merge_roulette/verify_boarding_scale.py --exe cs.local-nickname.exe
```

The isolated renderer traverses nineteen castles and three boarding phases at both 640x850 and 640x1408. Each phase checks 1,001 samples of the boarding path for the hero and crew reference sizes. Nine actual captures per viewport show castles 1, 10 and 19 during approach, jump and doorway entry. Evidence is under output/item-series/runtime/boarding-room-scale-20261219-*.

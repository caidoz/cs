# Construction hammer swing (2026-12-18)

The previous work hammer only translated vertically by 18px and never rotated. It now rotates around the painted handle end: gradual windup, fast downswing, short impact recoil and recovery, repeating every 0.85 seconds. At the impact angle the painted hammer head reaches the selected facility contact point. Dust and the iron impact sound use the same impact phase; multiple world/menu draws share one sound per cycle. The saw keeps its existing movement.

Shared native tools apply to lobby construction and menu thumbnails, including camera transforms. The transparent source atlas is unchanged. Pooled sprites avoid editing an already queued draw command. Tutorial work bounds include the complete swing. The actual construction timer still suppresses all tools after completion; no construction receipt, cost, inventory, save or completion logic changes.

Isolated CS_HAMMER_SWING_REVIEW captures the actual native hammer renderer over castle art at windup, impact and recoil in 640x850 and 640x1408. Fixture clock and temporary construction state are restored after every draw. Logs: output/hammer-swing-build.log, output/hammer-swing-f2p-build.log, output/hammer-swing-native.log.

Both builds and both native viewport captures passed. Inspected windup and impact frames: fixed handle pivot, changing head orientation/position, head touches castle roof and dust appears there. Existing campaign checkpoint retained before replacement.

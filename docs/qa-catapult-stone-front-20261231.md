# Starter catapult loaded stone foreground

Draw the starter catapult's fixed carriage, moving arm/cup, then loaded stone. Retain the original atlas, cup transform, mirrored pivot, scale, release/reload opacity, projectile origin and damage. Runtime scope: `Classes/MergeCastleLobbyRebuild.inc` only.

Construction timing was inspected without changing prices or paid receipts: the first construction across the entire untouched starter castle is 3 seconds; subsequent level-1 turret upgrade is 45 seconds, and the level-2 kitchen's next upgrade is 60 seconds. The supplied screenshot shows the turret already building with 23 seconds remaining and the kitchen's separate next-upgrade quote at one minute.

Validation in `output/catapult-stone-front-20261231`:

- Debug and Release builds passed; protected artwork validation passed.
- Isolated native Debug 640x1408 and Release 640x850 catapult reviews passed: loaded idle, windup, release, flight, reload, mirrored muzzle origin and actual damage.
- Viewed the native idle and lobby captures: the loaded stone appears in front of the cup/arm.
- Existing construction/loot C++ tests passed, including first-job-only 3 seconds, subsequent durations, persistence and duplicate guards.
- Legacy full-lobby review retained three failures concerning prior terrace/composition/control assumptions. These are outside this draw-order change; its capture remains available. No claim of a passing complete lobby review.
- Existing accounts, continuous-play STOP files and saved construction deadlines were preserved. Only isolated fixtures ran.

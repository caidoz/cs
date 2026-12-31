# Slow resting-party patrol / 2026-12-28

User reported rapid back-and-forth movement behind lobby tutorial panels. campOutsidePositionAt previously reused combat-derived speed over a small patrol radius. Native fixture measured515.122 logicalpx/s. Tempo-only35% still measured180.297px/s; retain that tuning evidence under tempo-only-native-1408.

Final outdoor resting-party movement uses35% travel/pose tempo and caps displacement at32 logicalpx/s. Hero position uses fractional travel ticks, and companion native stride distances interpolate between ticks, preserving smooth slow movement. Hero walk poses slow only during ordinary resting lobby; native running/boarding, combat, interiors, source art, scales, tutorial and accounts remain intact.

Actual640?1408 native lobby playback runs14 seconds on a fresh disposable QA account, samples positions continuously and checks continuity/speed, initial camp gathering, flame cadence and sparse embers. Repro: output/lobby-slow-patrol-20261228/run_native.py. Three actual captures and measured speed are in native-1408/checks.log and results.json. The previous guest-only installer is stopped; final build includes guest text-only offset and all prior icon/frame changes.

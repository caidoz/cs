# Independent lobby clouds and smaller outdoor companions

User request: distant clouds must be a separate slowly scrolling layer. Check the hero/companion hierarchy and prefer smaller outdoor companions; castle-interior residents must remain separate.

Runtime scope is `Classes/RailDayRuntime.inc`, `Classes/Func_Graphics.h`, `Classes/PortraitSkin.inc`, `Classes/LobbyCloudMotion.h`, and `Classes/OutdoorCompanionScale.h`. `Classes/PortraitGameReview.inc` updates only the isolated calibration review. The two outdoor guard/verifier scripts, cloud model/native verification tools, and `AGENTS.md` record the explicitly superseding calibration.

The unchanged `portrait-night.png` contains the skyline/terrain/stars, not the procedural clouds. The before executable already showed cloud drift: actual ordinary-lobby capture measured 3.912 logical px/s. This task does not claim to introduce all movement. It gives clouds a named draw pass between the sky and skyline, and their own double-precision presentation clock rather than sharing the window-light phase's hourly reset. Existing cloud shapes, heights, initial positions, night palette, and 4/4.75/5.5 logical px/s speeds are retained. Moon, skyline, castle and gameplay clocks do not scroll with the cloud pass.

The hero retains its existing target of 88 logical pixels against the captain's 82-source-pixel neutral reference (1.07317 source-pixel zoom), shared across the three heroes. Outdoor companions previously used 1.05. They now use 0.9: 14.2857% smaller, retaining native identity/pose ratios. A 60px child paints at 54px; a 50px dog at 45px. This is an explicit user-authorized replacement for the older 63px/52.5px outdoor calibration, not a return to the rejected 63/128 catalog denominator. Individual identities are never normalized or fitted to a window/population.

`PortraitLobbyCamp.inc` and `NativeArtworkScale.inc` remain byte-identical to their pre-edit snapshots. The change is consumed by the existing exterior resting-lane adapter only. Indoor room zoom, interior residents, shared catalog references, boarding's independent 1.25 scale/floor, card zoom, combat actors, assets, saves and paid clocks are unchanged.

Evidence: `output/lobby-cloud-crew-20261223`. `scope-before.json` predates all edits and is not refreshed. `tested-build.json` freezes the tested Windows executable and source/resource SHA256 values. Exact-scope checks pass with the six explicitly named Classes allowances, including the QA file. Both source/resource hashes and the tested executable remain unchanged through verification. The user's live game process is left running; the named executable is provided for a deliberate relaunch rather than terminating a live account session.

Validation:

- The ordinary native lobby path captures 40 frames over approximately 10 seconds, independently measuring first-cloud pixel displacement: 4.022 logical px/s at 640x850, 3.577 at 640x1408. These are image measurements, not values copied from the motion helper. MP4 recordings are included. The measured tall-view centroid is approximate; no claim of exact per-pixel 4.000 output is made.
- Native actor review passes all 64 companions and three heroes across idle/walk/run phases at both heights. Independent 54px/45px assertions, shared source zoom, hero zoom, card zoom and indoor-reference assertions pass.
- All 19 castles across three boarding phases at both heights pass 114 unchanged boarding/room-floor checks.
- The C++ model test passes cloud wrapping across the former hourly-reset boundary and long elapsed times, plus independent physical-size checks. Guard mutation checks reject both the old half-size catalog denominator and the superseded 63px calibration.

The continuous F2P campaign remains stopped. No account reset, Android packaging, or source-image modification is performed.

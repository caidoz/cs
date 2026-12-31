# Equipment menu performance — 2026-12-29

The equipment list, detail sheet and actual menu actions were measured separately from steady lobby/combat fixtures. A configured 60 Hz target does not establish achieved 60 FPS.

Changes retained:

- Cache the process-launch-only texture audit path and ranged-axis review flag. Sampling found repeated CRT `getenv` scans in the per-sprite path. Enabled texture audits still emit BEGIN/NAME/EDGE records.
- On Windows AMD OpenGL, use the engine's existing ordinary VBO submission path instead of its VAO orphan/map-buffer path. Selection occurs once before the native frame loop; `CS_NATIVE_USE_VAO` retains the original path for comparison, and `CS_NATIVE_NO_VAO` explicitly chooses VBO. Vertex data, order, shaders, artwork and physics remain unchanged. This uses the same SDK capability access pattern as the existing native frame clock; no renderer DLL was replaced.
- Reuse the screen render target when a menu opens without changing its actual width/height. Real logical-width/height changes still recreate the target; input cancellation, layout revision and touch-bound resets remain in place. Avoid repeating an unchanged design-resolution call.

The on-demand card-background cache was replaced, following the user correction, with startup-only preparation during LogoDraw loading step 40. Thirty-six fixed list/preview frame variants are prepared before title/lobby interaction. Equipment rendering only looks up those variants; unknown sizes/ranks use the original painter without allocating a new combined surface. Dynamic gear artwork, values, stars, selected state and hero animation remain live. Card pixels are compared with the cache-disabled route. The blend-equation experiment was removed after it showed no measured benefit. Existing static lobby-icon caching is retained.

Measurement tooling now supports isolated archived-account equipment tours, optional native idle dwell in list/detail views, per-window telemetry history, and opt-in intrusive main-thread stack sampling. Dwell is diagnostic-only and defaults to zero; it does not change the continuous account controller's pace, native delta, calendar or rewards. Sampling/logging runs are not achieved-FPS evidence.

Initial actual interactive tour: 44.856 FPS. Audit-option caching measured approximately 46-47 FPS. The VBO comparison measured 55.315 FPS including first-use/menu transitions, with a 295.698 ms maximum interval. Later combined experiments remained around 53-55 FPS and must not be called universally locked 60 FPS. Final-build measurements and native functional validation are recorded below.

The canonical account remains `output/rail-story/f2p-native-reset-hero-base-skill-20261229-122057`; investigation uses copied accounts. The owned equipment investigation STOP, original state and all failed performance evidence are preserved. No reset, injected resources, paid action rewriting or shortened clocks are authorized or used.


## Startup build v70 measurements

`qa-build-v70/build.json` is the frozen reviewed QA build; normal executable is `proj.win32/Release.win32/cs.equipment60-startup-20261229.exe`. Both use the same render changes and existing Release-ABI renderer DLL.

The startup trace confirms `equipment startup_entries=36 list=94x130 preview=72,48`, emitted during loading step 40. No equipment cache miss allocates a combined surface during menu interaction.

At 640x1408, the unextended interactive tour measured 55.385 FPS, including menu entry/actions (maximum interval 264.658 ms). A separate native dwell run retained every 300-frame window: entry 56.639 FPS; settled list 60.003 FPS; detail windows 59.995 and 59.909 FPS; later actions/list 60.022 FPS. Each window recorded exactly 300 render frames and 300 clock updates at a fixed 1/60 delta. Evidence: `output/rail-story/f2p-native-60fps-inspect-startup-{cold,steady}-v70-20261229`.

This establishes approximately 60 FPS in settled equipment screens, not a claim that first entry/actions have no hitches. The cold interactive total remains below the requested target, and its failed >=58 FPS result is preserved. Dwell is explicitly separated from cold interactive work rather than replacing that result.


## Final startup-only cache build v72

The startup preparation also includes 35 fixed lobby/mailbox icon surfaces, for 71 total surfaces (36 equipment + 35 lobby). Both equipment frames and static icons reject cache creation outside the startup prewarm scope; misses keep the original painter. Ownership-dependent hero offer art stays live. Partially clipped equipment cards keep the original native path to retain exact source-atlas boundary sampling; v70 found a one-row, 34-pixel difference in the last partly visible row, which prompted this final guard.

The final cold interactive tour measured 54.257 FPS, p95 19.114 ms and maximum 373.836 ms. This failed the unchanged >=58 FPS requirement and is retained under `output/rail-story/f2p-native-60fps-inspect-final-cold-v72-20261229`. Startup-only caching does not remove every first-entry/action hitch; it must not be reported as universally locked 60 FPS.

Existing older equipment fixture input checks stop at `FAIL touch area missing`; actual copied-account Core input tours complete. The generic adaptive fixture also has menu-input failures in both the earlier normal executable and the changed executable. The changed executable passes held-pointer cancellation on narrow resize, tablet-portrait restoration and wide-lobby restoration. Evidence remains under `output/adaptive-native/1280x900-1798546579493328600` and the earlier-build comparison `1280x900-1798546616416558300`. These old fixture failures are not silently removed or relabeled as passes.


Final settled-menu validation passes: 60.010 FPS at 640x1408 and 60.025 FPS at 640x850, each 300 renders / 300 native updates. Full window histories remain in `output/rail-story/f2p-native-60fps-inspect-final-steady{-850}-v72-20261229/frame-windows.json`; the earlier cold tour failure remains separate.

Final native captures complete the real owned-equipment tour, including details, equip, unequip, re-equip, cancellation of an unaffordable merge and returning to inventory. Selected card regions across list, detail, unequip and merge-quote captures match the original cache-disabled painter exactly: 0 differing pixels in 376,800 list pixels and 123,600 pixels in each of the other three regions. See `output/equipment60-startup-final-pixel-check-20261229.json` and `output/rail-story/f2p-native-60fps-inspect-final-capture-v72-20261229`.

The final normal combat fixtures (0 / 512 prepared captions) both measured 16.667 ms average across 240 samples; maxima were 19.834 / 17.356 ms. Evidence: `output/merge-performance/equipment60-final-combat-20261229-{0,512}`.

All final source, QA-source, executable and renderer-DLL hashes passed. The installed normal executable is `proj.win32/Release.win32/cs.exe`, copied from `cs.equipment60-startup-final2-20261229.exe`; the previous executable and native pointer are archived. `output/native60-current.json` identifies both normal and reviewed QA builds. The canonical account/state/owned STOP/supervisor were archived under `equipment60-startup-maintenance-v72` before same-account resume with reviewed v72, original real-time wall start, native 640x1408, adventure only and verified-only policy. No reset or resource/timer overrides were used.

Resume verification: supervisor attempt 15 is running with `resume=true`, v72 and the original wall start `1798514572.3103728`. Actual canonical phase `00437-day001-merge` completed without errors or currency changes, recording 300 renders / 300 updates and 55.904 FPS across its short interactive tour. This confirms the remaining cold/action limitation also exists in the resumed account; it is not hidden by the settled-screen results.

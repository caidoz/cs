# Native rendering and QA update at 60 Hz — 2026-12-29

The user's explicit correction supersedes the older QA loop: both visible rendering and QA target 60 FPS, with one native 1/60 update per rendered frame. A target setting is not evidence that a screen actually reaches 60 FPS.

## Timing and account preservation

- `AppDelegate.cpp` explicitly sets 1/60. `qa_native_clock.h` uses the same interval and fixed delta, advances the active counter by one, and no longer selects either 30 or accelerated 600 FPS.
- Calendar time in real-time QA still derives from the original shared `wall_start_unix` and epoch. Rendering changes do not shorten energy, calendar, construction or paid receipts.
- The same campaign remains `output/rail-story/f2p-native-reset-hero-base-skill-20261229-122057`. Maintenance stops wait for native phase completion. Original account/state/owned STOP snapshots and old binaries are retained; no account reset, funding, ads, purchases or forced victories were introduced.
- The actual `EVENT_AFTER_DRAW` loop records 300-frame windows in each phase's `frame-profile.json`, including actual FPS, mean/p95/max interval, target, fixed delta and active clock-update count. Short phases can finish before a full window exists.
- Continuous QA rejects old manifests without the 60 FPS / one-update policy. The renderer DLL is hashed as a frozen runtime dependency and checked on resume. Historical phase evidence is retained.

## Rendering work

The earlier renderer fixes alone achieved approximately 52–54 FPS in the measured combat fixture. Removing the QA cap alone was insufficient: intermediate live-account menu/lobby inspections still produced 20–33 FPS. Those failures remain recorded.

The Debug build retains its Debug ABI, assertions and symbols while optimizing native render adapters and selected engine traversal, sprite, label, texture, math and render-submission translation units. Physics/account source behavior and precise floating-point semantics are preserved. Selected engine units compile without the incompatible unoptimized precompiled header.

Rounded button/bar geometry previously submitted one sprite for each scanline. `UiSolidBatch` scopes batch only contiguous solid geometry, ending before captions, artwork or camera changes. Existing clipping, hit zoom, per-rectangle color/alpha and painter order are retained; glyph edges and artwork are unchanged. In an intermediate account inspection, the native sprite count fell from roughly 2,442 to 1,566. Native part timings distinguish world, lobby UI, header, offers and overlays.

## Verification

- `qa_native_clock_60_tests.cpp` executes the real clock helper with a minimal Director: 60 updates advance one second; 600 advance ten seconds; odd saved remainder, bootstrap exclusion, pause/freeze and real-time calendar calculation pass. The 300 rendered-frame / 300 clock-update telemetry also passes.
- The first optimized engine combat fixture measured 16.706 / 16.840 ms average (59.86 / 59.38 FPS), for 0 / 512 prepared captions. This is a combat fixture, not a claim about every menu or worst-case stutter.
- Native stat and turn presentations passed at 640×1408 and 640×850 with fourteen actual captures and unchanged combat model/ownership checks before the final UI batching addition. Final-build validation will be recorded below.
- Earlier irregular equipment tests failed at the same pre-existing interlock check before and after the rendering changes; their original failure evidence remains retained.

Failed/intermediate inspections under `output/rail-story/f2p-native-60fps-inspect-*` are diagnostic copies, never reset natural accounts. The canonical account was not replaced with a diagnostic copy. Existing overdue completion presentations settle through native input on those copies before steady-state measurements.

## Final reviewed build and measurements

Final normal executable: `proj.win32/Release.win32/cs.exe`; executable and frozen QA manifest pointers are recorded in `output/native60-current.json`. QA uses reviewed `qa-build-v66/build.json` under the same campaign. All frozen source, QA source, executable and runtime DLL hashes passed before resume. Release-ABI private QA explicitly retains the existing authoring policy through `CS_NATIVE_QA_BUILD`; ordinary production Release policy remains unchanged. Release and Debug DLLs are never mixed.

The Windows native loop now keeps a 60 Hz deadline without accumulating small scheduling overruns. Large stalls resynchronize the deadline without extra simulation updates. Both normal rendering and QA use one native update per rendered frame. Static opted-in lobby artwork uses separate color and coverage caches; text, moving glints, fades and ownership-dependent hero artwork remain live. Five selected icon interiors match the uncached rendering pixel-for-pixel; the attendance outer glint remains time-dependent. See `output/native60-icon-pixel-check-20261229.json`.

Final low-overhead measurements (detailed per-part disk tracing disabled):

| Actual native screen | FPS | Render/update count | Evidence |
| --- | ---: | --- | --- |
| Combat, 0 prepared captions | 60.00 | native normal loop | `output/merge-performance/native60-final-combat-20261229-0/timing.txt` |
| Combat, 512 prepared captions | 60.00 | native normal loop | `output/merge-performance/native60-final-combat-20261229-512/timing.txt` |
| Account lobby 640x1408 | 58.689 | 300 / 300 | `output/rail-story/f2p-native-60fps-inspect-steady-20261229/frame-profile.json` |
| Account lobby 640x850 | 59.776 | 300 / 300 | `output/rail-story/f2p-native-60fps-inspect-steady-850-20261229/frame-profile.json` |

The target is 60 FPS, with observed lobby performance approximately 59-60 FPS rather than a guarantee that every interval stays below 16.67 ms. Tall-lobby p95/max were 21.876/38.457 ms; short-lobby p95/max were 19.530/32.366 ms. Intrusive detailed tracing measurably reduces performance and is opt-in.

Final stat/turn native reviews passed all fourteen captures at 640x1408 and 640x850, under `output/item-series/runtime/native60-final-feedback-{1408,850}-20261229`. Existing portrait layout assertions (starter crane, revised composition and controls) fail identically in the original baseline and final build; their evidence is preserved in `output/native60-visual-{baseline,cached,legacy}-1408-20261229`.

Before resuming, account/state/owned maintenance STOP/supervisor metadata were archived under `native60-final-maintenance-v66`. The same account resumed with the original real-time wall start `1798514572.3103728`, visible 640x1408 native play, adventure only, verified frozen build, and no reset. Energy and all calendar waits remain real elapsed time.

## Remaining performance limitation in active menu work

Resumed canonical attempt 13 completed phases 295 onward with 60 Hz / one-update metadata and unchanged account identity. Its active equipment tour (phase 296) measured 44.856 FPS, loadout 48.977 FPS and growth 51.515 FPS. These are real failures to sustain the target, despite the steady lobby and isolated combat results above. They must not be described as universally locked 60 FPS. Later combat measurements during a concurrent diagnostic were also slower and are retained without treating them as isolated performance evidence.

An isolated archived-account equipment tour reproduced 44.395 FPS with intrusive detailed tracing enabled (`output/rail-story/f2p-native-60fps-inspect-merge-isolated-20261229`). Equipment CPU paint/update measured about 7-9 ms while whole-frame gaps were about 20-24 ms; render submission/presentation and first-use transitions remain to be separated. This identifies the remaining affected screen, not a proven GPU root cause. No further game or account changes were made to hide the failed measurements.


Equipment-menu follow-up and the startup-only surface cache supersede the v66 equipment limitation details where explicitly measured. Final installed/QA pointers, settled/cold FPS, exact-pixel checks and same-account v72 resume are documented in [qa-equipment-menu-performance-20261229.md](qa-equipment-menu-performance-20261229.md). Cold entry/action hitches remain recorded; settled 60 FPS is not a universal no-hitch guarantee.

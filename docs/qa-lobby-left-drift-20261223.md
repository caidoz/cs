# Leftward doubled clouds and a distant-background comparison

User request: clouds should flow left, at approximately twice their previous speed. Advise on additional movement to suggest travel: drifting scenery versus castle/rail vertical movement.

Runtime scope is exactly `Classes/LobbyCloudMotion.h` and `Classes/RailDayRuntime.inc`. Cloud speeds change from +4/+4.75/+5.5 to -8/-9.5/-11 logical px/s. The existing cloud clock, shapes, independent layer, wrapped entry/exit, night palette, moon, and actor scales remain unchanged. A review-only `CS_LOBBY_PARALLAX_PREVIEW` flag shifts the sampled distant skyline left by 1.2 logical px/s. It is disabled in the ordinary launch. Castle/rail positions, contact baseline, interiors, boarding, saves, rewards and clocks remain unchanged.

Recommendation: retain stable castle/rail heights and add restrained horizontal background parallax before considering any suspension bob. The comparison uses the same actual native lobby route: A has only the mandatory cloud change; B adds the distant-background study. No vertical camera/castle/rail motion is installed by this task.

Evidence: `output/lobby-left-drift-20261223`. The pre-edit `scope-before.json` is not refreshed; the exact two-file scope check passes. `tested-build.json` freezes the executable and complete source/resource hashes. All hashes remain unchanged through native validation. The ordinary default `proj.win32/Debug.win32/cs.exe` is replaced with the identical tested binary while no default process is running; its previous binary is archived and `default-update.json` records the resulting hash. Isolated QA accounts are used throughout; no user account is reset and the continuous campaign remains stopped.

Validation:

- Native image registration measures first-cloud leftward movement at -7.850 logical px/s in A and -7.856 in B at 640x850. Each uses 40 ordinary-lobby frames over approximately ten seconds.
- The attendance icon occludes the exiting first cloud on the tall phone. Its initial first-cloud registration correctly failed confidence checking. The tall recording instead measures the unobstructed middle cloud without weakening registration confidence: -9.501 logical px/s at 640x1408, matching its doubled leftward rate.
- Independent image registration of a distant blue skyline feature measures 0 px/s in A and -1.201 px/s in B, with a minimum registration overlap above 0.98. The preview's background shift is actual rendering, not a label or camera-number assertion.
- C++ checks pass signed leftward cloud wrapping across hour boundaries and large elapsed times. Independent outdoor 54px/45px assertions still pass.

`index.html` provides synchronized comparison playback. The background study remains preview-only; the default executable applies the requested doubled leftward clouds.

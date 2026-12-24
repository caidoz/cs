# Five-button main menu · 2026-12-24

The user explicitly confirmed the immediate target is the five bottom main-menu buttons themselves: Shop, Equipment, Adventure, Companions and Castle. Prior storefront/detail work is retained; this change targets the navigation component, not those pages or the lobby's other actions.

`UiButtonControls.inc` now uses one navy raised-button family with a cyan active tab instead of four bright cyan buttons and a large yellow selected block. Native icons and all five captions are larger. The active tab has a broad, restrained bottom accent. `MergeCastleLobbyRebuild.inc` gives the family a shared dark dock backing and replaces the locked-companion icon's covering 48px padlock with a 24px corner badge. Existing button bounds, commands, selected lift, menu placement and neighboring controls are unchanged.

Runtime scope: `Classes/UiButtonControls.inc`, `Classes/MergeCastleLobbyRebuild.inc`. QA scope: `Classes/AllMenuLayoutReview.inc`. The existing exact source allowlist and immutable checkpoint baseline remain unchanged. No source art, account state, tutorial rules, prices, progression or clocks are modified.

The native review covers all root transitions and five selected states at 640×1408 and 640×850. A separate first-stage-locked fixture sends a real Core tap to Companions and checks that the lobby remains open, the feature remains locked and the account snapshot is unchanged. The review page crops only the dock area from actual complete screenshots for direct comparison; linked originals remain intact. A silent native walkthrough shows real input and transitions.

The current default `cs.exe` was confirmed to contain the previous refinement code; its filename alone was not evidence of an outdated build. This review uses an explicitly named tested candidate. `install_main_menu_build.py` verifies that candidate against the frozen executable hash, archives the previous `cs.exe`, waits for the currently running `cs.exe` to exit normally, then atomically installs the tested candidate as the default. It never terminates/restarts the game or edits account files. `default-install.json` records whether installation is waiting or complete.

Evidence and build inputs are under `output/main-menu-dock-20261224`. The unrelated tutorial continuity document remains outside this commit.

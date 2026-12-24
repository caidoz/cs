# Unified popup back navigation

User request: every popup uses the settings screenshot's upper-left raised blue button and white Material back arrow.

Shared layout now places a 56px square 12px from the left and 4px below the popup top at 640px width. PopupClose reuses the licensed menu back-arrow painter, raised blue face, grayscale disabled state and press feedback. Legacy touch rectangles use the final painted face too. Existing command IDs, account state, purchases, release gating and clocks remain unchanged.

Runtime scope:

- Shared geometry/art: UiButtonSizing.h, RetroUiLayout.h, UiActionButton.h, UiButtonControls.inc, MenuRenewalSkin.inc.
- Independent popup placement and header clearance: Func_Menu.cpp, Func_Draw.cpp, CastleCompactFacilityMenu.inc, CompanionDetailStage.inc, DragPreviewRuntime.inc, GameDetailSheet.inc, ProgressionRuntime.inc, ShopRuntime.inc, GrowthJourneyRuntime.inc, SocialAuthUi.inc, SocialHubUi.inc, AsyncSiegeUi.inc, MenuRenewalDungeon.inc.

Account deletion's existing Back command moves to the header. Siege safety/list back commands stay local to their existing views. The dungeon's duplicate bottom return action is removed; its existing header back remains. Action confirmations/cancellations retain their actual decision behavior.

Validation:

- tools/ui/test_buttons.cmd: shared renderer contract, geometry and explicit upper-left 56px popup assertions.
- tools/ui/test_adaptive_layout.cmd: 1545 layout/input cases.
- Native HIT and outdoor companion guards.
- tools/ui/verify_all_menus.py --once at 640x850 and 640x1408: real Core navigation with isolated accounts, captures and touch rectangles.
- tools/ui/verify_popup_back.py audits captured popup faces and actual matching Core input. Growth Journey has a custom pointer vector that the legacy capture does not instrument; its shared Close rectangle is reviewed directly in the source and labelled separately in the audit.

The before capture is output/menu-qa-20261214-1797905470254000400, using cs-title-settings-entrance-20261222.exe. Existing findings there include the unavailable release-closed social/siege menus and unreached grid-expansion SKU after scrolling; these are not navigation regressions and those features remain closed. Runtime artifacts, after captures and immutable source/resource/build hashes are recorded under output/popup-back-20261222. Continuous F2P remains stopped.

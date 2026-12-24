# Lobby bar/layout correction — 2026-12-22

The user requested bottom alignment for unselected dock actions, 1.5x padlocks, approximately 20% larger attendance/starter-package/mail shortcuts with larger captions immediately below their artwork, a two-line starter-package caption, a 20% smaller vertically centered level star, and thin header bars behind larger left-hand currency icons. The requested stack is frame, number, add mark, icon, using the existing BarDraw unit as the common implementation.

Unselected dock faces now share the selected face's established lower baseline; their artwork uses a 4px lower inset. The selected appearance and dock width/enlargement remain. Press feedback uses the final moved face. Crew locks are 32→48px and follow the primary artwork rectangle published by the shared button renderer, including adaptive layouts. Expedition locks are 36→54px around the final painted utility face. Preset-slot lock artwork also grows by 1.5x with its existing inspection-only commands.

Side artwork grows 64→77px. Caption zoom grows .55→.72, with compact ink-based placement beneath the actual visible drawing. The starter-package name is localized before its last space becomes a line break (Korean: 초심자 / 패키지). Side tile widths become 96px; vertical spacing and scroll/page geometry reserve the larger caption. Mail and the first package stay separated. The attendance hit target clears the debug control, and both caption rows of the package remain inspectable. Claimable rims fit the artwork without crossing the caption.

The header star becomes 32px from 40px, preserves its native white rim and shared flight center, and is centered vertically on the same 56px interaction slot. Currency icons become 40px, with matching shared reward-flight target geometry. The gold/diamond/energy bar face is 32px high; the star's thinner face is 28px. Each frame begins behind the left icon's center. Resource values remain right-anchored before the orange add mark. Compact quantity formatting still uses the live values. Existing full resource/profile/settings touch commands and energy-recovery calculations are retained.

Func_Bar.h/.cpp extend the existing BarDraw entry point with a presentation-only overload. The live resource header, XP meter, castle-name plaque, adventure-region strip and header backing all call it. Func_Bar.cpp owns their frame colors/shape, bar-height rule, progress treatment, text/plus/icon placement and explicit paint order: frame/progress → numeric caption → add mark → native icon/level stamp. The separate DrawResourceHeaderSurface function is removed. The serialized BAR structure and the legacy BarDraw(BAR*, float) entry point are unchanged. Callers supply live values and retain their existing input commands.

Windows Debug build succeeds. Final native playback passes 12 layout/input assertions at 640x850, 640x1408 and adaptive 1408x1100, including common dock baseline, reachable lower edges, caption inspection, debug clearance, locked inspection without entering/spending, and unlocked expedition entry/cancel. The existing original-header fixture passes level 1/51/99/100 and large gold/diamond/over-cap energy with its five expected commands at both phone heights: eight additional native captures. The title/lobby/battle capture sequence checks neighboring scenes. Source button contract, native HIT, outdoor-companion scale, and exact runtime asset checks pass. No art/font/runtime-resource bytes changed; 1457 approved files remain 178.8 MiB. Foldable testing is a Windows adaptive preview, not physical-device certification. Android packaging was not performed.

Before/after evidence: output/lobby-bars-v2-20261222/index.html. The same isolated fixture and base castle are used in each comparison. All final captures name/hash the tested cs-lobby-bars-v2-20261222.exe; default cs.exe and test-pc-lobby.cmd now use that tested build. The prior executable is retained without terminating an existing user process. Restart the game for the new presentation.

The immutable scope-before.json precedes this task's changes. check_release_scope.py passes with exactly these runtime/QA file allowances; no baseline was refreshed to hide a failure:

- `Classes/AccountUpgradePresentation.inc`
- `Classes/AdaptiveLayout.h`
- `Classes/CrewPresetMenu.inc`
- `Classes/Func_Bar.cpp`
- `Classes/Func_Bar.h`
- `Classes/Func_Graphics.cpp`
- `Classes/Func_Graphics.h`
- `Classes/LobbyLiveOps.inc`
- `Classes/MailboxUi.inc`
- `Classes/MergeCastleLobbyRebuild.inc`
- `Classes/PhoneViewportCapture.inc`
- `Classes/PortraitGameUi.inc`
- `Classes/ResourceHeaderLayout.h`
- `Classes/UiActionButton.h`
- `Classes/UiButtonControls.inc`

Documentation: this file. Launcher: test-pc-lobby.cmd. validated-source.json freezes all Classes, runtime Resources, approved master sources, report, launcher and executable hashes; validated-build.json freezes native evidence and build identity. All tests use isolated QA accounts. The existing continuous F2P STOP file remains present; production accounts, receipts, progression clocks and the stopped campaign were not reset or resumed.

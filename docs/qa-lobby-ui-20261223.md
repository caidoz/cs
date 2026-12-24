# Lobby UI adjustments, 2026-12-23

Runtime scope: Classes/MergeCastleLobbyRebuild.inc, Classes/ResourceHeaderLayout.h, Classes/AccountUpgradePresentation.inc, Classes/PortraitGameUi.inc, Classes/Func_Graphics.cpp.

- Expedition lock 54 -> 32 logical pixels; centered on the same face. Input and progression remain unchanged.
- Header resource/experience typography 24 -> 22 logical pixels, retaining shared ink-centered text layout. Actual white digit heights 17 -> 15 pixels for gold/gems; observed centers remain within one pixel of the original.
- Superseded by user correction: header gold stays static through portraitGlyph/DrawUiCurrencyArtwork. Rotation refers to battle drops only; battle rendering was not changed. See output/lobby-gold-static-20261223 for the corrected build and hashes.
- Deferred PVP shield restored with dark tint and 24px lock. Closed-feature path adds no active touch command; open-feature path preserved.
- Mail, attendance and package shortcut painting gains broad material highlights, edge shadows and dark contours; identity, geometry and routing unchanged. No asset replacement.
- test-pc-lobby.cmd points to cs-lobby-ui-20261223.frozen.exe.

Validation: Windows Debug build passed, including native HIT and outdoor companion scale guards. Exact five-file release scope check passed against the baseline captured before edits. Four real header samples captured before, and four after at each of 640x850 and 640x1408. Inspected before/after 640x850 scene. Evidence: output/item-series/runtime/lobby-ui-before-20261223 and lobby-ui-after-{850,1408}-20261223; output/lobby-ui-20261223/number-alignment.json.

Limitation: the separate existing liveops navigation fixture fails its first icon click on the pre-change build (FAIL liveops icon). Do not count this fixture as a pass. No changes to navigation were made to work around it.

Source/resource SHA256 baseline and frozen executable hash: output/lobby-ui-20261223/baseline.json and frozen.json. No Android package requested or produced. Continuous F2P remains stopped; all captures use isolated QA accounts.

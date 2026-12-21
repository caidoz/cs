# Purposeful haptics and common settings ? 2026-12-21

Audit: legacy Vibration() was used by old combat/demo paths and the option preview,
not the current manual/automatic board merges. Windows Device::vibrate is a no-op;
iOS old engine calls undocumented system-sound IDs and ignores the supplied10ms.

Replace that backend with light platform feedback: Android View CLOCK_TICK on the
UI thread, respecting OS touch-feedback settings; iOS UISelectionFeedbackGenerator
on the main queue, gated by CoreHaptics supportsHaptics. Hardware-less platforms
hide the settings row; stale direct option commands are ignored while preserving
the stored option. No new permission is added. CoreHaptics linked for the iOS target
(iOS15 minimum already established). Existing legacy callers use the safe backend.

New event call sites are actual successful commits, not draws: manual board merge,
automatic chain step commit, confirmed inventory merge with count>0 and an ON
preview. Failed placement, stale/cancelled inventory quotes, movement/rotation and
ordinary button taps do not request feedback. OFF returns immediately; hardware
checks and a120ms wall-clock guard prevent repeated merge chains becoming a buzz.
No feedback in background/inactive UI; no delay, reward/stat or paid-clock changes.

Title and in-game both route POPUPTYPE_OPTION through OptionDraw into the same
RenewalOptionsDraw. Logged-in game settings add account/profile/name rows; iOS
restoration and mobile notification/privacy controls depend on actual capability.
Shared body/style and ON/OFF labels are not separate screen versions. The recent
raised-button and fixed-English toggle changes explain the visual change.

Primary API references checked on2026-12-21:
https://developer.android.com/develop/ui/views/haptics/haptics-apis
https://developer.apple.com/documentation/uikit/uiselectionfeedbackgenerator

Windows can test routing/policy and unsupported-device behavior, not physical
motor intensity. Objective-C++ compilation/device haptics still require Apple SDK
and hardware; do not claim physical iOS/Android tactile verification from PC.

Final validation: Windows Debug build, Android Java compilation and Android arm64
NDK27 syntax check for the native feedback implementation pass. iOS project graph
checks report no errors, including linked CoreHaptics. Rate-limit/OFF/unsupported
policy tests pass. Eight native fixture cases pass: settings, manual crew-board
fusion, automatic chains and atomic inventory merging at850 and1408. PC input
records confirm no unsupported vibration setting target.

Initial deck-fixture failures are retained. The old test depended on previously
unlocked player crew and left the new castle-sortie input lock active. The fixture
now explicitly supplies local test crew and a settled arrival state before actual
drags. These changes are inside the opt-in review fixture, not normal gameplay.

Latest user correction: restore the previously preferred settings arrangement;
do not roll out the changed wide toggle layout. Reference selection is pending
among saved prior settings designs. Haptic mechanics remain separate from that
layout restoration. No default executable installation of this haptics build yet.

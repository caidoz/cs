# Spacious settings follow-up — 2026-12-21

User rejected overlapping section headings, the shallow flag button, small2x2
footer actions and title account metadata painted over the popup.

Settings now reserve48px for each heading,64px for each option row and12px
between rows. Headings render inside their own32px text box, leaving16px before
the next row. The flag-only language action is96x64, preserving the right edge
of the96px ON/OFF actions and the native flag aspect. The source flag is unchanged.

Customer service, terms, privacy and rates follow the version row in one centered
column. All use the same426x64 logical face at640px width,28px shared captions,
and12px gaps;16px extra space separates them from the preceding options.
The old bottom pinning and2x2 footer are removed. The baseline panel is812px
high at640x850; all four desktop actions fit. Height remains capped to screen
minus32px. Supported notification/haptics/restore/ad-privacy rows retain their
conditions and may extend the body, which scrolls without moving the header.

SettingsOptionsTouch handles a clipped overflowing body on phones, title and
adaptive displays. Taps retain existing commands; dragging cancels button press
feedback and never dispatches the originally touched action. Other popups and
the fixed header retain normal Core input. No inertia or progression clock is
introduced. The native settings-sound fixture now drags after restoring BGM and
checks that overflowing content advances toward the lower actions.

Core paints VersionDraw before modal dimming/popup composition. It is no longer
painted again above the popup at the end of the frame. The studio-to-title frame
guard and held final logo remain. Account linking/nickname access stay in the
settings header, with no new profile body row.

Validation: common button/layout/scroll suite passes; dedicated Debug native
build is proj.win32/Debug.win32/cs-settings-spaced-20261221.exe. Native settings
fixtures pass at640x850,640x1408 and640x720 (12 cases), including actual saved
language selection, sound taps and scroll-to-bottom on the shorter screen.
Baseline and scrolled screenshots were visually inspected. The isolated title
navigation fixture also completes, but the offline bootstrap correctly gates
its settings target, so it is not claimed as a live title-popup input test.
Build log: output/settings-spaced-final-build-20261221.log.

Final adaptive2560x1600 settings cases pass as well (16 settings cases total).
Geometry audit confirms equal vertical footer faces with positive gaps, the
taller flag action, and a fully reachable rates action after the short-screen
drag. Review and executable hash: output/settings-spaced-review-20261221/index.html
and geometry.json. The final executable also passes the72-capture studio hold /
title-metadata suite, preserving the preceding startup correction.

No source artwork, account/save formats, haptic policy, receipts, paid clocks or
continuous campaign state changed. Continuous F2P remains stopped.

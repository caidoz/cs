# Animated BIG PIXEL startup ? 2026-12-21

Latest correction — frozen final pose and title-only metadata: final Debug build
cs-splash-hold-20261221.exe passes the updated native suite at640x850,
640x1408 and1280x720 (72 screenshots). All final/3.2s/5.2s/handoff frames
match pixel-for-pixel, logo source error is0, and metadata is absent throughout
the splash and present on the first actual title frame. Debug stats restoration
also waits for actual TitleDraw, keeping the handoff frame identical.
Build log: output/splash-hold-final-build-20261221.log. Final per-run paths:
output/studio-splash-20261221/summary.json. Older fade-out results below are
historical and are superseded by this correction.

User requested a modern animated studio logo. The existing opaque 192x256
res/logo.png remains unchanged. No new images, fonts, audio or packaged assets.

StudioSplashPresentation.h describes a 2.20-second reveal. The eight native color
cells arrive in sequence with a restrained uniform scale settle; the existing
BIG PIXEL wordmark fades and rises into place. A diagonal glint passes once within
those cells. The final fully visible pose stays frozen until the ordinary
title entrance replaces it. This supersedes the earlier fade-to-white choice
under the user's latest correction. Once assembled, the full original image is drawn, preserving its
exact native pixels and aspect. No looping spinner or recurring shine.

StudioSplashRuntime.inc renders the effect and saves/restores draw state. It uses
a local full opacity range because the legacy SetAlpha API intentionally floors
values at 4/32. The wordmark uses the established dark UI ink so it stays readable
on white. Native FPS statistics are hidden only during the splash, then restored.

LogoDraw retains its existing one-time frame 1..40 resource/buffer/audio loading
jobs in their original order. Later logo frames only wait for the presentation
clock, then call GotoTitle once. Long preload frames cannot skip the whole reveal.
Account receipts, combat/castle timers and login handling remain unchanged.

Checks:
- tools/ui/test_studio_splash.cmd: 30/60/120fps timing, long preload frame guard,
  eight distinct cells, exact assembled coordinates/scale and a fully visible
  frozen final pose through delayed loading.
- tools/ui/verify_studio_splash.py: isolated accounts, actual native screenshots
  of 22 poses plus handoff/title at640x850,640x1408 and1280x720. Compares the assembled mark with
  the original source pixels, checks identical final/3.2s/5.2s/handoff frames, and verifies handoff
  to MD_TITLE after native loading completes. The first capture test caught the
  legacy opacity floor; its failed evidence is retained beside later runs.
  Every splash capture keeps its upper-left region white; the actual title
  capture must contain the version/account/content metadata. VersionDraw also
  rejects the renderer frame in which LogoDraw ran, since GotoTitle changes
  drawHandle before that frame's Core overlays are painted.

An existing cs.exe session is open. It is left running unchanged. A conditional
MSBuild property sets only this app's target name to cs-studio-splash-20261221,
without changing dependent library target names or overwriting the open program.
Review executable: proj.win32/Debug.win32/cs-studio-splash-20261221.exe.
Build log: output/studio-splash-build-20261221.log.
Continuous F2P testing remains stopped, with its account and failures preserved.

Final Debug build and all three native profiles pass: 60 screenshots, zero mean
RGB error for the assembled native logo, visible dark wordmark, complete fade
and title handoff. The wordmark uses GameLocalization::RawScope to preserve the
studio identity in every language. Native snapshots and scrub/play review:
output/studio-splash-20261221/index.html; exact run paths in summary.json and
binary hash in build.json. The open original game process was left untouched.

## Latest user correction: retro BIG PIXEL wordmark

Replace the ordinary readable-font adapter only for the studio name with custom
5x7 arcade letterforms. Each pixel is a fixed4x4 logical square, two-column
tracking and an explicit word gap. Dark navy faces have a restrained one-pixel
upper bevel and one-cell pale shadow. No downloaded font or new bundled asset;
no global font changes. The wordmark keeps its fade/rise timing and centered
position below the unchanged native color symbol. Original logo pixels, native
loading sequence and2.2-second reveal remain unchanged.

Immediate user size correction: reduce the wordmark square pixel from4 to3 logical pixels (25% smaller,174px wide x21px face height). Keep glyphs/tracking, icon and animation unchanged.

Final smaller retro wordmark: Debug build passes; all60 native startup captures across640x850,640x1408 and1280x720 pass unchanged icon pixels (zero error), visible caption, full fade and title handoff. Review HTML points to the final3px lettering captures.

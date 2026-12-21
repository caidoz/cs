# Compact width-based studio logo — 2026-12-21

User correction: the startup mark is too large and must have the same relative
screen width on tall phones. The previous renderer painted the 192x256 source
at 1x. The mark is now 20% of actual viewport width: 128px on both 640x850 and
640x1408. Height never enters the zoom calculation. The complete mark/wordmark
group is vertically centered, retaining original source aspect and colors.

The studio-only 3px arcade lettering, 2.2s assembly/reveal, sound cue and fully
visible final-pose hold through loading/title handoff are unchanged. No source
image, ordinary fonts, actor scales, account state or startup loading job changed.

Runtime scope: Classes/StudioSplashPresentation.h and StudioSplashRuntime.inc.
Unit and native tests independently assert actual framebuffer mark widths of
128/128/256 at 640x850, 640x1408 and 1280x720. All 72 captures pass, including
frozen final/handoff poses, absence of early metadata, and title metadata.
Native nearest-neighbor source comparison has mean error 0.1674 or less on the
two phone shapes. See output/studio-splash-20261221/summary.json and the logo
comparison in output/swamp-atmosphere-20261221/index.html.

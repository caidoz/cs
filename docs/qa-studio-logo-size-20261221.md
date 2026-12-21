# Compact width-based studio logo — 2026-12-21

Latest user correction: the complete logo is still too large on the short phone.
The intermediate implementation shrank only the colored mark to 128px while
leaving a 174px wordmark, so it did not sufficiently shrink the whole group.
Both parts now share the compact width calibration: 96px colored mark, 116px
wordmark plus 2px shadow, giving an actual 118px complete group at 640px width.
Both 640x850 and 640x1408 use this same complete group width and 156px height.
Height only centers the group; it never changes its zoom. A doubled-width
viewport uses a 192px mark and 236px complete group.

The studio-only arcade lettering uses 2px square pixels at 640px width under
the latest whole-group sizing correction, superseding the earlier fixed 3px
calibration. Ordinary fonts are unchanged. The 2.2s assembly/reveal, sound cue and fully
visible final-pose hold through loading/title handoff are unchanged. No source
image, ordinary fonts, actor scales, account state or startup loading job changed.

Runtime scope: Classes/StudioSplashPresentation.h and StudioSplashRuntime.inc.
Unit and native tests independently assert actual framebuffer mark widths of
96/96/192 and full group widths of 118/118/236 at 640x850, 640x1408 and 1280x720.
All 72 captures check
frozen final/handoff poses, absence of early metadata, and title metadata.
See output/studio-splash-20261221/summary.json and the complete-group comparison
in output/studio-compact-group-20261221/index.html.

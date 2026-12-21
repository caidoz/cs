# Swamp atmosphere sample — 2026-12-21

Branch: sample/swamp-atmosphere-20261221, based on a471600e. This is a separate
presentation study, not a change to the game rules or warehouse/codex behavior.

Latest user correction supersedes the initial bright-color study: retain the
original dark night world. Dense bright painted layers bury the small actors.
Remove explanatory phase captions; immersion should come from the world itself,
music, ambience and character reactions, rather than a strong narrated story.
The sample now reuses portraitNight and the established rail rendering. The
optional comparison adds only a low-contrast night fog, not a daytime backdrop.
Daytime bird chirps have been replaced with very quiet nocturnal cricket pulses
(the internal sample-swamp-birds filename is retained). Earlier bright captures
remain historical evidence and are not the current direction.

The sample opens once after actual lobby arrival on this branch. It offers a
38-second scene and explicit Replay / Background / Lobby controls. Existing
normal menus and gameplay resume after closing. Set CS_ATMOSPHERE_SAMPLE_OFF=1
to bypass it on desktop. Other QA modes skip the sample unless its capture
flag is explicitly enabled.

Timeline:

- 0–8s: parked castle, peaceful theme, crickets, a sleepy companion and native ZZZ.
- 8–22s: smoothly accelerated travel, melodic JRPG-inspired rush arrangement
  of the same original motif, native rails and matching wheel travel.
- 22–25s: wildlife drops out, melody gives way to a low suspense bed, question
  reactions and a wood creak precede the reveal.
- 25–31s: the authored giant swamp creature appears behind the middle layer;
  a native tree approaches, with surprise/sweat bubbles and a short startled hop.
- 31–38s: relief, the peaceful motif and quiet wildlife return. One companion
  goes back to sleep while a faint presence remains in the night background.

The effects call the existing DrawEmoticon with original ZZZ/question/surprise/
sweat/happy resources. Character models and their established shared pixel
scales are reused. No monster AI, attacks, contact counts or outcomes are faked
as gameplay. The preview has independent time and restores transient render
copies; no save mutation, grants, entry cost, purchase or account reset occurs.
Narrative input/update and the account meter yield while the preview is open;
construction and receipt clocks remain on their existing paths.

Audio: three original recordings (peace 84 BPM, rush 144 BPM, suspense) and seven
procedural sound files, with matching AAC exports for iOS. BGM and effects retain
their separate saved mute preferences. Existing central music crossfades handle
the mood switches. Sample wildlife and one-shot voices are released on close
and replay. No existing music or sound asset was replaced.

Background assessment: merely enlarging the 1254x1254 silhouette atlas would
not restore its deliberately removed detail. An initial full-color experiment
used original 1088x1445 layers, but the user rejected that visual density. Those
far/mid/rail copies are removed from the runtime catalog. The accepted direction
keeps the original night artwork, with no background-resolution increase. Only
two existing 1536x1024 creature poses are added, drawn faintly behind the party;
these cost about 12 MiB of decoded RGBA memory. A/B snapshots hold the same
presentation clock, actors and wheel position at 37s for original night vs fog.

Latest studio logo correction shrinks the complete group, not just the colored
mark. At 640px width the mark is 96px and the wordmark is 116px plus its 2px
shadow, making a 118px full group on both phone shapes. The studio glyphs now
use 2px pixels; ordinary UI fonts are unchanged. Native aspect/colors, reveal,
short effect and final-pose hold remain intact. The complete group is centered.
Independent framebuffer bounds check both the mark and full group widths.

Runtime scope: AtmosphereSample.h/.inc, Func_MergeRoulette.cpp, Func_Sound.cpp,
GameBgm.h, AccountUpgradePresentation.inc, RailStoryRuntime.inc,
CastleTutorialRuntime.inc, generated ApprovedRuntimeImages.h, the explicit
CastleMenuReview.inc capture dispatch, and StudioSplashPresentation.h/Runtime.inc.
The exact per-file resource allowances
and unchanged initial baseline are under output/swamp-atmosphere-20261221.
Only the 15 new sample media targets are added to the runtime catalog.

Validation: timeline continuity/monotonic shared wheel/rail distance; waveform
peak and loop seams; native capture on 640x850 and 640x1408; all three central
BGM voices decode and play; seven SFX requests; semantic account equality;
replay reset and close voice cleanup; native HIT and outdoor-scale guards;
72 native splash captures across three viewports, logo aspect/color checks,
fixed visible logo widths, hold/handoff and title-only metadata checks.
The short-phone fixture also starts with unfinished narrative progression.
Android packaging uses --scope-baseline and verifies all approved asset bytes,
release signatures and ARM64 delivery. Physical-device execution is not claimed.

The gallery's sample-mix.m4a is an audition render of the same cue timeline,
not audio recorded from a device. Actual native screenshot captures are labelled.
Continuous F2P remains stopped; warehouse/codex changes remain pending.

# Lobby presentation polish — 2026-12-22

The user requested debug below attendance, native padlocks on existing locked actions, a full-width phone dock with only the same enlargement ratio on foldables, gold resource/name frames, a purple destination rim, orange add actions, a slightly larger diamond with right-aligned quantity, a slightly smaller XP star with lowered adjacent text, simpler side shortcuts and gentle night-background animation.

At 640px the dock changes from 592x74 to 640x80, preserving its bottom edge. The adaptive wide dock changes by the same approximately 8.1% ratio and stays centered rather than stretching across the wider viewport. Navigation artwork grows by this ratio. Existing shared raised surfaces and commands remain. Debug is below attendance in both layouts; battle debug position is unchanged.

Locked expedition keeps its existing boot/energy face and receives ICON_EVENT_LOCK (i5, 64*5+56), centered on the final shared button face. Crew navigation and preset-slot locks also use that native icon. Existing ownership/unlock checks and inspection notices are retained. The three native QA profiles exercise locked expedition/crew inspection, unlocked expedition entry/cancel, dock boundaries and unchanged wallet values.

Header resource caps receive thin gold rims and orange add faces. Diamond artwork grows 28 to 32px; the quantity is right-aligned before the add control. The XP star shrinks 44 to 40px around its existing center, and the adjacent meter text drops 3px. The castle-name plaque has a gold rim/corner ornaments; the adventure destination has a purple rim. Header commands, wallet values, XP calculations and reward destinations remain shared.

Side shortcuts have only lower captions: 출석, 우편함 and the package's actual name. The mailbox is a red postbox. Attendance/gift/postbox use simple code-native pixel artwork with a common palette and coarse highlights; other event symbols reuse native icons. There is no bundled bold counterpart to the current font, so the current font is retained. No image generation was used for these simple code-native icons.

The two retired lobby-event-icons/lobby-package-icons sheets were removed from the approved catalog, original production masters, encoded production payloads and generated runtime Resources. Shop package references share the new painter. Archived before-build evidence remains only under output. Exact old asset metadata is retained in retired-assets.json. Current runtime asset validation passes 1457 files, 178.8 MiB.

The home scene remains fixed night. A presentation-only delta-time clock moves the three existing clouds slowly, with complete off-screen wrapping. The existing skyline shader varies original warm window/star pixels independently; other scene modes keep their previous grading. Source artwork, foreground castle/actor/gear scales, progression, paid clocks and save formats are unchanged. Native time-separated samples independently show cloud displacement and changing distant window/star brightness.

Windows Debug build passes. Shared button/layout/scroll tests, button contract, native HIT and outdoor companion guards pass. Actual native captures cover 640x850, 640x1408 and adaptive 1408x1100, with seven interaction/layout assertions per profile. The standard title/lobby/battle capture sequence provides neighboring-screen evidence. Matching before/after standard captures and the complete final HUD/debug captures are in output/lobby-polish-20261222/index.html. Desktop foldable simulation is not physical-device certification. Android packaging was not requested or performed.

The immutable scope-before.json precedes this task's edits and includes the user's existing uncommitted work. check_release_scope.py passes with exactly the per-file allowances below; no baseline was refreshed to bypass a failure. validated-source.json freezes final Classes, runtime Resources, approved master sources, executable, launcher and this report. validated-build.json records final executable/evidence hashes. Default cs.exe now matches the tested dedicated executable; the previously running image was renamed and retained without terminating its process. Restart the game to use the new build. test-pc-lobby.cmd launches the same tested build.

All playback used isolated QA accounts. The continuous F2P STOP file remains present; no existing account, receipt or campaign was reset or resumed.

Exact authorized/change scope (QA/generated files included):

- `Classes/AccountUpgradePresentation.inc`
- `Classes/ApprovedRuntimeImages.h`
- `Classes/CrewPresetMenu.inc`
- `Classes/Func_Graphics.cpp`
- `Classes/LobbyLiveOps.inc`
- `Classes/LobbyLiveOpsReview.inc`
- `Classes/MailboxUi.inc`
- `Classes/MergeCastleLobbyRebuild.inc`
- `Classes/PhoneViewportCapture.inc`
- `Classes/PortraitGameUi.inc`
- `Classes/RailDayRuntime.inc`
- `Classes/ResourceHeaderLayout.h`
- `Classes/RetroLobbyIcons.inc`
- `Classes/ShopRuntime.inc`
- `Classes/UiActionButton.h`
- `Classes/UiButtonControls.inc`
- `Resources/manifest.tsv`
- `Resources/res/lobby-event-icons.png`
- `Resources/res/lobby-package-icons.png`
- `content/runtime-assets.json`

The production-master/encoded-file deletions are enumerated by exact path and old hashes in output/lobby-polish-20261222/retired-assets.json. Launcher: test-pc-lobby.cmd. Documentation: this file.

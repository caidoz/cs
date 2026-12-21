# Title login, metadata and slow cruise ? 2026-12-21

User requested official provider-specific buttons, fixed English login regardless
of the language pack, smaller labeled top-left game info, copyright beginning in
2026, and very slow motion after the castle reaches center. User clarified that
only Apple/Google/Guest should be changed; other login types are informational.

Apple and Google use unchanged official complete button artwork, selected for
Android/Web or iOS as appropriate. Their source aspects match on each platform.
UiAction::SignInProvider renders them uniformly, with smooth image filtering and
shared input bounds, without the old raised green frame, recolor or text overlay.
Minimum authentication touch height is 48dp. Availability still comes from the
existing server/platform checks: no provider, identity, session or token is faked.
Already linked account rows retain their explicit English linked status.

TitleLoginFlow and SocialAuth UI/copy use English inside RawScope, so ordinary
localization cannot translate the login labels, status, cancellation, error or
account-link messages. Game menus retain their existing localization behavior.
Provider-hosted browser/OS screens remain owned by the provider.

VersionDraw shows Game ver / User ID / Content ver in a compact three-line block.
User ID is the existing CS support code, or Not signed in when unknown. Android
and iOS version strings use Application::getVersion (installed package/bundle);
desktop uses the existing game version table. No release version was invented or
bumped. ContentActiveVersion reports the boot-selected content manifest version,
falling back to Bundled when absent. This is a content version, not the changing
account save revision. Settings is separate at the top right.

Copyright: (C) 2026 BIG PIXEL. All rights reserved. Runtime uses the actual U+00A9
copyright symbol and fixed English typography.

TitleCruisePresentation integrates a smooth 1.6-second acceleration after the
existing 2.4-second entrance. Cruise is 3 logical pixels/second, under 3% of the
110px/s ordinary travel reference. Wheels and rails share distance. The castle
stays centered, preserving native geometry. The renderer retains its last visual
phase into the parked lobby, without advancing castleScrollSeconds, accounts,
production or paid clocks. No battle/actor/equipment scale change.

Validation:
- Native Debug build with dedicated cs-title-brand-20261221.exe; the existing
  open cs.exe process is preserved. Build log: output/title-brand-build-20261221.log.
- tools/ui/test_title_cruise.cmd: monotonic distance, zero arrival velocity,
  smooth ramp, steady 3px/s and under-3% speed tests pass.
- tools/ui/verify_title_brand.py: isolated QA accounts, 12 game languages at
  640x850 and 640x1408, 48 native screenshots, exact provider aspect, 48dp targets,
  fixed English pixels and copyright, with currencies unchanged.
- tools/merge_roulette/verify_title_wheels.py: 58 real captures of entrance,
  slow cruise, and title-to-lobby handoff across both heights pass.
- tools/social/verify_social.py: local HTTP identity-service double and actual
  Core pointer/loopback callbacks verify account link, already-linked rejection,
  retry, cancellation, late callback handling and reauthentication without losing
  dirty progress. This does not certify live Apple/Google credentials or App Review.
- Runtime allowlist/pixel staging check: 1457 approved files, flat names and
 178.9 MiB image payload. Source images and unused alternatives are not bundled.

The first language fixture was intercepted by the ordinary merge-review bootstrap;
its early hook was corrected and the failed run remains as evidence. Successful
per-run paths are in output/title-brand-20261221/summary.json.
Continuous F2P remains stopped; no existing account was reset or resumed.

Final executable rebuild passes. Repeated final language capture tests pass all
48 images at both heights, and final real Core/loopback service-double tests pass
both account-link flows at 850 and fresh social sign-in at 1408. The latter checks
that another guest's save is not migrated into the newly authenticated account.
Final UI review: output/title-brand-20261221/index.html. Server-double traces:
output/social/title-brand-final and output/social-signin/title-brand-final-signin.

Latest user correction: keep pre-login settings for sound/language access, replace the English text button with the same56px header tool and native gear crop used in-game. Both share DrawUiSettingsArtwork; title retains TOUCH_FUNC_TITLE_OPTION and in-game retains TOUCH_FUNC_SETTING. No settings or login behavior changes.

Title gear validation: dedicated Debug build and48 native captures at850/1408 across12 languages pass. Final screenshot inspected: same native gear, square56px button at upper right; Settings text removed, login layout unchanged. Updated review HTML uses final captures.

# Settings popup sizing follow-up — 2026-12-21

The user requested four equal footer actions fitted to the privacy caption,
near-full-height popups at the baseline 1:1.33 phone ratio, a stronger back icon,
and a flag-only language action matching the ON/OFF controls.

- Settings and language selection use an 800 logical px baseline height,
  capped to screen height minus 32px. The parent remains a 75% floating panel.
  Language selection retains two equal columns and six rows, with extra vertical
  space allocated to those rows. Ordinary options retain their existing order;
  the legal/support footer sits at the bottom.
- All four footer actions share the measured localized privacy-caption width
  plus 32px padding, capped to available column width. SettingsFooterSize keeps
  this explicit equal width through the shared raised-button renderer.
- The language action is a 96px small action, right aligned with ON/OFF and
  the same height. Its current native flag is enlarged with preserved aspect;
  the language picker still shows flags and native language names.
- Shared back controls use the Google Material Icons arrow_back path, with
  a large white arrow and the existing raised surface/press feedback.
  Original SVG, source attribution and Apache-2.0 license are archived in
  content/ui/material-back-arrow; the license is also in Resources/fonts.
- The idle growth meter no longer paints or registers a profile target above
  settings/language popups. Active reward presentation remains unchanged.

No option persistence, notification/haptic support gates, account or provider
behavior, receipts, paid clocks, actor/gear scales or save formats are changed.
The 4px/s title cruise from the preceding request is included.

Validation: tools/ui/test_buttons.cmd passes the common sizing, contrast,
scrolling, frame coverage and shared-renderer checks. Dedicated executable:
proj.win32/Debug.win32/cs-settings-fit-20261221.exe.
Continuous F2P remains stopped. Native menu fixtures use isolated QA accounts.

Final native build passes. Settings fixtures pass four cases each at640x850,
640x1408 and adaptive2560x1600 (12 cases). Actual Core input selects English
and toggles sound back to its saved state. Geometry audits confirm four equal
footer faces, identical ON/flag action size and right edge,12 equally sized
unclipped country actions, and no idle-growth target over the back button.
Final screenshots inspected at the baseline phone ratio.
Review: output/settings-fit-review-20261221/index.html; audited geometry and
final executable SHA256: output/settings-fit-review-20261221/geometry.json.

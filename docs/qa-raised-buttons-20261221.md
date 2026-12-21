# Shared button shape correction ? 2026-12-21

User reported flat button faces in the settings screen despite an earlier request
that buttons must retain their button form. Root cause: UiAction::Secondary was
routed to a separate flat, thin-bordered dark rectangle. This included settings
sound/vibration toggles, language, legal/support controls and back navigation.

Route Secondary through the same raised face/rim/depth and pressed displacement
as ordinary actions, preserving its existing fill and all shared sizing/input
calculations. ON retains green; OFF retains its gray status marker on the shared button face,
and other actions use their existing blue fill. Selected tabs also use the raised shared renderer (yellow selected,
blue unselected), and popup close marks now sit on a raised gray button.

No menu-specific button renderer is added. Command IDs, control sizes, final hit
rectangles, translation and settings values are unchanged. Read-only version rows
remain content. Official provider buttons and true text hyperlinks keep their
approved distinct surfaces. No account/currency/paid-clock modifications; continuous
F2P remains stopped.

Validation: final Debug build passes. Native menu suite completed40 cases at640x850
with real Core inputs, including settings, language, BGM toggle twice and returning
from equipment/castle settings. No FAIL records. Five navigation findings are the
intentionally release-closed social/PVP entries; they are not claims of testing
those disabled screens. Final settings screenshot:
output/menu-qa-20261214-1797820418040060800/cycle-000-26-settings.png.
Shared control geometry is unchanged; actual screenshot confirms raised ON/OFF,
language, support/legal and back/account buttons. Continuous testing not resumed.

Latest user correction: DrawOptionToggle labels are literal ON/OFF via a scoped localization bypass. Both states share standard176px medium width, right anchored, with their current state marker and common raised action renderer. Settings persistence/commands are unchanged. Existing native-menu fixture can run --group settings for only settings, language and BGM toggle cases.

ON/OFF validation: Debug build passes; scoped native settings/language/BGM-toggle checks pass at640x850 and640x1408 (six cases total, no failures/findings). Final screenshot inspected: ON and OFF remain literal English with equal176px buttons; common input geometry matches. Evidence: output/settings-on-off-20261221/index.html and build.json. Default executable refreshed if unlocked, with the prior binary archived.

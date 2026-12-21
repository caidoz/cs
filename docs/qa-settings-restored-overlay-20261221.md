# User-selected settings restoration — 2026-12-21

Reference selected by the user: language contact sheet L01 (upper left), and main
settings based on2026-12-03. The reference controls the arrangement, not a new
font/actor scale. All state-changing controls keep shared raised button surfaces.

Main popup: Sound -> supported Notifications -> Other (supported haptics,
language, read-only version) -> platform restore if applicable ->2x2 support/legal
footer (existing required ad-privacy exception retained). Remove the recently
added profile body row; existing account link remains in header, and first-name
entry remains reachable from the header profile tool. Compact96px ON/OFF buttons
use literal English and no redundant state icon, avoiding caption wrapping.

A shared TranslucentPopupPanel style draws the existing popup frame at75% opacity.
Settings no longer paint an opaque full viewport, wood room backdrop or replacement
world. Its height follows its existing capability-dependent content, with a
clipped/scrollable body when necessary; underlying title/lobby/battle remains.

Language modal: equal304px columns, six64px rows (with explicit density-aware
minimum touch height), fixed gap, native flags/aspects and native-script names.
The shared LanguageChoiceSize is a narrowly scoped exception for the user-selected
roomy list; ordinary action dimensions stay unchanged. Globe/title and a real close
button use existing art. All12 command IDs and selection/persistence remain.

No new artwork/resources, actor/gear scale, account schema, receipts or paid clocks.
Continuous F2P remains stopped. Haptic behavior from the prior task is retained;
physical feedback still needs device verification, not a Windows claim.

Final verification: dedicated Debug build passes. Common button/layout/scroll
suite passes, including the spacious language role and light text on the dark
neutral palette. Native settings fixtures pass4 cases each at640x850,640x1408 and
2560x1600 adaptive tablet (12 cases). Actual Core input changes option.language to
English, BGM toggles restore their original state, and all12 country choices have
equal bounds in2 columns/6 rows without clipping. Final screenshots inspected.
Review: output/settings-restored-overlay-20261221/index.html. Default cs.exe was
refreshed from the tested binary when unlocked, with its prior executable archived;
exact status/SHA256 are recorded in build.json. No account files were copied.

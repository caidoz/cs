# Smaller resource-header numbers and account level

The user requested smaller upper-bar numbers so more digits remain visible, and a matching reduction of the account level inside the star.

Runtime scope: `ResourceHeaderLayout.h`, `PortraitGameUi.inc`, `AccountUpgradePresentation.inc`, `Func_Bar.h`, `Func_Bar.cpp`. `OriginalTopbarReview.inc` adds isolated native checks. Bar cells, icon sizes, add buttons, profile/currency/settings commands, reward-flight destinations, resource values, account level semantics, progression, saves and paid clocks are unchanged.

Resource/experience text has a 14-logical-pixel nominal size. An otherwise fitting long raw amount can use 12 pixels instead of switching prematurely to a suffix. Account level uses 12 pixels. A header-only `BarUi::View` opt-in uses measured selected-font widths and bounded text height to overcome the ordinary 22-pixel UI minimum without modifying that minimum or the shared text adapters. Non-header name/region bars and add marks retain their old rendering path.

The former unconditional four-character reduction is removed. Prefer grouped full amounts; if needed, remove grouping, then try the smaller full-number size. Large amounts retain up to two decimal places when they fit, with trailing zeroes removed, before the existing compact fallback. For example, `12,345`, `123456` and `9.99M` remain visible instead of being shortened to fewer significant digits. This only formats a read-only display value.

`tools/lobby/verify_header_numbers.py --exe cs-header-numbers-fit-20261223.exe` passes at 640x850 and 640x1408. Each viewport captures four preceding-build cases and six new cases: levels 1/51/99/100, five/six-digit values, million-scale amounts and maximum gold. It measures actual submitted TTF font scale rather than trusting the requested font size. Maximum observed amount font size is 13.241 logical pixels, long full amounts and levels 11.586 pixels. Both `12,345` and `123456` pass full-value checks, and all existing touch commands remain present in every case. Twenty native captures were produced; the small number, six-digit and level-100 frames were visually inspected.

The first QA pass incorrectly included unchanged `+` captions in the amount-font assertion, and the next compared formatted full amounts without accepting commas. Both checks were corrected to inspect their intended subjects. The six-digit case then exposed a real remaining capacity limit at 14 pixels; its full amount now opts into 12 pixels, and the unchanged check passes. No failing check was bypassed or reported as passing.

Windows Debug build passes, including native HIT and outdoor companion guards. Evidence is under `output/header-numbers-20261223`: `index.html` provides native before/after header crops, `native-results.json` records measurements, `runtime-changes.patch` contains the six authorized files, and `tested-build.json` freezes source/resource hashes. Original full screenshots remain under `output/item-series/runtime/header-numbers-20261223-{850,1408}-{before,after}`.

Frozen test executable: `proj.win32/Debug.win32/cs-header-numbers-fit-20261223.exe`, SHA256 `275d940a7b8851b58fa523861a8461cb767035400f82aa74e0b36bc3839202ba`.

The new task change guard passes with exactly six allowances and no resource changes. It does not refresh the prior release baseline. The cumulative authorized changes still leave the same 54 unrelated paths rejected against `output/three-tutorial-20261223/scope-before.json`; `release-scope-result.json` records that result. The default executable and Android delivery remain unchanged. The continuous F2P campaign remains stopped.

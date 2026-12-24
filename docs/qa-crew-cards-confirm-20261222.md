# Companion collection cards and concise confirmation

User requested a cleaner companion card design, then explicitly requested that tutorial acknowledgements say 확인 instead of 수치 확인. Runtime scope: Func_Graphics.h/.cpp, Func_Menu.cpp, and the acknowledgement caption in RailStoryRuntime.inc. CastleMenuReview.inc and RailStoryReview.inc contain isolated QA only.

Collection cards now use 176x216 faces, three columns at 640px, 228px row pitch, restrained rarity rims, dark name footers and the existing growth bar. Missing companions remain grayscale. Localized names use up to two lines with UTF-8-safe ellipsis for overflow. Native portrait pose, source scale and foot anchor remain unchanged; board, warehouse, reels, rewards and hero cards retain their existing rendering. No resources, balance, ownership, saves or paid clocks change.

The tutorial acknowledgement now says 확인. Its command, geometry and reaction remain unchanged; actual action buttons retain their action names.

Final executable: cs-crew-card-finish-20261222.exe. Native isolated QA covers 640x850 and 640x1408: top/middle/end collection pages, all 64 name layouts, full card touch bounds, and a real Core tap opening existing companion details. Separate guide QA visits crew, returns to equipment, equips the guided glove, captures 확인 and clicks it through Core. See captures.json in output/crew-card-redesign-20261222 and output/crew-equipment-guide-20261222. Earlier experimental captures/logs are retained; narrow four-column cards were rejected during visual review.

Before: output/crew-equipment-guide-20261222/native-850-1797908436426297800/guide-02-crew-menu.png. After: output/crew-card-redesign-20261222/native-850-1797910161648953900/crew-cards-top.png. The former has the guide overlay; both show the same native collection menu. Native HIT and outdoor companion scale guards pass. Continuous campaign remains stopped.

scope-before.json is unchanged from the prior validated build. Explicit per-file allowances include the later user-authorized confirmation caption, QA scripts, this report and launcher. validated-source.json and validated-build.json freeze source, executable and resource hashes.

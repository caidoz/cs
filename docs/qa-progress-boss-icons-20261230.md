# Centered fixed-pitch encounter progress / 2026-12-30

Use native DrawIcon(ICON_SUMMON + npc) portraits for boss points, selecting the explicitly flagged member from the frozen encounter plan. Legacy tutorial uses its existing red-tree identity. Ordinary encounters keep their existing progress dots and reached/current colour. No new artwork or resource IDs.

Pitch stays 420/(15-1)=30px at native 640px width. Rows of 3,5,12,15 points span 60,120,330,420px and are centred at x320; the caption shares that centre. The screen-space header focus bounds enclose the complete 15-point row and native boss portraits while keeping the pause face clear. No encounter data, stats, receipts or clocks change.

Validate the actual Debug client and native supply/battle header rendering. Preserve the manual game window and install its replacement after exit. Continuous balance session -11 refreshes QA/Release builds and resumes the same -08 account/clock after this presentation-only change.

The native SUMMON function uses species-specific foot anchors and a legacy portrait crop, so its visible CMF/crop bounds are fitted and centred on the point. If that old crop excludes an entire large enemy (the legacy final frog), use the same authored icon pose through native DrawCmfDetail centred in the icon box. Source artwork, aspect and enemy identity stay unchanged; all three legacy boss portraits remain visible at 15 points.

Validation: Debug build succeeded; native 640x1408 and 640x850 supply/combat reviews passed. Actual short (3) header and full 15-point header were inspected; spacing stays 30px and final large boss is visible. The separate legacy PortraitGameReview still asserts obsolete 16-cell initial capacity against the current 20-cell grid; its failed logs and incomplete first capture are retained. The 15-point fixture was used for visual capture only, not claimed as a passing legacy geometry audit.

Manual Debug replacement is queued in debug-installation.json and installs atomically after game exit (allow three seconds before relaunch). Session -11 rebuilds QA/Release and resumes the SAME -08 balance account and wall clock; no new reset or balance changes.

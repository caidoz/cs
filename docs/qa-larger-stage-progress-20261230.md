# Readable stage progress / 2026-12-30

Caption scale .95 -> 1.2; ordinary points 10 -> 16 logical pixels; native flagged boss portraits 26 -> 42; connecting rail 2 -> 4, with lighter unvisited rail/points. The exact original 30px reference pitch and centered 3/5/12/15 rows remain intact. The row is 15px farther below the caption and the shared protected header grows to 480x88, containing the larger icons while keeping native turn/feedback ceiling and guide focus bounds coherent.

No encounter identity, stage counts, save/economics/clock, artwork or combat changes. Explicit simulator STOP remains intact; no native simulator or automatic QA is launched. Validation is limited to normal builds and static sizing/placement checks.

Both normal Debug/Release builds passed. Static layout checks passed for 3/5/12/15 encounters: unchanged 30px pitch and centering, 42px boss portraits inside the 480px header, at least 1px neighbor clearance, and separated caption/row bounds. No native simulator or QA was launched. Evidence: output/larger-stage-progress-20261230/static-layout-checks.json and the two build logs/manifests. Matching cs.exe installers only replace binaries after exit; earlier waiting UI installers were superseded.

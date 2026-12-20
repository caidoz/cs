# Diana gun grid and tone, 2026-12-20

The user requested the sword-style star/grid progression and the approved sword design tone for Diana's guns. After built-in imagegen rejected the early10 batch twice, the user explicitly selected: “초기10종은 기존 원화를 유지하고, 전체 그리드와 나머지25종을 먼저 반영”. This is the installed scope.

All35 guns now use1/2-star1×2,3-star1×3,4-star2×2,5-star2×3 and6-star2×4. IDs/stars are unchanged. IDs11–35 have new coarse flat pixel art;01–10 preserve original designs with the new physical/grid registration. Distinct palettes, ornaments and barrel identities remain.

35 board/held textures and35 matching menu icon cells are installed through36 explicit lossless-approved runtime targets. Four-arm and ring boomerangs, all swords and all120 body equipment remain unchanged. Shared scale, native actor contacts, item stats, combat clocks and save format remain unchanged.

Validation:

- Every gun's actual opaque area is smaller than its same-ID sword. Area increases across all35 IDs; drawn height increases inside each fixed envelope. No stretching or footprint-specific runtime scale.
-35 exact published RGBA textures, correct star masks, original legacy alias sizes and opaque grip anchors.
- Original icon atlas pixels outside the35 selected cells match exactly. Other runtime catalog entries and protected gameplay/scale headers match the baseline.
-140 actual old pending attack/save/rotation migrations: frozen queues finish identically, then safe idle migration retains owned IDs, levels, grades, power, resources, RNG and clocks. Base20 and expansions24/28/32/36 remain.
- Win32 dedicated debug build succeeds (`cs-diana-flat-20261220.exe`). Native grid review passes8 pages; exhaustive gun-hand review passes70 captures covering35 identities in both directions and864 native motions per direction/identity. Isolated local QA accounts only, with no real-account reset or grants.
- Existing approved-sword and body-gear validators pass with the separately verified new gun targets explicitly scoped as the later user authorization.
- Standard `cs.exe` build also succeeds. Actual standard-build review passes10 icon pages and6 native held-gun pages. Exhaustive dedicated-build log records58,730 attachment checks with zero failures;70 completed identity/direction audits each traverse864 native motions.

Evidence: `output/diana-flat-v1-20261220/verification.json`, `install.json`, `encoding-proof.json`, `native.json`, geometry executable/log output and build logs. Standard executable target is `proj.win32/Debug.win32/cs.exe`; dedicated QA executable is retained separately. Whole catalog sheet includes actual masks, cell counts and native stars in ID order.

Source prompts, early-output limitation and user-approved handling are recorded in `content/weapons/diana-flat-v1-20261220/README.md` and `generation.json`.

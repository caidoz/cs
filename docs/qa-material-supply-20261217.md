# Free material supply reduction (2026-12-17)

Observed natural F2P campaign day 42: iron/wood approximately 6,950 each, leather/cloth approximately 4,000 each. Recent completed days still accumulated 97..100 leather/cloth and 108..168 iron/wood net per day. Recurring equipment enhancement consumption remains a harness limitation; this adjustment targets the separately identified excessive automatic supply, not gold or upgrade prices.

Authored MATERIAL_PRODUCTION_SECONDS=3600 and MATERIAL_PRODUCTION_TICKS=8 in content/balance.tsv. Previously 600 seconds and 48 ticks. The same eight-hour cap now stores 16 iron, 16 wood, 8 leather, 8 cloth (previously 96,96,48,48): one sixth of previous free production. Collection text now says hourly production. Sub-hour partial progress survives gold-only collections; mixed grants remain atomic and cannot be collected twice.

Owned materials, inventory, committed reward receipts, paid product rewards, expedition rewards, construction/gear costs and the ongoing campaign are preserved. Enemy chests already omit separate material drops; no duplicate removal or inventory reset.

Pure material regression passed: unchanged gear/castle/expedition costs, hourly boundaries, eight-hour cap and one-sixth output. Native fixtures and builds are recorded in output/material-supply-*-build.log and output/material-supply-native.log. The natural campaign account was backed up and paused on day 43 for replacement; intentional process interruptions are not combat losses or proof of required farming time.

Both Debug and F2P builds succeeded. Native production-only review passed at 640x850 and 640x1408 (output/material-supply-native-production.log): costs and exact atomic grants, one-hour partial progress, eight-hour cap and no duplicate collection. The broader legacy expedition fixture failed its separate expedition entry/reward assertion; it is not counted as production validation and expedition behavior was not changed.

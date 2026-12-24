# F2P opening shop input fix (2026-12-24)

The failed campaign is preserved at output/rail-story/f2p-native-reset-one-hour-20261224-103928, including its STOP. Continuous testing was not resumed.

Only tools/balance/build_f2p_native.py changed for this fix. The generated isolated QA overlay waits during RailStory::shopTourActive(), which intentionally returns no action target while browsing the real shop list. It also acknowledges the real FreeChest reaction=1 reminder through its visible nextBox before using the existing Back action. Runtime sources, rewards, tutorial completion conditions and paid clocks are unchanged.

Before: repeated FAIL story target absent at story step 16. After: both isolated checkpoint copies reach story step 18 and DONE rail story review with no FAIL. The shop-resume case replays actual tutorial combat, equipment, paid construction, shop tour and free draw (120.3 seconds). The reminder-resume case completes the existing saved free-chest step (33.2 seconds). Both retain native completion, ownership and duplicate-reward assertions.

Build hashes: output/f2p-shop-fix-20261224/build/build.json. Exact fix scope: output/f2p-shop-fix-20261224/fix-scope.json. Results: output/f2p-shop-fix-20261224/verification.json. Actual native logs and test account copies: output/rail-story/f2p-native-shop-fix-20261224.

The earlier initial transport timeout and delayed wall-clock timer wake are separate evidence; this targeted fix does not establish their cause or claim another successful one-hour campaign.

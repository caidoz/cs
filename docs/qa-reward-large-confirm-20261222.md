# Large full-screen reward acknowledgement

User requested a larger 확인 button on the loot reveal. Runtime scope: RewardPopup.inc, RewardRevealLayout.h and the rewardButton callback in Func_MergeRoulette.cpp. The shared loot/collection footer now uses a centered 304x72 face at 640px width, retaining its original 18px lower edge. Callback and fallback painting use the existing authored-size raised renderer so the short caption cannot shrink the face. RewardPopup's private pointer bounds are the exact same rectangle. The counter moves from 104 to 112px; the card viewport lower edge moves from 110 to 128px for clearance. Native card sizes/art and all grants/reveal timings remain unchanged.

QA-only RewardRevealReview.inc checks 304x72 bounds for 1/3/12/30 rewards and confirms each through real Core input near the new left edge, outside the former small painted button. Existing checks cover aggregation, fixed card scale, automatic reveal ordering, skip-to-summary, first-row visibility and scrolling.

Native runner: output/reward-large-confirm-20261222/review.py. Screenshots/logs: output/item-series/runtime/reward-large-confirm-20261222-850 and -1408. Isolated local accounts are explicitly supplied; continuous campaign remains stopped. Native HIT and outdoor companion guards pass.

scope-before.json is the immutable preceding validated shop-button build. Exact allowances: three runtime files, QA fixture, this report and launcher. validated-source.json and validated-build.json freeze delivered source/executable, native evidence and complete resource hashes. Reward ownership, prices, account formats and paid clocks are unchanged.

# Reward reveal / 2026-12-28

Chest cards use four columns at 640px width, 139.2?192.56px versus 100.8?139.44px (38.1% larger). One-row groups stay centered; incomplete subsequent rows start from the first column. Overflow scrolls.

Initial touch opens the chest and releases one card. Each later completed touch releases only one additional card after the current flip settles. Waiting, cancelled touches and repeated taps during the flip cannot skip cards. During opening only the touch hint appears; there is no fractional counter or confirmation button. Final summary shows confirmation and background taps do not dismiss it. Collection-only reward drops keep their existing automatic animation.

Title uses the shared resource-header bottom plus 16px clearance. Footer clears the native bottom safe inset and the largest 88px selected navigation bounds, plus 16px clearance. Chest base follows this footer; summary hides the spent chest.

Scope: RewardRevealLayout.h, RewardPopup.inc, Func_Gacha.cpp. Native review helpers and QA drivers now tap each card; saved accounts, reward grants, clocks, native assets, font and backgrounds are preserved. Explicit review-only finishReveal helper remains available.

Validation: tools/merge_roulette/verify_reward_reveal.py drives actual Core inputs with unique disposable accounts at 640?1408 and 640?1069 for 1/4/5/12/30 cards. Checks manual release, no autoplay, cancelled/rapid tap behavior, final confirm, scrolling and unchanged account snapshots. Native captures and checks are in output/reward-tap-four-20261228. tools/ui/check_reward_contract.py checks retired flight states remain absent.

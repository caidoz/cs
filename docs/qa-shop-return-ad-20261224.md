# Shop daily chest return and rewarded bronze chest

User requested preserving the shop after the tutorial draw, explaining the daily
refresh, and then requiring the actual top-left Back action. After the daily free
draw is consumed, split bronze chest actions into an advertisement icon on the
left and a narrower existing gold purchase on the right.

Immutable baseline: `output/shop-return-ad-20261224/scope-before.json`.
Allowed runtime files: `RailStoryRuntime.inc`, `RailStoryReview.inc`,
`Func_Menu.cpp`, `ProgressionRuntime.inc`, `ProgressionEconomy.h` under Classes.

The old FreeChest transition forcibly closed every menu. It now keeps the current
shop and advances a presentation reaction after the reward closes. Confirming the
daily refresh reminder only advances to Back guidance; actual Back and menu exit
are required before completion. Existing saved daily-claim state reconstructs the
reminder without another draw or replaying the browse tour.

The bronze ad action uses the original raised button/video artwork and Android
rewarded-ad request/status/callback bridge. Placement 3 shares the existing unique
session token and completion/duplicate/cancellation protections; original currency
placements 0–2 and their daily caps remain intact. Only a valid earned callback
grants one normal tier-0 chest via the existing transactional grant and chest
reveal. It does not debit gold or change the daily free claim. No new ad SDK,
simulated advertisement, paid purchase shortcut or daily cap was introduced.
Unavailable advertisements display a brief notice without granting a chest.

Native isolated Windows fixtures exercise the real tutorial pointer sequence,
reward close, reminder confirmation, Back and shop re-entry at 850 and 1408 heights.
Separate callback checks in these fixtures inject completed/cancelled/failed/
stale/duplicate events into the existing native handler; this is not a real device
ad playback test. Android's existing bridge dispatches callbacks on the GL thread.
Real SDK fill and video playback need a supported configured mobile device.

Model tests: `tools/lobby/test_progression.cmd`, extended placement-3 token checks.
Source/resource/build hashes and captures remain in the output folder. Continuous
F2P STOP, pointer, account, receipts and paid clocks remain untouched.

The first native run (`final-850`) exposed a retained tutorial finger when the
reward modal consumed the original chest press release. Its captures and account
are preserved. The completed-reward transition now releases that interrupted
gesture before enabling the reminder acknowledgement. The final runs use fresh
isolated `delivery-850` / `delivery-1408` fixture directories; no account resets.

The delivery fixture then passed actual reminder/Back and native ad settlement,
but its button geometry assertion ran while the bottom of the list card was still
viewport-clipped. `delivery-850` preserves that failure and its screenshot. The
review fixture now scrolls until both actual action rectangles are fully visible
before checking separation; final proof is `reviewed-850` / `reviewed-1408`.

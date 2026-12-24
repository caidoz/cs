# Shop tutorial browse presentation

User requested a full automatic tour of the existing shop, a pause at its bottom,
then a return to the bronze treasure chest before showing the free-draw guide.

Allowed runtime files: `Classes/RailStoryRuntime.inc` and its isolated native
fixture `Classes/RailStoryReview.inc`. Immutable baseline:
`output/shop-tour-20261224/scope-before.json`.

The tour uses monotonic presentation time, begins at the real list top, moves at
220–420 logical px/s depending on viewport height, holds at the actual content
bottom for 1.2 seconds, and returns to the recorded actual free-draw action.
The guide and pointer are absent and product input is gated until the return ends.
No changes to shop product order, offers, prices, grants, daily reset, paid clocks,
save layouts, art, or the stopped continuous campaign.

Title: 브론즈 보물상자. Explanation: 무료 뽑기를 열어보세요.
하루에 한 번 무료 혜택이 주어집니다.

Native isolated checks cover 850 and 1408 viewports, actual bottom/dwell/return,
unchanged assets during browsing, and the real pointer-triggered daily reward.
Captures, fixture accounts, logs and frozen hashes remain in the output directory.

The initial `after-850` fixture recorded its comparison before the deferred shop
entry and fresh-account initialization had settled, then stopped on an asset
comparison failure. It is retained with the first frozen build. The final fixture
waits for initial lobby setup and snapshots after actual shop entry; snapshots are
written verbatim for comparison. Runtime also waits for the shop opening animation
before recording the return target. Final runs use `final-850` / `final-1408`.

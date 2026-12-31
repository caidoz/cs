# Lobby proportions - 2026-12-29

User request: restore action names above their faces, reduce action widths, raise common button height, place the castle-name plaque under the hero, rebalance the resource header, align right offers with mailbox, and remove bottom navigation captions.

At native 640x1408: adventure width 400 -> 267, height 72 -> 80; both utility widths 280 -> 140 and height 64 -> 80. Titles use the existing shared above-face renderer. Utility faces use the same caller-sized role as adventure so actual paint/input remain identical. Titles are adventure-start, resource-production and expedition in Korean. Utility row moves up to retain the title gap. Compact portrait uses a shorter dock and a lower action stack to avoid the castle plaque.

Castle plaque top follows actual lobby hero foot minus 16 logical pixels, including camera movement. Header cell widths become star 113 (+21), gold 181 (+21), diamond 112 (unchanged), energy 86 (-42). Amount font 14 -> 17, fallback 12 -> 14; level font 12 -> 14. The narrowed energy cell uses a compact lightning glyph and preserves its complete amount and plus action. Recovery timer retains its separate 128px label.

Right offer icons use the same 80px column and center as mailbox. Only lobby captions lose the package suffix; catalog/detail product identities stay intact. Bottom dock removes captions, enlarges the normal icons to 76/80 logical pixels and lowers their center by 4px. Existing selection weighting, locks and actions remain.

Runtime scope: MergeCastleLobbyRebuild.inc, CastleVaultCollect.inc, PortraitGameUi.inc, ResourceHeaderLayout.h, LobbyLiveOps.inc, UiButtonControls.inc. PortraitGameReview.inc adds an isolated native lobby capture. No account, economy, reward, admission, receipt or calendar changes.

Evidence: output/lobby-layout-20261229; isolated native captures in output/item-series/runtime/lobby-layout-final-20261229-{1408,850}. Build retains existing compiler warnings; protected castle structure/art and runtime asset checks pass. The shipping process keeps its loaded executable until normal exit; tested replacement can be installed after that exit without touching the account.

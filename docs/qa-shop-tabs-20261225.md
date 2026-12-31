# Three shop categories

User request supersedes the December 23 unified storefront: first tab contains treasure chests and permanent grid expansion, second contains currencies, third contains packages. Research used Brawl Stars' section tabs and Clash Royale's separation of resource purchases and offers:

- https://supercell.com/brawlstars/en/blog/release-notes/release-notes-april-2026/
- https://support.clashroyale.com/hc/en-us/articles/49484957630619-Information-About-Discounts-Offers-and-Drop-Rates
- https://www.deconstructoroffun.com/blog/2024/2/11/brawl-stars-to-the-moon

Production scope is exactly `Classes/ShopRuntime.inc`. QA scope is `Classes/ShopStorefrontReview.inc`. Immutable baseline: `output/shop-tabs-20261225/baseline.json`. Existing unrelated workspace changes are included in this baseline and preserved.

The fixed tab row uses the shared raised renderer, existing chest/gem/package artwork, 56-pixel equal touch targets, gold selected state and a gold selection marker. Visual order is Gear / Currency / Packages; existing numeric catalog IDs remain Gear=0, Packages=1, Currency=2 to preserve existing shortcuts and pending-action indicators. Each tab draws and scrolls its own products. Product detail/back retains the selected tab and saved list offset. Direct package/currency shortcuts now select the appropriate tab without a unified-list scroll jump.

The first tab retains the merchant artwork and two treasure recommendations; starter package recommendation moves into the package category. The existing `ProgressionUi::gridOffer` and grid detail/purchase handlers restore permanent grid access in the first tab. Free daily currency supply and optional currency advertisement offers accompany the second tab. Existing chest, currency and package purchase handlers, prices, grants and receipt rules remain unchanged. No assets are added or modified.

The old unified list called `ProgressionUi::refresh()` through its supply section on every draw. After splitting that section into the currency tab, this existing daily/season synchronization must still run on every catalog draw. The failed detail/back account comparisons before restoring that call are preserved under `attempt2-daily-sync-1408` and `attempt2-daily-sync-850`; the semantic asset comparison remains strict.

Native review uses isolated local accounts at 640x1408. The pre-change storefront screenshot set is captured with the frozen December 23 storefront executable. The new review drives real Core taps on all three tabs, real list drag, recommendation jumps, pass detail/back, the final energy offers, grid detail/back and final shop exit. Wallet, inventory, ownership and receipts are compared throughout. A first QA attempt tried to scroll downward after the shorter first tab was already at its bottom; its failure is preserved in `attempt1-drag-at-bottom`. The corrected fixture starts its real drag from the top and keeps the scroll assertion.

Tutorial regression separately exercises actual free draw, reward return, reminder, explicit back completion and advertisement settlement. The unchanged real-time tutorial tour now traverses the first category's actual extent and returns to its free chest. Continuous F2P and its STOP remain untouched.

Review artifacts and final native results: `output/shop-tabs-20261225`. Source/resource/executable hashes are recorded in `tested-build.json`. Android/CDN publication is outside this change.

The initial Python runner counted only `0*.png`, excluding the new tenth and eleventh captures even though every native assertion had passed. Those complete native logs and images are retained under `attempt3-all-native-pass-runner-glob-*`. The runner now counts two-digit capture names and still requires all eleven native images.

Final results:

- Windows Debug build passes, including shared button contract, native HIT, outdoor companion and all 960 castle room-frame guards.
- `python tools/lobby/test_shop_catalog.py --shop-only`: prices, currencies, expected gold sink and catalog purchase guards pass.
- `python tools/lobby/verify_shop_tabs.py --exe cs-shop-tabs-20261225.exe`: 640x1408, eleven captures and all native checks pass.
- Same native review with `--height 850`: eleven captures and all native checks pass.
- `python output/shop-tabs-20261225/verify_tutorial.py tutorial-final cs-shop-tabs-20261225.exe`: all tutorial and ad-settlement checks pass; native browse duration 1.185 seconds.
- Exact release scope check passes against all 910 immutable baseline files with only the production and QA files named above allowed.

Frozen executable: `proj.win32/Debug.win32/cs-shop-tabs-20261225.frozen.exe`. The user's already running `cs.exe` process was left open and its executable was not overwritten. The change is installed in source and the separately validated build; `output/shop-tabs-20261225/index.html` shows actual native frames and the before/after comparison.

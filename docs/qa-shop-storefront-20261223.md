# Unified shop storefront with a woman merchant

User request: remove the shop tabs, group the small catalog into one scrolling list with named category ribbons, add an illustrated header and a woman shopkeeper like the other menus, and feature recommended products.

The runtime change is confined to `ShopRuntime.inc` and registration of one new banner. `CastleMenuReview.inc` and `ShopStorefrontReview.inc` provide isolated native QA. The selected original and full built-in generation prompt are in `content/shop-storefront-v1-20261223/README.md`. Production master: `asset_library/production/shop-merchant-banner-v1.png`; runtime: `Resources/res/shop-merchant-banner-v1.png`. The approved catalog, generated image allowlist and resource manifest add exactly this one asset. Removing that entry reconstructs the preceding catalog hash, accounting for Windows CRLF; removing its allowlist line also reconstructs the preceding hash. Existing runtime assets remain identical.

The scroll body starts with the original 3:1 travelling-shop illustration and an adult woman merchant. Titles and copy are rendered separately, not baked into the asset. Category ribbons divide recommendations, treasure chests, daily supply, season passes, growth packages, diamonds, gold and energy. There are no tab paint calls or tab hit rectangles. The old stable category IDs remain compatibility anchors for existing currency/package entry points, which now scroll the unified list to the appropriate section.

Two recommended previews use existing catalog data. The bronze preview shows the existing free state or its actual normal price. The second preview uses the visible unowned starter package, otherwise the existing crystal chest. Both raised 176x48 actions say 상품 보기 and only navigate to the actual offer. They never purchase or claim, and do not duplicate purchase buttons/SKUs. No new price, discount, reward, scarcity timer, merchandise or store availability is introduced. Existing product cards, receipts, purchase confirmation, stock/ownership gates, unsupported ads and release feature controls retain their paths. The existing chest transaction/grant/receipt implementation remains byte-for-byte unchanged.

Validation:

- `python tools/lobby/test_shop_catalog.py --shop-only`: chest costs, currency roles, expected gold sink and purchase guards pass.
- `python tools/assets/runtime_assets.py check`:1458 exact approved flat runtime files pass; only the requested banner is added.
- `python tools/lobby/verify_shop_storefront.py --exe cs-shop-storefront-final-20261223.exe --height 850` and1408: nine native captures each pass. Actual Core input exercises both recommendation jumps, a vertical drag, a pass detail and back, restored list offset and one final shop exit. The list reaches the final energy offers; semantic wallet, inventory, progression ownership and receipt state remain unchanged. No products are bought or rewards claimed in this UI review.
- The merchant/recommendation frame and package category were visually inspected. The initial recommendation buttons inherited the shared medium minimum width and overhung their cards; their final explicit176px geometry now fits inside each card and was recaptured.
- Windows Debug passes, including native HIT and outdoor companion guards. No actor/gear scale, source legacy artwork, battle model, balance, account, save format or paid clock changes. The continuous F2P campaign remains stopped.

Review: `output/shop-storefront-20261223/index.html`. Tests/captures: `native-850` and `native-1408`. Scoped source patch: `runtime-changes.patch`; source/resource hashes: `tested-build.json`.

Frozen test executable: `proj.win32/Debug.win32/cs-shop-storefront-final-20261223.exe`, SHA256 `cda7b05d2262958c1e976cc2dec6c68d577e1148efb0083bbe7f50987b6bc0a5`.

The recorded compiler include revision exactly matches the task baseline plus the authorized files and new banner registration. After the executable was built at11:25:09, unrelated edits appeared in CrewStrategyTutorial.h, CrewStrategyTutorialRuntime.inc, Func_MergeRoulette.cpp and QAPvpPlay.inc. `workspace-drift.json` records these later edits separately; they are not merged into the tested-input manifest or restored over another task. The final workspace scope check is blocked. The original release baseline is not refreshed, and the default executable/Android delivery are not replaced or published.

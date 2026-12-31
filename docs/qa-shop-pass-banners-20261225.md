# Two-column shop and illustrated pass banners

User requested two products per row and new horizontal illustrated artwork for every pass, including the adventure breakthrough pass. Product rewards, prices, eligibility, claims, ownership, receipts and clocks are unchanged.

Exact production source scope:

- `Classes/ShopRuntime.inc`: two-column treasure/currency/package layouts; two-column package reward summaries; five-banner integration in package and monthly owner views; local monthly shared-header clearance.
- `Classes/ProductPresentation.inc`: five new 3:1 banner assets and the seasonal banner renderer. Non-pass product banners retain their existing path.
- `Classes/ProgressionPassView.inc`: reserve the new 576x192 seasonal illustration and move the progress/list origins accordingly. The two reward tracks and their two-column reward chips, tiers, amounts and claims remain unchanged.
- `Classes/ProgressionRuntime.inc`: optional advertisement-offer columns, set to two by the shop only. Other callers retain the original default of three and their exact heights.
- Generated `Classes/ApprovedRuntimeImages.h` and the explicit `content/runtime-assets.json` registrations.

QA-only source: `Classes/ShopStorefrontReview.inc`. Immutable 911-file baseline: `output/shop-pass-banners-20261225/baseline.json`. Exact per-file release-scope checks keep the prior castle/actor/skill and continuing-account changes intact.

Five original banners were generated with the built-in image tool using the existing merchant illustration as the visual reference and the original Robin sprite as an identity reference for the adventure art. Subjects: adventure captain/map, companion collection cards, boss victory trophy, growth supplies and energy supplies. Full generated originals are 2172x724. No lettering, prices or interactive chrome are baked into the artwork. UI rendering preserves native image aspect; live labels remain separate. Work originals and full prompts are in `asset_library/work/shop-pass-banners-20261225`; runtime masters are approved as `res/pass-banner-{adventure,companions,boss,growth,energy}-v1.png` through the asset tool.

The three obsolete unused v2 seasonal art approvals were retired as part of replacing pass artwork. Their original production masters remain intact and their former staged copies were moved, byte-for-byte, into `asset_library/work/shop-pass-banners-20261225/retired-runtime-copies`. Existing v3 seals remain for prior frozen builds. All other prior asset bytes are unchanged. The 200 MiB res budget and frozen castle contour/master hashes are not widened or refreshed.

The whole-catalog lossless optimizer initially selected encoded copies for eleven old PNG approvals. Those non-task approvals were restored byte-for-byte before staging. `catalog-existing-check.json` reconstructs the exact original catalog hash before the five additions and three explicit retirements; `existing-assets-preserved.json` records all 1491 prior staged hashes. The global optimizer implementation is restored unchanged. Only the five selected new banners use new exact-RGBA lossless encodings; no artwork is resized or repainted by code.

The first native render passed functional navigation but visual review found that the legacy monthly body origin overlapped the header at tall-phone safe insets. The final monthly origin compensates only for that actual header clearance, keeping the footer at the same position. The first render captures/results remain under `first-render-after-1408` and `first-render-after-850`.

Native QA uses separate isolated accounts, never the continuing gameplay account. Monthly owner screens use explicitly prepared entitlement fixtures because those products are retired; no new sales or production entitlements are created. The review covers all three current seasonal passes and both retained monthly-owner views, first/last reward, actual Core drag, actual back, restored catalog offsets, all six gem and six gold products, and unchanged semantic wallet/inventory/ownership/receipts. Seasonal details are opened through the actual catalog controls; retired monthly bodies are opened by their existing native view entry and then tested with real scrolling/back. The original renderer is reproduced with external before-source copies, without reverting production files.

Builds and native evidence are under `output/shop-pass-banners-20261225`. Source/resource/executable hashes are frozen in `tested-build.json`. Review gallery: `index.html`. No Android/CDN publication is performed.

Final results:

- Windows final build and immutable exact release scope pass, including original native HIT/outdoor and 960 castle room-frame guards.
- Before 640x1408, final after 640x1408 and final after 640x850 each pass all five view/scroll/back cases with 15 native captures (45 final comparison captures).
- Final monthly back-button pixels exactly match the preserved before header region; the new banner no longer paints over the shared back face. Both monthly owner pages pass this native pixel comparison.
- Every pre-task asset's staged bytes remain equal to its frozen hash, including the three explicitly archived old v2 pass copies. The exact original catalog is reconstructable and the original 200 MiB budget is retained.
- The existing three-tab tutorial overview/free-draw/reminder/back/ad-settlement regression passes on the final binary; real overview duration is 4.452 seconds with the enlarged two-column catalogs.
- Frozen final executable: `proj.win32/Debug.win32/cs-shop-pass-banners-final-20261225.frozen.exe`. The continuing QA account is resumed on this verified binary, without a reset, funds, ad grants or clock overrides. The earlier phase49 normal native exit/no-completion evidence is archived and retained; the resumed phases continue the same save. `continued-build-switch.json` records the saved account hash and build change.

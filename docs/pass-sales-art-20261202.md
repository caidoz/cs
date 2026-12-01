# Pass merchandise and attendance separation

Monthly attendance is free lobby content, opened from the existing monthly-attendance shortcut. The package catalog no longer advertises or links to it. The two paid monthly supply subscriptions remain separate products.

The package tab leads with three complete 512 × 128 illustrated pass banners, followed by a shared action button showing the product name and live/fallback KRW price. An active pass instead labels its action as active and opens its reward track. The same banner appears at the top of that pass's reward track. The ordinary shop room and recommendations remain in the treasure/currency tabs.

Selected runtime artwork:

- `res/pass-sale-adventure.png`: blue/gold chest and equipment cards.
- `res/pass-sale-collection.png`: teal/gold chest with Robin, Diana and Maxx cards.
- `res/pass-sale-boss.png`: red/purple epic chest and boss-themed equipment cards.

Collection identities are explicit: Robin carries a large club, Diana has two short pistols and her trademark doll, and Maxx carries the gold/white winged boomerang. Laura was removed from this banner following the user's correction.

The images are marketing illustrations, not replacements for cardBg.png, game items, castle exteriors or canonical currency icons. Prices and numerical rewards remain outside the artwork. Existing reward-track free/premium columns and actual grants are unchanged.

## Artwork workflow and prompt set

Generated with the built-in image generation tool. Sources, selected-image manifest and export script are retained outside the runtime tree under `asset_library/work/pass-sales-20261202/`. Selected production masters are `asset_library/production/pass-sale-{adventure,collection,boss}.png`. Runtime IDs are explicitly approved in the asset catalog. Export preserves every subject and the source aspect ratio using nearest-neighbor containment with quiet side gutters; all final canvases are 512 × 128.

Common generation prompt: final Castle Survivor shop advertisement, ultra-wide 4:1, 512 × 128 logical pixels; chunky SNES painted pixel art with sharp square clusters; simple dark treasury backdrop; a large treasure chest and three fanned reward cards dominate the composition; rich premium colors and a few pixel glints; no text, prices, buttons, UI frame, currency symbols, coins or diamonds; no realistic scenery.

Adventure variation: royal blue/gold open equipment chest, cards depicting winged boomerang, helmet and club, recruitment scrolls and crafting crystals, amber lighting.

Collection variation: emerald/teal/gold recruitment chest and character cards. Final identity edit uses the existing Robin, Diana and Maxx illustration resources as references: purple-haired Robin with red scarf/armor and golden wooden club (never a sword); green-haired Diana in feathered purple hat with two pistols and visible red/brown doll; silver-haired Maxx in teal/gold coat with the gold/white winged red-gem boomerang. Retain the treasury, scrolls, chest and pixel style.

Boss variation: dark armored purple/gold epic chest, cards depicting horned helmet, red-gem cannon and angular dark armor; restrained dark room with vivid red/purple reward lighting, no anatomical heart.

## Validation

The native progression review checks the actual package touch targets: a pass offer is present and the monthly attendance route is absent. It also opens monthly attendance from the lobby and verifies real claims, claimed stamps, all three pass tracks, prices, growth purchase states and reward guards at both supported review heights. Inspect the captured catalog and pass detail images as well as automated results.

# Shared reward icon cards

`DrawRewardIconCard` in `CurrencyArtwork.inc` renders reward artwork with a dark outline, then a centered outlined quantity underneath. It never registers input. Set `cardFrame=false` to omit the outer information-card frame; icon outlines and the quantity remain visible. Gold, blue diamonds and energy reuse the canonical currency sources. Chests and materials use their existing artwork with the same outline and sizing rules.

`DrawItemCard` exposes an optional final `cardFrame` argument (default true). Its false mode delegates to this compact reward renderer instead of drawing the illustrated item-card background. Currency cards also use the shared icon/quantity presentation in chest and common reward reveals. Equipment/companion full cards retain their existing backgrounds, rarity frames and complete-front flight presentation.

Sizing: at most 64 pixels of artwork, fitted proportionally within the available width and height; 4 pixels between artwork and quantity; 16–24 pixels reserved for the number; the combined block is centered in the supplied rectangle. The optional outer frame uses a quiet solid fill and a 2-pixel border. No new raster assets or currency variants.

Consumers: pass rewards, product total rewards, hero-growth milestone rewards, monthly subscription before/after and pending rewards, monthly attendance tiles, daily advertisement rewards, lobby offer rewards, and currency reward cards in common/chest reveals. Payment buttons and the HUD keep the separate shared action-button/topbar layout.

Pass reward panels are 216 × 160 with up to three columns and two rows, spaced at 192 pixels vertically. Quantities remain under their own icons, including chests and materials. Growth milestones scroll within a bounded region so larger reward icons do not collide with purchase/claim actions. Product totals reserve 80 pixels; subscription comparisons reserve 64 pixels per row and their panels grow accordingly.

Validation: native progression and currency-shop reviews at heights 850 and 1408; chest-size/reveal review; shared button contract. Review the actual pass, growth, attendance and chest screenshots as well as claim/purchase guards.

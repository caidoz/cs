# Equipment screen cleanup

- Locked heroes retain their positions and render in grayscale. Hero stats and worn equipment remain in the main view; its redundant hero-detail entry is removed.
- Empty equipment slots use a plain dark empty frame, without card-room artwork or a plus glyph.
- Inventory equipment uses one artwork box and the same shadow path for all types. The weapon-only 1.3 multiplier and weapon-only shadow flag are removed. Existing item-series visible bounds normalize artwork without stretching its aspect ratio.
- Main inventory and hero-strip gestures capture pointer down, cancel activation after an 8-pixel drag, and dispatch only a matching tap on release. Tutorial input retains its existing dedicated handling.
- Lobby equipment detail reuses the existing equipment-specific panel: full actual attributes/options, current enhancement, next value and required/owned hammers. Generic mode/page tabs, hero skill information and unequip actions are absent.
- Basic actions are equip and enhancement through the shared button renderer. New protection locks are not offered here; previously protected items retain a clearly named “판매·합성 보호 해제” action so protection cannot become inaccessible.
- The existing main-screen bulk merge and sell actions remain. No second merge menu was created.

Enhancement reuses `itemUpgradeHammer` and its six purchasable steps. Cost lookup checks bounds, and the transaction validates the inventory index, ownership, balance and save conflict before charging. Equipped copies update by physical item ID across persistent hero equipment and live objects; matching item type/artwork does not identify the same item.

Native equipment validation at 640×850 and 640×1408 covers option scrolling, exact-instance equip, duplicates, enhancement charge and equipped stat propagation, insufficient hammers, maximum-level guards, invalid index, inventory drag and tap. Screenshots include the main inventory and simplified detail. All action surfaces retain the shared button contract.

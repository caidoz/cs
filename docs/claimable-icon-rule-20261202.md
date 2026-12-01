# Claimable icon feedback

`DrawUiClaimableFrame` in `UiButtonControls.inc` owns the shared visual: a thin stepped gold rim, a short warm trail and a white moving highlight, making a complete circuit every 2.4 seconds. It preserves alpha/color/grayscale state and uses existing clipped pixel primitives. No new image assets, bloom, static decorative frame or UI hit target.

`UiAction::Button::claimable` enables this feedback around the primary icon inside the sole shared button renderer. The effect respects the pressed position and is suppressed for disabled buttons. Content-only pass banners and growth-package illustrations call the same visual helper; icon painter callbacks still paint artwork only.

`ProgressionHasClaimable(view)` evaluates the same thresholds, claim bits, entitlement and current season/day as the actual claim handlers, using a copied state so an availability check cannot grant or reset anything. `ShopHasClaimableSupply()` shares the daily-supply calculation with actual monthly claims.

Live lobby entries covered: monthly attendance, three specialized passes, monthly supply icons, the aggregate pass entry, hero-growth entry and the treasure entry's daily free chest. Preview-only/unimplemented offers and instant-delivery purchases have no unclaimed rewards and do not glow. Free pass rewards do not require purchase; premium rewards do. Shop pass banners, growth illustrations and recommendations use the same state and effect.

When a pass, hero-growth or free-chest shortcut glows, tapping it opens the matching live reward view directly. The aggregate entries use the first currently claimable track rather than a stale proposal preview. Monthly supplies retain their before/after claim popup.

Validation: `tools/ui/verify_reward_ready.py` compares actual native moving rim pixels before claims and their disappearance after real attendance, free-pass, growth, monthly-supply and daily-chest claim handlers, at 850 and 1408 heights. It also checks locked premium gating, retroactive owned premium rewards and read-only availability queries. Run the shared button contract and disabled-artwork review after renderer changes.

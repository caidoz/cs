# Slightly larger battle-card rank badges

Increase the common `portraitRankBadge` face from 32x18 to 38x22 native pixels, its existing star glyph from 9px to 11px, and the existing image-number zoom from 0.40 to 0.48. Keep the same lower-right anchor and margins. Fit unusually small preview boxes proportionally so fixed narrow callers do not overflow. Normal battle-deck and supply cards receive the full approximately 20% increase.

Only badge presentation changes. Preserve equipment/companion artwork and actor scale, card footprints, actual stars, rarity, typography source, accounts, saves and clocks. Existing native six-rarity portrait fixture supplies visual checks under `output/rank-badge-size-20261231`; continuous play remains stopped.

Debug and Release builds passed protected-art validation. Existing six-rarity native review passed at Debug 640x1408 and Release 640x850, covering equipment and companions at every star. Viewed the actual battle-deck capture and enlarged inspection crop: numbers and badge are larger and remain inside their occupied cell. Existing equipment-link lines retain their original drawing order. `git diff --check` passed. No new behavioral tests or resource generation were added for this presentation-only change.

# Compact resource header ? 2026-12-18

Follow-up correction: the procedural rainbow shield was rejected. The header now uses the original native `ICON_SHIELD` silver shield at 36 logical pixels with `solid=0`, retaining its artwork and removing the added white stroke. The original procedural-rim entry below is historical and superseded.

- Settings-adjacent shield uses a compact 30?32 logical-pixel silhouette with a seven-color rim and no white border; existing siege-shield command and touch area remain.
- Gold, diamonds and energy each keep an independent frame with icon, amount and purchase shortcut on one row. Shared coin-flight destination follows the moved gold icon.
- Account header uses a star, current level and yellow growth-star meter. Requirements below 100,000 show current/required; larger requirements show compact current while preserving the actual progress ratio. MAX remains explicit.
- Tapping the account meter opens the existing account page, which now contains the profile photo/name. Reward transactions and save layout are unchanged. Star flights end at the new header star.
- Windows Debug build passed. Isolated account-level review captures cover levels 1/2/100 and reward acknowledgement at 640?850 and 640?1408. This is Windows UI evidence, not iOS device certification.

Evidence: `output/header-ui-build.log`, `output/header-ui-review.log`, `output/account-level/850/`, `output/account-level/1408/`.

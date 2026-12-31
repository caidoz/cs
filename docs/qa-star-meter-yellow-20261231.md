# Visible yellow account-star meter

The account meter already calculated current-level stars divided by the next-level requirement, but used a blue fill beginning underneath the left-overhanging star. At displayed level 1, the requirement is 300 stars: 20/300 is 6.67%, whose short initial fill was covered by the star artwork.

Use the same shared `BarDraw` renderer with a yellow `0xF4C542` fill. Add an optional `progressInset` presentation parameter so this meter starts filling at the existing visible number lane, after the star artwork. The default zero inset preserves other resource/material meter geometry. Keep the current-only amount caption, star level, header dimensions/touches, reward-flight destination, animation interpolation and full/max behavior.

No progression thresholds, earned stars, account state, awards, saves or clocks are changed. The isolated original-header review adds samples of 0/300, 20/300, 150/300 and maximum level under `CS_STAR_METER_REVIEW`. Evidence belongs to `output/star-meter-yellow-20261231`; continuous QA stays stopped.

Validation passed: Debug and Release Win32 builds, protected artwork validation, native Debug 640x1408 and Release 640x850 original-header reviews, all four captures per review and existing profile/currency/settings touch checks. Viewed the 20-star native capture and a four-state inspection strip. Framebuffer measurements beyond the star (x56..120) found 0, 94, 657 and 1,258 yellow pixels for empty, 20, 150 and MAX in both configurations, accounting for the tall viewport's header inset. The respective fill extents are empty, x56..59, x56..87 and x56..119. `git diff --check` passed; only isolated fixture processes were closed.

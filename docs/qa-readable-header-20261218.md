# Readable resource header ? 2026-12-18

The displayed account level is centered inside the original star, using the shared dark text palette for contrast. The yellow progress meter is28px high and stays vertically centered in its56px frame, including during upgrade flights. Large requirements (>=1000) show current stars only; actual current/required arithmetic and fill ratio remain unchanged.

ResourceHeaderLayout.h is the shared source for frame boundaries, glyph positions, text areas and the star target. Resource frames now reserve more number space; nominal28px counters use34px text rows and stay on one line. Full comma-separated values are kept where they fit, then exact ungrouped values, then the existing compact K/M/B/T representation when necessary. This is display-only; wallet amounts and shop/energy accounting are untouched. Compact unit strings use the common numeric single-line text path.

The profile and resource touch frames and coin/star flight destinations follow the same geometry. Growth-star flight size/timing are preserved; its offset now uses its actual icon half-size to land at the star center.

Validation:
- Debug Win32 and separate cs.f2p-readable-header-20261218 QA builds passed; final QA input hashes match current client sources.
- Native header proof passed at640x850 and640x1408: displayed levels1/51/99/100, short values,1million,9.99million and maximum gold; eight captures. Actual raster checks verify level ink lies centered inside the star, the meter's vertical center is38px from the viewport top and resource ink remains readable/single-line. Existing profile, gold, gem, energy and settings commands remain present.
- Account-level boundary/menu/retained-state reviews passed both heights, including Lv100 and reward acknowledgement.
- Actual equipment/hero/castle upgrade-star transactions, flight/celebration, Core confirmation, duplicate-release guards and cold-restart checks passed in an isolated account.

Evidence: output/irregular-restore-baseline/header-readable-*.log; output/item-series/runtime/readable-header-{850,1408}/; output/account-level/; output/upgrade-stars-1797584551002901600/.

Original natural F2P account was safely handed off after actual phase05924-day059-combat completed, with no reset or account replacement, then resumed on the new executable. Actor scale, board shapes and combat clocks were not changed by this header work.

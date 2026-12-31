# Rejected supply drops mark their release cells

When a drag is rejected in supply preparation, retain a 650ms transient red outline at the intended release position. Grid drops outline the actual occupied footprint cells, including rotation and the current grid projection; scrolling reprojects the same cells. Outside-grid rejection uses a small marker at the release point. The existing board clipping and safe input geometry remain in use. Successful placement and reopening clear the marker; cancellation does not create one.

The existing rejection path already uses M_ERROR. Keep its single sound request instead of duplicating it in the renderer. Its approved resource is res/sfx-ui-denied.ogg, matching asset_library/production/sfx-ui-denied.ogg and its 0.34-second mono 32kHz master. Respect effect mute, existing voice priority and repeat suppression. No sound is generated or added.

The focused native review uses actual Core drags for occupied cells and for a legal empty cell with all five supply points used. It checks unchanged formation/supply, live target-cell feedback, exactly one sound request and natural outline expiry. Diagnostic accounts are isolated. Preserve inventory, admission, owned assets, saved run journals, clocks and continuous campaign STOP.

Evidence and build/install hashes: output/supply-drop-denied-20261231.

Verified Debug 640x1408, Debug 640x850 and Release 640x850. All three actual Core-input runs passed occupied-cell rejection, full-supply rejection, unchanged formation/supply/assets, one sound request per failure and natural expiry. Actual screenshots were inspected: the red border surrounds the intended empty cell for supply shortage and the occupied release cell for collision. Existing valid drag/cancel/ordinary-tap checks also pass. Protected source-art staging passes; no image/audio resources were added or changed.

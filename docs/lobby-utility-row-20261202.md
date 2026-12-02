# Lobby utility row

Castle income and expedition already shared the same requested top Y=240 and height=48. Both now use Y=252 and height=52 in 640px logical coordinates: move the two buttons and their shared-renderer titles up 12 pixels, and add four pixels of vertical thickness. `LobbyUtilitySize` preserves the authored 52px height instead of rounding it to the general 8px grid and shifting the drawing away from its input rectangle.

The castle nameplate's old number was `run.stage + 1`, a castle-list ordinal. It was unrelated to individual part upgrade levels. The nameplate now shows only the castle name. The separate map/stage/wave progress bar remains.

Native verification reuses the settlement/lobby review at 850 and 1408 heights, checks identical utility-row top/height and clearance above Battle Start, and captures the rendered lobby. The shared button review covers ordinary sizes and disabled rendering.

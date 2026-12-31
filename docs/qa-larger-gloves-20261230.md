# Larger glove artwork / 2026-12-30

The first glove grid image paints only 183x182 of its 256px canvas, while its dedicated icon paints just 157x164; the shared compact native grid calibration further reduces it. This left it noticeably smaller than neighboring boots.

A shared NativeGearIcons::DisplayZoom enlarges glove-family grid artwork by up to 1.35x, limited by 96% of the actual available width/height using the original opaque bounds. Grid gloves center on those bounds even outside the battle deck. Rotation swaps the fitting dimensions. Existing crops, clipping and aspect ratio remain intact; large upper gloves fit rather than lose fingers beyond the rim. Other equipment, actors, source PNGs/atlas cells, footprints, badges, stats, ownership, saves and clocks are unchanged.

Explicit USER STOP remains active. Validation uses source-bound/geometry checks and normal builds only; no simulator or campaign is launched.

Latest user steering: reels distinguish equipment vs companions, then use the same zoom within each category. Removed the proposed glove-only dedicated-icon enlargement before installation. The final change affects grid artwork only; DrawItemSeriesInBox and the existing roulette icon size path remain unchanged. Interrupted pre-correction build logs are preserved.

Static checks passed for all 24 glove source PNG opaque bounds and four rotations (96 cases): enlargement fits 96% of the 49px native display box with no source/aspect edits. The first glove grows from approximately 33px to 44px on the board; large upper gloves cap before clipping. Static source checks confirm the common equipment reel scale is unchanged and there is no glove-only override in the dedicated icon painter. Evidence: output/larger-gloves-20261230/static-artwork-checks.json.

Both corrected normal Debug and Release builds passed. Matching installers only replace their cs.exe after exit and never launch a game. No account/paid queue changes and explicit simulator STOP remains intact.

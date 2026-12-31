# Reward frame and large swords / 2026-12-28

DrawEquipmentCollectibleCard lower label band now uses the identical inner inset as DrawIllustratedCardFrame (edge+p), keeping the colored rim intact. Previously3?scale encroached onto the5px side rim. Scale, artwork, item data, grants and inputs unchanged.

Equipment cards currently use bounded GridItems artwork with uniform fit; GetItemIcon is the fallback. Original baseline had an icon route. Isolated native fixtures show real details1/19/25/34 (Longsword, Giant Sword, Reaper Scythe, highest Sovereign Sword) at640?1408 and640?1069. Core reveal/confirm tests passed. All eight upper/lower outer rim strip comparisons passed. Current card front rasterizes to125px from126px logical width due integer conversion; sampled side strips follow actual rasterization.

Native gallery, checks, source/executable backup and installed executable hash: output/reward-frame-swords-20261228. No QA account resets outside unique disposable fixture accounts.

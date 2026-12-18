# Held tree sword proportions (2026-12-17)

User identified the whole-tree sword (zero-based sword detail 20, w0_21). The shared grid artwork is square, but DrawSwordAtHand forced it into a 32x96 held canvas. This squeezed its crown/trunk width to one third.

The held tree sword now retains the texture aspect ratio at the existing 96px logical height, resulting in 96x96 before pose scale. The same normalized grip pivot, rotation, mirroring, pose timing, texture and native contacts remain. Board footprint stays 1x3; no weapon damage, inventory or saves change. Other sword display sizes are unchanged.

Native fixture CS_TREE_SWORD_REVIEW draws the actual equipped hero in idle/attack poses on both sides, alongside the unchanged board icon. Shared-sword regression distinguishes this explicitly requested held-tree proportion exception from the remaining 34 swords.

Debug and F2P builds succeeded. Native equipped hero captures passed at 640x850 and 640x1408; inspected the 850px capture for crown/trunk proportions and mirrored grip alignment. Evidence: output/tree-sword-native.log and output/item-series/runtime/tree-sword/850/1797519242715816300/tree-sword-native-poses.png.

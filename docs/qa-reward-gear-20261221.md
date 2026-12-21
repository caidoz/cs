# Reward equipment preview

The reward popup used GetItemIcon's legacy 32px atlas cells. Long sword detail 1 therefore retained the old thin diagonal sword instead of the approved grid_items-grid1.png artwork. The `+0` badge was a literal enhancement argument supplied by RewardPopup, not the item's ownership level.

Only reward equipment fronts now use current grid artwork with its measured opaque bounds, uniform aspect-preserving thumbnail scale, existing fixed card dimensions and rarity frame. This UI thumbnail does not change board, inventory, held equipment, source assets or their common artwork scales.

A full-width translucent bottom strip centers `Lv 1` for zero-based enhancement 0. Entry enhancement is an ephemeral presentation field defaulting to 0 for newly awarded equipment; lv retains its existing ownership semantics. No saved fields, grants or stats change. Non-equipment reward routes are unchanged.

Native build: proj.win32/Debug.win32/cs-reward-gear-20261221.exe.
Standard review: tools/merge_roulette/verify_reward_reveal.py --exe cs-reward-gear-20261221.exe.
Additional CS_REWARD_GEAR_PREVIEW_REVIEW fixture covers long sword and 3/4/5/6-star swords with lv=0 and enhancement 0..4.

Windows build passed. Both standard and equipment fixtures passed at 640x850 and 640x1408 (66 captures total). Standard checks retain count-independent card size, sequential turns, rare reveals, summary aggregation, scrolling and confirmation. Equipment captures were visually inspected: current upright long sword, complete high-tier artwork, centered Lv 1..5 and continuous bottom bands. Evidence: output/item-series/runtime/reward-gear-850 and reward-gear-1408; standard reward-reveal-850 and reward-reveal-1408. Continuous F2P remains stopped.

Scope baseline: output/release-native-hit-20261221/source-manifest.json. Allowed existing files: Classes/Func_Graphics.cpp, Classes/Func_Graphics.h, Classes/RewardPopup.inc and Classes/RewardRevealReview.inc. Assets and other recorded files must match the baseline.

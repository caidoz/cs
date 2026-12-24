# Keep the opened reward chest through acknowledgement

Runtime scope: Classes/RewardPopup.inc only. Previously summaryAge faded the chest over 18 frames and then omitted it, leaving the reel visible beneath the reward summary. Remove that fade and omission for chest rewards. The existing native opened chest retains its landing position, size and artwork until the popup closes. Collection rewards still have no chest. Card timing, scroll geometry, grants, saves and confirmation behavior remain unchanged.

Build: cs-reward-chest-retain-20261224.frozen.exe. Native HIT/outdoor guards and exact one-file release scope pass. Source/resource/executable hashes: output/reward-chest-retain-20261224/tested-build.json. Native isolated reward fixtures cover 1/3/12/30 entries at 640x850 and 640x1408, with staged reveal and acknowledgement checks. Evidence: output/item-series/runtime/reward-chest-retain-20261224-{850,1408}. Continuous campaign account and STOP remain untouched.

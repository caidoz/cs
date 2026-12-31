# Upper battle notifications ? 2026-12-29

Player/hero turn, enemy turn and boss banners share a screen-space center two thirds from the rail toward the bottom of the actual stage-progress header. Manual world camera shifts do not move this anchor. Header geometry is shared with its renderer. Native 640x1408 art sizes and all horizontal motion, timing and sound remain unchanged. Short 640x850 layouts fit banner dimensions into the available upper space, including a compact boss nameplate.

Native captures passed at both sizes: three notification states each, exact two-thirds center (within rounding), progress clearance, unchanged combat serialization and account snapshot. Evidence: output/upper-battle-alerts-20261229/index.html and tested-build-final.json.

During the separately authorized fresh F2P campaign, preserved two QA adjacency-planning failures and a tutorial Goal input gate stall. QA-only planning now moves one obstructing support piece through real Core drag when necessary. The readable-instruction gate applies to instruction stages, not the free-control Goal stage. The same paid boss encounter/account is retained; no reset, grants, forced win or clock shortening.

Frozen v54 resumed the same account successfully. Native Core actions passed the boss/Goal sequence and advanced into castle tutorial step 15, including the real paid construction-timer gate. Continuous visible realtime testing remains running; no additional reset.

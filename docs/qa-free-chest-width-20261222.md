# Free chest button width

Reported issue: the first chest's free action shrinks to a 96px content-width face while neighboring paid actions use 176px. Allowed runtime scope: the free branch of ShopBoxCard in Classes/Func_Menu.cpp only. Set that button to the shared MediumWidth role (176 logical px at 640 width). Height, vertical alignment, green surface, caption, attention dot, claim command and availability remain unchanged. Existing shared rendering registers the same painted/touch face. Paid buttons, rewards, prices, account data and clocks are unchanged.

QA-only Classes/MenuSceneReview.inc extends the existing CS_SHOP_TREASURE_REVIEW under CS_FREE_CHEST_WIDTH_REVIEW. It compares width, height and top against the neighboring paid button before and after the free claim. Existing checks retain exactly-once free grants, exact gem charge and unsupported-ad gating.

Native review at 640x850 and 640x1408: output/free-chest-width-20261222/review.py, captures.json and native traces; treasure-free.png and treasure-gold.png. The user's screenshot is the before reference. Native HIT and outdoor companion scale guards pass. Continuous campaign remains stopped.

The immutable scope-before.json is the preceding validated support-flow manifest. Exact additional allowances are Func_Menu.cpp, MenuSceneReview.inc, this report and the local launcher. validated-source.json and validated-build.json freeze source, executable and full resource hashes.

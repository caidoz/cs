# Resting front hero stays before screen midpoint

User clarification: this concerns the front hero waiting in battle, rather than lobby seating or an attack sortie.

The single-enemy fallback previously requested 64–74% of viewport width. Adaptive castle placement could also push the resting hero past the midpoint. `monsterHeroX` now caps the shared home at half the viewport minus at least 32 logical pixels, expanded when the native neutral body needs additional forward clearance. Existing positions further left remain intact. Native targeting, approach and return consumers use the same home; the sprite is not independently moved during drawing. Siege placement and field review placement retain their existing paths. Actor sizes, offensive endpoints, attack timing, damage, saved actions and account economics are unchanged.

`HeroHomeReview.inc` exercises single-enemy, three-enemy and boss resting formations through the actual native renderer, and checks the shared home, drawn captain position, model and account. All fixtures use isolated accounts. Runner: `output/hero-midpoint-20261229/run_review.py`; native checks and captures: `output/item-series/runtime/hero-midpoint-20261229-{1408,850}`.

This change does not replace the running continuous campaign's frozen executable or reset its account.

Validation passed: six native resting captures across 640x1408 and 640x850, covering single, group and boss fixtures. Shared home and actual drawn captain are both x=276 before midpoint x=320; model and account snapshots remain identical. Single-target body barrier regression passes. The verified normal executable is installed as `proj.win32/Debug.win32/cs.exe`; hash and checks are in `output/hero-midpoint-20261229/tested-build.json`.

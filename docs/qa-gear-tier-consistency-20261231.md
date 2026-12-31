# Canonical roulette and merge tiers

Normal adventure's virtual equipment ladder now starts at its native one-star artwork and base enhancement, independent of worn equipment detail/enhancement. Each subsequent battle star uses the canonical authored tier for that hero and slot. Actual worn hero growth/baseline stats remain on their existing native path.

`blockGearItem` now resolves a physical source, then projects its battle copy to the requested star when the source artwork belongs to a different star. Matching-star owned variants retain their native identity. Higher-tier copies preserve source enhancement/value proportion without mutating inventory. Party weapon artwork follows its battle tier as well.

Future normal-adventure merges call a derived native growth hook: update copied tier detail/power and the real authored footprint while retaining physical source ID and all other cards. The hook is rebound after entry/restore and is not serialized. Non-native model tests retain their prior geometry path. Existing committed action damage/receipts are not rewritten. Derived owned-weapon quotes now key by source ID **and battle star**, so two copies of the same source at different tiers do not share the first matching damage quote; their weapon element also uses the resolved tier detail.

The original bonus-star rates remain 500/300/160/80/40/20 per 10,000 results for stars 1..6 (89% ordinary one-star fallback, 94% one-star overall and 6% stars 2..6 where available). A missing owned-equipment pool now yields the virtual equipment of that rolled star instead of silently downgrading it. Eligible companions use the same bonus-star draw and select a matching role/star identity from the existing eligible roster; a missing eligible tier retains the original result without rerolling. No permanent equipment/companion is granted, and no hero/ownership gate is bypassed. Existing paid reel snapshots remain saved as committed.

Runtime scope: `Func_MergeRoulette.cpp`, `MergeRouletteModel.h`, and the existing probability-policy comments. Source images, common icon scale, fonts, inventories, admission/action prices, saved receipt format, pending numerical settlement and clocks remain preserved. No continuous F2P campaign is resumed.

Isolated native review `GearTierReview.inc` covers all three heroes, six equipment families and six tiers, real native icons/power/footprints, owned merges, existing companion merges, missing-ownership high rolls, eligible companion high rolls, party weapons and same-source/different-tier damage quotes. Evidence is under `output/gear-tier-consistency-20261231`.

Validation passed:

- Final Debug and Release Win32 builds, protected original castle/room validation and unchanged 1,502-resource staging.
- Final native Debug 640x1408 and Release 640x850: each checks 108 distinct tier entries, 90 actual production model equipment merges, 57 eligible companion merges, forced bonus-star boundaries with empty owned gear pools, eligible role/star companion identities, party weapon artwork and source/level damage separation. Each source item remains byte-identical after projection/merge. Viewed the actual native six-tier catalogue, including visibly different first/second-star gloves.
- Actual Core preparation/admission/confirmation and enemy arrival passed on the final Release build (`native-entry-850`), preserving its paid run, RNG, spins, energy, exact formation and initial reel display.
- Existing native hero-stat review passed all three heroes, two weapons and hero levels 1/2/5 (`native-hero-stats`): native hero growth is counted once, party native attack is unchanged, skill percentages retain that baseline and fixture account state restores exactly.
- Existing 1,500-stage model/paid-contact/save-roundtrip test passed (`model.log`), including saved reel histories. No natural balance campaign was resumed or reset.
- `git diff --check` passed. The inspection-only first Release catalogue remains separately under `release-1408`; final evidence is in `debug-1408-final` and `release-850-final`.

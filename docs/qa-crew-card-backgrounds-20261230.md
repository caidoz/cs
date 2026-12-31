# Companion illustrated cards / 2026-12-30

DrawIllustratedCardFrame returned early for ITEM_CREW and drew a flat DrawUnitCardFrame instead of the original CARDBG_IMG atlas. Removed that bypass and the remaining crew-only geometry/tint differences so companions use the same illustrated silhouette, inner background treatment and rarity/selected rims as equipment. Authored backgroundIndex values are preserved; the existing native 198x288 atlas supplies the artwork. Existing call sites cover actual battle/preparation cards, menu/collection/reward cards and skill plates.

No new art/resources or mechanical/account changes. Hero-fragment DrawUnitCardFrame remains separate and unchanged. Session -13 and the same -08 account retain internal review STOP and all paid/clock evidence. Session -14 rebuilds reviewed QA/Release then resumes the same account, with no balance reset.

Validation passed: Debug build, seven native combat captures at each of 640x1408 and 640x850 with unchanged combat/account assertions, plus actual common-card gallery captures at both heights. CARDBG_IMG texture draw audit confirms res/cardBg.png was actually painted; screenshots show illustrated companion backgrounds in both the battle deck and common card gallery. Evidence: output/crew-card-backgrounds-20261230/native-results.json and output/item-series/runtime/crew-card-backgrounds-20261230-{1408,850}.

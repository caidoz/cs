# Compact body equipment and normal roulette mix

User scope: compact armor/boots/helmets/gloves/pants, retain visibly large armor
as 1x2, make the pictured gold/green gunner bracelet 1x1, reduce companion rolls
and favor small equipment. This supersedes the old all-body 1x2 rule.

`tools/items/build_compact_body_layout.py` reads approved source alpha at the
frozen native calibration and publishes `Classes/Data/BodyEquipmentLayout.h`.
111 designs use 1x1, including bracelet grid162. Nine armor sources retain 1x2:
129,130,134,135,136,143,144,151,152. Compact grid artwork shares a .70 multiplier
on its previous native source zoom; large armor and all weapons keep their prior
zoom. No PNG, atlas, alpha, source aspect, grip, actor or companion scale changes.
The independent body verifier checks the nine explicit identities, source hashes
and all compact painted bounds within 44px at the 64px cell baseline.

Normal combat uses 85% equipment category coins. The old forced companion in
every all-equipment roll is removed for normal combat. All-companion outcomes
still receive one equipment card. Eligible 1x1 non-weapon families receive
weight2 versus weight1 for weapons/large armor. Across 10,000 seeded spins:
14.98% companions, 85.02% equipment and 67.91% single-cell equipment. Other combat
paths retain their existing category selection and mixed-result rules.

Compact normal-combat armor protection/recovery is reduced by half, rounded up.
Glove attack and boot HP additions above actually worn equipment are halved;
earned worn baselines remain authoritative. Boot supply/spin gains are halved,
rounded up, so a useful one-point effect stays one. Large armor keeps its full
effect. Body tier growth remains its previous1.5 multiplier and does not gain
an extra jump from changed cell geometry. Armor retains the prior-tier defensive
floor, preventing a large-to-compact merge from lowering existing protection.
Item ownership/value/enhancement, supply allowance5+saved level, entry energy,
receipt data and save version35 are unchanged. Existing pending action/spin
geometry remains frozen; the existing idle-only migration shrinks old footprints
without losing IDs, power, rotation, position or tray contents.

Runtime files: CompactEquipmentPolicy.h, Data/BodyEquipmentLayout.h,
EquipmentFootprint.h, NativeArtworkScale.inc, MergeRouletteModel.h and
Func_MergeRoulette.cpp. BattleSupplyReview.inc adds isolated visual assertions.
Exact per-file allowlist and immutable before manifest:
`output/compact-equipment-20261222/allowed-files.json` and `scope-before.json`.

Checks: `test_compact_equipment.cmd` covers compact/large geometry, bracelet,
effects, merge floor, drop distribution, legacy mixing, frozen pending actions,
save migration, existing model/turn/irregular/supply suites and boot progression.
`verify_compact_body_layout.py`, native HIT and outdoor scale guards pass.
Native supply/entry/save: `output/battle-supply-20261220/native-850-1797903057195412400/`.
Full fresh tutorial to cannon/chests/completion:
`output/compact-equipment-20261222/tutorial-1408/`.
Unobscured six-tier captures:
`output/warehouse-footer-20261221/850-1797903728548296000/` and
`output/warehouse-footer-20261221/1408-1797903728548913800/`.

Failed early gallery runs are retained: a new QA flag initially collided with an
existing equipment-study mode and prevented warehouse drawing. The dedicated
CS_SMALL_BODY_LAYOUT_REVIEW flag resolves it; no game routing was widened.
The first model log also retains the superseded all-boots-1x2 assertion failure.
Final merge-floor suite: `output/compact-equipment-20261222/model-tests-final.log`.
Final executable: `cs-compact-equipment-reviewed-20261222.exe`.
Final tall-phone entry/save regression:
`output/battle-supply-20261220/native-1408-1797904026104485500/`.
Continuous F2P remains stopped; every native test used an isolated account.

# Include protected starting cards in supply — 2026-12-21

User requested supply usage to include default cards already on the formation.
Previously SupplyScene::used skipped sources<0, treating protected starting
weapons/companions as free. BattleSupply::cost also retained a basic=true zero
cost exception. The display and all budget checks therefore omitted defaults.

Supply is now the sum of the native star costs of all carried formation cards,
including protected defaults and starting overflow in the tray. Warehouse stock
that has not been selected is excluded. Basic status continues to control
removal/ownership protection, not supply cost. The per-card star formula and
10+saved-account-level allowance are otherwise unchanged.

The UI display, add action, inventory drag/drop and final confirmation all use
the same SupplyScene::used total. Moving/rotating a card changes no cost; removing
an additional card returns only that card's cost. Protected defaults continue to
count. Existing running battles, inventory ownership, wallet/entry costs, save
formats, layouts, actor/equipment scales and clocks are unchanged.

Runtime scope: BattleSupplyModel.h and BattleSupplyRuntime.inc only. The native
review adjusts its old zero-baseline assumptions and checks a positive initial
total independently from protected source markers. Unit tests cover basic-star
costs, mixed default/additional cards, overflow, move invariance and exact budget
boundaries.

Verification:
- tools/merge_roulette/test_supply.cmd passes.
- Native Core supply review passes at640x850 and640x1408, five captures each.
  It checks default total, actual drag load/unload, over-budget rejection without
  losing cards, cancellation preserving account assets, exact prepared formation
  entering battle, one entry charge and ordinary run-journal reload.
- The reviewed starter fixture now shows2/10 before loading and3/10 after adding
  one1-star item. All five1-star cards in the user's example count as5/10.
- Release source-scope check passes against the previous start-button checkpoint
  with only the two runtime files plus BattleSupplyReview.inc allowed.
- Native Windows Debug and standalone Android Release builds pass. Build logs:
  output/supply-total-build-20261221.log and
  output/android-supply-total-20261221-build.log.

Native evidence: output/battle-supply-20261220/native-850-1797834599245284700
and native-1408-1797834599244847300. Review/checkpoint:
output/release-supply-total-20261221. Continuous F2P remains stopped; native
fixtures are separately funded isolated QA accounts.

Final checkpoint contains2357 source/resource hashes; Android packaging passes
the exact --scope-baseline and outdoor companion guard. All1458 approved assets
match source bytes; signature matches the preceding delivery. Final APK SHA256:
cda761d9eebe0f3c617af7a509013ba76e0292482ed7d142e219eaf8faaa0fd4.
Delivery: output/android-test-20261221-supply-total. No physical Android device
installation was performed in this task.

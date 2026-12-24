# Lobby start directly enters grid preparation

Runtime scope: `Classes/Func_MergeRoulette.cpp` and
`Classes/BattleSupplyRuntime.inc`; isolated assertions:
`Classes/BattleSupplyReview.inc`.

The ordinary lobby battle button, including the departure tutorial, now opens
warehouse/grid preparation directly. The obsolete hero preparation popup remains
unreachable through normal battle entry; expedition retains its existing flow.
Insufficient energy leaves the lobby and wallet unchanged.

On accepted lobby entry the existing quote is deducted exactly once and an
ordinary run is initialized with the protected starting formation. The existing
run journal saves that admission and wallet together; combat simulation pauses
while preparation is open. Closing preparation checkpoints the current layout.
Reopening that same admitted sortie preserves its setup and never charges again.
Confirmation checkpoints the selected formation and resumes through the existing
run initialization, without a second energy debit, automatic spin or extra cards.
Cold recovery can use the same standard paid-run journal; no new save format,
payment receipt or clock policy is introduced. New-region arrival and the
original first-battle event start with actual combat, after preparation.

Before screenshot: `output/warehouse-catalogue-20261222/850/warehouse-scene.png`.
After: `output/direct-warehouse-entry-20261222/850/warehouse-scene.png`.
Native input/payment checks:
`output/battle-supply-20261220/native-850-1797899609139745400/`.
Final tall-phone input check:
`output/battle-supply-20261220/native-1408-1797899782973423300/`.
Windows build: `cs-direct-warehouse-final-20261222.exe`.
Source scope and frozen hashes: `output/direct-warehouse-entry-20261222/`.
Continuous F2P remains stopped.

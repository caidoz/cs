# Construction materials belong to the boss clear reward

The old flow granted the tutorial glove from an encounter chest, marked construction supplies as deferred, then granted missing first-room materials/gold from a separate lobby collection titled `출정 지원 보상`. This was construction-tutorial provisioning, not a reward from any established in-game supporter.

New flow: the existing material grant executes only when the tutorial's terminal boss is actually defeated. Its entries join the same `rewards` vector as the boss loot before the existing pending-chest journal is saved. The existing deferred flag clears in the successful material transaction. The lobby consequently has no separate construction-support popup. Companion recruitment remains its own unlock-driven flow. No stage/region-clear flag is invented for the tutorial boss.

Compatibility: accounts that have already passed the boss with an outstanding construction receipt settle that existing receipt once as `스테이지 클리어 보상`. Already-paid receipts remain paid. Legacy accounts already in the facility guide receive an explicit earned-clear presentation before guidance continues. Existing material/cost formulas, shortage amounts, rollback, inventory overflow handling and saved field layouts remain unchanged.

Exact runtime scope: `RailStorySupplies.inc`, `RailStoryRuntime.inc`, `Func_MergeRoulette.cpp`. `RailStoryReview.inc` adapts the existing isolated receipt fixture to test boss-chest inclusion, no early material grant, duplicate protection, facility progression and one-time legacy settlement. Evidence, executable/source/resource hashes and the unmodified pre-edit scope baseline are under `output/boss-clear-materials-20261224`. The continuous campaign account and its STOP remain untouched.

# Paid-account survival protocol — 2026-12-19

User-selected scenario: all three paid season passes, starter pack, captain growth pack and maximum battle board. No real purchases, production accounts or server deployment. Preserve the original natural F2P account and its unfinished campaign.

## Account and purchase scope

- Fresh native NewGame; ordinary tutorial, combat, contacts, wins, losses, equipment, fragments and construction remain real game behavior.
- Initial baseline observation budget:30 game minutes/day, two visits/day. The user's subsequent explicit request to play all day supersedes this for the paid account:1440-minute daily opportunity budget,24 hourly visits,90 calendar days requested. This does not grant energy, bypass losses or count unavailable play time as actual play. An unfinished action completes before the next maintenance phase. Preserve the schedule change in state.play_schedule_history; do not compare it as equal play time to the natural30-minute campaign.
- Three passes: current common season only, no renewal; no up-front grant of their total advertised rewards. Claim existing transactions only when their actual progress gates are met.
- Starter: 2,000 diamonds and 300 energy once. Captain growth: existing level1/10/20/30 claim transactions; no hero level or fragment injection.
- Maximum grid: 36 cells, including all prerequisite expansions. The prerequisites cost 26,000 diamonds, which these packs do not supply at NewGame. Thus this is an explicitly externally financed entitlement fixture, not proof that this cart can buy 36 cells immediately through the live shop. Do not credit the prerequisite financing to the playable wallet.
- Assumed entitlements are initialized in the separate QA overlay and checkpointed; no verified IAP/server purchase receipt is fabricated. Paid reward claim pages use direct QA navigation and existing grant/eligibility/receipt code; combat uses Core input.

## Incoming PVP assumptions

The observed original account's days61..67 had 1/2/3/3/3/2/2 outgoing departures: mean2.286/day. At server encounter probability15%, the initial equal-population incoming estimate is0.343 attempts/day. This is a scenario estimate, not production telemetry. Replace the prior with the paid account's latest seven completed native days as they become available.

Only apply incoming events after displayed account Lv.10. Incoming scheduling uses a separately seeded Poisson model, never the game's combat RNG. Assume eligible different attackers, all attackers win, and sufficient spacing for one-hour protection. Enforce five incoming attempts and three unshielded defeats/day; daily login shield+1, capacity3, no shield purchases or revenge. Matchmaking/population concentration is not measured by this local run.

The first unlocked exposure deliberately forces one actual destroyed room after shields to satisfy the requested failure case. Label it initial forced stress; do not treat its attack count as a population measurement.

Apply the server's100% damage to one healthy built room per damaging defeat, highest repair price first. Use the existing gold10% loot cap1500*(castle+1). Incoming events are assumed outcomes, not replayed multiplayer victories. A native QA transaction rebases production and stats, persists damage/loot, then uses the real repair function and original deadline. No old local25% two-part damage helper, shortened timers or repair subsidies.

Offline events are applied at login rather than replaying exact hourly production. This approximates offline timing; do not claim exact accumulated downtime or lost production. Local outgoing sieges remain explicit practice without online fees/loot. Therefore this run is not a complete measured live multiplayer economy; real fee/settlement correctness is a separate server test.

## Evidence and verdict

- Native: per-phase before/after saves, trace, executable/source hashes, paid entitlement checkpoint, actual paid claims, gold shortage gates, repair costs/deadlines, damaged facilities and expansion obstruction.
- Repair stress audit: `tools/balance/audit_paid_survival_repair.cmd` compiles actual CastleRepairModel/BalancePacing/CastleMenuModel headers.110 cases cover19 castles, built level1/5, feasible1..3 damaged rooms, serial exclusivity, disabled effects, exact deadline restoration, one-time completion acknowledgement and insufficient-gold immutability. Its income table is sensitivity arithmetic, not campaign progress or actual damaged-facility income.
- Server: `go test ./...` passed. Existing isolated server integration remains separate from the native assumed incoming outcomes.
- Running report: `docs/qa-paid-survival-20261219.md`. New account: `output/rail-story/f2p-native-paid-survival-20261219-r2`. The first attempt is preserved separately as an onboarding-summary automation failure, not a game defeat.
- Fixed the QA tutorial driver's terminal reward-summary acknowledgement through its existing Core pointer path. No player-facing reward or tutorial progression rule changed.
- All-day observation exposed a real manual-drop bug at phase00421: `drop` selected the correct occupied silhouette, but `place` reselected after aligning origins. An irregular target's origin was a usable hole, so the valid merge became a no-op move. Preserve the chosen target and reject a failed targeted merge instead of silently moving. The identical checkpoint now performs one actual Core gear merge and wins wave7 with the original growth policy, with owned inventory unchanged.128 rotational/tray/board-order/filled-hole regression cases pass. The QA driver also avoids repeating an unchanged rejected pair; its `attack-only` policy now skips merges. Keep both failed diagnostic phases; neither is a combat defeat. See `docs/qa-merge-target-hole-20261219.md`.

Judge survival from observed repair affordability, repair backlog, facility/expansion obstruction and subsequent native progression after damage, including the season-expiry transition. Do not call a clock jump free growth, a harness error a game failure, or a started90-day observation a completed90-day result. Do not retune balance before inspecting the evidence.

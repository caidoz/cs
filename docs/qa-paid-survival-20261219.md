# Paid progression and incoming siege survival — 2026-12-19

Status: **stopped_for_actual_failure_or_harness_review**, calendar day 1, visit 5.

Isolated Windows native account. Catalog-purchase assumptions, not real payments or verified store receipts. Original natural F2P account is untouched.

Current daily opportunity budget: 1440 minutes / 24 visits. This is an available-play budget, not measured play time; ordinary energy/loss/construction gates remain active.

- Three passes purchased for the current common season only, starter2000 gems/300 energy, captain growth pack (claim only at earned levels), maximum36 cells.
- Maximum grid includes assumed prepayment of the prerequisite26,000 gems. This is external scenario spend, never additional wallet income.
- No assumed native victories, combat stats, shortened repair/construction timers or production rewards.
- Paid/growth rewards use existing eligibility/receipt/grant functions with native reveal; QA navigates directly to these claim pages. Normal combat and growth automation use existing Core input.
- Incoming defeats are explicit modeled events, not actual multiplayer battles. Damage mirrors server damageSiege100%; loot10% capped1500*(castle+1); repairs use CastleStartRepair and original deadlines.
- Rate follows actual outgoing departures x15%, assuming equal population inflow/outflow. Seeded Poisson scheduling is independent of combat RNG. First unlocked exposure deliberately forces one destroyed room after shields, separately labeled stress.
- Incoming attacks are spaced over an hour; the native phase applies pending offline damage at login. Actual room downtime between visits is not directly measured. Daily shields are scenario-side; no purchased shields or revenge.

Native ordinary victories: 335; defeats: 0.
Castle: 1; gold: 480013; gems: 16950; energy: 704.
Measured native active minutes: 283.52.

Current damaged facilities: 0; active repair: 0; expansion blocked by outstanding damage: False.

Native applied room-destruction events: 0; repair starts: 0; observed repair gold gates: 0.

| Day | Outgoing/day mean | Expected incoming | Attempts | Shielded | Scheduled damaging defeats | Initial forced stress |
|---:|---:|---:|---:|---:|---:|---|
| 1 | 2.29 | 0.343 | 0 | 0 | 0 | False |

## Actual incoming/repair/paid-claim observations

```text
OBS actual captain growth package claim tier=0
OBS actual premium reward transaction pass=0 tier=0
OBS actual premium reward transaction pass=0 tier=1
OBS actual premium reward transaction pass=0 tier=2
OBS actual premium reward transaction pass=0 tier=3
OBS actual premium reward transaction pass=0 tier=4
OBS actual premium reward transaction pass=0 tier=5
OBS actual premium reward transaction pass=0 tier=6
OBS actual premium reward transaction pass=0 tier=7
OBS actual premium reward transaction pass=0 tier=8
OBS actual premium reward transaction pass=0 tier=9
OBS actual premium reward transaction pass=1 tier=0
OBS actual premium reward transaction pass=0 tier=10
OBS actual premium reward transaction pass=0 tier=11
OBS actual premium reward transaction pass=0 tier=12
OBS actual premium reward transaction pass=0 tier=13
OBS actual premium reward transaction pass=0 tier=14
OBS actual premium reward transaction pass=0 tier=15
OBS actual premium reward transaction pass=0 tier=16
OBS actual premium reward transaction pass=0 tier=17
OBS actual premium reward transaction pass=0 tier=18
OBS actual premium reward transaction pass=0 tier=19
OBS actual premium reward transaction pass=1 tier=1
```

## Latest phases

| Day | Phase | Status | Wins/losses | Gold before/after |
|---:|---|---|---:|---:|
| 1 | combat | complete | 1/0 | 481371/481531 |
| 1 | combat | complete | 1/0 | 481531/481691 |
| 1 | combat | complete | 1/0 | 481691/481941 |
| 1 | combat | complete | 1/0 | 481941/482101 |
| 1 | combat | complete | 1/0 | 482101/482261 |
| 1 | combat | complete | 1/0 | 482261/482421 |
| 1 | combat | complete | 1/0 | 482421/482581 |
| 1 | combat | complete | 1/0 | 482581/482831 |
| 1 | claims | complete | 0/0 | 482831/482831 |
| 1 | extras | complete | 0/0 | 482831/482962 |
| 1 | claims | complete | 0/0 | 482962/482962 |
| 1 | merge | complete | 0/0 | 482962/479112 |
| 1 | loadout | complete | 0/0 | 479112/479112 |
| 1 | growth | complete | 0/0 | 479112/479123 |
| 1 | paid | complete | 0/0 | 479123/479123 |
| 1 | combat | complete | 1/0 | 479123/479283 |
| 1 | combat | complete | 1/0 | 479283/479443 |
| 1 | combat | complete | 1/0 | 479443/479603 |
| 1 | combat | complete | 1/0 | 479603/479763 |
| 1 | combat | process_exited | 1/0 | 479763/480013 |

No long-term survival/completion claim until the corresponding native observations finish.

Evidence: `output\rail-story\f2p-native-paid-survival-20261219-r2/state.json`; per-phase before/after dumps, clock and native trace.

## Separate authoritative repair stress audit

This table is a sensitivity calculation, not native campaign income. All facility effects start at zero in the baseline income assumption; actual production losses and combat earnings must be observed separately. Wallet100,000; capped10% loot each time; repair spending occurs between sequential defeats.8h passive collection uses two visits with a4h baseline storage cap. No claim that every castle can have3 damaged rooms.

| Castle | Facility Lv | Rooms destroyed | Repair gold | Serial repair minutes | Loot | Baseline8h income | Income minus loot/repairs |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 | 5 | 1 | 720 | 32 | 1500 | 8000 | 5780 |
| 10 | 5 | 1 | 1800 | 68 | 10000 | 15200 | 3400 |
| 10 | 5 | 3 | 5400 | 204 | 26578 | 15200 | -16778 |
| 19 | 5 | 1 | 2880 | 104 | 10000 | 22400 | 9520 |
| 19 | 5 | 3 | 8640 | 312 | 26264 | 22400 | -12504 |

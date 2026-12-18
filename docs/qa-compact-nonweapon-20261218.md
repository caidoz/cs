# Compact non-weapon equipment ? 2026-12-18

Latest user direction: preserve current weapons; other equipment uses1x1 or, where needed,1x2. After measuring current art, user selected two occupied cells with overflow allowed, then authorized a slight reduction for that case.

- All105 weapon identities keep their existing footprints, masks and artwork zoom, including the five-cell tree and corrected boomerang base orientation.
- Current120 non-weapon designs exceed a64px cell in at least one dimension, so their authored placement uses1x2 rectangles. Rotation produces2x1. The board entitlement and1x2 companion placement are unchanged.
- A single fixed0.85 multiplier applies only to non-weapon artwork. Source textures, export-density factors, base weapon zoom, companion1.215 zoom and source aspect ratios remain intact. Some art may extend beyond the narrow card, as approved; no per-item/window fitting or cropping was introduced.
- The existing safe-idle MR3v35 migration updates old owned/visual footprints while retaining every card, ID, tier, owned power and rotation. Pending paid actions finish before migration. A regression verifies rotated owned2x3 armor becoming2x1 while retaining ID12345, tier4, power345, RNG/spins/HP and exact save round-trip; free cells increase14 to18.
- Existing merge-growth rules continue to use authored footprint growth; this change does not rewrite inventory stats or grant account capacity, inventory or rewards.

Validation:
- Eight model suites passed, including all225 four-turn masks, all120 compact non-weapon footprints, weapon holes, placement/merge and owned shrink migration.
- Debug Win32 and separate cs.f2p-compact-gear-20261218 QA builds succeeded.
- Native aspect checks passed225 board designs and105 mirrored held weapons at850/1408. Shared-scale review passed both heights, all64 companions and19 interior references.
- Real Core tests passed compact boots in the unchanged weapon's holes,1x2 armor rotation to2x1, no free-arrange turn, one paid attack, existing boot supply restoration and queued-contact save equality at both heights. Forecast/actual damage both297.
- Earned-account copy replay is evaluated separately below. Formation-only policy failure is not treated as evidence of a required natural grind and never receives a forced win or asset grants.

Evidence: output/irregular-restore-baseline/compact-*.log and compact-native-bounds.json; native captures output/item-series/runtime/irregular-combat-{850,1408}/. Original resources were not changed.

Earned-account copy evidence:
- output/rail-story/f2p-native-irregular-probe-1797582489116664400 completed native contacts for all three heroes, two actual spins, one merge and three formation attacks. HP5555/5555 was retained, supply reached0 and actual defeat acknowledgement returned to lobby.
- This intentionally formation-only policy does not use the ordinary tactical cannon choice. It is not proof that natural progression is blocked or requires a minimum grind. The original unconditional-victory wrapper rejected this legitimate outcome; an explicit--allow-loss option now validates acknowledged defeat while still requiring native contacts, real formation attacks, noFAIL and real DONE. Default strict victory behavior is retained.
- Prepared Core tests separately matched exact physical damage297 and paid-action/recharge behavior. No source-account replacement, funding or forced outcome occurred. Original day59 account resumed on the new executable after the handoff.

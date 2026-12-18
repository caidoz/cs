# Short companion turns and single-card encounter chests

User direction (2026-12-17): companion intervals 1..3 turns; lower potency to compensate. Enemy drops one chest containing one equipment-or-companion card plus gold. Bosses use the existing higher chest skin/rarity. Remove separate guaranteed clear weapon, extra materials and energy refund. Preserve existing hero fragment receipts and put those fragments in the same chest.

Implemented all 64 identities in content/crew-skill-turns.tsv with potency_pct. Ordinary identities use ceil(old interval/2), capped at three; Chill/Shock/Inspire/Cleanse use three. Per-use potency is new interval / previous interval, rounded to percent. Direct hits, DoT (derived from hit), summons, Expose, Empower bonus, healing, shield restoration and engineer cannon bonus use that scale. Durations and contact rules stay unchanged. This is an initial sustained-throughput calibration, not a completed natural-progression balance verdict. Control/cleanse duration is unchanged and control skips at most one counter per action.

MR3 v34 stores fractional Empower as percent in its existing field; v7..33 and BR7 remain readable. Previously committed shots and cooldown waits remain as saved; new casts use the new intervals. Duplicate sharing, merge maximum wait, paid-turn advance and preview immutability are preserved. Realtime raid seconds are unchanged.

The live F2P executable was verified against its manifest and every source hash before modification. The old normal path had one/two encounter cards and then added clear weapon/material/energy/fragments to the same reveal: a real boss had seven entries. A separate legacy GotoGacha -> GenerateCastleBoxReward path still had up to twelve entries. Both production chest generators now enforce one non-currency card. Shop remains one to three cards with separate gold. Existing committed rewards are not regenerated or confiscated.

Checks: 64-identity cooldown/save/forecast/sharing/merge tests, average budget compensation checks, v33/v34 Empower compatibility, model tests, combat tests, effect timing tests and all nineteen construction/drop tables passed. Native build/replay results are appended after completion.

Current campaign is retained to completion. After it completes, archive it and begin a separate new-account F2P campaign; do not reset the current account mid-run.

Native verification completed: normal Debug and separate F2P builds passed. Core-input companion turns 1/3 cast, 2/4 wait, exact forecast/contact damage and per-hit saves passed at output/crew-preset-1797439877412753300. Encounter generation 10,260 rolls and legacy generation 400 rolls passed at output/single-drop-native-20261217. Boss reward/reload/return tests passed at 850 and 1408; visually confirmed one gear card, gold and two existing hero-fragment entries. Proof: output/short-crew-single-drop-proof-20261217.json.

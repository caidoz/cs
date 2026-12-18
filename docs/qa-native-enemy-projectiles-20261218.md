# Native enemy projectile restoration — 2026-12-18

The space robot (ENEMY_SPACE2 / CMF47) already emits two original projectiles at PO_C47_A5 and PO_C47_A9. Turn combat replayed the body without executing these spawn/movement handlers. NativeEnemyProjectiles.inc now borrows the native object world, executes EnemyMove_AddObj / EnemyMove_AddObj2 and the original movement functions, and draws their original artwork. No new bullet asset is introduced.

The borrowed world restores objects, native auxiliary state, audio settings and RNG state. Stable scoped randomness avoids consuming gameplay/reward RNG. Each living, eligible ranged escort uses its own formation origin; dead or stunned tactical actors are excluded. Damage follows physical contacts within the existing single counter budget. Existing pending-contact save metadata is retained.

Isolated native audit: 357 NPC/palette IDs with three turn probes each (1,071 cases, not 1,071 distinct patterns); 150 projectile-emitting probes across eight native source families. Robot emits two projectiles; physical HP changes are 50 then 49 at contact frames 37 and 45, with no premature HP debit, one completed counter and pending-save roundtrip. Native launch/flight/impact captures are recorded under output/enemy-projectiles/. Group fixture separately checks living/dead/stunned ranged escorts.

Regression: test_enemy_multihit.cmd passes. The broader verify_enemy_patterns.py fails at NPC309 on both the previous hammer-swing executable and this change; that existing pattern-order failure is separate from the projectile audit.

The natural F2P account remains output/rail-story/f2p-native-full-20261215/account. Isolated audit accounts and supplied HP are not natural progression evidence. Intentional controller interruptions are harness stops, not battle losses or required grinding.

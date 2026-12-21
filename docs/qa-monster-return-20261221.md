# Monster return faces away

The leader already faced RIGHT on an outbound walk, but the tree's front-facing composite retained its eyes and open mouth after a horizontal flip. Escorts also used their neutral animation while the formation translated, making them appear to slide backward.

Normal-combat returning trees now use a rear composite built only from their unchanged native parts: omit front eyes (12/13), replace the mouth strip (11) with another unscaled plain-bark part (10), keep canopy, feet and arms in the original walk motion. All seven palettes use their own existing native texture. No asset repaint, atlas edit, CMF edit or new image is involved. This applies to the leader and living escorts only during an actual outbound walk. Approaching/attacking/idle trees retain the original renderer; return completion restores their normal facing.

Moving escorts use their own native approach/return animation, keeping the shared formation position and direction. No model, scale, coordinates, damage, contacts, phases or account mutations change. The previous no-crossing clearance fix is retained.

Native verification: verify_enemy_approach.py --exe cs-monster-return-20261221.exe --return-view checks seven tree colours plus a two-tree formation at640x850/1408 (48 captures). Actual return draws must use RIGHT and original bark twice, with no mouth/eye parts; every pose preserves model/account state, front clearance and original phase durations. Standard one/two/three-monster approach fixtures run separately (24 captures).

Evidence: output/item-series/runtime/monster-return-850-1797837456327348800 and monster-return-1408-1797837473494013700. Original tree and mixed formation back captures were visually inspected. Continuous F2P remains stopped; no real device installation is performed here.

Scope baseline: output/release-enemy-front-20261221/source-manifest.json. Runtime changes are confined to the normal monster drawing branches of Func_MergeRoulette.cpp and MonsterReturnPresentation.inc. EnemyApproachReview.inc and verify_enemy_approach.py are isolated QA. Artwork, models and prior UI remain hash-identical.

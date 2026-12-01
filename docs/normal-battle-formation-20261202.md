# Restore normal encounter formation

The distance-ruler prototype was enabled for ordinary new and resumed runs. Its hero anchor is around 31–38% of the screen width, with small enemies entering from the far right. This unintentionally replaced the established normal encounter: one enlarged monster, a hero near it, and companions behind the hero.

`fieldWanted` now requires the explicit `CS_FIELD_REVIEW` environment flag. Normal play uses `monsterHeroX`/`monsterHomeX` and `monsterZoom`; PVP retains the separate siege-side anchors, and real-time boss raids retain their own hero/lane/large-boss positions. The ruler review remains available for experiments.

Resumed field runs migrate through `Run::useSingleEnemy`: preserve the remaining aggregate health fraction against the current wave's normal health total. Do not reset stage, wave, board, spins, hero health, guard or battle energy. Already defeated enemies remain defeated. New wave initialization still uses the normal wave table.

Verification: turn-model migration assertions, actual normal formation/attack/arrival reviews, and mode-specific native PVP/raid reviews. Compare the normal formation capture with the raid and siege captures at both screen heights.

# Native skill range, motion and target correction

The primary target in normal combat is the living front formation seat. Caster jumps and authored dashes must not select a rear enemy. The isolated replay branch of GetClosestObj also returns the first live ordered seat, so guided missiles retain that target after launch. Per-enemy collision boxes use the rendered CMF pose and actor scale; damage and HIT feedback use the contacted seat's anchor.

`GetAttackRange` retains explicit skill cases before the motion/default result. Restore the historical Maxx ranges (64, 200, 160, 80 for skills 7, 10, 11, 12). Guided missiles and orbital laser use the explicit long range of 320. This guided-missile correction is intentional: its launch-pose CMF had produced 32 even though the projectile travels independently. No projectile velocity, acceleration or range gain is added to compensate.

Approach ends at the selected skill's range. During activation the shared legacy motion decoder, horizontal integration, motion events and jump/fall integration determine displacement. Rendering consumes the same recorded native owner coordinates as collision. Remove generic party approach, starter lunge/lift, attack-row omission, fabricated flame projectiles and post-construction boomerang steering/range overrides. The original timed FIREN stance supplies flamethrower presentation.

Normal companion CREWBULLET actions now use the existing three-argument AddObject constructor and FollowMove instead of a 36-frame icon flight. Separate siege, defense, field and rail-boss adapters retain their existing companion presentation. CREWSUMMON is not converted into a homing bullet.

## Validation

- Debug Win32 native build: `cs-skill-range-fixed-20261226.exe`, default phone 640x1408.
- Guided missile final cases 12/13: returned range 320; home and cast X both 227; approach frames 0. Actual per-enemy HP, displayed damage and HIT checks pass with a living formation and an intervening corpse.
- Pre-final native motion/collision run: 62 cases across three heroes, no issues. The final offensive rerun also passes 62 cases with no issues, recorded under `output/native-collision-20261226/final-offense`.
- Seven original projectile handlers compare unchanged against HEAD: three-way, laser, bomb, guided, satellite, boomerang and FollowMove.
- Deck-link model tests pass, including front-seat ordering independent of vector order, no-contact zero damage, explicit single-seat masks, full simultaneous multi-seat damage and corpse exclusion.
- Earlier 341-formation balance and 63-case area audits predate this physical-target correction. They validate the preceding balance work, not the corrected range behavior.

Fixtures use isolated local accounts. Existing natural-play accounts, saves, balances, paid clocks, source artwork and actor scales remain preserved. Accelerated native audits run 16 simulation ticks per draw; they do not establish a full-speed visual timing review.

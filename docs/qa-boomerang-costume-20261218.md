# Boomerang costume position and late growth, 2026-12-18

User correction: the equipped hunter boomerang was visibly above the head in the equipment menu. Lower the weapon and make later costume designs larger. This explicitly authorizes costume-only scale changes, without recalibrating the common board/inventory equipment scale.

## Change

- `Classes/BoomerangCostume.h` centralizes the presentation adjustment. The held CMF attachment adds18 to its local vertical coordinate before the existing mirroring/actor rotation. This lowers the rendered weapon; subtracting it raises the weapon in this renderer. An initial incorrect-direction candidate was rejected by actual native captures before completion.
- Early costumes1..18 retain their prior size. Costumes19..35 grow progressively by2 percentage points per catalog identity, ending at1.34x. Both axes scale together around the existing grip. This is catalog progression, not merge-tier growth or viewport fitting.
- `DrawPlayer` applies the curve to both native held/flying costume parts. The separate legacy real-time boomerang draw uses the same curve. No projectile position, collision, HP, damage, cooldown, action cost or trajectory was changed.
- Native artwork, the shared board/inventory calibration, masks, occupied cells, equipment stats and saves remain unchanged. The running natural F2P campaign was not stopped, granted equipment, reset or replaced.

## Verification

- Debug Win32 build succeeded: `output/boomerang-costume-build-20261218.log`. Shipping executable: `proj.win32/Debug.win32/cs.exe`.
- `tools/boomerangs/verify_native_costumes.py` uses separate local fixture storage and the actual DrawPlayer renderer. It captures all35 boomerangs in both directions, with idle/walk/run/throw poses, at850 and1408 viewport heights (70 captures per height). These are prepared visual fixtures, not earned-account progression.
- Final850 captures: `output/item-series/runtime/boomerang-hand-20261218-1797578375049914700/`. In particular `boomerang-hand-09-0.png` shows the design from the user's screenshot lowered to hand/shoulder height; `boomerang-hand-35-1.png` shows the enlarged final costume.
- The earlier folders ending8141298179700 and8270761780800 are rejected position candidates, not final evidence.
- `tools/merge_roulette/verify_combat.py --exe proj.win32/Debug.win32/cs.exe --turn` passed at850 and1408: neutral loops, allied/enemy action order, enemy approach/contact/recovery, turn completion, and actual wave5/10/15 bosses. Evidence is in `output/merge-turn-review/`.
- The old `verify_max_foundation.ps1` passed its boomerang model check (one hit, return, pause, target loss, readiness), but its legacy real-time live throw fixture failed to start. That live fixture requires IsStageRealtime and does not establish a passing current-game throw test. Production combat was not changed to satisfy it; the current turn-combat verification above passed.

The natural campaign uses a separately compiled fixed-clock executable already running in another process. Updating cs.exe does not hot-reload that process. This change is available in the rebuilt ordinary executable; the ongoing campaign remains on its existing binary until a controlled normal build transition.

Final1408 evidence: `output/item-series/runtime/boomerang-hand-20261218-1408-1797578536099137800/` (70 native captures, passed). Both final visual runs and both current turn-combat runs passed.

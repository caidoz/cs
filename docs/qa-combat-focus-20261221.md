# Combat presentation correction ? 2026-12-21

User requested native damage numerals, explicit support results including zero,
companion/icon/hero/target focus for skills, muzzle/projectile/target focus for
artillery including lasers, and no construction countdown in battle.

`imageNumber` now draws the unchanged num2 atlas with num2Off crops directly.
It no longer passes combat damage through DrawImageNum/DrawNum2, whose readable
UI adapters use a TTF font. General UI typography stays unchanged.

CombatLog accepts zero support results, while zero damage/absorption stays hidden.
Stat sprites show HP +n, DEF +n, STR +n and ENERGY +n at the affected actor,
including capped healing and shield recovery. Existing actual positive-value
bridges stay authoritative; no resource is awarded for displaying an effect.

SkillHandoff uses 14 rise / 24 flight / 20 arrival frames before native playback.
Arrival uses the shared native SKILLREADY pose for the actual acting party hero.
The transferred skill icon and sparkle finish before the named activation caption.
Camera follows the source head, exact icon arc, hero, native projectile, and hit
body. Artillery follows the existing muzzle and TurretAttack trajectory; lasers
follow their advancing tip. Camera gain and position ease back to the ordinary
view, with fixed controls. Both portrait buffer and adaptive direct-world routes
use the same camera transform. The normal battle route owns this presentation;
independent siege, defense and raid presentations remain separate.

The combat-only CastleConstructionLabel call is removed; lobby construction
status and the real construction job/receipt remain intact.

The continuous test STOP file was created via
output/balance/continuous-f2p-current.json; supervisor.json confirms stopped_by_user.
Its account and failure evidence remain intact. The user's subsequent clarification
authorizes targeted isolated tests of these changes without restarting that campaign.

Skill captions now use an independent 0.65-second display clock: 0.08-second fade
in, brief hold and 0.20-second fade out, with a small vertical drift. A serial
latch prevents a stalled or long native action from repeatedly showing its name.
The caption continues to expire independently of simulation hit stops. Existing
pause confirmation freezes its display clock; leaving combat hides it.

Tests:
- tools/merge_roulette/test_combat.cmd: transient name expiry while sampling the
  same stalled action, later action activation, zero support events, original
  motion/contact/turn/save tests pass.
- tools/merge_roulette/test_combat_log.cmd: delivered-hit totals, targets and
  feed lifetime/capacity tests pass.
- tools/merge_roulette/verify_combat_focus.py: actual native handoff arc, title
  entrance/hold/expiry and zero-value stat sprites at 640x850 and 640x1408.
  Per-run isolated accounts and 32 screenshots; paths in
  output/combat-focus-targeted-20261221.json.
- tools/merge_roulette/verify_combat.py: ordinary combat, native projectiles,
  requested hero motion, damage numbers, guard gains and exactly-once contacts
  pass at both heights (output/merge-combat-review).
- tools/merge_roulette/verify_turret_attack.py: all 19 artillery types at both
  heights pass exact impact damage/timing and resource checks, with 180 captures
  including energy charging and laser flight
  (output/combat-focus-turrets-20261221).

Manual screenshot inspection caught an uncovered black edge during target
tracking. The camera pivot is now bounded to the rendered viewport so the zoomed
portrait buffer always covers the screen. The name-review fixture suppresses
its own debug tab overlay so the normal activation caption can be reviewed.

Build log: output/combat-focus-build-20261221.log.

Final rebuild passes. The final binary repeats the 32 skill/zero-stat captures
and 20 stone/laser captures at both heights. The before/after title and laser
screenshots were inspected directly; the caption is absent after expiry, and
the camera no longer uncovers a black strip. Final visual review:
output/combat-focus-review-20261221/index.html. Binary hash is in build.json.

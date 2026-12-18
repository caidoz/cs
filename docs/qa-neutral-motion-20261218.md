# Neutral motion audit ? 2026-12-18

The expanded data was still present. Several presentation paths bypassed it: equipment/crew pages selected four legacy hero poses; battle support heroes divided the expanded loop clock by six; leader monsters and companions selected `crewPos + frame` rather than their authored CMF neutral script. The captain also advanced the 16-step neutral loop twice as quickly as the gunner. Lobby residents recalculated sprite scale from the currently animated bounds, causing scale changes during the pose.

## Changes

- `GetHeroNeutralMotion` supplies one shared cadence (two 60 Hz ticks per expanded pose). Lead/support/opponent, raid residents, animated hero selectors, equipment/crew pages and existing journey/unlock presentations use it. Static reference poses remain static. Attack, walk/run and skill playback retain their clocks.
- `GetNpcNeutralMotion` samples native neutral scripts, without running AI, movement commands, transitions, contacts or combat effects. It validates indices and retains a legacy fallback. Wired into battle leaders, crew on both sides, lobby residents, companion details, completion residents, field/defense views and raid shop/residents.
- Lobby hero/companion scale uses a fixed neutral reference, preserving the shared foot origin instead of rescaling each displayed pose.
- No save schema, ownership, account growth, reward receipts, paid action clocks or current F2P campaign changes.

## Validation

- Windows Debug build passed: `output/neutral-motion-build.log`.
- `python tools/merge_roulette/verify_neutral_motion.py`: all three heroes retain interpolated poses under 30 fps sampling and repeat over two cycles. Native idle scripts and wraparound validated across the NPC catalog; 394 entries include expanded poses. Six native hero renders per pose (three heroes, both directions), 16 captures.
- Captures/animation: `output/neutral-motion-1797555575048615900/three-heroes-idle.gif`. This is an isolated native renderer fixture, not footage of the natural F2P account. GIF timing approximates the 30 fps cycle because GIF timestamps use 10 ms units.
- `python tools/merge_roulette/verify_combat.py --exe proj.win32/Debug.win32/cs.exe --turn`: passed at 640?850 and 640?1408; neutral loops, allied/enemy ordering, counterattack payment/damage sequencing, native approach/return and bosses at waves 5/10/15.
- `python tools/merge_roulette/verify_lobby_idle.py --exe cs.exe --idle-only`: actual lobby path reaches distinct hero poses at 640?850 / 640?1024 / 640?1408. Evidence: `output/neutral-motion-lobby-only.log`.
- The original combined lobby suite failed its separate expedition reward/energy assertion (`FAIL expedition`, `output/neutral-motion-lobby.log`). That suite is not claimed as passed. The idle-only option stops after the two completed native-pose captures, before the unrelated expedition transaction fixture; it does not alter game code or bypass a player gate.

Windows captures are not an iOS device performance certification. Existing compound boss part controllers and static catalog thumbnails retain their native behavior.

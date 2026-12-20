# Combat word sprites and brief turn sweeps

Runtime uses a new approved flat atlas `res/combat-text-native.png`. The old
scrolling sentence renderer is no longer called. Healing and defense recovery
show `HP UP +122`, `DEF UP +64` over the affected side; observed attack gain shows
`STR UP +37`. Exact integer amounts use the same sprite alphabet, including +.
Damage/absorbed-hit numbers and native status effects remain at their targets.
Duplicate recovery-only bare numbers are hidden in the normal battle route that
previously displayed the scrolling log. Siege/defense retain their independent
numeric feedback. No rectangular log background
or turn-banner frame is drawn.

Both PLAYER TURN and ENEMY TURN use a 0.5-second right-entry/left-exit sweep,
with 0.24-second centered hold. Normal and field phases share one visual-only
state; siege reuses its existing turn event. No simulation, contact, fee,
cooldown, inventory, account or save-schema changes are made.

Assets: `content/combat-text-v1-20261220/README.md`. Original EF glyph faces and
their proportions are reused, with additions matched to cap height and tracking.
No general UI text/font change. Original ef.png and goldFont.png are unchanged.

Checks:

- `tools/merge_roulette/test_combat.cmd`: model/contact tests and new monotonic
  half-second sweep, side replacement, repeated-side deduplication, popup expiry
  and cumulative HP 100+22=122 checks.
- `tools/merge_roulette/verify_combat_text.py`: isolated native 640x850 / 640x1408
  captures of stat sprites and both three-phase turn sweeps; encoded combat and
  ownership snapshots must stay identical during presentation.
- `output/combat-text-20261220/build.log`: native build.

The visual fixture is separate from the ongoing F2P campaign and grants no
inventory or currencies to it. The model/contact suite, native build, all 14
stat/turn captures, and the existing ordinary-combat review at both viewport
heights pass. Native combat review also validates full motion completion, native
bullet impact, hero requests and animated guard/damage bars.

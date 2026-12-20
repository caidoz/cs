# Equipment support targets and seven cell stages — 2026-12-20

Body equipment previously entered the generic enemy-impact branch even when its
damage was zero. Support contacts now burst on the allied hero and use the native
power-up sound. Before contact, a short trail travels from the board card to the
hero. Defensive gear uses blue; footwear uses yellow; other support uses green.
The model contact, receipts and action duration remain unchanged. Actual guard
changes continue through AnimatedValue and the existing friendly StatPulse bar.
No enemy recoil, hit stop, hit flash or sword-hit audio is emitted by body gear.

## Draw and merge answers

Battle roulette builds its role pool from **owned, eligible one-star companions**.
With no acquired companions, no companion roles enter that pool. Chest rewards do
not require previous companion ownership: CrewChestAvailable checks the castle
catalog and the companion's owner hero. No acquisition grants were added.

The current six-tier virtual weapon recipe advances appearance detail by six
(capped at 34), through MergeTrees::GearDetail. Thus merging starter clubs can
produce a lightning/crystal sword. This is the existing recipe, independent of
the separately displayed catalog growth order. This change does not silently
rewrite acquired identities or change the six-tier merge rule.

## Authored geometry

| Stage | Cells | Geometry |
|---|---:|---|
| 1 | 2 | 1×2 |
| 2 | 3 | 1×3 |
| 3 | 4 | 2×2 |
| 4 | 5 | two columns of 3+2; original tree keeps its T |
| 5 | 6 | 2×3 |
| 6 | 7 | two columns of 4+3 |
| 7 | 8 | 2×4 |

Each stage contains five catalog entries. Sword presentation order moves the two
original polearms into the seven-cell stage, retaining their identity and natural
staff proportions. Persisted identity numbers are unchanged. All rotations use
the same artwork/mask pair. Empty cells remain usable. Authoring checks every
opaque source pixel against occupied cells, preserving aspect and whole artwork;
there is no new runtime per-item scale or fit behavior. The original tree grid,
pivot (47.5, 88.5) and runtime asset entry remain exact.

Native/grid exports use the same pixels, at the existing common runtime scale.
Existing idle footprint restoration preserves cards, rotations and tray overflow;
queued paid actions keep their frozen geometry until they finish.

## Art source and prompts

Built-in image_gen was used for two five-item redraw atlases. Project copies:

- `content/swords/grandeur-v3-20261219/slender-three-cell-source-20261220.png`
- `content/weapons/ranged-refine-v2-20261219/guns/three-cell-source-20261220.png`

Sword prompt: redraw identities 6–10 as five separate upward swords in one
transparent row, preserving silver arrow/blue diamond, blue crystal leaf/green
guard, blue crystal/gold guard, rose spiral and violet angular/amber gem themes.
Naturally long slender blades, blade length about five blade widths, total
height about 3.2 total widths, native pixel shading, connected opaque silhouettes,
no panels/text/glow/shadows. Preserve original identity motifs and colors.

Gun prompt: redraw identities 6–10 as five upward guns in one transparent row,
preserving blue/gold twin barrels, silver/cyan single barrel, blue/gold single
barrel with side nozzle, silver/gold twin barrels and magenta/gold flower single
barrel. Practical moderately longer barrels, narrow grips, compact receivers,
bands and opaque native outlines, no thin rifle poles, inflated receivers,
text/grid/glow/shadows. Preserve barrel counts and individual designs.

The existing authoring scripts slice these atlases into explicit per-ID overrides
and uniformly export them. Source atlases and historical candidates remain.

## Verification

- `python tools/swords/verify_weapon_cell_stages.py`: all 70 sword/gun identities;
  seven stages, occupied-cell alpha containment, native aspect, shared grid/held
  pixels, published asset equality and exact original tree.
- `tools/swords/test_grandeur_geometry.cmd`: 140 sword save/rotation/pending-action
  migrations and native transform checks.
- `tools/swords/test_ranged_geometry.cmd`: 280 ranged save/rotation/pending-action
  migrations; boomerang content unchanged.
- `tools/merge_roulette/test_combat.cmd`: presentation/contact gating and turn
  model tests, including guard restoration and mixed roulette pools.
- Native combat review at 640×850 and 640×1408: existing projectile, damage,
  companion handoff and animated defense gain checks pass. Captures reside in
  `output/merge-combat-review/{850,1408}`. These are isolated QA fixtures, not the
  ongoing natural F2P campaign.

Windows review executable: `proj.win32/Debug.win32/cs-gear-stages-20261220.exe`.
Build log: `output/gear-stages-build.log`. The natural account was not opened,
reset or granted items by this work.

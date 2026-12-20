# Fixed sword-stage artwork and grid study

2026-12-20. Fixed-footprint comparison history, image-only proposal.

**Latest:** the user selected the RIGHT/B artwork, then requested the remaining
adjustments for all35 swords. See `../approved-b-v10-20261220/README.md` and
`output/sword-approved-b-20261220/index.html` from the repository root.

| IDs | Native rarity | Authored footprint |
| --- | --- | --- |
| 01–10 | 1–2 stars | 1×2, two cells |
| 11–15 | 3 stars | 1×3, three cells |
| 16,17,19,20,22 | 4 stars | 2×2, four cells |
| 18 | 4 stars | 1×4, four cells |
| 21 | 4 stars | T: top3×1 plus centered1×2 handle, five cells |
| 23,24,25,27,28,29 | 5 stars | 2×3, six cells |
| 26 | 5 stars | 1×5, five cells |
| 30–35 | 6 stars | 2×4, eight cells |

The largest member establishes each ordinary stage's common physical size.
Source art is uniformly resampled, never stretched independently along axes.
Each ordinary stage preserves smaller earlier members, and its final images
increase in actual height and opaque area within that stage. Special polearms
and the tree have the explicitly requested independent envelopes. Authored
occupancy is authoritative; it is not inferred from tiny opaque pixel crossings.
The tree's four lower side cells remain empty and no painted pixel crosses into
them. Frame pixels and all artwork are presented at the same64px cell scale.

The new compact4-star stage, tall polearms, and T shape produce height/area
changes across stage/shape boundaries; this revision does not claim universal
monotonic height or painted area across every adjacent ID. Actual measurements
are in the review CSV. The previous v8 automatic footprint review is archived
and unchanged. Guns and boomerangs retain their preceding study sources.

## Selected source and alternatives

Built-in **image_gen** produced three rarity strips. Exact prompts and outputs
are in `generation-prompts.json` and `generation-results.json`.

The five ordinary4-star swords were further redrawn to keep their identities
while becoming compact. **Selected:** `compact-five-source.png`, prompt
`compact-five-prompt.md`, provenance `compact-five-provenance.json`.

`compact-five-broad-source.png` was initially an alternative; the user explicitly
preferred and APPROVED it after the side-by-side review. The v10 builder consumes
it for IDs16/17/19/20/22 and reauthors the other30 in the same treatment. The v9
builder remains the earlier A-style comparison for history. These are alternative
renders of the same IDs, not extra catalog weapons.

IDs01..15 use existing v8 artwork. IDs18/21 and23..35 use the new rarity strips.
Original runtime sources and exact production tree pixels are not modified.

```powershell
python tools/swords/build_fixed_sword_stages.py
```

Review: `output/sword-fixed-stages-20261220/index.html` from repository root.
`swords-grid.png` places35 IDs in seven columns/five rows.
`swords-by-star.png` groups the **same final35 swords**, one rarity per row.
They are two arrangements of identical final assets, not two artwork proposals.
Both show ID, numeric rarity/stars, footprint and exact occupied-cell count.

No runtime resource, board capacity, expansion/payment rule, save, receipt,
running account or combat clock is changed by this proposal.

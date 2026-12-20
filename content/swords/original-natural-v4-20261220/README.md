# Original-based natural sword study

This is an image study, not a runtime deployment. The user requested artwork
growth first, then a footprint inferred from the finished artwork. Earlier
two/three/four/etc. cell stages do not constrain this draft.

- Original identity references: the 35 untouched `content/swords/source/w0_*.png`
  legacy sheets, with source rectangles from `content/swords/sprites.json`.
- Built-in image_gen redraw: `source-atlas.png`; exact prompt in `prompt.md`.
- `art/`: completed individual swords, with increasing actual pixel height in
  ID order. Polearm length increments at IDs 18 and 26 carry into later IDs.
- `grid/`: the exact same artwork pixels, with transparent padding only.
- `manifest.json`: artwork dimensions and proposed occupied cells.
- Generator: `tools/swords/build_original_natural_swords.py`.
- Comparison: `output/sword-original-natural-20261220/index.html`.

The first sword establishes a 1×2 grid at 64 display pixels per cell. Occupancy
is derived afterwards from alpha, without scaling or distorting the artwork.
Completely empty outer rows/columns are removed. Native aspect and ID order
are retained. Original source hashes are in `original-provenance.json`.

Runtime weapon assets, equipped silhouettes, board rules, paid actions, saved
items and the running natural account are unchanged by this draft.

# Roulette overflow and discard

Spinning requires no unresolved tray results and a valid board. Drag one pending result or board card onto the discard bin to remove exactly that card, with no cost or refund. A spin turn completes after every result is placed or discarded. Card movement and input rules are unchanged.

## Current artwork (2026-12-06)

Runtime: `Resources/res/roulette-discard-bin.png`. Master: `asset_library/production/roulette-discard-bin.png`. Two equal square alpha frames show the same wooden salvage bin closed and open, with dark forged-iron bands, bronze rivets and a muted red discard stripe. It matches the castle/equipment pixel palette and has no face or monster features. Renderer reads the actual sheet dimensions and preserves frame aspect ratio in the existing 56px target.

Built-in image_gen created the sprite; authoring output and prompt are in `asset_library/work/discard-bin-20261206/`. Promote through runtime_assets.py, optimize losslessly and stage. No authoring images belong in Resources.

## Retired artwork

The modern silver tin was still actively referenced while the older mimic had been retired from runtime but retained a reference master, compressed production copy, old image-name entry and obsolete QA script. Both old designs have now been deleted from masters, production encodings and staged resource copies. The old image ID/name and mimic-specific verifier were replaced, retaining the enum slot to avoid shifting following IDs. Historical QA screenshots/reports remain evidence, not deployable resources.

## Validation

`python tools/merge_roulette/verify_discard_bin.py` checks transparent closed/open frames, aligned baselines and real native drag-to-discard at 640x850 and 640x1408. It requires `proj.win32/Debug.win32/cs.discard-bin.exe` and uses named isolated fixture accounts. The fixture checks lid proximity, three individual removals, unchanged cost and normal turn completion. It does not claim natural acquisition evidence.

Opponent discard destination is visible during real discard drags and release feedback. The same bin/lip draws in front of an oversized held card; release shrink is drawn behind it. `verify_discard_bin.py --exe <current-preview.exe>` tests player Core drags; `verify_siege_opponent.py --exe <current-preview.exe> --pending-only --height 850 1408` checks actual opponent target/open/release rendering and individual removal.

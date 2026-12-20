# Board equipment alignment

The user noticed the starter club sitting too close to the lower star badge and approved centering the actual visible artwork in the remaining card area.

The user subsequently corrected the scope: every equipment image must be centered. This supersedes the initial weapon-only and small-rectangle restrictions. All225 equipment images (105 weapons and120 body gear) now use the same opaque-bounds centre, with no family, size or mask exclusion. Companions retain their established character foot anchors.

`boardGearArtwork` requests21 logical pixels for the existing18px badge plus its3px bottom margin. Both UV clipping and image drawing use the same opaque presentation pivot, including quarter-turn rotations. Available badge clearance is capped at the actual spare vertical space; large gear is still centered and never shrunk or pushed outside the card to create extra room. Bounds come from unchanged active textures through `tools/items/build_weapon_card_bounds.py`, exported into `Classes/Data/WeaponCardBounds.h` (legacy filename, now225 entries). Scale, source pixels, combat/held grip pivots, menu placement and footprint geometry remain unchanged.

Native before/after review: `python tools/items/verify_weapon_card_center.py --standard`, using the standard Win32 build and an isolated local account. All225 bound records are checked against live RGBA textures. Twelve captures cover all18 equipment families upright and rotated; previous placement is left and new placement right. Evidence is `output/weapon-card-center-20261220/native-standard.json`.

Regenerate the bounds header after any later authorized equipment-art replacement. This task does not edit images or any stats, accounts, saves, ownership, prices, actions or timers.

The standard `proj.win32/Debug.win32/cs.exe` is also rebuilt. Its first link encountered an existing PDB FORMAT(11) error; the old PDB was archived under `output/weapon-card-center-20261220/link-backup` and a nonincremental debug link succeeded. Standard executable verification uses `python tools/items/verify_weapon_card_center.py --standard` and records `native-standard.json`.

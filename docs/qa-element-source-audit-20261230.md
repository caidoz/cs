# Original affinity-art audit — 2026-12-30

The prior neutral orb was drawn before a proper source audit. That procedural drawing is removed. The equipment layout, native enhancement/ownership/economics and actual affinity table remain unchanged.

Inspected original icon atlas contact sheets for `i0` through `i7`, plus `sIcon.png`, `statusIcon.png`, `attr.png` and the legacy lobby art; traced `IconDef.h`, the native item icon table, effect rendering and the original December 16 affinity implementation record. Existing extended gear-atlas reviews already cover `i8`/`i9`.

| Display | Original source | Meaning |
| --- | --- | --- |
| Fire | `i3.png`, cell 0 / icon 192 | Original native fire-affinity art |
| Frost | `i3.png`, cell 1 / icon 193 | Original native frost-affinity art |
| Thunder | `i3.png`, cell 2 / icon 194 | Original native thunder-affinity art |
| Holy | `i3.png`, cell 3 / icon 195 | Original native holy-affinity art |
| Dark | `i3.png`, cell 4 / icon 196 | Original native dark-affinity art |
| Neutral | `i0.png`, cell 50 / `ITEM_GEM_PERL` | Explicit reuse of the original pearl artwork; not an original dedicated neutral icon |
| Earth | `i1.png`, cell 4 / icon 68 / iron ore detail 0 | Explicit reuse of the original ore artwork; not an original dedicated earth icon |

No dedicated neutral or earth symbol was found in these inspected original icon/effect atlases. `attr.png` contains attack/effect animation fragments; `statusIcon.png` contains ailment icons; `sIcon.png` contains skill art. They are not an unused complete seven-affinity icon set. The former earth constant points into an empty skill-atlas cell, and icon 199 is explicitly the unknown-item question-mark icon, so neither is relabeled as a real affinity asset.

Runtime resolves the two reused originals through `GetItemIcon` and renders all seven via native `DrawIcon`. No procedural icon, new image file, atlas edit, per-item scale/crop data, changed element assignment or economic change is introduced. Audit contact sheets are inspection artifacts only under `output/element-source-audit-20261230`.

Bounded native fixture checks use separate accounts and close their own windows afterward. The user's manual account and continuous F2P STOP are retained.

Final Debug 640x1408, Debug 640x850 and Release 640x850 passed the retained native input/equip/upgrade/MAX checks (14 captures per case). Native neutral-art captures match the original pearl opaque pixels with zero mean RGB error in all three cases; final executable hashes and source coordinates are in verification.json. The native screen was visually inspected. Source hashes remain identical to the audit; no source image was edited. Both configuration builds exited zero and passed existing protected-resource checks. Normal executable replacement waits for the running user game to close, without terminating it.

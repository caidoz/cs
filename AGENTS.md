# Resource workflow

# Visual identity

- User direction (2026-11-29): ultra-simple retro UI. Flat solid panels, thin pixel lines, minimal decoration. Color accents and detail belong to characters, monsters and content, with the castle as the maximum complexity reference.
- Preserve the main-menu representative background image sets, including castle-specific equipment dressing rooms and menu room scenes. Simple UI styling does not authorize removing scene artwork.
- Projectile art must match the current characters' painted pixel-material tone. Both event and package shortcuts use generated, content-specific painted icons in the same tone, with transparent 64 x 64 canvases and no UI frames. Keep the left and right lobby rails visually consistent.
- Do not add ornate metallic frames, jewels, gradients, bloom, large auras or generic mobile-game presentation to UI. Lobby shortcut art is small, unframed pixel art at the characters' pixel density; effects are sparse pixel feedback only.
- User direction (2026-11-29): item cards have opaque, very simple low-contrast backgrounds and thick solid borders. Distinguish companion, equipment, material, gold and lightning cards with corner silhouettes and restrained background motifs; preserve rarity colors. This is a card-specific exception to thin UI lines.
- User direction (2026-11-29): keep an animated pixel campfire in the lobby with sparse, randomly timed rising embers. Boarding entrances must use door artwork and coordinates extracted from each of the 19 castle exteriors; never overlay a shared generic gate.
- Every popup border uses DrawUiPopupFrame (analytic nine-patch); fixed dialogs use RetroUi::Dialog. Do not reuse lobby/navigation button art as a popup frame or stretch a whole frame texture.

- User instruction (2026-11-18): do not create art or intermediate files inside `Resources/res`, and do not create new subfolders there.
- All future image work must start outside the build resource tree. Import only final assets that are actually used by the game; a loader reference or preload alone is not evidence of use. Keep unused finals, alternatives and source files in the external asset library.
- Generate drafts, source artwork, variants, references and intermediate exports in `asset_library/work/<task>/`. Existing reference art is in `asset_library/reference/Resources/res/`.
- Promote only a selected final asset using `python tools/assets/runtime_assets.py add <source> --name <flat-name.png>`. Production masters live in `asset_library/production/`; new runtime names must be flat (`res/<flat-name.png>`).
- `content/runtime-assets.json` is the explicit build allowlist. Do not add recursive directory globs to build packaging. Every runtime image must be directly under `res/`; there are no legacy subfolder exceptions. Keep image-name strings and dynamic filename formats flat too.
- Run `python tools/assets/runtime_assets.py stage` after editing a production/reference master. `Resources/res` contains generated runtime copies only. Never edit these copies directly.
- For PNG changes, run `python tools/assets/optimize_images.py --apply` before staging. It preserves original masters and verifies exact RGBA pixels, dimensions and alpha-channel semantics. Edit `original_source` for encoded assets; staging rejects stale encodings. Existing .png runtime IDs can contain lossless WebP payloads; inspect format magic instead of relying on the suffix.
- Keep runtime data (`Resources/data/content.pack`), fonts and audio approved in the same catalog. Source art, metadata, prompts, backups, logs and archives must not be bundled.
- Validate with `python tools/assets/runtime_assets.py check` and native runtime reviews. Android's asset-pack task stages only approved files automatically.
- Keep runtime images below the catalog's 200 MiB image budget. The removed two-castle duel must not be restored; current PVP is the single enemy-castle siege in `Classes/MergeSiege.inc`, sharing the basic castle renderer.
- Preserve the source aspect ratio of artwork. Only UI window/button frames and transient animation effects may scale the axes independently. Castle hull visible widths must remain equal.

- Lobby shortcut icon artwork uses a 64 x 64 logical-pixel canvas. This applies to the artwork, not a global minimum for button frames or touch areas. Preserve simple unframed pixel art and reserve separate space for captions.

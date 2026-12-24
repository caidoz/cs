# Boss arrival heraldry and warning

The new BOSS banner follows the approved crimson ENEMY TURN heraldry. Imagegen used `Resources/res/turn-heraldic-v1.png` as its style reference and generated one transparent sibling sprite with the exact four-letter BOSS title. The final RGBA PNG is promoted without pixel edits. Monster names remain dynamic localized game text.

Production source: `asset_library/production/boss-arrival-heraldic-v1.png`. The runtime copy has identical bytes. The original generated file and prompt metadata remain under the task output and the imagegen source directory.

`tools/audio/compose_boss_warning.py` authors the original 1.45-second two-pulse warning through the established deterministic SFX pipeline. Production OGG and identical Apple PCM exports are `sfx-boss-warning.ogg` and `ios-sfx-boss-warning.wav`. Stable legacy cue 69 (`M_EMERGENCY`) is used; no cue IDs are inserted or shifted.

Only these three assets are added through the explicit runtime asset catalog. Existing turn artwork, actor art, gear, fonts and audio masters are unchanged. Native checks, before/after tutorial screenshots, audible preview, source/resource hashes and limitations are in `output/boss-arrival-20261224` and `docs/qa-boss-arrival-20261224.md`.

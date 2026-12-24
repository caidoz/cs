# Approved A heraldic turn banners

The user selected concept A on 2026-12-23 and asked to remove the old turn style.
The old geometric panel and TACTICAL PHASE / ALLIED COMMAND / HOSTILE ADVANCE
copy are removed from runtime. There is one shared drawTurnCallout renderer,
now using only the approved heraldic artwork; there is no fallback old panel.

`approved-reference.png` preserves the exact selected comparison image.
`turn-banner-atlas.png` is the full-size transparent production extraction,
1536×1024 RGBA, produced using built-in imagegen editing. No scripted repaint,
resizing or alpha alteration was applied to the generated PNG. Transparent
pixels can retain hidden RGB; alpha is preserved exactly.

Exact final edit prompt, reference and generated source path:
[image-edit-prompt.json](../../output/heraldic-turn-20261223/image-edit-prompt.json).
Original concept-generation prompt A:
[prompts.json](../../output/turn-style-concepts-20261223/prompts.json).

Project asset paths:

- `content/heraldic-turn-v1-20261223/turn-banner-atlas.png`
- `asset_library/production/turn-heraldic-v1.png`
- `Resources/res/turn-heraldic-v1.png`

The two source rectangles are HERO `(108,128,1320,340)` and ENEMY
`(108,632,1320,340)`. The shared 568px maximum logical width and uniform aspect
preserve crowns, spear ends, crests and hanging cloth. The previous lower edge
is retained where possible with 72px of clearance below the top safe inset.
Native text is baked into the user-approved image, independent of readable UI
font adapters and combat effect atlases. World art, actors and gear are unchanged.

Entry direction, alpha, 0.22/1.10/0.28-second presentation phases and short-turn
queue are unchanged. Combat text support/stat labels retain their existing code.

Review and native timeline:
[index.html](../../output/heraldic-turn-20261223/index.html).

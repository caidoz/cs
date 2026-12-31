# Thin UI text outline

The shared ordinary TTF drawing path now enables one black native glyph-pixel outline before retaining the existing black lower shadow (alpha 145, offset 0/-2). It uses Cocos Label's native outline, not multiple shifted copies or an extra outer stroke. The one native glyph-pixel width follows the existing label/viewport transform; this does not claim a fixed physical display-pixel width at every device scale.

The original official Maplestory Bold and whole-string multilingual fallback remain unchanged, along with text faces and the shared button contrast policy. No fonts, images or provider artwork are changed. Native combat/HIT artwork remains intact. Tutorial Speech stops adding its separate wider colored rim and inherits this same thin black edge.

Files: PixelTextStyle.h, Func_Text.cpp and CastleTutorialRuntime.inc. Captions, prices, counters, descriptions and headings that already use the common UI path receive the same edge. Geometry, touch bounds, game data and account saves remain unchanged.

Native verification: PASS real Core shop/equipment/crew/castle navigation, asset preservation on inspection, lobby return and single normal admission at both 640x1408 and 640x1069. Existing native captures from hero-unlock-status-20261228 provide the before comparison; current captures and verification.json are under output/ui-thin-outline-20261228. Examples include small 0/2 and 30/100 counters, ordinary white text, and navy captions on yellow/green buttons. Native QA uses isolated accounts and preserves the running F2P account.

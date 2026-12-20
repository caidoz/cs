# Smooth UI font sources

Primary: unchanged Pretendard Medium, SIL OFL 1.1.

- Official source: https://github.com/orioncactus/pretendard/tree/main/packages/pretendard/dist/public/static
- Runtime file and upstream license: `Resources/fonts/Pretendard-Medium.otf`, `Pretendard-LICENSE.txt`.

Fallback: `CastleUiFallback-Medium.ttf`, a renamed SIL OFL derivative produced
by `tools/ui/build_readable_fonts.py`. It combines static weight 500 instances
of Noto Sans KR, Thai and Arabic, and missing shipped CJK glyphs from Noto CJK.
Glyph silhouettes are preserved; supplementary CFF outlines are converted
to quadratic curves with a one-source-unit tolerance. FontTools retains script
layout tables. Native text shaping behavior is unchanged.

- Noto Sans KR source and license: existing `content/font-review-20261216/fonts/NotoSansKR.ttf` and `NotoSansKR-OFL.txt`.
- Noto CJK: https://github.com/notofonts/noto-cjk/tree/main/Sans/OTF/Korean
- Noto Sans Thai: https://github.com/google/fonts/tree/main/ofl/notosansthai
- Noto Sans Arabic: https://github.com/google/fonts/tree/main/ofl/notosansarabic

Each source license is retained here and copied into the combined runtime
`CastleUiFallback-LICENSE.txt`. Modified font family/full/PostScript names use
Castle UI Fallback. Run the generator with fontTools, then stage the explicit
runtime asset manifest. Old pixel font files remain for frozen test binaries.

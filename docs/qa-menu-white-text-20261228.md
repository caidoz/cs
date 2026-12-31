# White menu lettering ? 2026-12-28

All shared menu action captions, prices, quantities, selected tabs and disabled action captions now use white (#FFFFFF). UiButtonColorPolicy::ink returns white for all faces; disabled text is white too. The existing Cocos native one glyph-pixel black outline and black lower shadow (alpha145, offset0/-2) remain unchanged. No extra stroke or shadow copies were added. Button face roles, sizes, touch bounds, fonts, native combat/HIT and provider artwork remain unchanged.

Native Core checks passed at640x1408 and640x1069: shop/equipment/crew/castle inspection, assets preserved, back navigation and unchanged admission quote. Recorded5556 menu caption draws all useFFFFFF. Existing color tests passed with white/edge contrast; bright button face contrast alone is not claimed.

The old UI-polish protected-file baseline separately flagged previously approved MergeRouletteModel, runtime registry and first-gauntlet resources. Its failure is retained in tool output; the model matches the pre-change v50 snapshot and native build approved-resource/castle-contour checks pass. These historical differences are explicitly recorded in verification.json rather than replacing the old baseline.

Evidence: output/menu-white-text-20261228/index.html, verification.json, core-*/results.json and button-colors.tsv. Installed verified executable as proj.win32/Debug.win32/cs.exe; previous executable preserved in the evidence directory. Ongoing F2P campaign/account were not interrupted or reset and retain their reviewed frozen executable.

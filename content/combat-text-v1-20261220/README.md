# Native combat word effects

User authorized HP / STR / DEF effects matching the original CRITICAL family,
including its tracking and condensed glyph proportions, plus brief right-to-left
PLAYER TURN / ENEMY TURN callouts. These replace the visible scrolling result
feed; existing native hit numbers, ailments, entrances and deaths remain visual.

`tools/ui/build_combat_text.py` exports `combat-text-native.png` and
`Classes/Data/CombatTextArt.h`. No installed/system font or goldFont is used.
The faces for ! A C D E G I L P R T U X are extracted from the unchanged original
`ef.png` CRITICAL / GUARD / PIERCE / EXTRA regions. The missing F H M N S Y and
digits/signs are sampled from the archived built-in imagegen output, normalized
to the native cap height and per-letter advances, then given one common palette
and rim. Cap height 20 source pixels, face-to-face tracking 6, word-space advance
12. All runtime glyphs, including numeric values, share the same metrics and
one uniform zoom. The original ef.png is unchanged.

Built-in imagegen source prompts: use `reference-native-text.png`, a nearest
neighbor crop of the existing text family; produce eight transparent rows HP UP,
STR UP, DEF UP, SPD UP, PLAYER TURN, ENEMY TURN, HEAL, SHIELD, matching narrow
upright cream block faces, peach rim and dark red outline, tight tracking,
without gold, extrusion, soft glow or italic. Numeric source prompt: the twelve
separated glyphs 0 1 2 3 4 5 6 7 8 9 + -, same native style, transparent gutters.
The first wider generated draft was rejected. Whole generated rows are not used
as runtime words; only missing glyph faces are selected for the measured export.

The used final atlas is promoted through `tools/assets/runtime_assets.py add`,
losslessly optimized and staged using the explicit runtime catalog. Source sheets
remain here. Review: `output/combat-text-20261220/index.html`.

Turns last 0.50 seconds: enter 0.12, hold 0.24, leave 0.14. Both sides enter from
the right and leave left; changing side replaces the current notice. No new
input lock, model delay or payment wait is introduced. Existing siege sequencing
and tutorial gates retain their original clocks.

HP UP and DEF UP report actual committed recovery, STR UP reports the observed
attack-power gain from gear changes. Passive gloves do not acquire a fictitious
cooldown/cast. ENERGY UP reports actual credited board energy from footwear,
never a made-up speed increase. These labels do not grant anything.

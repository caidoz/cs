Game locale catalogs
====================
ui.tsv contains 12 locale columns with stable saved language IDs: ko, en, ja,
zh-Hans, zh-Hant, es, pt, fr, de, th, id and vi. The Korean source phrase is
the lookup key in ui.tsv (58 settings/shared labels). game.tsv adds 6,763
compiled authored game text keys, with a separate source column followed by
all 12 locale columns. It covers story, tutorial, equipment, skills, companions,
monsters, castle, combat, rewards, shops, events and service/error messages.
Legacy strings are included for coverage; this does not reactivate retired
content, currencies, rewards or purchases. User names, account IDs, coupon
codes, paths, save IDs and economic values are preserved.

Shared text rendering chooses the existing NeoDGM pixel font
for ASCII/Hangul and the unmodified GNU Unifont OTF for other scripts.
Dynamic formatted text is matched after the original game formatting; converted
translations are never passed as new printf programs. Framed dialogue reflows
when the saved language changes. Ambiguous weekday and battle-energy labels
use explicit context keys. A legacy private-use bullet is normalized to U+2022
in displayed values while retaining the original lookup key.

Authoring and validation
========================
python tools/settings/build_catalog.py regenerates the settings subset.
python tools/settings/extract_english_ui.py refreshes the approved English UI
inventory; python tools/settings/extract_game_text.py refreshes source locations.
tools/settings/translate_game.py has resumable english, targets, review and
catalog stages; consult --help. Its Python environment needs ctranslate2,
sentencepiece and opencc-python-reimplemented. Reviewed terminology, story,
numeric overrides, target-language corrections and authored rows live alongside
the generated caches. The opening/tutorial also has authored Japanese wording.
python tools/settings/verify_game_catalog.py independently checks exact source
coverage, every language field, printf types/order, original numeric literals,
remaining Korean in foreign translations and shipped font glyph coverage.
tools/settings/test_runtime_catalog.cpp tests the actual runtime loader/matcher
against both shipped TSVs, including exact and dynamically formatted strings.
Only ui.tsv, game.tsv, fonts and their licenses enter the runtime allowlist.
Models, raw caches and authoring metadata are not packaged.

Translation provenance and limits
=================================
Translations were produced locally with machine assistance and authored
terminology/story/UI corrections. Source/English translation used MADLAD-400
3B (Apache 2.0); multilingual targets used M2M100 418M (MIT); Traditional Chinese
was converted with OpenCC s2twp. Raw generated JSON caches are intermediate
authoring outputs and may contain rejected translations; game.tsv is the
validated runtime output. No text was sent to a hosted translation service.
https://huggingface.co/google/madlad400-3b-mt
https://huggingface.co/facebook/m2m100_418M
https://huggingface.co/jncraton/m2m100_418M-ct2-int8
All-language source coverage and functional QA are distinct from native-speaker
editorial certification. Native editorial review, terminology polish and actual
device QA remain release tasks; do not describe this as human-certified prose.

GNU Unifont 16.0.01 compiled font, chosen under SIL Open Font License 1.1:
https://unifoundry.com/pub/unifont/unifont-16.0.01/font-builds/unifont-16.0.01.otf
https://unifoundry.com/unifont/
https://unifoundry.com/LICENSE.txt
The original font and complete license are shipped together under fonts/.

Local notifications
===================
Only energy-full and the saved paid construction deadline are scheduled when
the app backgrounds, the master/category switches permit it and the operating
system permits notifications. Foreground entry cancels only IDs 501/502.
No push provider, marketing audience, remote credentials or economic grants
are created. Android uses inexact alarms; OS power policies may delay delivery.
iOS uses UNUserNotificationCenter. Desktop hides unsupported notification UI.
Android emulator tests do not certify physical-device delivery or Apple builds.

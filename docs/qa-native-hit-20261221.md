# Native HIT artwork restoration — 2026-12-21

User reported that HIT art and its preceding gold image digits had been replaced
without a request. Git records the shared readable numeric/English adapter change
in commit c5de24dc at2026-12-20 17:03:54+09:00. DrawGoldNum and DrawGoldAlphaText
were changed to DrawReadableLegacy, so DrawHitCombo inherited ordinary font
rendering instead of its combat art. The broad adapter change missed the combat
exception; the current supply/start-button corrections did not introduce it.

DrawHitCombo now has a dedicated atlas-only implementation. Digits use the
unchanged goldNumData / GOLDFONT_IMG glyphs, original advances, comma grouping
and brown edge passes. HIT uses the existing48x22 source region at430,358 in
ef.png. A uniform scale retains the existing32px caption height and native
aspect. The caller's animation, zoom, lifetime, positions and render state are
preserved. Width measurements use the same atlas metrics as the actual paint.

Normal combat and merge combat already call DrawHitCombo. The legacy demo's
direct ordinary-adapter calls now use it too. Ordinary UI text/number helpers
remain unchanged; the entire Func_Graphics.cpp prefix/suffix outside the HIT
block was compared with the prior release checkpoint. Func_MergeRoulette.cpp
differs only at its two HIT width calls. No source art, ordinary font, damage,
contact schedule, save data, actor/equipment scale, camera or paid clock changes.

Regression controls: check_native_hit_combo.py rejects HIT paths through the
ordinary text adapters and requires both native atlases. Windows builds and
Android delivery packaging run it. A mutation test confirms the original
DrawGoldNum adapter regression is rejected. The existing outdoor scale and
per-file release-scope guards are retained.

Verification: Windows Debug and Android Release builds pass. Native captures at
640x850/1408 show2/12/123/1,234 at0.6x,1x and1.5x (six captures). Pixel checks
require actual gold digit colors and authored pink HIT colors, asset-draw logs
require goldFont.png and ef.png, and model/account snapshots remain unchanged.
A real12-contact Gatling fixture passes six further combat captures; summed
damage equals its planned amount and commits exactly once. The live6-HIT image
was visually inspected along with the atlas comparison sheet.

Evidence: output/item-series/runtime/native-hit-850-1797835179777633700,
native-hit-1408-1797835187091791000, and
native-hit-live-contacts-850-20261221. Builds:
output/native-hit-build-20261221.log and output/android-native-hit-20261221-build.log.
Only isolated QA accounts were used. Continuous F2P remains stopped.

Final checkpoint: output/release-native-hit-20261221/source-manifest.json,
2359 source/resource hashes. Exact scope, native HIT and outdoor scale packaging
guards pass. All1458 approved assets match their source bytes. Android signer
matches the preceding delivery. APK SHA256:
7769132729004ea9ec712b8083e19dcea91bfaeea4239be6ff15222eca6877a7.
Messenger delivery: output/android-test-20261221-native-hit. No physical Android
device installation was performed in this task.

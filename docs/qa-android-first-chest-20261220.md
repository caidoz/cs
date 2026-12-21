# Android tutorial first-chest crash

## Reproduction and cause

The original signed ARM64 delivery APK (`5ec2d3c81f95566d3726cfd49058105fe271f359476dd14d6f8f1f78b369092f`) was installed in a new, private API 36 x86_64 AVD with the ARM64 native bridge. Actual touches completed guest setup, supply preparation, spin, merge and attack. Opening the first earned tutorial chest reproduced SIGSEGV on the GL thread.

The native build ID `998ccbddc4ab896b929b0394e92067a02ae5b1fb` matched the unstripped library. `llvm-addr2line` identified `RewardPopup::front`, `RewardPopup.inc:135`, while reading the temporary RenderTexture sprite. This was an ABI mismatch, not a missing image: model-first includes parsed libc++ under `#pragma pack(8)`.

ARM64 compiler probes, using the same release compiler flags:

| Include order | std::function size/alignment | Node size | RenderTexture size |
| --- | --- | --- | --- |
| Original model first | 40 / 8 | 720 | 1576 |
| Engine first | 48 / 16 | 768 | 1728 |
| Fixed model first | 48 / 16 | 768 | 1728 |
| Fixed model inside caller pack(1), then engine | 48 / 16 | 768 | 1728 |

`MergeRouletteModel.h` now loads dependencies with native packing, restores the caller's setting, and limits its pack(8) region to model declarations. Serialized run encoding/version and legacy packed save declarations remain unchanged. The packed-caller compiler probe also checks that the caller's pack(1) is restored.

## Verification

- Android standalone Release build passed; APK signature v2 verified.
- All 1,453 catalog resources match their original bytes; ARM64 only.
- `tools/merge_roulette/test_supply.cmd` passed, including save reload and legacy opening behavior.
- `tools/store/verify_android_model_abi.py --commands output/android-chest-crash-20261220/compile-dry-run.txt --output output/android-chest-crash-20261220/abi-check` passed all three include orders. The command file records the release NDK command with `-n -B V=1`.
- Updated the same isolated emulator installation using `adb install -r`; did not uninstall or reset its guest/save.
- Resumed the pending first chest, opened it, displayed all three reward fronts, confirmed, and returned to encounter 2. Existing 160 gold remained 160 on reopening. The app process remained alive with no new crash for the updated process.
- Evidence: `output/android-chest-crash-20261220/before-first-chest.png`, `crash.log`, `fixed-first-chest-open.png`, `fixed-after-confirm.png`, compiler probes and build log.

Delivery: `output/android-chest-fixed-20261220/`. APK SHA-256 `227e13f822a1e91edc3716265ef83c8b23c42834c324ad1f6c78d0f74b2fd477`; 185,806,232 bytes. ZIP 181,367,870 bytes. Install over the prior APK to retain its account data.

This is Android ARM64 translation evidence, not Samsung physical-device certification. The user's phone was remote and unavailable over USB. The existing natural F2P campaign was not modified.

## Galaxy S25 USB follow-up

The physical SM-S931N connected later. Its installed base APK hash was still the original `5ec2d3c...`, and the retained Samsung crash traces matched original build ID `998ccbdd...` at `RewardPopup::front`. Installed the fixed APK over USB with `adb install -r`, without uninstalling or clearing data. The installed base APK hash then matched `227e13f8...` exactly.

Launched the updated game and observed the user's existing run progress through encounter 2 and back to the tutorial lobby, with gold progressing from 160 to 320. The updated process (31610) remained alive, with no fatal entry for that process in the crash buffer. The user was operating the phone during this observation; screenshots establish continuation and lobby state rather than a separately recorded full physical-device chest animation. Evidence is in `output/galaxy-chest-20261220/`. No extra purchases or resource grants were issued.

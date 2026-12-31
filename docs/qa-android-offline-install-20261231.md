# Android offline manual-test package — 2026-12-31

User requested installation on the connected phone without server access. Build opt-in: `:cs:assembleDebug -PCS_OFFLINE_TEST=true -PPROP_APP_ABI=arm64-v8a -PCS_NATIVE_JOBS=4`. This also selects standalone assets, so Play asset delivery is not needed.

The package is `kr.bigpixel.cs.offline`, label `Castle Survivor Offline`. It coexists with the standard `kr.bigpixel.cs` package and uses its own Android private storage. No normal package uninstall, data clear, account reset or save copy is performed.

Native server URL is forced empty for this opt-in build, and local bootstrap is used. Nickname registration retains native validation/UI but uses the isolated local save. The merged Android manifest removes INTERNET and ACCESS_NETWORK_STATE and the Mobile Ads startup provider. Java skips Play Billing startup/resume and disables rewarded ad units. No ad completion or purchase grant is simulated. Ordinary builds retain their existing online configuration because the Gradle flag defaults false.

Initial merged-manifest checks passed: correct package/label, no network permissions, no ads init provider. APK validation and device installation results follow below. Phone USB debugging permission must be accepted on the device; no computer-side bypass is used.


Final build succeeded (ARM64 Debug, NDK 27.2, Android API 36 target / API 24 minimum). APK is output/android-offline-20261231/castle-survivor-offline-arm64.apk (~232.8 MB), with v2 signature verified. All 1,502 approved bundled resource files matched source bytes. Final packaged manifest verified isolated package/label and absence of INTERNET and ACCESS_NETWORK_STATE. Network object timestamp is newer than the local nickname implementation. Native test/campaign STOPs remain untouched.

USB device was detected but reported unauthorized even after the first user confirmation; reconnect and ADB server restart were attempted without deleting keys or touching device data. Installation remains pending phone-side USB debugging authorization.

Final phone result: USB authorization completed on the connected ARM64 phone. ARM64 APK installed successfully with adb install -r; offline package launched successfully and remains running in foreground. Installed package has no INTERNET permission; app PID log contained no startup fatal errors. First-launch screenshot and final package report are in output/android-offline-20261231. No normal package data was cleared and no gameplay input was automated.

After successful installation/launch and foreground logo verification, the phone disconnected during a later screenshot attempt. The empty capture was removed; no further gameplay verification is claimed.

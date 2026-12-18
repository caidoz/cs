# Earned-loadout QA selector, 2026-12-18

Natural campaign05721/day56 failed after hero0: owned hero equipment selector absent. The unchanged campaign account was copied into an isolated output directory; the same failure reproduced before the fix. No new account, funding or progression injection.

The pointer helper used the centre of the registered hero card without checking the topmost hit command. The contained level-growth action can cover that point after fixed button sizing. Selecting the already-active hero0 then appeared successful because the assertion only checked hero identity and wallet; the growth modal hid the next hero selector.

The shared opt-in QA tap helper now checks GetTouchFunc, retains the centre when valid, otherwise samples exposed points in the same registered rectangle and requires the requested topmost command. It still sends actual Core down/up events. No direct command dispatch, arbitrary actor scale, button geometry or product UI change. Fully occluded/absent controls still fail.

The loadout assertion additionally requires the equipment root and live hero selector; it can no longer pass just because hero0 was already active behind a modal. Historical failure evidence is retained. Validation pending post-fix copy replay and original campaign resume.

Validation:
- Before: isolated copied account reproduced the same failure, output/shared-buttons/loadout-selector-before.log.
- After: tools/balance/verify_earned_loadout.py passed all3 owned heroes,6 actual earned equipment upgrades and original-hero restoration, with wallet/owned identities/quantities preserved. output/rail-story/f2p-native-loadout-probe-1797566063548066500/summary.json and phases.log.
- Trace confirms each card centre resolved to1900001110..1112 (growth), while exposed points resolved to20000506..20000508 (hero selection). Input remains actual Core pointer down/up.
- Debug Win32 build succeeded: output/shared-buttons/loadout-selector-build.log. Matching QA build succeeded: output/shared-buttons/loadout-selector-f2p-build.log, cs.f2p-loadout-selector-20261218.exe.
- Original campaign resumed at day56 using the same account/state. Prior failure05721 retained without resets/refunds/save edits. Source account was never replaced by the validation copy.

Original account confirmation:
-05726/day56 loadout completed successfully with6 genuinely owned equipment upgrades, all3 heroes inspected and the original hero restored. Wallet, owned quantities and IDs preserved by actual runtime checks.
- The same campaign automatically advanced to05727/day56 growth under cs.f2p-loadout-selector-20261218.exe. Historical05721 failure remains in the journal; no evidence or account replacement.

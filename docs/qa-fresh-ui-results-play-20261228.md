# Fresh native playtest ? 2026-12-28

User authorization: `?? ?? ??? ??? ???? ??`.

- New campaign: `output/rail-story/f2p-native-reset-ui-results-20261228-194144`. Canonical pointer: `output/balance/continuous-f2p-current.json`.
- Exactly one new account; subsequent runner attempts reuse it. Real calendar/energy waits, visible native 640?1408, actual Core input, no ads, purchases, funding, forced wins or shortened receipts. Continue until user stops.
- Prior account stopped at its saved idle energy-wait boundary; no native process was active. Account copy and SHA-256 evidence: `output/balance/reset-f2p-ui-results-20261228-194144`. Original account, STOP, receipts and failure evidence retained.
- Frozen reviewed build: `output/rail-story/f2p-native-reset-ui-results-20261228-194144/qa-build/build.json`; shipping executable untouched.
- Prelaunch harness failure retained in runner-0001.log: fresh start incorrectly received resume-only --frozen-build. Supervisor now applies that flag only on resume; consent-only bootstrap is retried without deleting or replacing account data.
- Common native modal automation now taps each manually waiting reward card through Core input, preserving actual card grants.
- Opening evidence: `output/rail-story/f2p-native-reset-ui-results-20261228-194144/00000-day001-opening/phases.log`. Fresh native NewGame verified wooden club only and no companion; synopsis/touch-target checks proceeding.

Live progress and failures remain in the campaign state.json, supervisor.json, phase directories and runner logs. Initial bootstrap failure is harness evidence, not a gameplay loss.

## Live native verification

- Opening attempt one exposed a QA timing failure: the driver dragged a supply card during the new departure animation. Preserved complete failed phase and account. Isolated overlay now waits for supplyDeparture to finish. No shipping gameplay change and no account reset.
- Continued the same account using qa-build-v50/build.json. Actual manual supply gear drag, unchanged ownership and confirm passed.
- First two tutorial encounters won through actual native combat/cannon. First chest touch and confirmation continued correctly. Full evidence: 00001-day001-opening/phases.log.
- Actual window inspected at 640x1408; screenshot fresh-native-current.png. Boss/remainder still running; do not represent these checks as full campaign completion.

- First three tutorial encounters, including the tree boss, now won naturally. Boss result HP67/67, guard43/67. Actual reward journal committed and tutorial advanced through shop/equipment into the real construction timer (story14). No FAIL in the resumed phase at this observation. Background supervisor remains active with realtime/verified-only.

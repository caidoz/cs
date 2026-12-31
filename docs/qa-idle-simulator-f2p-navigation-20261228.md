# Idle simulator windows and natural F2P navigation — 2026-12-28

User observed three apparently idle simulators. Process/log checks found:
- Old v41 and current v45 boss review processes remained alive on their completed Elkein 27/27 frame. These were completed diagnostic reviews, not ongoing play. Both windows were closed after preserving logs/screenshots.
- Natural F2P supervisor32680 was retrying the same claims failure (28 failures). Its v20 binary searched for Progression free chest command120 on Currency while the actual first treasure chest lives on Gear. Currency scrolling could never reach it. At inspection no F2P native child was running; the supervisor was waiting to retry. This was not healthy continuous play or an energy wait.

Fixes:
- QAMarathon selects Gear for the free chest and returns to the top through actual input scrolling, then separately switches to Currency for monthly/basic daily supply. Updated the deck route to the actual direct product commands on Gear; phase9 observes settlement instead of clicking a second purchase action.
- Removed obsolete build-time string replacements for deck navigation. Canonical behavior now lives in QAMarathon only. Existing verified-build, actor/resource, receipt/clock and ownership rules remain.
- Boss realtime review captures its completed frame and automatically requests native window close on completion.
- Native campaign window title puts the current phase before the day number so it remains visible in a 640px window.

Validation and preservation:
- Maintenance STOP created with a unique owned token only after confirming no user STOP. Archived under output/f2p-window-status-20261228. Supervisor exited at a saved boundary. Actual serverdb hash remained identical before resume; all failed phases and old runner logs retained.
- First build v46 failed a stale build-script assertion. An inadvertently selected stale v45 manifest preflight was immediately aborted on an account COPY; actual account untouched. Manifest renamed aborted-stale-v45-manifest.json; never treated as v46 evidence.
- Verified v46 (SHA256 2cd01a6c5c38ca286d3460395e578a58f48c220581acc8ebeb57be3eadb04ff7) copy-account claims preflight completed in33.176 wall seconds: actual free chest1, daily supply1, no errors, gold33587 ->34064 from actual reward receipts, diamond550 unchanged, no grants/funding/reset/ads.
- Actual existing F2P account resumed with supervisor784, runner31452, verified-v46/build.json. Removed only the exact maintenance STOP token. Account remains output/rail-story/f2p-native-reset-links-skills-20261227-005557/account; no account reset or clock manipulation. A complete backup and prior state are retained in the status output.
- Same-account resume confirmed: actual phase01159 claims completed, free chest1 + supply1, no errors. Next phase01160 extras is actively collecting native production rewards (PID34628 at observation). Only one native simulator process remains; both completed boss windows are closed. This is staged reward/growth/combat QA, not nonstop combat.

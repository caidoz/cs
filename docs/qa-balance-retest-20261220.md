# Balance retest — 2026-12-20

No gameplay balance values were tuned during this retest.

Automatic coverage: 17 test programs plus the economy audit and 6,600 prepared model combats (66 scenarios, 100 seeds each). Final test executions passed. Original failing logs are retained: two siege fixtures assumed the retired 16-cell board, and the engineer fixture expected +32% before the approved 67% frequency compensation. Fixtures now use the actual board and +21% compensated result; production rules were not changed to pass them.

The prepared model shows a late cannon-damage concentration: tactical cannon share is 61% at castle 12, 80% at castle 15 and 93% at castle 19. These are prepared profiles, not naturally earned inventories or proof of appropriate F2P progression.

Existing natural F2P account: continued day 68 from 6,386 historical phases, preserving a full account/state backup under `output/balance/retest-20261220/campaign-before`. New actual claims, extras and merge phases completed. A loadout inspection exceeded the 300-second harness timeout after performing genuine owned-equipment changes; it is recorded as a harness failure, not a combat defeat. The saved account and unfinished evidence were retained.

After updating the QA controller to confirm the current visible supply-preparation button through Core input, a separate combat phase completed on the same account: castle 12, encounter 1 won, no defeats, 1,095 gold earned. The save retains the already-paid ongoing sortie and its next encounter. The first enemy was defeated with one cannon shot. This is one real encounter, not a full campaign replay or proof that late recovery requires a day.

Build and evidence: `output/f2p-balance-held-clockwise-build-20261220/build.json`, `output/balance/retest-20261220/summary.json`, the three preserved test logs and `simulation-summary.json`. Original campaign traces and before/after snapshots remain in `output/rail-story/f2p-native-full-20261215`. The final shoulder-pose mirroring follow-up changes drawing only and does not alter these tested combat/economy rules.

User requested continued testing. A current-source fixed-clock build is recorded in `output/f2p-continued-build-20261220/build.json`. The same day-68 account resumed with its already-paid pending sortie; the first new phase's before-save hash exactly matches the preserved checkpoint. The hidden runner continues toward test day 100 at 30 active minutes/day and two visits/day, using native free claims, real equipment transactions and combat. It stops on actual game/harness failures rather than assuming outcomes. Launch/checkpoint proof and runner log: `output/balance/continue-20261220-1797778454679341200/`. The first continued encounter (castle 12, wave index 1) completed with a real victory; the next encounter was active when continuity was verified.

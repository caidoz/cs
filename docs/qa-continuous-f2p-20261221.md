# Fresh continuous natural F2P test ? 2026-12-21

Explicit user request: reset once, then continue testing until told to stop.
The previous account stopped safely between complete phases; its account/state
and byte-hash proof are preserved in output/balance/reset-20261221/previous-account.
The original previous campaign directory remains intact.

New isolated account: output/rail-story/f2p-native-reset-20261221-1797787591339638100/account.
The actual native fresh-account check confirms one equipped wooden club and no
combat companion. No source account, account editing, funding, purchase assumption,
ads, forced wins or shortened construction receipts are used.

run_f2p_native_campaign.py --continuous uses an unbounded day iterator and keeps
running after the final castle. Existing30-minute/two-visit simulated calendar
cadence and fixed native QA clock remain unchanged. Individual actions still run
through the actual native Core input flow and real save/reward receipts.

run_continuous_f2p.py supervises the process. Native/harness exits keep the account,
logs and incomplete phase directories, then retry with --resume and backoff.
Failed checks remain failures in evidence; retries never convert them to wins or
reset/fund the account. A stale build is rebuilt in a dedicated QA output directory
before a subsequent attempt. There is no scheduled overall expiry.

Control pointer: output/balance/continuous-f2p-current.json. It identifies the
supervisor PID, account, output and explicit STOP-file path. To honor a future
user stop request, create that STOP file. The current native phase finishes and
saves before the runner exits; the supervisor then records stopped_by_user and
will not restart. Do not delete the account or its evidence.

Current proof: supervisor.json and state.json in the run directory show running,
day1, continuous_until_user_stop=true, cash/ads/funding=false, and an active native
opening PID. Keep checking phases.log/runner logs for actual progress or failures.

# Fresh balance playtest after hero-base and weapon-percent fixes - 2026-12-29

User authorized one fresh game reset and renewed balance testing after the native hero-stat correction.

New campaign: output/rail-story/f2p-native-reset-hero-base-skill-20261229-122057. Canonical pointer remains output/balance/continuous-f2p-current.json. Exactly one NewGame; supervisor retries resume this same account and never clear it. Continue until user stops; the old overnight morning deadline applies only to its archived campaign.

Preservation: output/balance/reset-f2p-hero-base-skill-20261229-122057 contains the previous pointer, account, STOP, state/root logs and all five failed phase directories. Entire old campaign remains at output/rail-story/f2p-native-reset-ui-results-20261228-194144. Original account and STOP hashes were checked after the new launch and remain unchanged.

Frozen reviewed QA build: qa-build-v52/build.json in the new campaign. Executable SHA256: fbea6ed9e65de7a995313b6a8039e5ea3ce725e6facf9dc8ce97a038d11cb20b. Latest normal hero-base/recipient-percentage/full-lethal-hit/UI/tutorial fixes are included. The separate normal installed game remains independent. QA uses the existing native two ordinary physics ticks per render, 30fps visible playback, and REAL elapsed wall calendar/energy time (--realtime); no receipt shortening or offline clock skipping.

Launch: run_continuous_f2p.py with explicit --height 1408 --realtime --adventure-only --verified-only. Frozen executable only; working source edits are not installed mid-campaign. Actual Core pointer input, natural adventure combat, genuine rewards/free claims and owned equipment/companion/hero growth. Skip separate PvP/challenge extras. No ads, purchases, funding, forced wins or additional resets.

Initial live verification: native window title F2P | opening | day 1 - Castle Survivor, actual fresh account owns only the equipped wooden club and no combat companion. Synopsis starts before lobby controls. The first departure enters real supply preparation through Core pointer; manual gear drag, unchanged permanent ownership, readable confirm guidance and actual supply confirmation pass. First combat is active; this is ongoing play, not a completed balance result.

Ongoing evidence: supervisor.json, state.json, runner logs and numbered phase directories. Natural wins/losses, actual energy/calendar waits, rewards, growth and failures remain recorded. Any harness failure must retain account, journal and failure evidence; subsequent attempts resume without reset. Do not label a harness failure as a natural loss or assume a victory.

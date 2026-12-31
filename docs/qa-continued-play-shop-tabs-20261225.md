# Continue actual play after the shop update

User clarified that the shop change should naturally carry into the existing tutorial and asked to continue testing, rather than treat tutorial redesign and repeated onboarding reports as the objective.

The same account that completed the native tutorial is now continued:
`output/rail-story/tutorial-tabs-complete-20261225-1408/account-1798164624192576200`.
It is archived before continuation under `output/continued-play-shop-tabs-20261225/account-before-continuing`. There is no reset, new funded account, advertisement, forced victory, fixed combat RNG or economic-clock override. The older stopped continuous F2P account and its control pointer/STOP/deadline are untouched.

Production runtime changes in this continuation: none. The exact native QA scope is `Classes/RailStoryReview.inc`: ordinary playback now presses the actual enabled preparation-confirm target through Core callbacks, just as the tutorial driver does. The previous ordinary driver still assumed the old entry popup and waited in preparation. Its initial log and paid save are preserved. Closing that isolated idle QA process retained the already-paid run; the supervisor resumes the saved run without another debit.

Immutable source baseline: `output/continued-play-shop-tabs-20261225/baseline.json`. Exact one-file release allowance: `Classes/RailStoryReview.inc`. Build logs retain the native HIT/outdoor and 960 castle room-frame guards. Frozen executable: `proj.win32/Debug.win32/cs-shop-tabs-continued-play-20261225.frozen.exe`; source/resource/executable hashes: `tested-build.json`.

`tools/lobby/continue_shop_play.py` runs one real encounter per saved phase on the same account and keeps going until this continuation's STOP is requested. Native phases use real Core taps/drags, actual roulette results, normal contacts, rewards and defeat confirmation. Natural losses are retained. Between complete sorties it may equip stronger already-owned items through the existing real inventory UI; it never discards a pending paid run to open inventory. Any newly unlocked pending guide is continued on the same account. An unexpected assertion or native error pauses for review and preserves the failure, rather than resetting or inventing success.

Each phase records the original save, semantic before/after snapshots, native captures, contacts, rewards, wins/losses and driver log. `supervisor.json` records current PIDs, status, latest native lines and phase history; `README.md` summarizes actual observed outcomes. No natural progression or balance conclusion is inferred from the earlier prepared tutorial fixtures. Close-win classification is not claimed from post-reward HP.

Stop control: create `output/continued-play-shop-tabs-20261225/STOP`. The supervisor lets the current native phase save, then exits without starting another phase. Never clear this STOP or reset this account without explicit user authorization. The current continuation has no new overall deadline.

# Upgrade menu focus - 2026-12-18

Removed the passive gold rate/collection row from the castle facilities screen. Lobby collection continues through CastleVault; production, accrued gold/materials, receipts and upgrade costs/timers are unchanged. The facility list starts 60 logical pixels earlier. Content height, scroll limits and turret-focus review offsets follow that change.

Windows Debug build passed (`output/upgrade-menu-focus-build.log`). Native 640x850 and 640x1408 captures show overview bonuses followed directly by the upgrade list: `output/upgrade-menu-focus-850/castle-01-menu.png` and `output/upgrade-menu-focus-1408/castle-01-menu.png`.

The existing combined four-facility suite fails its facility-model guard assertion before its first capture (`output/upgrade-menu-focus-review.log`); it is not claimed as passed. Separate native visual capture used that fixture only to inspect the screen, without claiming its transaction assertions. All fixture accounts are isolated. No changes were made to transaction logic to satisfy that older suite.

F2P executable rebuild/handoff evidence: `output/upgrade-menu-focus-f2p-build.log`, `output/upgrade-menu-focus-handoff.log`. Existing campaign account and progression are retained.

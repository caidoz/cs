# Lobby shortcut edge alignment — 2026-12-22

The user requested attendance 16px farther left, mail/starter package 16px farther right including captions, and a tighter mail caption matching the starter package's first caption line.

Runtime scope is exactly Classes/LobbyLiveOps.inc and Classes/MailboxUi.inc. Side rail positions move by -16/+16 logical px. The mailbox artwork/caption center moves by +16px; its hit-box width becomes 80px while retaining the same 77px artwork and .72 caption zoom, keeping the right notification marker inside the viewport. The unread marker follows the final right anchor. Mail caption lift changes 2→8px (6px upward), matching the package caption setting. The other artwork sizes, fonts, vertical menu positions, touch commands and existing locks are retained.

Windows Debug build passes. Standard phone, tall phone and adaptive foldable native captures each pass the existing 12 layout/input assertions, including locked inspection without entry/spending, lower dock hit edges, both package caption lines and attendance/debug clearance. Before/after native touch manifests independently confirm attendance -16px, package +16px and mailbox center +16px at 640px phone width. Same-scene before/after captures were visually inspected, including screen-edge clearance. Foldable evidence is desktop simulation, not physical-device certification. Native HIT, outdoor-companion and shared-button source guards pass. Android packaging was not requested.

The original scope-before.json is immutable; check_release_scope.py passes with only the two runtime files allowed. No runtime image/font/data resource bytes changed. Native evidence: output/lobby-edge-20261222/index.html. Default cs.exe and test-pc-lobby.cmd use the tested cs-lobby-edge-20261222.exe. The prior executable is retained without terminating the user's running process. Restart to use the changes.

validated-source.json records final source/resource/master/executable hashes; validated-build.json records native capture hashes and displacement measurements. All playback uses isolated QA accounts. The existing continuous F2P STOP file remains present; the campaign was not restarted or reset.

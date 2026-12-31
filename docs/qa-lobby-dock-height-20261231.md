# Preserve lobby dock height on short phones

The portrait dock explicitly switched its base height from 88px to 64px below a 1000 logical pixel viewport height. This made the same navigation artwork appear flat in the supplied 640x850 screenshot.

Portrait dock faces now retain the same 88px base height on both short and tall screens, with the existing selected elevation, 5:4 width weighting and matching native touch geometry. Short-screen adventure and utility positions rise 32px to retain their existing mutual gaps and clear the enlarged dock. The short-screen lobby rail/name rises by the same amount; the stage plaque moves up 24px to retain separation above the unchanged castle artwork. Long-screen positions and wide-layout branches retain their existing geometry. No actor or source artwork is resized.

The opt-in CS_LOBBY_DOCK_HEIGHT_REVIEW checks five actual full-height action targets, their shared safe baseline and selected elevation, then captures the native lobby. Evidence: output/lobby-dock-height-20261231. Preserve account state, costs, ownership, saved run journals, clocks and continuous campaign STOP.

Verified Debug 640x1408, Debug 640x850 and Release 640x850: all five touch targets retain at least 88px height, share the bottom baseline and include the selected elevation. All three reviews passed; actual short and tall captures were visually inspected. The short dock clears Adventure, utility labels clear the castle name and the castle clears the stage plaque. Protected resource staging passed. Initial review-only compilation failure logs are retained separately from the successful fixed-build logs; installation hashes/status accompany the captures.

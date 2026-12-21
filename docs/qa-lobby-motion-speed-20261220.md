# Lobby motion speed ? 2026-12-20

User reported slow lobby characters.

`PortraitLobbyCamp.inc` additionally divided the real-time 60 Hz visual clock by 5 for hero walking, 6 for outdoor crew walking and 7 for indoor crew walking. These call sites already use expanded animation sequences.

- Hero walking now uses the same 30 Hz pose sampling as hero running and shared neutral animation (2.5 times the former walking cadence).
- Outdoor and indoor companion walking now sample the native 60 Hz sequence directly (6 and 7 times the former cadence).
- Outdoor periodic wandering advances twice as fast within the same authored bounds. Gathering transition timing remains unchanged.
- Actor reference sizes, natural aspects, footprints, attack playback, saves and paid clocks are unchanged.
- Build uses `PreviewTargetName=cs_lobby_motion_review` so the running game stays available.

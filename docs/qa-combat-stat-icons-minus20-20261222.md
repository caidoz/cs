# User-selected 20% smaller combat symbols ? 2026-12-22

Exact runtime scope: Classes/PortraitGameUi.inc. The four player/castle stat icons change from 48 to 38.4 logical px (integer drawing 38) on the canonical 640px phone, and 60 to 48 in adaptive mode. This supersedes the previous 48/60 selection. Enemy demon-heart remains 39/48. Existing centered expansion, castle clearance offset, pulse effects, numbers, gauges and all balance/single-attack changes remain. No resource changes.

Prior accepted 48px screenshot is retained as before.png with its source/hash. Final native 640x850 capture uses the existing isolated phone-view fixture. Windows build and release scope are checked; tested source/resources/executable are frozen. No continuous F2P restart or production account changes; no Android packaging.

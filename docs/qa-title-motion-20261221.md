# Title rolling speed follow-up — 2026-12-21

User requested matching wheel/rail motion and slightly faster overall title travel.
TitleCruise::Speed is now 4 logical px/s (previously 3), retaining the 2.4-second
entrance and smooth 1.6-second acceleration. This supersedes the earlier 3px/s
title selection. Rails and wheel travel still sample the same cruise distance;
gameplay and paid clocks are unchanged.

Near and far castle wheels now derive rotation from the actual drawn rim radius,
PortraitCastleArt::WheelSize(c) * zoom / 2, rather than the padded texture height.
This matches drawPortraitWheel's existing crop-to-diameter rendering and prevents
sliding when an exported wheel canvas differs from its registered diameter.
Artwork, wheel dimensions, contact positions and castle scale are unchanged.

Validation: tools/ui/test_title_cruise.cmd passes arrival continuity, monotonic
distance, smooth ramp and steady 4px/s. Dedicated native executable:
proj.win32/Debug.win32/cs-title-motion-20261221.exe.
Continuous F2P remains stopped; targeted native captures use isolated QA accounts.

Native Debug build passed (output/title-motion-build-20261221.log).
tools/merge_roulette/verify_title_wheels.py --exe cs-title-motion-20261221.exe
passed 58 captures at 640x850 and 640x1408, covering entrance displacement,
cruise and parked lobby handoff. The existing running cs.exe was preserved.

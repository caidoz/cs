# PC phone preview scale regression ? 2026-12-21

User observed title logos, in-game castle, residents and event icons abruptly
shrinking in the larger PC phone window. Reproduced when CS_ADAPTIVE_WIDTH was
present: desktop density is1, so640 window pixels were interpreted as640dp,
passing the600dp tablet threshold. calculate() selected a1280px design canvas,
then the640px physical window drew fixed native artwork at half size. Some header
controls compensate, making the world/actor regression particularly visible.

Fix Windows only: frame dimensions control physical window size, not simulated
device class. Default remains the canonical640px phone canvas regardless of
window size. Explicit CS_PREVIEW_ADAPTIVE=1 retains tablet/foldable simulation.
CS_QA_SINGLE_VIEW remains a stronger isolated-QA override. Mobile platform density,
thresholds and authored world/actor/gear scales are unchanged. Existing resize
input cancellation, model clocks, accounts and receipts remain untouched.

Dedicated adaptive test launchers explicitly opt in. verify_all_menus defaults
to phone and exposes --adaptive for tablet/foldable cases. Earlier native menu QA
artifacts remain evidence of the old unintended desktop tablet interpretation.
Continuous F2P remains stopped.

User clarification: adaptive layout is for tablets/unfolded foldables only. Native
mobile600dp minimum-side classification and resize re-evaluation remain active;
cover/narrow windows retain phone layout. For desktop device simulation,
CS_PREVIEW_DENSITY supplies backing pixels per dp instead of treating resolution
as physical device width. Tablet/foldable tests now create true native-pixel
windows (including2560x1600 and1856x2160), with screenshots captured at those exact
sizes; no small-window screenshot upscaling. Desktop frame-size safety cap lifted
from2048 to8192 to support real high-resolution framebuffer validation.

Validation findings retained: initial exact fold test detected the native Windows
window being constrained from1856x2160 to1856x1879. A launcher-only borderless
attempt also failed exact-frame assertions. Neither failed capture is presented
as device-sized evidence. A Debug-only, isolated-window WM_GETMINMAXINFO override
now permits8192px tracking dimensions for CS_QA_EXACT_FRAME under the explicit
output/device-pixel-review QA account directory; ordinary user windows are untouched.

Pure adaptive suite passes1545 viewport/hand/hinge/inverse-input cases after two
stale expectations were corrected: the resource header may shift left to reserve
both tool buttons, and official provider geometry uses SignInButtonMetrics rather
than ordinary AutoSize button bounds. The broad native adaptive fixture still
reports a left/right menu-swap expectation failure in its additional fixture; phone resize and
return to tablet are individually logged PASS. This is not labelled full-suite
success and does not establish real Android/iOS fold-posture certification.

Final build passes. All7 native frame profiles pass21 title/lobby/battle captures:
640x850,960x1275,1280x1700 phone previews;2560x1600 tablet;1856x2160 unfolded fold;
968x2376 cover;1080x2640 open narrow flip. Every PNG exactly matches its requested
framebuffer dimensions. Audited design widths are640 for phones/cover/flip and1280
for tablet/unfolded fold. Phone lobby control geometry is identical at all three
same-aspect window sizes. No screenshot rescaling is used as test evidence.
Final runs/summary: output/device-pixel-review-20261221/summary-all.json.
Interactive review defaults to1:1 pixels: output/device-pixel-review-20261221/index.html.
Default cs.exe is refreshed from the tested binary when unlocked, with its prior
executable archived; exact installation result and SHA256 are in build.json.
No existing account was reset. Prior failed captures and the additional native
handedness-fixture failure remain documented separately, not disguised as passes.

# Actual tall dialog buttons and centered captions / 2026-12-30

UiDialogButtonRect requested 72px, but DrawUiDialog left sizeRole=AutoSize. The common Sizing::bounds adapter silently collapsed its painted face to StandardHeight=48, explaining why the earlier height change was not visible. Per the user's follow-up, the fix is in the shared automatic renderer: Sizing::height now returns max(StandardHeight, requested) for AutoSize. The dialog requests 80px through the ordinary AutoSize path; no popup-specific role override remains. Explicit fixed-size price/tool/standard roles retain their authored contracts.

Existing UiControls::outlinedText uses measured glyph ink to center each caption at top - height/2; it now receives the full actual 80px face rather than the collapsed 48px rectangle. Shared button drawing, input remapping and manual resumeChoiceBox all use that same rectangle. Maximum width 176px and bottom clearance 42px remain unchanged. Normal enabled/disabled/pressed behavior and native fonts/one-pixel edge remain unchanged; no handler/account/save/clock changes.

USER STOP remains active. Validation uses a standalone shared-sizing check and normal builds only; no native simulator/continuous QA is launched.

The initial local MenuActionSize approach was removed before installation. Interrupted pre-correction build logs are preserved; the final shared-path change applies consistently to every automatically sized button that has reserved a taller rectangle.

The compiled production UiButtonSizing.h check passed (exit 0) for 12 width-scale/requested-height cases through the actual shared AutoSize bounds function. It confirms the dialog stays 80px tall, retains 42px bottom clearance and centers at top-height/2, while explicit price/tool roles retain their fixed sizes. Source checks verify no popup role bypass remains and caption drawing uses measured glyph-ink centering across the full actual face. Evidence: output/dialog-height-center-20261230/sizing-check.log and static-results.json.

Final shared-renderer Debug and Release builds both passed. Matching installers replace cs.exe only after exit and never launch a game. Earlier waiting UI installers superseded; accounts, paid journals, clocks and USER STOP remain unchanged. No simulator/continuous QA launched.

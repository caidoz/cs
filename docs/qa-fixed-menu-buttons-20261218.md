# Shared menu controls, 2026-12-18

Root cause: the shared renderer accepted a caller's entire slot width and arbitrary8px-rounded height, expanded split actions to that slot, then enlarged the height again for wrapped captions. The layout probe recorded the requested slot rather than the drawn face. Some legacy adapters independently registered the original slot for input.

Ordinary buttons now select96/176/304 logical widths from measured content, with fixed48px height.304 is below half the640px viewport. Small/Medium/Large are explicit common options. Only actual currency prices may extend for the complete amount. Explicit compact card prices32, icon tools40, header tools56, lobby utility52 and authored dock/shortcut surfaces remain exceptions. No actor artwork scale changes.

One DrawUiActionButton owns sizing, frame, icon/caption placement, pressed/disabled feedback and final input. Shared legacy input remapping handles registration before/after painting. The actual face is recorded by the layout probe.

One DrawUiPanel(style) dispatches existing PopupPanel/ContentPanel artwork. DrawUiPopupFrame/DrawRenewalPanel/legacy DrawUiPanel calls remain adapters; content caching remains bounded. Moved the existing content shader, without creating a screen-specific panel renderer.

Validation pending final build/native reviews. No account reset, gifts, production deployment or economy changes.

Validation:
- tools/ui/test_buttons.cmd passed fixed patterns/heights, logical scaling, legacy remapping, disabled contrast and common popup coverage.
- Two native heights850/1408 passed shared-button geometry, final hit bounds, disabled grayscale, pressed state, long64-bit currency and caption ink centers.
- Settings/languages actual input and selection passed at850/1408.
-40 actual menu cases at850 completed with no failures or findings: output/menu-qa-20261214-1797564702656196500/summary.json.
- Natural campaign had separately stopped at05716/day56 merge: native snapshot wait, game clock only3.067sec after2089.994wallsec, no gameplay loss or transaction failure reported. Evidence preserved. QA snapshot requests now keep rendering refresh active while their callback is pending. No account/save rewrites or refunds.

-1408:40 additional actual menu cases completed, no failures/findings: output/menu-qa-20261214-1797564982083372000/summary.json. Total80 cases across two heights.
- Final shipping Debug build: output/shared-buttons/fixed-pattern-capture-build.log; QA build: output/shared-buttons/fixed-pattern-final-f2p-build.log.
- Existing earned-account COPY passed actual equip/unequip/re-equip, merge quote/cancel, sale quote/cancel, exact asset preservation and phase completion. output/rail-story/f2p-native-button-copy-1797565144772552800/phases.log. This is an isolated copy, not additional natural progression evidence.
- The previous05716 timeout could not be reproduced on the copy. Its last trace was the detail inspection, but QA builds skip that particular screenshot; therefore a screenshot callback has NOT been established as the old stall's cause. The original timeout evidence is retained. Pending screenshot refresh is a separate opt-in QA robustness change.
- Resumed the original day56 account using cs.f2p-fixed-menu-buttons-final-20261218.exe after successful copy validation; no account reset, refunds or manual asset changes.

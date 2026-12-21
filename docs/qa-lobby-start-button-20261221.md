# Larger lobby start action — 2026-12-21

User requested the main game-start action at about1.5x size, with neighboring
buttons moved upward and no contact with the bottom main menu. This applies to
the lobby's existing battle-start action; login/provider controls retain their
existing layout.

At640px phone width the face is264x72, previously176x48. Its top moves160->184,
so the lower edge remains112 plus the existing bottom inset. Bottom navigation
position/selection animation is unchanged. Resource collection and expedition
remain176x52 and move252->276. Their captions retain a separate band above the
buttons. The castle name strip moves up8px for caption clearance; castle/world,
rail, hero, companion and equipment scales/positions are unchanged.

LobbyStartSize preserves the authored final rectangle in the shared raised
renderer. Drawing, press feedback and the existing model touch handlers share
the same264x72 rectangle. The wide-lobby helper grows the main action by1.5x,
preserves its lower edge and lifts side actions without enlarging them.

Runtime-effect scope: UiButtonSizing.h, MergeCastleLobbyRebuild.inc and
PortraitGameUi.inc. Func_MergeRoulette.cpp changes only its existing QA utility
row assertion. PortraitGameReview.inc adds a dedicated isolated acceptance
fixture. Common button tests cover exact face dimensions/bottom edge.

The release source-scope check passes with exactly those five Classes files
allowed against the previous companion-fix checkpoint. The outdoor companion
guard still passes. No content pack or artwork is changed.

Validation: common button/layout/scroll suite passes. Native acceptance captures
at640x850 and640x1408 verify1.5x dimensions, dock/utility spacing, final paint
matching native touch bounds, a tap in the newly added top-left area opening and
cancelling battle preparation, and the lifted expedition opening/cancelling
without energy/gold spending.

Existing whole-expedition and legacy recall tests failed on their old surprise-
encounter/recall assumptions. Feature releases and preparation flow were not
changed to satisfy those unrelated expectations. Their evidence remains in
output/entry-choice/expedition-850 and
output/item-series/runtime/start-button-input-850-20261221. No passing complete
sortie/encounter test is claimed by this UI-only change.

Final native executable: proj.win32/Debug.win32/cs-start-button-20261221.exe.
Build logs: output/start-button-final-build-20261221.log and
output/android-start-button-20261221-final-build.log. Acceptance traces/captures:
output/item-series/runtime/start-button-verified-{850,1408}-20261221.
Continuous F2P remains stopped; all native input tests use isolated QA accounts.

Final Windows and Android Release builds pass. The source checkpoint records
2355 source/resource hashes; the packaging --scope-baseline check passes with
no post-validation changes, and the companion scale guard still passes.
1458 approved assets match source bytes. Android signature matches the prior
delivery. Delivery: output/android-test-20261221-start-button. The messenger ZIP
is181407064 bytes; APK SHA256 is
b6e012dcdeff0206ae61b21af45e6da656d701103ba222e4f2026218a3bd7890.
Final review/checkpoint: output/release-start-button-20261221/index.html.
This task did not install or certify the APK on a physical Android device.

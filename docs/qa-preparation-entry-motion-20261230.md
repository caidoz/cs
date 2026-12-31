# Preparation entrance / 2026-12-30

Cause: the separate preparation renderer forced entryElapsed to MergeCastleTransition::Duration and painted all tiles, status and warehouse at settled geometry. The boarding transition ran, but no preparation HUD assembly followed.

Restore native tile flight/rotation/pop using gridArrivalPose, TileLand and gridCardPop. A presentation-only clock begins at the native boarded CoverEnd and advances once per rendered frame only while preparation is actually drawn. Reuse BoardEnter/ControlsEnter for status and warehouse/footer arrival and native tile landing sound. Native world preview stays at its settled camera/actor geometry with no enemies.

Input and guide targets remain blocked until this entrance settles. Setup confirmation still joins the same paid run directly, with no repeated tile assembly or travel. No account, admission, grid footprint, rewards, real calendar or combat mechanics change.

Native SupplyTransitionReview captures intermediate assembly and attempts an early setup tap to verify it cannot settle or charge anything. Existing checks cover settled geometry, enemy-free preparation, exactly one admission and the direct combat handoff. Validate native 640x1408 and short 640x850 in separate fixture accounts. Actual manual executable is Debug.win32/cs.exe; preserve the user's running window and install after exit if locked.

Validation complete: the actual Debug client build succeeded. Native 640x1408 and 640x850 reviews passed in separate fixture accounts, including an intermediate rotating-tile/status capture, ignored premature setup tap, fixed boarding endpoint, enemy-free preparation, one admission, continuous setup handoff and normal enemy materialization. PNG verification now waits for the asynchronous native capture to finish rather than terminating on a partially written image; the original incomplete capture evidence is retained.

Reviewed Debug binary: proj.win32/Debug.win32/cs.preparation-entry-20261230.exe. The prior expedition-only pending installer is superseded; the new installer includes both changes and atomically installs after the currently running manual Debug game closes. Allow three seconds before relaunch. output/preparation-entry-20261230/debug-installation.json records installation state.

The continuous balance account under variable-encounters-20261230-08-r001 and its real wall clock are retained. Outer supervisor variable-encounters-20261230-09 builds the reviewed QA/Release equivalents and resumes that same account after this presentation-only update; no balance reset or reward replay.

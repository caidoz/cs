# Turret upgrade completion on the lobby

The current nineteen-castle turret renderer selects one exterior per castle, independent of its six saved levels. Upgrading changes its authored cannon percentage, not the exterior. The upgrade comparison now explicitly says `외형 유지 · 포격 위력 강화`. Existing legacy ten-castle upgrade images are not substituted into the current weapon lineup.

When a turret construction deadline arrives on the castle menu, close that page and run the existing native focused completion on the actual lobby turret. Room completion retains its prior menu behavior, and repairs retain their prior acknowledgement path. A turret with unchanged exterior no longer blinks identical before/after artwork.

After the focus returns to the lobby scale, reuse `CastleConversationGuideDraw` and its existing tutorial frame. Show the actual old/new display levels, `CannonTurnPercent` before/after values and the percentage-point increase, plus the unchanged-appearance explanation. Keep the paid completion receipt until a real tap acknowledges it; dragging or cancellation must not acknowledge. Reopening an unacknowledged saved completion retains the existing receipt behavior without awarding or charging again.

Runtime scope: `CastleCompletionScene.inc`, `CastleFacilityCompletion.inc`, `CastleCompactFacilityMenu.inc`. Bounded isolated native review lives in `CastleFacilityCompletionReview.inc` and `tools/castles/verify_facility_completion.py`; evidence is under `output/turret-lobby-summary-20261231`. Account, construction deadlines, stars, costs, source artwork, scales and continuous-play STOP remain preserved.

Validation completed:

- Debug and Release Win32 builds passed, including protected original-art validation and staging 1,502 approved resources.
- Debug 640x1408 and Release 640x850 isolated native reviews passed. Each opened the real castle menu through Core, waited for its fixture's real three-second deadline, retained the room's menu completion, and returned the turret completion to the lobby.
- Both reviews verified exact facility camera focus, firework/cheer dispatch, unchanged gold, saved completion transport, restored camera/interior, tutorial summary values, retention until actual Core acknowledgement, and no repeated completion/grants.
- Viewed both `turret-summary.png` native captures. The tall layout puts the tutorial frame above the castle; the short layout places it below without covering the turret. Both show `Lv.1 → Lv.2`, `350% → 411% (+61%p)` from the real fixture quote.
- `git diff --check` passed. No continuous balance campaign was resumed.

# Larger combat stat and status feedback ? 2026-12-29

Use CombatFeedbackSizing.h for shared combat feedback geometry: 36px effect/status icons, 28px ordinary white gain values, 40px stat rows, 42px row/icon pitch and 16px remaining-turn numbers, in logical 640px units. Equipment gain icons increase from 24 to 36; values from 22 to 28. Persistent status icons increase from 18 to the same 36, and application notices use that size too. Status turn counts increase from 10 to 16. Native status art, source fonts and underlying status/gear mechanics are unchanged.

Stat values use the ordinary shared single thin black edge instead of repeated extra outer-stroke draws. Measurement follows the actual larger font. The three-row gain group is raised to keep its lowest row above the hero; short viewports arrange active gain rows horizontally below the stage header, preserving all displayed values. Existing fade/lifetime/scroll clocks remain unchanged. Status tile wrapping, head anchoring, safe screen/ceiling bounds and max-column rules are retained with the larger pitch.

Runtime scope: CombatWordFeed.inc, BattleStatusView.h, BattleStatusRenderer.inc, the status-application notice in Func_MergeRoulette.cpp and the shared sizing header. No artwork, actor scales, attack values, status duration, rewards, prices, saves or account clocks change.

Validation uses existing native stat and status review fixtures at 640x1408 and 640x850, plus the existing status layout cases across scales, effect counts, screen edges and ceilings. The full older test_battle_status.cpp fails later at line 24 on a companion Exposed expectation following the earlier link rebalance; its layout cases pass. That unrelated combat expectation is not changed for a presentation-only task. Evidence/logs: output/combat-feedback-size-20261229.

The ongoing F2P campaign retains the same account and real-time wall start; frozen-build replacement waits for a completed native phase, without another reset.

Final validation: all 40 native captures passed (7 gain/turn and 13 status states per viewport). Actual native images confirm enlarged values above actors, short-screen horizontal gains, original status artwork/counters and unchanged model/account checks. Final normal executable and frozen v58 are recorded in tested-build-final.json and the campaign build manifest.

Normal cs.exe installation is verified by SHA256. Frozen v58 resumed the same account after completed phase maintenance; its account/state/owned STOP snapshot is retained under feedback-size-maintenance-v58. No reset or clock edit.

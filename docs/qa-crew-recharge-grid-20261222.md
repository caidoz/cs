# Grid-based recharge and protected rims ? 2026-12-22

Runtime scope: Classes/CrewRechargePresentation.h and the recharge section/draw order of Classes/Func_MergeRoulette.cpp. QA: Classes/CrewRechargeCardReview.inc, tools/crew/test_recharge_presentation.cpp, tools/crew/verify_recharge_cards.py.

The cast turn is consumed by finishCrewTurn. Previous progress included that already-consumed turn, displaying 1/3 immediately after casting and 2/3 at the waiting midpoint. Cosmetic progress now uses max(1, interval-1): post-cast empty, midpoint half, ready full. Cooldown integers, activation gates, balance, save wire, single attacks and the latest HUD icon sizes are unchanged.

The charge boundary uses the whole grid footprint, not artwork/inset size. All painting and completion glow intersect the existing clip and a safe rectangle inside DrawUnitCardFrame's rounded face/lower depth. Rim and star badge render afterward. Clip/alpha are restored. Vertical/rotated directions, interpolation timing and duplicate sharing remain.

Native validation: 96x240 / 240x96 at 640x850 and 640x1408, plus actual 64x128 / 128x64 at 640x850. Half-charge pixel boundary matches the full footprint midpoint within one raster pixel. Outer-frame pixels are exactly identical to the ready reference during partial charge and completion glow. Actual-size half capture was visually inspected. Evidence folders: output/item-series/runtime/crew-recharge-grid-verified-{850,1408}, crew-recharge-grid-after-850-grid; old baseline: crew-recharge-grid-before-850.

Unit checks cover cast-turn empty, 0/50/100, 1/2/3-turn edges, interpolation, cold restore, duplicate frame and glow. The old gameplay test initially fails its blanket frequency-compensation premise because the user's earlier crew-3 75->100 override supersedes it. Saved gameplay_check.cpp changes ONLY that premise to assert crew 3 =100; all original 64 activation/save/duplicate/pass/cannon/heal/cleanse/merge-inheritance checks then pass. The original gameplay test is retained unchanged. See unit.log.

Windows build, exact release scope and native HIT/outdoor scale guards pass. Tested executable/source/resources/evidence are frozen. Default cs.exe and test-pc-lobby.cmd now use the tested build, preserving the old executable without terminating user processes. Continuous F2P remains stopped; no production reset or Android packaging.

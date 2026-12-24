# Separate companion and equipment inspection

User rejected the ambiguous “check companions and supplies” notice. Keep the approved five-enemy miniboss return, then inspect companions first and equipment second.

Allowed runtime files: Classes/RailStoryRuntime.inc and Classes/RailStoryModel.h. The existing AfterBattle save phase now guides an actual crew-menu visit and back action instead of accepting a generic notice button. Recruitment uses the same existing grants, quantities and ownership guards; its collection appears on entering that phase. Once the crew menu has been visited and closed, the existing Equipment phase targets the equipment menu and guided glove detail. Copy names companions or equipment separately. The obsolete Supplies Check action is removed.

No new save fields or phase IDs. Reloading AfterBattle can repeat the menu instruction, but existing owned-companion checks prevent repeated grants. Equipment inspection/equipping, five-encounter completion, encounter rewards, full-region receipts, source art/scales, account integration and clocks remain unchanged. Completed story phases are not reset.

Evidence: output/crew-equipment-guide-20261222.

- Immutable source scope-before.json comes from the tested five-encounter tutorial build. Combat/tutorial-boundary files are outside this fix's allowances.
- Before capture: disposable copy of a completed QA account with its story phase set to AfterBattle; cs-tutorial-five-final-20261222.exe shows the old ambiguous notice and Supplies Check action.
- Reviewed executable: cs-crew-equipment-guide-reviewed-20261222.exe.
- tools/lobby/test_rail_story.cmd passes the explicit-visit state model.
- tools/lobby/verify_crew_equipment_guide.py runs isolated post-combat UI fixtures at 640x850 and 640x1408. Actual Core input acknowledges recruitment, opens the crew menu, closes it, follows the distinct equipment guide and opens the actual equipment detail. Both runs preserve the normalized owned-assets snapshot during inspection. Four screenshots per ratio are retained in captures.json.
- Native HIT/outdoor companion guards and exact per-file release scope pass. Tested source/resource/executable hashes are frozen beside the captures.

These UI fixtures do not replay combat or claim a new five-enemy balance test; the existing tested five-encounter runtime remains byte-for-byte unchanged. Continuous F2P remains stopped.

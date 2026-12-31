# Battle-energy exhaustion emphasis ? 2026-12-31

The user asked for a clear explanation that exhausting battle energy causes game over. This is presentation/copy only: Run::spendBattleEnergy, contact settlement, kill refill, loss rules, prices, ownership, journals and clocks remain unchanged.

The first tutorial's ambiguous free-entry line is corrected: admission is free, but actions still use battle energy. The supply lesson explicitly says supplies/attack/cannon cost one lightning and that an enemy remaining after exhaustion causes game over. The refill lesson says kills restore all five charges, with the exhaustion consequence repeated.

When actual battle energy and its settled display both equal one, the normal battle gauge gains a red fill/rim and a persistent last-energy warning. Exclude unlimited-action modes, siege/defense, losses, combat-HUD entry and refill animations. The warning waits for native turn/boss banners and attack/entry transitions to finish, so it is readable without overlapping them. The gauge turns red immediately; no popup confirmation, extra audio or action lock is added. The warning uses the common panel/text renderer and no new art.

Game-over reason explicitly says battle energy zero / game over, separate from the existing health-loss reason. The last energy can still kill an enemy and refill, because no early loss check or paid-action modification was introduced.

Native bounded simulator review uses a separate account at 640x850 and 640x1408 for full energy, one remaining charge and energy-zero game over. Rendering is checked to preserve the entire model encoding. Initial captures exposed overlap with the native HERO TURN banner; the final version waits for that visual announcement. Previous captures remain as evidence. These fixtures are UI checks, not natural balance results. No continuous campaign resumed or real account reset. Phone remains disconnected; this task does not install a new Android package.

Build/capture results are recorded below; evidence is under output/energy-warning-20261231.

Final Debug simulator build passed. Final isolated 640x850 and 640x1408 reviews each captured full, last-charge and zero-energy game-over states, with unchanged full run encoding; all six final captures passed and the last-charge/game-over screenshots were visually inspected. Turn-banner overlap is resolved. Review windows closed; existing user and earlier interactive simulator windows/accounts remain untouched. git diff --check passed. This change was not installed on the disconnected phone.

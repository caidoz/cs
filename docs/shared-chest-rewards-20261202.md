# One chest reward presentation

Normal encounter victories previously accumulated gold until wave 15 and did not open chests for waves 1–14. Shop and granted-box rewards entered the old Gacha renderer, which still sent cards to bottom-menu destinations after confirmation.

Current rule (2026-12-12): native normal encounters use `EncounterLoot.h` and `GenerateEncounterBoxReward`, not the legacy `castleRewardBoxRate`/`rewardBoxData` tables. The chest skin is fixed by wave; item stars use the castle row independently. Normal chests contain one gold entry plus one item (two items on waves 5/10/15). Region-clear extras remain explicit additional rewards. The first tutorial chest adds only its guaranteed glove, for three total entries. Recruitment and construction support are separate story transactions and collection presentations. A persisted deferred-support marker distinguishes new receipts from older chests that already granted all support; existing pending journals retain their exact contents.

Every normal monster victory pays its pending encounter gold once and generates a chest from the encounter rules above. The grant and advanced run are saved before presentation. The final boss retains its additional stage rewards and returns to the lobby after confirmation. PVP and defense settlement remain separate.

Tutorial v7 uses a real departure, spin, observation, merge and formation attack. The first kill opens its three-entry chest; confirming it continues the same sortie to the energy-refill explanation and a required cannon shot against the second enemy. The cannon costs one battle energy and must actually defeat the target before its ordinary reward chest becomes terminal. Confirming that chest returns to the lobby. Completed lessons remain completed. An existing v6 terminal chest still finishes normally with its committed rewards; unfinished v6 pre-kill lessons gain the cannon stage. Older pre-v6 migration rules remain in place.

Run save v19 adds a bounded presentation journal containing the committed chest identity and exact cards. If the app closes before confirmation, resuming reopens those cards without generating or granting anything again. Confirmation clears the journal; in tutorial v7 only the cannon-victory chest is terminal and retires the run. The first chest preserves its continuation. The run layout and older v7–v18 readability are unchanged.

All chests use `RewardPopup`: chest drop, explicit touch to open, complete-front card dealing, the existing common reward ribbon and a scrollable card grid. Confirmation closes this presentation immediately. `SharedChestShow` accepts the original chest identity and an optional close callback. Shop grants are already committed and are never applied again while drawing or closing.

The chest settles at the bottom of the screen: its base is 96 logical pixels above the lower edge, independent of portrait height. `GachaChestBaseY()` owns this anchor for drawing and tutorial touch targets. Card and ribbon layout stays unchanged.

Removed the old Gacha presentation state machine, card/tray/menu destination animation, per-card bar-target structures and fields, delayed inventory grants, and the old duplicate-grant input handler. `GotoGacha`/`GachaDraw`/`GachaKey` remain small compatibility adapters to the same common presentation for legacy world callers. The existing reactor backdrop, castle chest loot tables and popup/card artwork remain in use.

Run `python tools/ui/check_reward_contract.py` to prevent reintroducing retired destination states. Verify all six shop chest identities, native first-kill tutorial completion, normal 15-wave payouts/close guards and common reward reveals at compact/tall heights. No image generation or new runtime art is required.

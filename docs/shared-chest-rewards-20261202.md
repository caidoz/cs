# One chest reward presentation

Normal encounter victories previously accumulated gold until wave 15 and did not open chests for waves 1–14. Shop and granted-box rewards entered the old Gacha renderer, which still sent cards to bottom-menu destinations after confirmation.

Every normal monster victory now pays its pending encounter gold once and generates a chest from the existing castle reward table. The grant and advanced run are saved before presentation. The final boss retains its additional stage rewards and returns to the lobby after confirmation. PVP and defense settlement remain separate.

Tutorial v6 uses a real departure, spin, observation, merge and attack. The first kill opens a chest, the user touches it to reveal complete cards, then confirms the rewards and returns to the lobby. It does not require a second kill or a cannon kill. A completed v5 lesson stays completed; unfinished older post-kill steps migrate to the attack lesson. Completed pre-v5 accounts retain their previously requested one-time interactive update lesson.

Run save v19 adds a bounded presentation journal containing the committed chest identity and exact cards. If the app closes before confirmation, resuming reopens those cards without generating or granting anything again. Confirmation clears the journal; the first tutorial reward confirmation also completes the lesson and retires its run. Older v7–v18 runs remain readable.

All chests use `RewardPopup`: chest drop, explicit touch to open, complete-front card dealing, the existing common reward ribbon and a scrollable card grid. Confirmation closes this presentation immediately. `SharedChestShow` accepts the original chest identity and an optional close callback. Shop grants are already committed and are never applied again while drawing or closing.

The chest settles at the bottom of the screen: its base is 96 logical pixels above the lower edge, independent of portrait height. `GachaChestBaseY()` owns this anchor for drawing and tutorial touch targets. Card and ribbon layout stays unchanged.

Removed the old Gacha presentation state machine, card/tray/menu destination animation, per-card bar-target structures and fields, delayed inventory grants, and the old duplicate-grant input handler. `GotoGacha`/`GachaDraw`/`GachaKey` remain small compatibility adapters to the same common presentation for legacy world callers. The existing reactor backdrop, castle chest loot tables and popup/card artwork remain in use.

Run `python tools/ui/check_reward_contract.py` to prevent reintroducing retired destination states. Verify all six shop chest identities, native first-kill tutorial completion, normal 15-wave payouts/close guards and common reward reveals at compact/tall heights. No image generation or new runtime art is required.

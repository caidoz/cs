# Native tree identity and fixed actor scale ? 2026-12-29

The campaign selected the base green tree as both an ordinary and boss leader, including the mandatory third encounter. Boss waves already used the shared 1.5 scale versus ordinary 1.2 (25% larger), but the identical colour obscured the distinction. The actor draw path also added a transient 3.5% spring-based hit enlargement.

New tree boss leaders use the existing native red upper identity ENEMY_TREE_RED (55, CMF129); ordinary trees retain ENEMY_TREE (4, CMF4). The mandatory opening uses the same red boss. No art is recoloured/generated and no custom tree zoom is added. All leader boss scales follow combatEnemyIsBoss through the common NormalEncounterGroups rule. The hit-only size multiplier is removed; position recoil, world-camera combat focus, native poses and source artwork remain intact. Formation count already has a constant multiplier of one.

Existing base-tree boss identities are upgraded only while idle, by changing the identity alone. In-flight paid actions are not rewritten. HP, guard, board, escort seats, status effects, counter turn, grants, receipts and clocks remain intact. The saved initial-snail migration now selects the same red tree. Native upper/base tree combat patterns and elemental affinity are equivalent.

Validation: 22,500 campaign encounter identity checks; common scale/count rules; base/red counter and pattern equivalence; old save encode/decode preservation. Native 640x1408 and 640x850 each captured two ordinary appearances and the red boss, with exact 1.2/1.2/1.5 draw scales (including active hit feedback), unchanged account snapshots and combat serialization. Evidence: output/tree-boss-identity-20261229/index.html, model-tests.log, tested-build-final.json.

The current real-time F2P campaign remains the same account; frozen-build replacement waits for a completed native phase and never resets the account or shortens clocks.

Frozen v55 successfully resumed after CampaignSliceComplete. Maintenance snapshot and owned STOP are archived under tree-boss-maintenance-v55 in the same campaign. The supervisor retains the original real-time wall start. Tested normal executable installed as cs.exe.

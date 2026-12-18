# Gun hand attachment — 2026-12-18

The Diana weapon draw path multiplied the animated hand offsets by `extra`, a head enlargement flag initialized to false for each CMF part. Gun parts never set this flag, so both hand coordinates became zero. The weapon was anchored at the actor root instead of following the native per-motion hand. The neutral vertical adjustment was also multiplied by that zero flag.

Use the actor zoom directly for the native hand offsets and the existing neutral adjustment. Preserve the original gun grip data, angle selection, mirrored anchor, textures, sizes, costume parts and combat contacts. The change is in the shared DrawPlayer path used by menus and combat.

Verification: tools/guns/verify_native_hand.py runs one isolated account and captures six actual native views: idle/walk/fire in each direction, with four different gun sizes. The rendered-path trace checks nonzero hand displacement, the per-frame native offset scale and changing hand positions for all eight gun/direction combinations. Actual idle and firing captures were visually inspected. Both Debug and the separate F2P executable rebuilt successfully. No inventory or progression was granted/reset. The paused natural account was backed up before resuming.

## Full 35-gun audit

Completed tools/guns/verify_all_native_hands.py with the actual Debug renderer. Each of 35 guns was replayed in both directions through all 864 native Diana CMF motions: 60,480 actor-motion replays, including motion entries without a visible gun. Actual visible gun-part draws totalled 58,730. Every draw passed rendered position/pivot and source texture bounds checks. Every gun/direction had at least 496 weapon-bearing motions and at least 213 distinct native hand positions; no collapsed constant hand anchor remained.

Saved 70 actual native contact views (one per gun/direction, each showing idle/walk/run/fire samples), plus seven overview sheets. All seven overview sheets were visually inspected. Evidence: output/item-series/runtime/all-gun-hands/1797554509425809300/summary.json, checks.log, gun-hand.log, gun-render.log and gun-all-*.png. This verifies weapon attachment/presentation, not every skill's projectile or damage simulation. No additional runtime attachment fix was needed after the prior zero-multiplier correction. The test is isolated; the natural campaign account was preserved and backed up before resuming with the matching QA build.

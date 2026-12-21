# Held boomerang quarter turn — 2026-12-20

User requested rotating the held boomerang by 90 degrees. `BoomerangCostume::HeldAngle` adds a quarter turn only to native held part IMG_C2_82, clockwise in the right-facing reference, then mirrors that entire shoulder-rest pose for left-facing. This follows the user clarification that the weapon must rest on the shoulder. The existing grip remains the rotation pivot; local hand coordinates and authored lowering are unchanged.

The airborne part IMG_C2_83, projectile trajectory, collision/contact timing, weapon scale curve, source PNGs, board/inventory orientation, masks, cells, stats, ownership and saves are unchanged. This is a held-pose rendering change.

Validation: separate Win32 Debug executable `cs_boomerang_shoulder_review.exe`; native costume captures exercise all 35 designs in both directions across neutral/walk/run/throw poses at heights 850 and 1408. The balance retest continues using its separately recorded immutable executable; this drawing-only change does not alter its combat or economy rules.

The earlier mirrored-angle candidate captures are retained as rejected direction evidence; final clockwise captures are separately timestamped.

A uniform screen-space clockwise turn was also inspected: right-facing rested on the shoulder, but left-facing stood upright. That candidate is superseded by the final mirrored shoulder pose; source art, opaque grip, scale and flight remain unchanged.

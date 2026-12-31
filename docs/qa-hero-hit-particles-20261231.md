# Hero contacts throw visible pixel fragments

Hero attacks against monsters now add eight solid pixel fragments and short trails around the existing native hit mark and radial impact lines. The fragments share the actual contact emitter, age, fade and bounded emitter pool, rather than starting another timer or attack event. They scatter outward with a slight downward fall and use the attack colour plus pale highlights. Rapid emitters use four fragments. Existing original hit artwork, source art and actor scale remain intact.

The shared hit renderer recognises the actual hero actor, so both ordinary and per-target area impacts receive fragments. Field contacts now pass the same caster identity into the shared emitter. Cannon and monster-to-hero emitter identities retain their current behavior. Damage, contacts, hit stop, audio, saves, accounts and economic clocks do not change.

The opt-in CS_HERO_CHIP_REVIEW captures a frozen actual hero contact twice with all existing effects retained, hiding only the new fragment layer for the second capture. Pixel differences must therefore demonstrate the added layer rather than the existing native sprite. Camera freezing remains limited to that diagnostic. Basic attacks also verify physical contacts, exact queued damage and one action resolution.

Evidence, captures and installation hashes: output/hero-hit-particles-20261231 and output/hit-particle-visibility/hero-hit-particles-20261231-*.

Verified all three actual hero contacts at Debug 640x1408 and Release 640x850. Hiding only the added fragments changes 220/250/348 local pixels on the tall view and 220/249/343 on the short view. The actual captures/differences were visually inspected; each emitter belongs to the correct hero and the existing hit-stop actor-clock check passes. Basic native attacks retain their exact 99-point queued totals, contacts 1/1/7 and one resolution each. Shared burst pooling remains capped at sixteen, and no image/sound resources were added. Protected-art staging and source checks pass. Any older waiting Debug installer is superseded by this verified build without terminating the user's game.

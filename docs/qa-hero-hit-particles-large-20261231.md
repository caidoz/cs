# Larger particles when enemies are struck

The previous added hero-contact fragments were only 5-6px at native width and their isolated framebuffer difference was about 220-348 pixels, matching the user's report that they were hard to see. Increase ordinary fragments from eight to twelve, their native size to 11-14px, their spread speed from 30-54 to 70-110px and their trails from 7x2 to 18x4px. Mix the attack tint toward white and give the largest pale fragments a white core so particles stay readable against both the enemy artwork and the night background. Rapid emitters use six rather than four fragments.

Only the existing outgoing hero-contact fragment layer changes. Actual contact position, original hit art, lifetime, sixteen-emitter cap, attack timing, damage, sound and actor scale are preserved. Incoming enemy-to-hero hits remain red-tint-only. No image or audio resources are added.

The native fragment-only comparison retains all other effects and requires at least 1,000 visibly changed pixels around each actual contact, compared with the former 80-pixel minimum. Verify all three heroes on Debug 640x1408 and Release 640x850, inspect the actual captures and retain exact native attack settlement checks.

Evidence and installation hashes: output/hero-hit-particles-large-20261231 and output/hit-particle-visibility/hero-hit-particles-large-20261231-*.

Verified all three heroes: isolated new-fragment differences are 1,986/2,442/4,436 pixels at Release 640x850 and 2,274/2,398/4,437 at Debug 640x1408, versus the prior 220/249/343 and 220/250/348. Actual captures were visually inspected. All six comparisons exceed the raised 1,000-pixel floor. Native basic attacks retain exact 99-point totals, 1/1/7 contacts and one resolution. A new actual incoming-contact check also passes: hero red tint with no hit emitter, followed by original colour restoration. Protected-art staging and source checks pass; continuous STOP and user accounts remain preserved.

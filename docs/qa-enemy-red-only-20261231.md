# Incoming hero damage uses red tint only

User clarification: particles belong to enemies being struck. When an enemy strikes the hero, retain the original temporary red hero tint and remove the added contact sprites/particles.

The ordinary native HP and guard feedback functions no longer emit CuteBurst hits. The extra guard emitter and Fogra contact explosion are removed from ordinary incoming delivery, and the captain/party HIT_ITEM_SMALL overlay draw calls are removed. The field's shared hero-damage path likewise uses tint. Red captain/party tint, real HP/guard numbers, sounds, hit stop, native enemy attack/projectile art and settlement remain in use. Castle impacts and separate legacy raid presentation are outside this ordinary-combat correction.

Hero-to-enemy native hit art and the added hero pixel fragments remain unchanged. No damage, contact location, ownership, paid journal, reward, account or economic clock is changed.

The isolated CS_ENEMY_RED_ONLY_REVIEW records an actual incoming contact with real HP loss or guard depletion, asserts there is no hit emitter and captures the same frozen frame with hero tint on/off. The difference must show actual sprite tint. Outgoing fragment-only visibility and native basic attacks are checked separately to preserve the user's intended direction.

Evidence and install hashes: output/enemy-red-only-20261231.

Rendering review found pooled DrawImage paths that cleared the global colour/shader without explicitly clearing the node RGB tint. Both ordinary/rotated image paths and the shadow sprite path now reset node colour to white before applying the current explicit colour, so a temporary tint can return to the original source colours. The initial diagnostic also captured the tint-off request before the next redraw; it now waits for that actual rendered frame. Initial failed comparison evidence is preserved and is not counted as passing validation.

Final v3 validation passes: actual HP and guard contacts at Debug 640x1408 and Release 640x850 create no hit emitter and show a real red sprite tint. Tint-on/off differences are 4,984/4,366 pixels on the tall view and 4,367/4,338 on the short view. Captures were visually inspected, including the return to original colours. Final outgoing fragment-only comparisons still pass for all three heroes (220/249/343 pixels), and their native basic attacks retain 99-point totals, 1/1/7 contacts and one resolution. Protected source-art staging and source checks pass. Final executable hashes/installation state accompany the evidence; the user's game is not terminated by installation.

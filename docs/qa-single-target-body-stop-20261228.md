# Single-target attacker body stop

User direction: an attack that does not pierce multiple enemies must not carry the attacker through an enemy body.

`NativeSkillReplay.inc` now constrains the hero's horizontal body edge before contact sampling and after native movement. It stops one native pixel before the closest living enemy body. Native attack rectangles, projectiles, vertical motion, contact timing and return animation remain in use. Both travel directions use the same boundary helper. Corpse bodies do not block movement.

Only the action's actual area/multiple-target metadata allows passage. Armor-ignoring damage alone does not. This change concerns the hero attack/replay movement; companion NPC walking uses its existing movement logic.

Validation is isolated from the continuous F2P account. Native fixtures use 640x1408, actual Core attack input and actual registered weapon footprints. The two-sword fixture checks ordinary attacks and the connected Grandfa skill replacement, two activations and return, in-flight persistence and unchanged account balances. The area audit measures three real enemy seats, dead-target exclusions, native delivered HP damage and displayed damage/HIT for all three heroes. Results and captures are under `output/single-target-body-stop-20261228`.

The body helper unit test covers both directions, retreat, multiple body widths and unchanged area passage. Native recording logs report `minimum_gap`, `stops` and `contacts`; single-target gaps must remain at least one pixel. Actual area skills retain their original crossing motion, including negative body gaps, with zero body clamps.

The manual game may keep its currently loaded executable until exit. `install.json` records the guarded replacement state. No live account reset, funding, clock edit or forced result is involved.

Verified body recording summary: 54 recordings, 42 single-target and 12 area. Every single-target body gap is at least one native pixel. Area recordings include negative body gaps with zero clamps, confirming passage remains enabled. Both actual two-sword/Grandfa Core-input cases completed with exactly two activations and unchanged account assets. See `body-results.json` and native logs.

Full three-hero native area regression: PASS, 210 cases at 640x1408; all per-enemy HP, displayed damage/HIT and shared utility assertions passed. Detailed results: `other-heroes/results.json`. The ongoing original F2P campaign/account was not interrupted or altered by these isolated tests.

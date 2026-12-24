# Prologue account HUD suppression

Reported scene: Rails, “멈추면 끝이다”. The prologue bypasses ordinary lobby controls, but Core's final AccountUpgradeDraw call still painted the level star/meter and registered its profile input.

Only runtime file: Classes/AccountUpgradePresentation.inc. Its shared visibility gate now excludes active introductory RailStory overlays (Ruins/Rails/Evening). This also suppresses the invisible profile/upgrade input and pauses queued presentation without removing awards or changing saved levels, experience, energy, clocks or story timing. Ordinary lobby, later gameplay guidance, preparation and combat retain their existing paths.

Validation evidence: output/intro-level-hide-20261222.

- Immutable before source/resource scope: scope-before.json, inherited from the tested popup-back build.
- Before executable: cs-popup-back-20261222.exe; targeted capture confirms the gold level star is present.
- After executable: cs-intro-level-hide-20261222.exe. verify_intro_level_hud.py checks the reported Rails frame, following narration, parked arrival and disembarkation at 640x850 and 640x1408. All four captures require zero gold star pixels in the HUD region.
- Existing native original-topbar review: all four level/resource samples retain real profile/currency/settings targets; visually checked ordinary lobby star remains. Native HIT/outdoor companion guards pass.

Retained diagnostic limitations: the old opening-only runner continues into an outdated battle-preparation-popup expectation and fails there even on the before build. The focused capture stops before gameplay input. Initial focused attempts expected the very short first narration despite resource-loading stalls, then read asynchronous PNG writes too early; the capture now targets the reported scene and waits for complete image decoding. The old readable-header Python ink-centering assertion also fails on the current font; its four native input/render checks pass, and this change does not touch fonts or ordinary header geometry. No baseline or runtime scope was expanded to address those unrelated checks. Continuous F2P remains stopped.

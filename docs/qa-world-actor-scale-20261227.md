# World actor scale and combat zoom correction — 2026-12-27

Latest user decision: disable the additional 20% enlargement and set BOSSZOOM to 2.0.

- `WorldActorScale::Multiplier` is 1.0. The shared world setting remains available; cards/icons do not use it.
- `Config/RenderConstants.h`: BOSSZOOM 2.0; MONSTERZOOM remains 1.5.
- Arena, raid and invasion combat resolve through the common combat constants. Removed the temporary portrait-only boss override. UI `enemyZoom` / `enemyBossZoom` are not combat inputs.
- Hero/companion world draw and authored stride conversions share the same multiplier, applied once. At 1.0 their previous size is restored.

Correction to earlier statements: the legacy source constant BOSSZOOM was 2.5 (present in commit 416ef2630), but the current turn-based helper before these edits returned 1.5 for bosses and 1.2 for normal enemies. Saying the current turn-based boss was originally 2.5 was incorrect. Applying the legacy 2.5 plus the requested 20% produced an oversized 3.0; the user's screenshot and `realtime-v30` preserve that failure. The temporary portrait base 1.0 in v31 was superseded by the explicit user decision above.

Evidence retained:
- `output/boss-parts-20261227/realtime-v30`: oversized build, stopped after user report.
- `output/boss-parts-20261227/realtime-v31`: intermediate portrait base, superseded/stopped.
- v30 reflection laser native presentation audit: 30 contacts, 30 drawn HIT, 600 damage / 600 expected; one real action. This establishes the contact-cap fix, not final v32 sizing verification.
- v31: 68 native boss attack cases passed; outdoor native 640x850 and 640x1408 checks passed. These are intermediate-build checks, not final v32 results.

All reviews use isolated accounts. The ongoing natural F2P account and its STOP policy were not reset or modified. No claim that every boss visual/controller is complete follows from passing contact checks.

Final v32 evidence:
- Verified native build `cs.boss-world-v32-20261227.exe`, SHA256 `74fd990205c0d8cc94e3a5204c89ea6de1d39f0b1134c643d1519ff55deba660`.
- Visible realtime 640x1408 review: `output/boss-parts-20261227/realtime-v32`, PID at launch 14144, beginning at Bahamut. `observed-now.png` confirms requested scale; upper head extent still touches/clips the viewport during focused action. No further unrequested scale adjustment applied.
- Outdoor native checks at 640x850 and 640x1408 both passed, including all three hero identities / 64 companion zoom checks and visible captures.
- Native boss-pattern regression: 68 cases, 64 pass / 4 fail. Ship (NPC44) pattern0 misses at both powers; Tetrakun (NPC50) pattern1 delivers 2/3 of its quoted total at both powers. These are unresolved scale-sensitive contact problems, not successful balance validation. Evidence `output/boss-parts-20261227/native-patterns-v32/results.json`.
- Native HIT atlas and outdoor common-scale release guards pass.

Latest superseding user decision:
- MONSTERZOOM = 1.2; BOSSZOOM = 1.5; shared WorldActorScale multiplier remains 1.0.
- Hero/companion values were queried, not changed. For width 640, normal combat passes 640/(2*431)*1.20/0.85*1.10 = 1.15299577 to the hero draw and 80% = 0.92239662 to companions. Field combat adds factor 0.9 (1.03769619 / 0.83015695); siege companions use the hero zoom. These are world actor base zooms before camera focus. HEROZOOM/CREWZOOM remain 1.5 constants, but this turn-based draw path does not use them directly.
- Supersedes v32's 2.0 boss and 1.5 normal settings.

## Superseding fixed actors, sustained beam contacts and camera floor (v36)

User decisions: MONSTERZOOM 1.2, BOSSZOOM 1.5, HEROZOOM 1.5, CREWZOOM 1.2; shared extra actor multiplier 1.0.

Removed `PortraitGame::battleActorScale` and all references. Its source-width/castle-width formula first appears in commit 5c05f449 (2026-11-28, castle-scale/entrance work); it was not the native HEROZOOM/CREWZOOM path. Main combat now reads HEROZOOM directly, including field/Fogra; companions use CREWZOOM directly, including siege guards. Removed 1.10 battle boost, 0.9 field shrink, 80%-of-hero crew derivation and 1.05 raid hero boost. Raid overview camera still transforms the world as a camera; fixed actor bases remain separate. Lobby/interior-specific native presentation adapters are retained.

Sustained beams: native reflection/satellite projectile handlers still determine all real geometry and lifetime. Once a sustained beam is spawned, forecast no longer stops collision collection at its hit budget. Existing `limitContacts` distributes authored hit count across the entire recorded physical-contact interval. Total skill damage and actual-overlap requirements are preserved. Reflection beam's original `BulletLaserMove` now uses half the old step. The shared BULLET_LASER_DX constant remains unchanged because BulletSpinMove also uses it; monster spin movement is not altered by this request.

Camera: `BossAttackCamera::keepAbove` constrains downward translation against the stat bar plus 12 logical px. Applied both to boss body framing and focus-zoom pivot; focus considers the lowest visible party foot anchor. It deliberately permits clipping the top rather than sinking heroes into the HUD if both cannot fit. Native world, particles and damage text continue sharing the same camera.

v36 verified build SHA256: 3fd56f9a148464513284eb419bedbee7e8fb7bcdb0659550d0a6874d8933af75.
- Camera/adaptive tests: 1572 checks pass; combat presentation tests pass. Removed obsolete tests of already-deleted synthetic actorStep (no runtime API added).
- Three native basic attacks pass, damage 99 each; contact counts Robin 1, Diana 1, Maxx 3. Evidence: output/skill-complete-20261224/fixed-zoom-v36-20261227.
- Reflection laser native 1x presentation: 30 contacts / 30 drawn HIT, damage 600 exactly, contact frames 108..273 (165 ticks, 2.75 seconds), timing/camera checks pass. Raw physical contacts 165 before the unchanged 30-hit budget selection. Evidence: output/boss-parts-20261227/laser-v36.
- Visible 640x1408 realtime review: output/boss-parts-20261227/realtime-v36, launch PID 4016. observed-now.png inspected: Bahamut body/neck/head rendered together, heroes remain above HUD. This single scene does not prove all 19 boss visual patterns complete.
- Final v36 native boss-pattern regression: all 68 cases pass (supersedes v32/v33 failures under earlier actor sizes). Orbital laser native presentation also passes: 12 actual/rendered contacts with exact total damage. Passing damage/contact checks does not certify every boss source-controller/visual detail.

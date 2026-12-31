# Machine height continuity and authored impact artwork — 2026-12-28

User defects: Machine hovers too high then suddenly drops; impact artwork appears absent.

Findings and corrections:
- Machine idle motion18 MIS is [-88,-60,212,108], whose implied bottom is +48, while its actual six body-image pieces run from y=-92 to y=16. Attack motion21 runs to y=48. This stale 32-source-pixel idle rectangle caused a 48-logical-pixel offset at combat zoom1.5 and a drop when changing poses.
- Existing NativeRig::groundBottom now derives Machine's body bottom from original CMF image pieces (IMG_C25_17..TOTALC25OFF), excluding separate shot flashes. Native replay uses each original pose's bottom so its world-space baseline remains fixed. Machine hurt-body vertical bounds use the existing enemyDrawnTop and the same bottom instead of stale MIS.
- Removed the extra sinusoidal body offset and manually chosen eight-frame attack images from NativeRig's Machine branch. Its arena spirit now uses original MachineBossMove horizontal shooting/dash, original speed/projectile functions and the existing half-speed boss playback. No image rescaling, fabricated damage contact, save-balance change or new projectile implementation.
- drawImpactSequence had replaced authored HIT artwork with generated tiny cubes. Restored its existing DrawEffect(1000+frame) atlas path. Existing CuteBurst contact records now additionally draw attacker-specific authored hitMarkData frames through DrawEffect at the actual contact point, using HITMARKZOOM. Particles remain supplementary. No new independent impact system or native damage simulation.
- Old particle visibility test could tap during intro/deck-arrival gates; now waits for those gates just as the existing combat-feel review does. Its launcher now uses an isolated account instead of unspecified save storage.

Verification/evidence:
- v42 interim baseline correction failed all six Machine attack cases; preserved under output/boss-parts-20261228/machine-v42. Not a successful build claim.
- v43 original MachineBossMove: all six native cases pass (original shooting emits three real projectiles; alternate dash uses original native contacts).
- v44 exact CMF-body anchor: all six native Machine cases pass; MACHINE_BASE telemetry reports body bottom=528, floor=528 across idle/attack poses. Three native hero basic attacks pass, 99 damage each, contacts1/1/3. Evidence under output/boss-parts-20261228/machine-ground-v44 and output/skill-complete-20261224/machine-native-hit-v44-20261228.
- Earlier v42 particle-on/off fixtures did not launch a real attack and failed; no visibility-pass claim is based on those failures. Native contact screenshots and final corrected fixture verification are separate evidence.
- Previous full review output/boss-parts-20261227/realtime-all-v41 stopped only via its own STOP, preserving completed early-boss logs. Natural F2P account/STOP policies untouched. New review begins at Machine (boss7), not claimed a complete latest-build 19-boss run.

Final v45 evidence:
- Verified executable cs.machine-ground-v45-20261228.exe, SHA256 90a8438607e8df0d904ad42fe50a51a9bd159b1bbd9d037822f73ab9f08ccf82.
- All six native Machine attack/power cases pass: output/boss-parts-20261228/machine-final-v45/results.json.
- All 164 native MACHINE_BASE samples report actual body bottom equal to floor528 across 12 original motion IDs: 18,21,22,23,24,25,26,27,45,73,74,75. This covers height continuity, not a fixed sprite-origin Y; pose origins correctly compensate their different authored offsets.
- Visible 640x1408 realtime review: output/boss-parts-20261228/realtime-machine-v45, launch PID33980. Inspected round0/round1 hero-contact screenshots: body tail meets the rail instead of hovering; authored hit artwork visible at Robin/Diana contacts. Gameplay continues with alternating heroes and bosses.
- The isolated legacy particle-on/off test still does not reach its intended real hero contact and is not counted as passing. Verified image evidence comes from actual gameplay contact screenshots; no all-19-boss completion or campaign-balance claim.

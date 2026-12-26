# Native status, locomotion and boomerang audit

User correction: locomotion follows the actor's current status and its authored motion displacement. Heroes use their existing `dx_walk` / `GetSpeed` path. Skill activation retains authored movement and boomerangs retain native constructors, acceleration, state transitions and return handling. Do not replace these with generic lunges, fixed cast positions or stretched paths.

## Confirmed defects and corrections

1. Hero return reused approach duration even when the skill ended at a different position. Approach and return now step by the actual native speed and independently clamp their final step. Walk poses use their own state frame; authored skill displacement remains separate.
2. Monster status displacement was normalized to an arbitrary endpoint in a single animation cycle. Each actor now repeats its own status cycle, including zero-displacement frames, until the endpoint is reached. Its actual travel duration determines the phase timing. Synthetic machine walk/attack clips and the companion's fixed 12px lunge were removed.
3. `GetSpeed` indexed the three-entry hero `dx_walk` array with NPC types. NPC speed now reads the current CMF status frame; heroes retain their existing equipment-aware path. Summoned NPC walking no longer replaces authored pauses with a minimum speed.
4. `GetSkillLv(obj, skill)` read `ao[SKILL_DIANA1]` instead of the requested actor. The macro now reads the requested actor. The boomerang constructor also read the new projectile slot instead of the owner's passive level. Constructor velocity, acceleration and hit allowance now use the owner and the original tables. The normal-flight table no longer constructs a pointer before the beginning of the array.
5. Homing boomerang creation consulted `ao[PLAYER].target` even when another actor owned it. It now consults the actual owner. Native cast completion updates the owner state observed by camping and orbital handlers.
6. Native projectile drawing scaled `icon` as if it were a coordinate for every projectile. Only boomerang coordinate trails receive that transform; companion atlas IDs remain unchanged.
7. A read-only range query left an active probe in the replay world, bypassing first-frame placement. Restore the unstarted owner after the query and require actual owner initialization in the native skill audit.
8. Companion projectile contact placeholders were copied into action end time, creating an approximately one-million-tick wait. Only actual forecast contacts determine their presentation deadline.
9. Restore the original explicit-skill/default range policy rather than deriving ordinary approach distance from every extent of a CMF attack box. Preserve native equipment default-range adjustments, explicit Maxx cases, and the corrected long-range guided/orbital cases.

## Evidence and limits

- All loaded playable NPC status rows: 106,646 rows. Audit checks current-frame speed and valid motion references.
- Hero range policy: every native attack slot for all three heroes, recorded in `hero-ranges.tsv`.
- Native boomerang matrix: 216 flights = three owner slots × nine variants × four passive levels × two directions. Covers states 0–6, constructor values, exact outbound displacement/acceleration and completion; 10,242 native steps in the completed diagnostic run, zero issues.
- Actual monster approach/attack/return and tree-back playback: 24 captures each at 640×850 and 640×1408. Each authored stride and pose is checked; isolated model/account snapshots remain unchanged.
- Standalone travel contract: authored pauses, repeated cycles, scaled displacement, final-step clamping, stationary states and different approach/return lengths pass.
- Whole-combat audit results and all failures are retained under `output/native-motion-audit-20261226`. Interrupted pre-fix runs are evidence, not passes. A zero-contact offensive action is explicitly an issue in the full audit.
- CREWSUMMON requires actor-controller inspection rather than projectile-icon validation. Separate siege/defense/field/boss adapters are not certified by the normal-arena tests.

No source artwork, actor scale, ownership, authored balance table, saved account or paid clock is rewritten by these diagnostic fixtures. Fixing the actor skill-level lookup intentionally restores the requested actor's real existing stats. Accelerated combat audits use isolated accounts and do not establish full-speed camera timing.

## Preserved pre-repair whole-combat result

The final native run completed 341 formations and 452 actions at 640×1408. It is **not an all-pass result**: 26 distinct actions remain issues (34 issue entries include eight duplicate icon diagnoses).

- 18 zero-contact actions: Robin Hypercharge / skill 21 (nine calls, including companion callers), Diana downward starter / skill 34 (six), and Diana three-way / skill 48 (three). Miss-frame tables retain the real owner and target rectangles. No invisible damage was added to make these pass.
- Eight CREWSUMMON actions: Labeth skills 262/263 and Elkein skills 265/266. The current deck adapter still lacks their full native actor-controller path; a model damage match does not certify their movement, magic circles or dash contacts. They remain explicitly unresolved rather than being replaced by a fabricated homing projectile.
- The independent three-enemy suite completed all 210 cases with exact HP/display/shared-recovery checks passing. This does not override the single-enemy zero-contact findings above.
- Final table/trajectory checks passed: 106,646 status rows, all 65 hero attack/range slots and 216 boomerang flights / 10,242 steps. The status table covers 427 NPC identities and 419 CMFs; NPC_SHIP (388) uses its separate NPCSHIPMOVE controller and has no applicable combat status rows.

Evidence: `output/native-motion-audit-20261226/audit-summary.md`, `final-full/results.json`, `final-area/results.json`, and `final-tables/*.tsv`. Executable SHA-256: `86cb000043a011a16d6fb78d3f4c4ccd391f70297a844e045b7b217aaa8bd59a`. The preview is `cs-native-authored-complete-20261226.exe`; this audit does not certify it as a clean release.

The older standalone `test_strategy_tutorial.cpp` also fails its pre-existing assertion that an unlinked direct call delivers 300 damage. The model and the test prefix through that assertion are unchanged since the start of this audit; the proof is recorded in `legacy-test-baseline.json`. The current deck-link balance contract passes separately. This stale fixture failure is retained and is not counted as a passing check.

## Follow-up native-controller repairs

- Fixed the replay vertical integration to use the original y += dy. The reversed sign made native falling move upward. Diana downward attacks now enter through the original jump table, with the same airborne state carried into the attack. No synthetic arc or attack rectangle was added.
- Hypercharge now measures the farthest living enemy independently of the moving caster; its old endpoint followed the caster indefinitely. Swept actor contacts use the existing attack/body rectangles.
- Diana three-way range includes the original projectile muzzle offset from dianaBulletData, so missiles do not start behind the front target. Projectile speed and flight remain native.
- Labeth/Elkein use original CrewMove states and original magic/straight/three-way/follow object handlers, with the correct approach-state tuple. Replay suppresses only global turn/camera completion side effects. Actor identity and actual native state completion replace the incorrect projectile-icon check.
- Original failing final-* runs remain preserved. Replacement evidence is under verified-full, verified-area and verified-tables; only completed results may certify the final build.

## Follow-up result and remaining defects

The replacement full audit completed 341 formations / 452 actions: 448 passed, four zero-contact actions remain (Labeth laser 263: one single and two duplicate calls; Elkein jump attack 265: one call). The replacement three-target suite passed all 210 cases. Status and boomerang checks passed again at 106,646 rows / 216 flights / 10,242 steps. These results do not certify a clean release.

Normal-speed presentation rechecks for Hypercharge and Diana downward attack passed real contacts, total damage, native HIT/damage rendering, camera and authored cadence after the camera fix. Labeth magic 262 also passed its native actor-controller presentation. Laser and jump attack still fail: actor identity and state completion are correct, but there is no actual target collision. The zero model quote is not accepted as evidence of a successful attack.

The remaining laser miss records show actor x274 / target x499 and a maximum forward attack edge x452. Elkein's jump attack reaches x386 / attack edge x476 against target front x483. A provisional forward-envelope approach adjustment did not resolve these failures and was removed; no hitbox expansion or synthetic damage was substituted. NPC skill order was checked against its own NPC attack-pattern rows; order alone does not explain these misses. Further diagnosis must distinguish actual approach target and effective CMF bounds. Source DX/DY integration for attack states is retained.

Evidence: verified-full/results.json (all 452 actions), verified-area/results.json (210 cases), final-presentation-hyper/results.json, final-presentation-down/results.json, presentation-labeth/results.json; failed contact-* and diagnostic-* folders preserve the remaining cases. Later completed-* attempts were explicitly interrupted when switching binaries and are not passing results. The basic cs.exe was not replaced by an uncertified audit build.

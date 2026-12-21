# Outdoor companion regression and release controls — 2026-12-21

The reported tiny outdoor companions came from an earlier change to preserve
native identity ratios. That change replaced each identity's standing-height
denominator with the maximum catalog height128, while retaining a requested
height63. The resulting source-pixel zoom was63/128 =0.4921875. The starter's
60px body therefore painted at29.53125px, and the50px dog at24.609375px.
The later settings/startup edits did not change that draw path, but the faulty
earlier path was included in the newly delivered APK. Existing tests repeated
the same denominator as the implementation, so equality/ratio checks passed
despite the wrong absolute size.

The pre-regression starter had a60px standing reference and a63px outdoor target.
The corrected common outdoor pixel zoom is pinned to63/60 =1.05. The starter
returns to63px; the dog is52.5px, retaining its natural ratio. This uses one
constant for all64 identities and all poses. It does not normalize each identity
to63px or fit actors to castle/population/available space.

Runtime change scope is limited to two files:

- Classes/OutdoorCompanionScale.h: the independent, fixed outdoor pixel scale.
- Classes/PortraitLobbyCamp.inc: the idle exterior companion call uses it through
  a unit-conversion adapter. Catalog height cancels out instead of setting size.

Shared campCrewSprite, card scales,128px catalog/indoor references, indoor room
clearance, boarding floor/1.25 multiplier, heroes, battle actors, poses, source
images, inventory and accounts retain their existing calculations/data.

Regression prevention:

- The native review asserts1.05 directly, independently of the implementation's
  reference, for64 companions across idle/walk/run review phases. It independently
  checks starter60px ->63px and dog50px ->52.5px and verifies source references.
- check_outdoor_companion_scale.py rejects the half-size constant, the legacy
  idle draw call and catalog/card/room dependencies. Windows builds and Android
  delivery packaging run this guard. Mutation checks verify both old failure
  modes are actually rejected.
- check_release_scope.py checks source/resource SHA256 values and detects edits,
  deletions and added Classes files outside an exact per-file allowlist. It never
  updates a baseline. Approval for a new task determines its allowed files; do
  not widen the list or refresh a baseline merely to make checks pass.
- Android packaging accepts --scope-baseline and then requires an exact match
  to the tested source checkpoint. The final delivery uses this option.

The local checkpoint records2354 source/resource hashes and a source-only ZIP
for restoration. It excludes account directories and external signing keys.
The messenger ZIP contains only the APK, never that local source archive.

Release workflow: capture a baseline, list the defect's allowed files, apply only
that fix, check scope, compare the same scene at representative sizes/poses,
run affected and neighboring regressions, then record the tested artifacts and
package against that exact manifest. No opportunistic UI/art/scale changes.
No continuous F2P campaign is restarted or reset.

Before captures: output/item-series/runtime/outdoor-companion-before-20261221-850.
Final evidence, exact artifact hashes and comparison page are recorded under
output/release-outdoor-companion-fix-20261221.

Final verification: native Windows and signed standalone Android Release builds
pass. The final native executable passes all64 companions across three pose
families at850/1408 heights, including the independent63px/52.5px absolute-size
checks and unchanged card/indoor references. The19-castle boarding suite passes
all57 phase checks per height. The shared catalog audit also passes all225 gear
and64 companion rotations plus19 indoor-clearance checks; that draw code/data
did not change during the final63/60 calibration. Actual idle-camp before/after
captures use the same prepared isolated scene and roster, without advancing a
paid battle. Visual inspection confirms exterior companions grow while heroes
and room residents retain their sizes.

An older optional interior-drag comparison fixture failed before the fix, in
cs-settings-spaced-20261221.exe, at its interior-open gesture. Its failed evidence
is retained at outdoor-companion-yard-before-20261221. It was not repaired as
part of this defect; the current idle-camp fixture supplied the actual scene
comparison instead. No claim of a passing interior gesture test is made.

Corrected Android delivery: output/android-test-20261221-companion-fix.
APK SHA256:9ea2cd0378d2b290bc2ede0b0cb42ab5f088d38de8b9b007e76a8f448b5c4984.
Approved assets1458 match source bytes, ARM64 only, same signing certificate as
the prior delivery, no native debug symbols. APK device installation was not
performed in this task. Earlier delivered ZIP/account state remains preserved.

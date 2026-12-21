# iPhone portability and unused event cleanup ? 2026-12-21

Removed the uncompiled legacy Net.c/Net.h transport and its54 packet structures,
TEMPSAVE/tempSave, unused backupMem, and six never-instantiated archive serialize
methods. The old ITEM serializer indexed socket[6], option[12][2], name[40]
past their bounds. Active server saves use Func_Net.cpp's table transport and
active legacy file recovery uses the retained ROBINDATA/ITEM fields and saveMem.
No live save field, receipt, pending action, item identity or clock was removed.

GrowthJourney and repair byte transports now name their32-bit fields explicitly.
The shared AppleNativeBridge.h declares identical C++ signatures for callers and
Objective-C++ definitions; BOOL/NSInteger do not cross that boundary. NativeUtf8Copy
bounds size_t before narrowing to int and clips localized UTF-8 on code-point
boundaries. Invalid UTF-8 product/order identifiers reject safely before indexing
Objective-C dictionaries. Removed malformed typedef declarations without changing
any enum values, and stopped redefining the platform NULL macro.

Removed471 unused legacy event/guide/action-card/log/quest-description strings
and129 enum definitions from Text.h/TextDef.h. Current synopsis, tutorial and
referenced notices remain. Identity-indexed item/monster/skill/image families
remain. The two unused172-entry quest-description blocks are gone; quest names
still used by the original UI remain. No changes to quest or account identities.
The remaining10,983 complete compiled strings match the prior byte values exactly.
Every remaining named index maps to its corresponding retained string.

Text ID compaction also requires packed demo tables to rebuild. build_pack.py now
follows transitive local header/inc dependencies, including Def/TextDef.h, and its
regression test covers a nested enum/include change and generated-file exclusion.
The new pack is checked against every compiled built-in value, then staged.

Evidence under output/ios-cleanup-20261221:

- event-text-cleanup.json: removed definitions/indices and compiler mapping proof.
- event-text-byte-check.json: all retained compiled UTF-8 strings match exactly.
- structure-cleanup.json: retired structures and preservation scope.
- before/: pre-change files and runtime pack for local recovery/comparison.
- LP64 layout comparison: output/ios-audit/clang-lp64/layout-results.json; before
  and after sizes/alignments/offsets are identical, including1,382,708-byte ROBINDATA.

Checks: native Win32 bridge/type/UTF-8 tests, shared58-source LP64 Clang syntax
check, Apple project graph and six Apple preflight tests pass. The shared-source
check uses an Android NDK LP64 sysroot; it is not an Apple SDK or Objective-C++
compile. Actual iPhone device/simulator builds and purchase/restore checks require
macOS/Xcode and remain unverified here. tools/ios/build.sh provides both builds.

The natural F2P campaign reached day69 and phase06468 on the same account before
pausing between completed phases for the new binary/pack. Exact account/state
backup: output/ios-cleanup-20261221/campaign-before-rebuild. No reset or funding.

The unused per-OBJECT nickname string is replaced by same-size reserved bytes.
OBJECT is now statically required to be trivially copyable: existing native actor
memcpy/reset paths no longer alias/destroy std::string ownership on either STL.
Raw legacy file import copies around the live account nickname string, rather
than restoring a prior process pointer; the raw file remains intact. Server/table
nicknames are unaffected. A name existing only as a raw std::string object image
cannot be recovered safely and is left empty for authoritative naming.

Base-plus-index readers are protected as complete families: daily-quest and
level-reward captions stay intact despite lacking individual symbol references.
verify_actor_storage.py compiles the actual before/after actor declarations,
checks their layouts and exercises256 actor byte-copy/reset lifecycles. Actor
storage now satisfies the compile-time trivial-copy requirement.

Final verification: native Debug and fixed-clock QA builds passed. Fresh opening
through synopsis, camp and real preparation entry passed. Actual HTTP save loss
followed by cold restart retained the newer reward and reconciled the receipt
without duplicate payment/grant (output/reward-restart/ios-cleanup-final-20261221-drop-after-850/).
All1453 approved runtime files passed exact catalog validation. Six Apple
preflight checks pass with exit0; pack dependency regression and actor storage
lifecycle checks pass. Text-bearing translation units were checked again by LP64
Clang after the final pruning. There are still unrelated legacy compiler warnings;
these results do not certify an Apple SDK build.

The same natural account is running the rebuilt fixed-clock executable at day69.
Resume proof and runner log: output/ios-cleanup-20261221/campaign-resume-1797786588573242700/.
Phase06469 starts with the exact pre-rebuild serverdb.dat bytes. No account reset,
funding or paid-clock edits were made. Tests continue toward the prior100-day goal.

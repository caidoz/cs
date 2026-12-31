# Flat native-detail roulette ladder ? 2026-12-31

Subsequent companion-only correction: see qa-crew-owned-draw-20261231.md for actual-owned direct candidates, independent merge ladder and renormalized companion weights. The equipment ladder below is unchanged.

Latest user acceptance supersedes both the earlier bonus-star table and the intermediate tenfold same-star detail selection. Equipment uses one flattened native-detail draw, not a star draw followed by a variant draw. Weapons have 35 details, other five families have eight each. The active hero's eligible inventory and worn equipment set the per-family highest native detail; absent ownership means detail zero only. All details zero through that maximum are eligible, including intermediate details no longer physically held; higher details are excluded.

For N eligible details, detail d (zero-based) has integer weight 2^(N-d-1); total is 2^N-1. Thus P(d)=100*2^(N-d-1)/(2^N-1). Four unlocked details produce 53.333333/26.666667/13.333333/6.666667 percent. Full eight-detail equipment produces 50.196078/25.098039/12.549020/6.274510/3.137255/1.568627/0.784314/0.392157 percent. Full 35-detail weapons end at approximately 0.000000002910383046 percent. These are conditional on the equipment family already selected by the existing spin; family/companion allocation is unchanged.

The result's actual native GetItemStar follows its selected detail. An exact physically owned detail reuses the existing owned variant and enhancement. A missing intermediate detail uses a native base-level virtual battle copy, with a dedicated positive 3e18 ID namespace distinct from saved siege's 4e18 namespace. Existing Block owned fields preserve detail, power and native footprint with no save-format change or inventory grant. Virtual descriptions say battle rather than owned. Existing merges and committed paid/saved results remain unchanged. Companion bonus-star probabilities and roster gates retain their earlier policy; the accepted 35/8 table applies to equipment only.

The 35-bit weighted ticket uses existing journaled Run RNG with 16-bit chunks and rejects its single unused ticket; no percent quantization removes the final tier. This is ordinary game PRNG sampling. Source images, prices, admission, account data, clocks and pending numerical settlement are preserved. No simulator or continuous campaign was launched.

Validation: dedicated C++ test checks all 35 cap sizes and both boundaries of every detail interval, exhaustive tickets for every eight-step cap, unused-ticket rejection, the highest 35-bit result, and virtual detail save roundtrip. Full model suite previously fails at its unrelated pending-reward serialization assertion (model_tests.cpp:115), before probability checks. Build result is recorded below.

Final Debug Win32 build passed with existing dependencies; protected castle/room artwork and 1,502-file resource staging checks passed. Dedicated probability tests and git diff --check passed. No native windows launched.

Final user confirmation: flattened half-weight table applied to Release Win32 as well. Release build and repeated dedicated probability/save checks passed; no simulator launched.

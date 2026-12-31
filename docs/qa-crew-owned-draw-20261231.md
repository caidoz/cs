# Owned-only companion draws, independent merge growth ? 2026-12-31

Direct companion roulette now consumes a dedicated ownedDrawRoster snapshot built from actual positive-count/level ITEM_CREW inventory, gated by the companion's unlocked owner hero. It is frozen before MergeCrewGrowth::complete expands the separate live merge roster. Owning a hero does not unlock direct draws of its unowned companions. Future merge results keep their existing authored higher-star ladder and do not grant permanent ownership.

The accepted higher early-tier proposal uses star weights 6500/2500/800/150/45/5 for 1..6 stars (65%,25%,8%,1.5%,0.45%,0.05% with all stars owned). Missing owned stars contribute no weight. Draw once from the remaining total, then uniformly select an actually owned identity at that role/star. With only stars 1/2, rates become 72.222222% / 27.777778%; one available star gets 100%. Existing pooled unlocked-hero identity selection remains; no new equal-hero-first rule is introduced. The already configured role/family allocation remains unchanged.

A stale role with no actual owned candidates becomes a normal baseline equipment draw rather than emitting an unowned crew. Existing committed saved reels and numerical paid settlement are not rewritten. No inventory grants, hero unlocks, clocks, costs, source artwork or simulator campaign changes.

Validation: crew_draw_tests.cpp exhausts all 64 star-ownership masks and all eight hero masks, verifies renormalized ticket counts, exact owned identities, no missing-hero candidates, immutable direct roster and independent merge expansion. All passed. Release build result recorded below. No native windows launched.

Final Release Win32 build passed. Dedicated companion draw tests, unchanged equipment probability/save tests, protected castle/room art and 1,502-file staging checks passed; git diff --check passed. No simulator launched.

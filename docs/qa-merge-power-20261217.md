# Merge power adjustment (2026-12-17)

User requested same-footprint crew/gear steps x1.5 instead of x2, and growing gear steps x2 instead of x3.

Crew / unchanged gear multipliers at stars 1..6: 1, 1.5, 2.25, 3.375, 5.0625, 7.59375.
Gear uses its actual authored footprint to select each step. For footprints 2,2,3,3,3,4 cells, multipliers are 1,1.5,3,4.5,6.75,13.5.
Fractional multipliers survive until integer damage/recovery calculation. Tooltip displays fractional multipliers.
No inventory, account, campaign, save or receipt reset. Existing hero-call tier compensation remains unchanged, so those calls also receive the reduced merge scaling.

Validation: board model and merge roulette regressions passed (including 5,000 random operations and save roundtrips); Debug executable rebuild checked separately. Natural F2P campaign observations made before this change remain evidence for the old balance, not the new balance.

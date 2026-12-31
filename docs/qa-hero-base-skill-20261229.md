# Native hero stats in weapon skill damage - 2026-12-29

User requested that hero base-stat increases also contribute to weapon-enabled companion skills.

The ordinary live per-weapon measurement already calls RefreshStat on the actual hero with each candidate weapon. It therefore includes native STR/hero-specific stats, equipment/passives/facilities and the single existing HeroFragmentGrowth scale. Adding another hero bonus to those live quotes would double count growth, so that path remains unchanged.

Fixed missing paths in Func_MergeRoulette.cpp: configure's entry attack uses the refreshed hero PS_DMG rather than raw GetEquipPower; secondary hero attacks use QuoteHeroGrowthStats.attack without another HeroFragmentGrowth::scale; companion reference/damage previews use the selected hero's full native quote, rather than a raw weapon quote hard-coded to Robin. The recipient-specific skill percentage, companion training percentage, adjacency budgets, capped HP delivery, full lethal-hit display, saved paid attacks and costs remain unchanged.

Final native audit: 18 temporary stat cases (3 heroes, weapon details 0/5, hero levels 1/2/5). Entry equals the full native quote in every case, the same weapon gains attack with hero training, party attacks use exactly their own full native quote, and skill preview/reference include the current hero quote before the percentage. Temporary fragments/equipment/levels are restored; these are isolated formula fixtures, not acquisition evidence. Example: Robin weapon value 10 -> native attack 27/28/31 at levels 1/2/5; weapon value 49 -> 130/131/135. Diana/Maxx values and all references are in hero-base.csv.

Native Core percentage/contact regression passes 11 captures, including different weapon strengths, companion growth, full lethal numbers and capped HP, pending save/load and account preservation. A copy of the same earned account passes 3 natural attack-only encounters (no cannon), ending at 1619/1619 HP. The original earned account hashes and STOP remain unchanged. No ads, funding, purchases, forced wins, clock changes or continuous-play resume. Short checks are not a long-run campaign balance certification.

Evidence: output/hero-base-skill-20261229/index.html, hero-base.csv, tested-build-final.json; output/item-series/runtime/hero-base-skill-20261229 and hero-base-skill-contact-20261229; output/rail-story/hero-base-skill-after-attack-20261229-1408. Protected asset/build checks pass; existing compiler warnings remain in build.log.

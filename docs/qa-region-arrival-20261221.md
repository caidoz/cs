# Region arrival and background verification ? 2026-12-21

The existing first-battle story ran only for the initial tutorial. Normal boarding
suppressed that story, so a newly opened area had no region-specific arrival title.
The authored19-scene background route itself rendered correctly.

RegionArrivalPresentation.inc now shows the existing region name for2.2 seconds,
sliding/fading in and out above the battlefield. It starts on a fresh normal sortie's
first wave in an uncleared region (stage>0 and stage>=mergeStageCleared). Resumed
or restored battles, already-cleared areas, siege and defense do not start it.
The original tutorial covers stage0. A fresh retry of an uncleared area may show
the title again; no persistent receipt/seen flag is introduced.

The overlay is non-interactive and never delays combat, advances a run, modifies
energy, pays a reward or changes a saved clock. Exit clears its transient clock.
It uses existing text rendering and RaidRegionScenery::Names, without new images,
actor/gear scaling or background stretching.

Progression flow remains intact: the last normal encounter commits its chest and
clear receipt, acknowledgement returns home, and the next owned castle is committed
by its existing paid construction receipt. The lobby/title/campsite deliberately
retain their fixed home night background (user direction2026-12-03); regional
scenery appears in sortie/combat. No stage or construction gate was bypassed.

Verification:

- Existing scenery review: all19 authored routes at noon and midnight,38 native
  captures at640x850. Exact scene ID,3 layers, uniform scaling and shader pass.
- Native arrival review:19 routes x3 phases x2 heights(850/1408),114 captures.
  All show the exact scene, preserve the encoded battle journal/gold/energy, and
  reject restored/resumed/cleared eligibility. Stage0 retains tutorial behavior.
- Construction region focus: real transaction/roundtrip checks across19 castles,
  full curtain reveal from castle1 to2 (marsh to canyon), late committed17 to18
  resume, exact acknowledgement with no repeat grant, and normal room completion.
  It captures25 frames under output/region-opening-20261221/unlock/850.
- Native Debug build and Clang LP64 syntax check of the changed translation unit pass.

The old all-purpose construction review initially stopped at an unrelated chest
assertion: its old curHero equality check conflicts with BoxEquipmentHero choosing
among owned heroes. Default validation remains unchanged. --region-unlock selects
only transaction/presentation coverage and does not certify encounter loot.

Evidence: output/item-series/runtime/region-arrival-20261221/
850-1797787167879494900 and1408-1797787167881973700 contain per-scene screenshots,
checks.log and summary.json. Day/night scenery captures are under
output/item-series/runtime/raid-scenery/850-12 and850-00.

The same ongoing natural F2P account resumed with the rebuilt fixed-clock binary.
The pre-resume serverdb.dat hash matches the between-phase backup exactly.
Account/state backup: output/region-opening-20261221/campaign-before-rebuild.
Runner proof: output/region-opening-20261221/campaign-resume-1797787340857763100/runner.json. No account grant, reset or paid-clock edit.

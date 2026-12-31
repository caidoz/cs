# Common nominal icon canvas and boss connectors / 2026-12-30

The user clarified that equal equipment scale means equal native icon-canvas zoom, regardless of the amount of transparent padding or painted shape. The attempted opaque-bounds normalization was the wrong interpretation. Removed the new DrawReelEquipmentIcon API/implementation/call and deleted Classes/Data/ReelEquipmentArtwork.h. No replacement per-item sizing data is introduced.

Every equipment reel symbol now calls the existing DrawIcon at one fixed 1.75f zoom times viewport scale (native 32px icon -> nominal 56px). This is independent of item family/tier/alpha bounds and of individual reel width. Dedicated high-resolution item icons draw the full original 256px atlas cell at the existing 32/256 conversion; old per-item opaque crop rectangles no longer cut the first glove. Companions retain their existing separate common category zoom. Earlier grid-only glove presentation is unaffected.

This build also completes the already-requested visible boss connectors and 3px square rims from qa-progress-boss-connectors-20261230.md. Ordinary 30px pitch, >=12px exposed boss connectors, full-visible-group centering and 520x88 protected header are retained.

No source image/ID, results, RNG, card grants, mechanics, accounts, paid queues or clocks change. USER STOP preserved; normal builds/static checks only, no simulator/continuous QA launch. The superseded per-item bounds audit was deleted too at the user's request. Ordinary old build/error logs remain preserved.

Static verification passed: no new per-item runtime sizing table/API remains, all dedicated icon rendering uses the complete 256px cell at native conversion, every reel equipment symbol uses the same 1.75f viewport-scaled nominal zoom, and original source atlas SHA256 values remain unchanged. Previous connector/centering checks also passed. Evidence: output/uniform-icon-canvas-connectors-20261230/static-checks.json.

Both normal Debug and Release builds passed. Matching installers only replace cs.exe after exit and never launch a game. Previous normalization installers were stopped/superseded; no attempt is made to resume a campaign or reset an account. USER STOP remains unchanged.

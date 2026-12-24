# Bottom menus and owned-item inspection · 2026-12-24

The user requested a substantive redesign of all bottom-tab pages and their details, at least ten games studied, production artwork matching the design, and a branch/checkpoint before implementation.

Branch: `ui/bottom-menus-20261224`. Immutable pre-redesign checkpoint: `9281743b`. The checkpoint preserves the user's existing work. The normal `cs.exe` is retained; `preview-menu-redesign.cmd` launches the separately named review executable on a visibly labelled, isolated UI REVIEW profile.

## What creates desire here

The object needs room to be seen, a recognizable reason to want it, and a clear next action. New package pictures therefore depict the journey, companionship and challenge of the traveling castle. Exact rewards and prices remain separate live data. Owned companions and equipment use their actual native models/grid artwork on a quiet exhibition stage. Character scale changes are confined to this local menu exhibit and retain the shared source-pixel size ratios.

The shared menu treatment uses navy surfaces, warm display lighting, cream information panels, cyan secondary actions and yellow primary actions. The connected dock remains available across root pages. It replaces one root page with another through the existing command paths; details and other modals retain their own input. Equipment details separate the object, main stat, scrollable options, protection/salvage, costs and equip/upgrade controls.

## Research and art

The ten games are Clash Royale, Brawl Stars, Clash of Clans, Genshin Impact, Honkai: Star Rail, NIKKE, Arknights, AFK Journey, Monster Hunter Wilds and Destiny 2. Public screenshots were inspected alongside their source descriptions. These are version-specific public examples, not a claim that every reference depicts the latest client. Observations, choices and direct source links are in `content/menu-redesign-v2-20261224/reference-decisions.json`; the local review gallery pairs them with their images.

Five original pixel-art backgrounds were generated using the imagegen skill and installed as approved production assets: three distinct pass scenes, one shared collection stage and one expedition-supply scene. Prompts, selected source files and provenance are in `art-provenance.json` and `art-selection.json`. Reference-game imagery is restricted to the output comparison desk and is absent from runtime assets.

## Validation and preserved findings

Native Windows playback uses 640×1408 by default, with 640×850 neighbor checks. Prepared accounts are explicitly isolated; these are UI fixtures, not naturally earned progression. No continuous F2P account, STOP file, receipt, ownership rule, price or paid timer is changed.

The native suites cover the unified storefront, pass entry/back and preserved list position, actual equipment instances and enhancement behavior, root/detail routes, four cross-root dock transitions, all 64 companion details and 18 weapon/body equipment families. The gallery suite checks unchanged inventory and bounded detail actions. The short-phone equipment fixture exercises actual inventory scrolling.

Issues discovered and corrected through rendered playback include an oversized chest icon from a legacy helper, white text on cream through the existing font adapter, requested button widths being reduced by automatic sizing, a root-menu render return omitting the dock, insufficient short-phone stock-list space, a prepared-account duplicate-crew fixture, retired shop-tab calls in the old navigation harness, capture callbacks saving the following screen, duplicate pass titles, and unscissored reward labels entering the pass footer. Old outputs and failed runs are retained rather than relabelled as passing.

The final header-caption correction is rechecked under `verified` (shop and menu navigation); unchanged detail renderers retain the complete `release` coverage. Final evidence is under `output/menu-redesign-20261224/release`, with short-phone evidence under `release-small`. `recorded-tour-final/native-playback.mp4` contains silent actual native navigation. `index.html` combines actual implementation captures, before/after views, all detail captures and the ten-game reference desk. Results JSON and native phase logs record checks next to each capture set.

## Source and build freeze

`allowed-runtime-files.json` enumerates the exact runtime/QA source scope. `freeze_menu_review.py` checks it using the immutable checkpoint-derived baseline, records every source and approved runtime input before the build, then verifies that no input changed before freezing the executable hash in `tested-build-final.json`. Earlier input snapshots and failed serialization attempts are retained. The original pre-checkpoint scope snapshot is also retained; its known tutorial-source difference was already present in the user-requested checkpoint and is not part of this redesign.

The resource catalog validator and existing native HIT/outdoor-companion build guards remain enabled. The shop catalog check verifies prices, currency units and purchase guards. MSBuild emits existing legacy warnings; validation here concerns the native Windows review build and does not claim physical mobile-device certification.

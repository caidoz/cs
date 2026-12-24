# Larger expedition preparation action

User requested enlarging the blue expedition confirmation. Runtime scope is Func_MergeRoulette.cpp: entryChoiceBox part 2 now reserves a centered 304x72 face at 640px width; the expedition action uses the existing authored-size raised renderer so painting and private pointer bounds agree. Expedition-only popup height grows from 614 to 638px, preserving the hero-card/title gap and leaving room below the action for the existing error caption (606px offset). Non-expedition entry geometry stays unchanged. Costs, reward calculations, hero art/scale, account data and clocks are untouched.

QA-only RailStoryReview.inc adds CS_QA_LARGE_EXPEDITION_ACTION on a separate prepared local account with expedition unlocked and siege still locked. Real Core input opens the dialog, verifies 304x72 bounds/hero/footer clearance, cancels without spending, confirms near the newly expanded left edge, verifies one 10-energy debit with the existing reward, rejects duplicate charge, and checks insufficient energy preserves the wallet and dialog. Native ready/error captures cover 640x850 and 640x1408.

Evidence: output/expedition-large-action-20261222/captures.json and native folders, expedition-large-ready.png and expedition-large-insufficient.png. The user's screenshot provides the prior small action reference. Native HIT/outdoor scale guards pass. Continuous campaign remains stopped.

scope-before.json is the immutable prior validated crew-slot tutorial build. Exact allowances: Func_MergeRoulette.cpp, QA-only RailStoryReview.inc, this report and launcher. validated-source.json and validated-build.json freeze source, executable and full resource hashes.

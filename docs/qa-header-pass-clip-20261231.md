# Header meters and partially visible pass rewards

The retired shield slot now belongs to the four resource meters. At native 640px width their cells are 119, 189, 114 and 126px, ending at x564 before Settings at x572. All four meter faces are 40px high, matching their 40px artwork. Amounts use 22px lettering with the existing bounded large-number fitting; the account level uses 18px. Paint, input and reward-flight destinations share ResourceHeaderLayout. The obsolete shield paint and touch target are removed.

Pass rewards previously skipped the entire icon/number tile unless it fitted completely inside the scroll viewport. Partial tiles now render their complete native card to a bounded cached texture and crop the composite at the actual viewport intersection. This retains partial icons and number glyphs without leaking captions above or below the reward list. Fully visible cards retain their ordinary renderer.

Scope: ResourceHeaderLayout.h, PortraitGameUi.inc, AccountUpgradePresentation.inc, ProgressionPassView.inc, CurrencyArtwork.inc and its public declaration. CastleMenuReview.inc contains the opt-in isolated presentation review. No source artwork, fonts, reward amounts, claims, prices, account data, saves or clocks change. Continuous F2P STOP files remain intact.

Native build, captures and verification results are recorded under output/header-pass-clip-20261231. Initial review-dispatch failure evidence is preserved separately; it is not counted as successful validation.

Validation completed: Debug at 640x1408 and 640x850, Release at 640x850, five actual shop/pass captures per case. Inspected the upper edge through tier 16 artwork and the lower edge through tier 20, including partially clipped number glyphs on the short viewport. All three reviews completed successfully. The retained 48px scroll comparison has mean channel differences below 2.6/255 between the partially composited and fully visible reference tiles; icons and amounts remain present in all four lanes. Approved resource staging also passed its protected-art checks. Build hashes and installation status are stored alongside the captures.

# Reward card scale correction / 2026-12-28

User requested 20-30% enlargement rather than the previous 38.1%. Set RewardReveal::CardZoom to original .42 ? 1.25 = .525. At logical640, original100.8?139.44 becomes126?174.3, exactly25% wider/taller. Previous139.2?192.56 is reduced by9.48%. Original layout held5 columns; revised natural fit holds4, using unchanged12px gaps and40px total side allowance. Removed artificial four-column cap: fit follows actual card width.

Preserve manual per-card taps, final confirmation, HUD/dock-relative header/footer anchors, centered single row/left-aligned subsequent rows, scrolling, equipped stars, reward data, grants, accounts, art and clocks.

Native validation: existing Core reveal reviewer checks exact126?174.3 dimensions and4 columns, with1/4/5/12/30-card cases at640?1408 and640?1069. Captures/checks and previous38% comparison: output/reward-scale25-20261228/index.html. All use unique disposable QA accounts.

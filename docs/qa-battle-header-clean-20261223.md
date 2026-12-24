# Remove recurring combat header strategy text

The boss-pattern branch in drawWaveHeader still rendered attribute, next
multiplier, status chance and counter damage, then returned before the usual
progress markers. A separate strategy-boss branch rendered other strategy text.
Both branches predated this task; leaving them present made checking an ordinary
encounter insufficient to verify removal.

Authorized runtime scope: Classes/Func_MergeRoulette.cpp only. Deleted both
presentation branches, retaining wave, gold and progress markers. No combat
rules, attacks, accounts, save data or turn image changes.

Windows Debug build passed. Both 640x850 and 640x1408 passed 26 native turn
captures each with encoded combat and semantic ownership unchanged. Native
ENEMY hold visually inspected; 70% heraldry retained. Static header check finds
no attribute, multiplier, status, damage or strategy rendering path.

Evidence: output/battle-header-clean-20261223. Initial scope check passed.
Post-test scope check detected a concurrent Classes/AdventureCampaign.h change;
this task did not edit it or widen any baseline. Existing release restrictions
remain. Isolated executable: proj.win32/Debug.win32/cs-header-clean-20261223.exe.

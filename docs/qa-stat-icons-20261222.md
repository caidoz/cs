# Equipment stat symbols

Request: show basic attack/combat power and similar summaries with icons.

Allowed runtime changes: Classes/EquipmentMenuV2.inc and Classes/MenuRenewalEquipment.inc. Existing native sword, shield, heart and crossed swords identify attack, defense, health and combat power. Equipment summary totals, the equipped-item tutorial reaction, and the stats overview share these symbols. Critical chance/bonus damage and detailed explanations retain their captions to avoid ambiguous symbols. Existing calculations, interpolation, positions, commands and text values are preserved. No asset, actor, gear-scale, account, save or paid-clock changes.

Classes/CastleMenuReview.inc adds an opt-in CS_STAT_ICON_REVIEW overview capture to the existing isolated equipment stats fixture. It clears only that fixture's earned-star notification before the final menu captures. output/stat-icons-20261222/review.py compares the previous tested executable against cs-stat-icons-reviewed-20261222.exe at 640x850 and 640x1408. It exercises exact-instance equip, duplicate status, scrolling, and native menu/detail captures. Screenshots and native traces are under before-stats-HEIGHT and after-stats-HEIGHT. The older CS_PIXEL_EQUIP_REVIEW fixture failed its initial navigation on the unchanged baseline; this evidence is retained in review.log. The maintained equipment stats fixture is used instead, without modifying its existing checks.

The separate crew/equipment tutorial walkthrough also verifies the icon reaction and unchanged confirmation command, using cs-stat-icons-20261222.exe (same runtime changes; final executable adds only the optional QA capture). Its evidence is recorded in guide.log and the referenced crew-equipment-guide captures. Native HIT and outdoor-companion guards pass. Continuous testing remains stopped.

scope-before.json is the immutable prior validated-source manifest. Per-file scope additionally allows the QA capture, launcher, and this report. validated-source.json and validated-build.json freeze the delivered executable, source and full resource hashes.

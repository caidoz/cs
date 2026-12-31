# Equipped gear stars / 2026-12-28

EquipmentMenuV2.inc now draws the existing native star indicator at the upper center of each valid equipped slot, using GetItemStar(type,detail,grade). Empty slots stay blank. The existing high-tier star/count treatment and enhancement +N badge are retained. Star scale follows the existing 72px/48px slot sizes; art, touch bounds, ownership and stats are unchanged.

Build: cs-equipped-stars-20261228.exe; installed as cs.exe after backing up the previous executable. Existing isolated equipment-stats native review passed at 640?1408 and 640?1069: six captures each, detail/duplicate/equip/scroll input checks passed. Visually inspected equipment-main.png at both sizes. Source backup, logs, results, executable backup and gallery: output/equipped-stars-20261228.

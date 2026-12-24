# Remove warehouse page padding

Runtime scope: `Classes/BattleSupplySceneUi.inc`. Native checks:
`Classes/BattleSupplyReview.inc`.

The old catalogue packed each rarity into viewport-sized pages, reserving the
whole final page even when only a few columns contained cards. Fixed page edges
also left unusable columns beside larger footprints. Each rarity now packs into
one continuous horizontal strip and contributes only its actual occupied width
plus the existing 16-pixel rarity separator. Artwork, zoom, masks, roster order,
grayscale/load states, ownership, supply, paid admission and saves are unchanged.

Native QA checks each rarity's tight right bound and absence of entirely empty
columns, and confirms that the total scroll width is shorter than padded pages.
Existing scrolling, drag, protected return feedback, load/unload color, supply,
admission and saved-formation tests remain active.

Build/scope hashes: `output/warehouse-packed-20261222/`.
Native captures and checks:
`output/battle-supply-20261220/native-850-1797900551137242000/`.
Prior captures:
`output/battle-supply-20261220/native-850-1797900320250557800/`.
Executable: `cs-warehouse-packed-20261222.exe`.
Continuous F2P remains stopped.

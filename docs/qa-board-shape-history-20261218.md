# Board artwork and irregular occupancy history, 2026-12-18

User request: investigate why equipment no longer has irregular shapes/usable empty cells, including2x2/3x3 boomerangs. This audit changes no artwork scale, geometry, saves, balance or production deployment.

Confirmed original behavior:
-70a3003c,2026-10-05: boots changed from a full2x2 to3 occupied cells (mask0x23), deliberately leaving the upper-left cell available for other equipment. The commit explicitly describes placing another small item there.
-29b9509f,2026-10-06: weapon silhouettes became authored occupancy shapes, including3x3 cross/ring-like boomerangs and nonrectangular guns. The initial hand-authored high-tier ring was subsequently corrected; do not restore this obsolete intermediate shape blindly.
-33099d52,2026-10-06: highest boomerangs revised against actual artwork, removing upper corners rather than assuming an empty centre.
-8c6abee4,2026-10-07: boomerang inventory artwork and per-identity occupancy generated together. InventoryBoomerangShapes.h has2x2/2x3/3x3 entries. Examples: w2_1={2,2,0x32},3 cells; w2_32={3,3,0x272},5-cell cross. SwordSpriteInfo/SwordCells and InventoryGunShapes provided their own shapes.

Primary removal:
-85c4c8d3,2026-10-25: GridWeaponShape deleted the per-weapon SwordSpriteInfo/swordTileCells, kInventoryBoomerangShapes and kInventoryGunShapes branches. Replaced them with w=1; h=detail<10?2:detail<25?3:4; cells=0, for all weapon types.
- The same diff removed armor/helm/glove/pants/boots shape cases (including boots0x23), leaving equipment mostly1x1. The commit message discusses enemy armor and does not explain removing these packing rules; this audit has not established user authorization for that removal.

Subsequent rectangular-only model:
-e771084d,2026-11-12: MergeBoardGearShape imported only GridPart.w/h into the roulette battle model. GridPart.cells was not transmitted. By this time boomerangs had1x2/2x2 dimensions but no holes.
-5b5910b6,2026-11-16: GridItemCatalog::WeaponColumns/WeaponRows became the common dimensions helper. It still has no occupancy field and GridWeaponShape explicitly sets cells=0.
- Current MergeRouletteModel::fits() checks every cell of a bounding rectangle and rectangle-vs-rectangle overlap; at() likewise considers the whole rectangle. Restoring only a shape table's width/height cannot restore placing items inside its holes. Rotation, placement, merge search, drag/hit behavior, packing, persistence and existing-save compatibility must share an actual occupancy mask.

What still exists:
Classes/Data/InventoryBoomerangShapes.h, InventoryGunShapes.h, SwordCells.inc and SwordSprites.h retain original shape data. GridPart.cells and GridPartCell still exist in the older inventory subsystem. The data was disconnected rather than entirely lost.

Separate current display regression:
The live board uses GRID_ITEM_FIRST_IMG+id, loading res/grid_items-gridN.png. Held swords use the same grid texture via DrawSwordAtHand; weapon legacy aliases also route to those textures. The tiny image in the recent screenshot is not proof of an icon texture being selected: the recent NativeArtworkScale::gear calibration applies0.116071429 to all raw PNG pixels, even though source canvases/densities differ. That introduced a separate reduction in visible board art. No recalibration was performed during this history audit, in accordance with the user's approval rule.

Recovery must pair the correct grid artwork/native held-weapon design with its authored nonrectangular occupancy, retain aspect ratio, and preserve owned saves/footprints through an explicit compatible migration. Historical intermediate masks must not simply clip newly repainted artwork. Scaling and occupancy are separate contracts; the latest shared-scale request did not authorize deleting packing holes.

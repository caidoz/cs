# Castle upgrade readability and artwork audit

Upgrade components reuse the existing `DrawRenewalPanel` rounded, clipped, cached information surface from `MenuRenewalSkin.inc`. Its existing implementation is exported for the castle menu; no image assets or separate panel renderer were added. Buttons continue through `DrawUiActionButton`.

The action name “강화” sits above each green cost button. The canonical outlined gold icon and formatted amount sit inside it, so price and action stay together. Insufficient funds disables the action through the common renderer; maximum level shows “강화 완료”. Room rows reserve additional vertical space for the action label.

Artwork audit:

- The active exterior turret set has 19 `portrait-turret-*.png` images, one per castle. `MergeRouletteCastleTurretPreview` takes no upgrade-level argument, so both comparison previews currently share the same turret artwork.
- The active interior set has 211 extracted components: 192 rooms and 19 structural layers. `InteriorPartImage` selects a component by index, without a level index.
- Stats support Lv.0 through Lv.5. The old six-grade four-room atlases and other legacy upgrade sheets are separate from these active extracted-room/exterior-turret sets; their existence does not provide six matching appearances for every current upgrade target. No new grade artwork is claimed or generated in this change.
- The existing interior validation confirms exact source reconstruction for all 19 castles and RGBA matches for all 211 runtime/master components.

Native growth reviews at 640×850 and 640×1408 include current turret and room screenshots, preserve scroll-versus-tap behavior, and exercise expansion transaction guards. Existing room validation covers actual room transactions and live effect bindings.

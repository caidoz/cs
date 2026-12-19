# Selected and discarded image generation — sword-only, 2026-12-19

Used built-in image_gen with transparent output; no CLI/API fallback.

## Selected source-atlas.png

Redesign35 identities as one7-column×5-row atlas, exact original row-major identity order. Reference1 was `content/equipment/pixel_art/robin_sword_atlas.png` (motif/order); reference2 was native captain `asset_library/reference/Resources/res/c0.png` (dark-plum outline, muted three-tone clustered pixel shading). Keep starters compact, middle weapons progressively more substantial, late2×3 weapons larger and more ornate, final2×4 weapons huge and majestic. Keep substantial short grips, preserve the blue and red blade-on-staff identities, no thin rods, no text/grid/background/scene. Use one native pixel scale, clear gutters, upright complete sprites. Existing tree is restored separately and no generated tree is published.

Target identity sequence: wooden club; silver red-gem sword; bronze curved blade; purple feather; blue straight blade; silver broad blade/green grip; blue crystal; pale blue; pink feather; dark-purple red gem; orange fire; starry blue slab; purple fire; orange floral; yellow chicken; black/red runic slab; rainbow spiral; blue staff blade; volcanic scimitar; stone; tree; golden rune; gold triangle/blue inlay; black/red hook; silver/lion guard; red staff blade; blue crescent; gold serrated; turquoise/gold; purple split; green serpent; magenta crystal; holy blue/rings/wings; black/green futuristic; starry void.

## Retained source choices

The original narrow-blade generated master is selected. The later attempt to broaden middle blades by60percent is stored as`source-atlas-too-broad-archived.png` and is NOT used: the user rejected thick blades. Original native aspect ratios are preserved during authoring. The two staff sources and exact old tree source are copied into this versioned package. The package manifest binds every final item to its old identity ID.

## Polearm source

Two original blade-on-staff weapons, blue and red, kept long but substantial. Conceptual body roughly26wide×112high in a1×4 footprint, blade/head about42, shaft40, lower grip24 and pommel6. Native dark-plum outlines and grouped shading. A corrective edit kept the same length and identity while thickening the exposed shaft to about80percent of grip width and widening the head/collar modestly; no ordinary full-length sword replacement. The final packed length is116 source pixels, with uniform scale and preserved proportions.

## Immutable tree

`preserved-tree-grid.png` and`preserved-tree.json` hold the previous384×384 runtime master and its original catalog pointer/pivot. Neither a regenerated crown nor a procedural T cutout is used.

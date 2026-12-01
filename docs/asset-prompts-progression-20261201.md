# Progression artwork

Generated with the built-in `image_gen` tool, transparent backgrounds. Selected outputs were copied into `asset_library/work/monetization-20261201/`, promoted with `runtime_assets.py`, losslessly optimized, and staged. Runtime copies are generated files.

| Final master | Native use |
|---|---|
| [hero-growth-robin.png](../asset_library/production/hero-growth-robin.png) | Archived; replaced by native animated Robin |
| [hero-growth-diana.png](../asset_library/production/hero-growth-diana.png) | Archived; replaced by native animated Diana |
| [hero-growth-maxx.png](../asset_library/production/hero-growth-maxx.png) | Archived; replaced by native animated Maxx |
| [turret-energy-atlas.png](../asset_library/production/turret-energy-atlas.png) | Energy cannon charge, beam, rings, cube motes and impact |

The three hero portraits are archived production masters. They are no longer runtime assets: package list and detail now compose enlarged native multipart heroes, real walk/basic-attack poses, and falling currency artwork. Only the energy atlas below remains in runtime use.

## Hero prompt set

Shared production specification: a full-body transparent square hero illustration, approximately three heads tall, chunky Super Famicom era RPG proportions. Crisp stepped painted pixel-material shading, warm brown leather, painted metal highlights, clear silhouettes, no realism, anime, 3D rendering, aura, background, UI, text or currency. Match the existing Castle Survivor native head atlas and lobby character/castle screenshot rather than introducing a different character design. Keep the whole weapon and feet visible with transparent margins.

- Robin: use `robin-head-reference.png` (`c0.png`) and the existing lobby screenshot. Blue-haired male warrior, silver/gunmetal open helmet, deep-blue hair/plume, red scarf, brown leather armor, brass fittings, wooden club over the shoulder.
- Diana: use `diana-head-reference.png` (`c1.png`) and the same lobby screenshot. Female gunner with bright green tied-up hair, brown leather gunner outfit, dark leggings, boots, long fantasy rifle held diagonally. Preserve the green hair and native face identity.
- Maxx: use `maxx-head-reference.png` (`c2.png`) and the same lobby screenshot. Male hunter with spiky golden-orange hair, red scarf, brown/muted-green outfit, boots, gold-and-steel boomerang. Preserve the native face identity.

Package currency composition is drawn by the game using the same hero master and existing gem, gold and lightning artwork; the hero is not regenerated for each product view.

## Energy atlas prompt

Create a production sprite texture atlas for a painted PIXEL ART fantasy cannon laser, transparent background, square 1024x1024. Four equal nonoverlapping 512x512 quadrants, each object entirely within its quadrant with generous transparent margin. TOP LEFT: long horizontal magenta laser beam centered vertically, white hot solid center from left to right, stepped saturated pink violet fringes with tiny pixel sparks, mostly horizontal. TOP RIGHT: circular muzzle energy portal ring facing viewer, intense magenta outer ring white pink inner ring, transparent central hole, crisp stepped pixel edges. BOTTOM LEFT: a radial explosive impact burst white hot center, irregular pink violet sharp pixel rays, transparent between shards. BOTTOM RIGHT: three small glowing magenta wireframe cubes clustered at center, white corners, transparent. No labels, no typography, no background, no character, no UI, no realistic smoke, no smooth lens bloom. Match chunky vibrant SNES painted pixel sprite material. No object crosses quadrant boundaries.

The generated atlas is 1280×1280. The renderer derives quadrant size from the texture dimensions and crops the horizontal beam strip inside its quadrant. Independent axis scaling is limited to these transient effects.

# Weapon material depth and detail

The user's latest correction is more paint/detail and material volume, benchmarked against the most detailed current swords. The previous flat coarse color treatment was too weak for the guns. New shading describes connected rounded/planar masses instead of adding many separate small ornaments.

Scope:25 guns11–35 and23 flat swords (02,05,06,08,09,10,12,14,16,17,18,19,22,23,24,25,26,29,31,32,33,34,35). Initial guns01–10 keep the previously authorized original-art exception. Reference swords20/28/30 and the other nonselected equipment remain unchanged.

The source painter is built-in imagegen. Exact prompts, reference images and copied source outputs are in `content/weapons/material-volume-v2-20261220/generation.json`. Python registers source paint into the unchanged native silhouettes; it does not create replacement shading. Actual exports use nearest sampling at native density.

Validation:

- All48 texture dimensions and alpha channels match the prior approved images exactly. This retains bounding boxes, all painted-area/growth measurements, holes, pivots, opaque grip contacts, source geometry and common scale.
-51 selected runtime resources decode exactly to their intended RGBA masters after lossless encoding.
-48 selected icon cells retain exact alpha; all other pixels in their three atlases remain identical.
- Every unselected runtime catalog entry is unchanged, including initial10 guns,12 other swords,35 boomerangs,120 body equipment and all character artwork.
- Sword/gun geometry, grip, common scale, centering-bounds and model/save headers match their archived hashes; no battle model, stats, timer or save code is modified.
- Existing sword, gun and body validators pass with this independently verified material layer explicitly accounted for, retaining their underlying source/geometry checks.
- Dedicated and standard Win32 Debug targets build successfully. Native standard-build captures cover all35 swords across seven shared board/inventory/held pages, six gun hand/movement/fire pages and ten icon pages, on isolated local QA accounts.

Evidence: `output/weapon-volume-v2-20261220/verification.json`, `install.json`, `encoding-proof.json`, `native.json`, build logs and before/after sheet. Full ID-ordered current catalogs include grid masks, occupied-cell counts and native stars, using identical common scale. The game executable is `proj.win32/Debug.win32/cs.exe`.

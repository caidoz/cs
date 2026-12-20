# Remaining equipment material tone

User requested all remaining equipment match approved weapon material rendering. Repainted120 existing body designs,40 per hero: headwear, upper armor, handwear/rings, lower clothing and footwear.

Five built-in imagegen edits used current body designs and approved weapon reference. Paint strengthens connected material masses, beveled edges, rounded highlights, contact shadows, leather thickness and cloth folds. Source artwork, exact prompts and provenance: `content/equipment/body-volume-v2-20261220`.

Publication changes RGB only inside exact original alpha. Original canvases, silhouettes, size, crop/pivots,1x2 footprints, four rotations and common scale remain. Only124 selected resources change:120 grid images and four icon atlases. All105 weapon textures and every atlas pixel outside120 body icon cells remain unchanged. Renderer, scale, bounds, attachment, footprint and model files are checked against pre-task hashes. No ownership, live account, save, transaction or clock changes.

`tools/items/verify_body_volume.py` verifies decoded resource equality, original alpha/dimensions, meaningful paint coverage, shared-scale bounds, unselected catalog equality, neighboring atlas pixels and protected source hashes. Earlier catalog validators accept new colors only after independent verification.

Build/native evidence: `output/body-volume-v2-20261220/build.log`, `verification.json`, `native.json`. Native review uses current standard executable,225 grid items across8 pages and full icons across10 pages. Isolated local QA accounts only. Human comparisons use equal physical scale; preview geometry never changes runtime geometry.

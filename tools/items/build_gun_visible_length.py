"""Install the user-authorized ice-gun length correction and its next-ID guard."""
from pathlib import Path
import argparse
import json
import re
import shutil
import sys
import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / 'content/weapons/gun-visible-length-v1-20261221'
DEST = ROOT / 'asset_library/production/gun-visible-length-v1-20261221'
OUT = ROOT / 'output/gun-visible-length-20261221'
HEIGHTS = {11:128, 12:139, 13:142, 14:143, 15:144}  # Fixed authored pixels; no runtime fitting.


def area(im):
    return int(np.count_nonzero(np.asarray(im.getchannel('A')) > 32))


def bounds(im):
    return im.getchannel('A').point(lambda a: 255 if a > 32 else 0).getbbox()


def main(apply=False):
    for path in (WORK / 'before', WORK / 'runtime', OUT, DEST):
        path.mkdir(parents=True, exist_ok=True)
    sys.path.insert(0, str(ROOT / 'tools/assets'))
    import runtime_assets
    from optimize_images import encode
    current = runtime_assets.load()
    baseline = WORK / 'before/runtime-assets.json'
    if not baseline.exists():
        baseline.write_text(json.dumps(current, indent=2), encoding='utf-8')
    for name, source in [('i8.png', ROOT / 'Resources/res/i8.png'),
                         ('DianaGunData.h', ROOT / 'Classes/Data/DianaGunData.h'),
                         ('WeaponCardBounds.h', ROOT / 'Classes/Data/WeaponCardBounds.h')]:
        target = WORK / 'before' / name
        if not target.exists():
            shutil.copy2(source, target)
    old_atlas = Image.open(WORK / 'before/i8.png').convert('RGBA')
    atlas = old_atlas.copy()
    header = (WORK / 'before/DianaGunData.h').read_text(encoding='utf-8-sig')
    grips = [tuple(map(int, v)) for v in re.findall(r'\{(\d+),(\d+),(\d+),(\d+)\}', header)]
    assert len(grips) == 35
    records, targets, rectangles = [], [], []
    for number, height in HEIGHTS.items():
        gid = number + 34
        prior = WORK / 'before' / f'grid{gid}.png'
        if not prior.exists():
            shutil.copy2(ROOT / f'Resources/res/grid_items-grid{gid}.png', prior)
        before = Image.open(prior).convert('RGBA')
        generated = Image.open(WORK / f'source-{number}.png').convert('RGBA')
        generated = generated.crop(bounds(generated))
        width = round(generated.width * height / generated.height)
        assert width <= 56
        art = generated.resize((width, height), Image.Resampling.NEAREST)
        art.save(WORK / f'art-{number}.png')
        canvas = Image.new('RGBA', (64, 192))
        left, top = (64-width)//2, (192-height)//2
        canvas.alpha_composite(art, (left, top))
        result = canvas.resize(before.size, Image.Resampling.NEAREST)
        assert before.size == (148, 444) == result.size
        path = WORK / 'runtime' / f'grid{gid}.png'
        result.save(path)
        b = bounds(result)
        visible = (b[3]-b[1]) * .433333333
        assert visible >= 128 and (b[2]-b[0])*.433333333 <= 56
        # Existing legacy alias dimensions and native hand contacts stay fixed.
        lw, lh, _, _ = grips[number-1]
        tx, ty = (left+width*.82)*148/64, (top+height*.88)*148/64
        alpha = np.asarray(result.getchannel('A'))
        points = []
        for gy in range(lh):
            for gx in range(lw):
                px, py = round(gx/lw*148), round(gy/lh*444)
                if px < 148 and py < 444 and alpha[py, px] > 160:
                    points.append(((px-tx)**2+(py-ty)**2, gx, gy, px, py))
        _, gx, gy, px, py = min(points)
        # Duplicate rows are common; write these by row index below.
        grips[number-1] = (lw, lh, gx, gy)
        icon = 512+number-1
        ix, iy = (1+icon%8*33)*8, (1+(icon%64)//8*33)*8
        prior_icon = old_atlas.crop((ix, iy, ix+256, iy+256))
        bx, by, br, bb = bounds(prior_icon)
        z = min((br-bx)/width, (bb-by)/height)
        icon_art = art.resize((round(width*z), round(height*z)), Image.Resampling.NEAREST)
        icon_canvas = Image.new('RGBA', (256, 256))
        icon_canvas.alpha_composite(icon_art, (bx+(br-bx-icon_art.width)//2, by+(bb-by-icon_art.height)//2))
        atlas.paste(icon_canvas, (ix, iy))
        rectangles.append((ix, iy, ix+256, iy+256))
        targets.append((f'res/grid_items-grid{gid}.png', path))
        records.append(dict(id=number, grid_id=gid, before_bounds=bounds(before), after_bounds=b,
                            before_height=(bounds(before)[3]-bounds(before)[1])*.433333333,
                            displayed_height=visible, displayed_cells=visible/64,
                            area_before=area(before), area_after=area(result),
                            grip=[gx, gy], opaque_grip_pixel=[px, py], icon_rect=[ix, iy, 256, 256]))
    entries = iter(grips)
    original_header = (WORK / 'before/DianaGunData.h').read_text(encoding='utf-8-sig')
    header = re.sub(r'\{\d+,\d+,\d+,\d+\}', lambda _: '{'+','.join(map(str,next(entries)))+'}', original_header)
    (WORK / 'DianaGunData.h').write_text(header, encoding='utf-8')
    atlas.save(WORK / 'runtime/i8.png')
    targets.append(('res/i8.png', WORK / 'runtime/i8.png'))
    unchanged = np.ones((atlas.height, atlas.width), dtype=bool)
    for x, y, right, bottom in rectangles:
        unchanged[y:bottom, x:right] = False
    assert np.array_equal(np.asarray(atlas)[unchanged], np.asarray(old_atlas)[unchanged])
    sources = {}
    for gid in range(225):
        path = WORK / 'runtime' / f'grid{gid}.png' if gid in {n+34 for n in HEIGHTS} else ROOT / f'Resources/res/grid_items-grid{gid}.png'
        sources[gid] = Image.open(path).convert('RGBA')
    assert all(area(sources[n]) < area(sources[n+1]) for n in range(35,69))
    assert all(area(sources[n]) < area(sources[n-35]) for n in range(45,50))
    assert all(bounds(sources[n])[3]-bounds(sources[n])[1] < bounds(sources[n+1])[3]-bounds(sources[n+1])[1] for n in range(45,49))
    manifest = dict(records=records, scope='Three-star guns11..15: gradual visible height above two cells, native35-ID area order, exact existing masks/shared zoom/legacy aliases', atlas_other_pixels_unchanged=True)
    (WORK / 'manifest.json').write_text(json.dumps(manifest, indent=2), encoding='utf-8')
    if apply:
        selected = {a['target']:a for a in current['assets']}
        proofs = []
        for target, source in targets:
            master = DEST / source.name
            shutil.copy2(source, master)
            entry, proof = encode(dict(target=target, source=master.relative_to(ROOT).as_posix()))
            selected[target] = entry
            proofs.append(proof)
        current['assets'] = list(selected.values())
        runtime_assets.save(current)
        shutil.copy2(WORK / 'DianaGunData.h', ROOT / 'Classes/Data/DianaGunData.h')
        runtime_assets.stage(ROOT / 'Resources')
        sys.path.insert(0, str(ROOT / 'tools/items'))
        from build_weapon_card_bounds import main as rebuild_bounds
        rebuild_bounds()
        (OUT / 'install.json').write_text(json.dumps(dict(applied=True, targets=[t for t,_ in targets], proofs=proofs), indent=2), encoding='utf-8')
    print(json.dumps(manifest, indent=2))


if __name__ == '__main__':
    p = argparse.ArgumentParser()
    p.add_argument('--apply', action='store_true')
    main(p.parse_args().apply)

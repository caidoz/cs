"""Promote replacement room art without changing the frozen castle structure.

Only the five upgrade-frame hashes may change in the boundary contract.
Original masters, base crops, contours, dimensions and runtime image IDs stay fixed.
"""
from pathlib import Path
import argparse
import hashlib
import io
import json
import shutil
import sys

import numpy as np
from PIL import Image, ImageChops, ImageDraw

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / 'asset_library/work/castle-room-levels-20261224'
OUT = ROOT / 'output/castle-room-facilities-20261227'
CONTRACT = ROOT / 'content/castles/room-upgrade-interiors-20261224/contract.json'


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def review(only=None):
    """Show the exact masked composites, including a small-distance comparison."""
    OUT.mkdir(parents=True, exist_ok=True)
    contract = json.loads(CONTRACT.read_text(encoding='utf8'))
    records = []
    for castle in contract['castles']:
        c = castle['castle']
        if only and c != only:
            continue
        source = ROOT / castle['original_source']
        assert sha(source) == castle['original_sha256'], (c, 'original changed')
        base = Image.open(source).convert('RGBA')
        atlas = Image.open(WORK / f'castle-room-levels-{c:02}.png').convert('RGBA')
        assert list(atlas.size) == castle['atlas_size']
        sheet = Image.new('RGB', (1200, len(castle['rooms']) * 150 + 24), '#101b23')
        draw = ImageDraw.Draw(sheet)
        draw.text((8, 6), f'CASTLE {c:02} / exact interior composites / base + five NEW facilities', fill='white')
        full = [base.copy() for _ in range(6)]
        for room in castle['rooms']:
            r = room['room']
            x, y, w, h = room['box']
            original = base.crop((x, y, x + w, y + h))
            mask = Image.new('L', base.size)
            pen = ImageDraw.Draw(mask)
            pen.polygon([tuple(p) for p in room['native_contour']], fill=255)
            for hole in room.get('native_holes', []):
                pen.polygon([tuple(p) for p in hole], fill=0)
            local = mask.crop((x, y, x + w, y + h))
            inverse = ImageChops.invert(local)
            frames = [original]
            for lv in range(1, 6):
                sx = (lv - 1) * castle['stride']
                tile = atlas.crop((sx, room['y'], sx + w, room['y'] + h))
                assert not ImageChops.multiply(tile.getchannel('A'), inverse).getbbox(), (c, r, lv, 'outside contour')
                image = original.copy()
                image.alpha_composite(tile)
                frames.append(image)
                full[lv].alpha_composite(tile, (x, y))
            small = [np.asarray(im.convert('RGB').resize((96, 64), Image.Resampling.LANCZOS)).astype(np.int16) for im in frames]
            for lv in range(1, 6):
                delta = np.abs(small[lv] - small[lv - 1])
                records.append({'castle': c, 'room': r, 'upgrade': lv,
                                'thumbnail_mean_difference': round(float(delta.mean()), 3),
                                'thumbnail_changed_fraction': round(float((delta.max(axis=2) > 24).mean()), 3)})
            for lv, image in enumerate(frames):
                image.thumbnail((188, 117), Image.Resampling.LANCZOS)
                sheet.paste(image, (lv * 200 + (200 - image.width) // 2, r * 150 + 28), image)
                draw.text((lv * 200 + 6, r * 150 + 148), f'room {r:02} / Lv {lv+1}', fill='white')
        sheet.save(OUT / f'facilities-c{c:02}.jpg', quality=92)
        thumbnails = []
        for lv, image in enumerate(full):
            image.thumbnail((190, 650), Image.Resampling.LANCZOS)
            thumbnails.append(image)
        distant = Image.new('RGB', (1200, max(im.height for im in thumbnails)+48), '#101b23')
        for lv, image in enumerate(thumbnails):
            distant.paste(image, (lv * 200 + (200-image.width)//2, 30), image)
        distant.save(OUT / f'distance-c{c:02}.jpg', quality=94)
    (OUT / 'thumbnail-differences.json').write_text(json.dumps(records, indent=2))
    print(f'Reviewed {len(records)} masked adjacent-level comparisons; minimum thumbnail difference {min(r["thumbnail_mean_difference"] for r in records)}')


def install(only=None):
    contract = json.loads(CONTRACT.read_text(encoding='utf8'))
    records = json.loads((WORK / 'registered-rooms.json').read_text(encoding='utf8'))
    by_room = {(r['castle'], r['room']): r for r in records}
    catalog_path = ROOT / 'content/runtime-assets.json'
    catalog = json.loads(catalog_path.read_text(encoding='utf8'))
    old_paths = json.loads((OUT / 'superseded-encodings.json').read_text()) if (OUT / 'superseded-encodings.json').exists() else []
    replaced_hashes = set(json.loads((OUT / 'replaced-atlas-sha256.json').read_text())) if (OUT / 'replaced-atlas-sha256.json').exists() else set()
    for castle in contract['castles']:
        c = castle['castle']
        if only and c != only:
            continue
        assert sha(ROOT / castle['original_source']) == castle['original_sha256']
        for room in castle['rooms']:
            record = by_room[c, room['room']]
            assert record['rgba_sha256'][0] == room['rgba_sha256'][0]
            # The original hash, immutable contours and dimensions are never refreshed.
            room['rgba_sha256'][1:] = record['rgba_sha256'][1:]
        name = f'castle-room-levels-{c:02}.png'
        shutil.copy2(WORK / name, ROOT / 'asset_library/production' / name)
    sys.path.insert(0, str(ROOT / 'tools/assets'))
    import optimize_images
    for i, asset in enumerate(catalog['assets']):
        if not asset['target'].startswith('res/castle-room-levels-'):
            continue
        if only and asset['target'] != f'res/castle-room-levels-{only:02}.png':
            continue
        master = ROOT / asset.get('original_source', asset['source'])
        if asset.get('original_sha256') == sha(master) and (ROOT / asset['source']).exists() and asset.get('encoded_sha256') == sha(ROOT / asset['source']):
            continue
        old_paths.append(asset['source'])
        if asset.get('original_sha256'):
            replaced_hashes.add(asset['original_sha256'])
        raw = master.read_bytes()
        image = Image.open(io.BytesIO(raw)).convert('RGBA')
        buffer = io.BytesIO()
        image.save(buffer, format='WEBP', lossless=True, quality=100, method=6, exact=True)
        encoded = optimize_images.preserve_alpha_hint(buffer.getvalue(), True)
        with Image.open(io.BytesIO(encoded)) as decoded:
            assert decoded.convert('RGBA').tobytes() == image.tobytes(), asset['target']
        key = hashlib.sha256(optimize_images.VERSION.encode() + raw).hexdigest()
        encoded_path = ROOT / 'asset_library/production' / f'runtime-{key}.webp'
        encoded_path.write_bytes(encoded)
        proof = {'source_sha256': hashlib.sha256(raw).hexdigest(), 'rgba_exact': True}
        result = dict(asset, source=encoded_path.relative_to(ROOT).as_posix(),
                      original_source=master.relative_to(ROOT).as_posix(), encoding='webp-lossless',
                      original_sha256=proof['source_sha256'],
                      rgba_sha256=hashlib.sha256(image.tobytes()).hexdigest(),
                      encoded_sha256=hashlib.sha256(encoded).hexdigest())
        replaced_hashes.add(proof['source_sha256'])
        catalog['assets'][i] = result
    CONTRACT.write_text(json.dumps(contract, ensure_ascii=False, indent=2) + '\n', encoding='utf8')
    catalog_path.write_text(json.dumps(catalog, ensure_ascii=False, indent=2) + '\n', encoding='utf8')
    (OUT / 'superseded-encodings.json').write_text(json.dumps(old_paths, indent=2))
    (OUT / 'replaced-atlas-sha256.json').write_text(json.dumps(sorted(replaced_hashes), indent=2))
    print(f'Replaced {1 if only else 19} existing image IDs; preserved every original structural hash and contour.')


def cleanup():
    """Delete only superseded assets after the caller has validated the replacement."""
    blocker = OUT / 'cleanup-blocked.json'
    if blocker.exists() and json.loads(blocker.read_text())['status'] == 'blocked':
        raise RuntimeError('Automatic approval review blocked image deletion. Do not retry through an alternate deletion mechanism.')
    catalog = json.loads((ROOT / 'content/runtime-assets.json').read_text(encoding='utf8'))
    used = {a['source'] for a in catalog['assets']}
    used.update(a['original_source'] for a in catalog['assets'] if 'original_source' in a)
    removed = []
    for name in json.loads((OUT / 'superseded-encodings.json').read_text()):
        path = (ROOT / name).resolve()
        assert path.is_relative_to((ROOT / 'asset_library/production').resolve())
        if name not in used and path.exists():
            path.unlink()
            removed.append(name)
    for pattern in ('castle-*-grid.png', 'castle-*-generated.png', 'castle-room-levels-*.png'):
        for path in WORK.glob(pattern):
            assert path.resolve().is_relative_to(WORK.resolve())
            path.unlink()
            removed.append(path.relative_to(ROOT).as_posix())
    hashes = set(json.loads((OUT / 'replaced-atlas-sha256.json').read_text()))
    cache = ROOT / 'asset_library/work/runtime-encoding/cache'
    for proof in cache.glob('*.json'):
        record = json.loads(proof.read_text())
        if record.get('source_sha256') not in hashes:
            continue
        for path in (proof.with_suffix('.webp'), proof):
            assert path.resolve().is_relative_to(cache.resolve())
            if path.exists():
                path.unlink()
                removed.append(path.relative_to(ROOT).as_posix())
    manifest_path = OUT / 'generation.json'
    if manifest_path.exists():
        generated_root = (Path.home() / '.codex/generated_images').resolve()
        for entry in json.loads(manifest_path.read_text(encoding='utf8'))['records']:
            path = Path(entry['path']).resolve()
            assert path.is_relative_to(generated_root) and path.suffix == '.png'
            if path.exists():
                path.unlink()
                removed.append(str(path))
    (OUT / 'removed-image-resources.json').write_text(json.dumps(removed, indent=2))
    print(f'Deleted {len(removed)} superseded or intermediate images; production originals remain canonical.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('mode', choices=['review', 'install', 'cleanup'])
    parser.add_argument('--castle', type=int)
    args = parser.parse_args()
    if args.mode == 'cleanup':
        cleanup()
    else:
        globals()[args.mode](args.castle)

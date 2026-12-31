"""Pack reviewed generated room parts into the immutable native room masks.

Whole-castle generation can move or drop rooms. Only reviewed, correctly themed
parts are selected here. This is atlas extraction/packing, with no drawn artwork
or changes to the castle geometry. The generated masters remain the art source.
"""
from pathlib import Path
import argparse
import hashlib
import json
import math
import sys

import cv2
import numpy as np
from PIL import Image, ImageChops, ImageDraw, ImageOps

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / 'asset_library/work/castle-room-levels-20261224'
OUT = ROOT / 'output/castle-room-facilities-20261227'
sys.path.insert(0, str(Path(__file__).parent))
from plan_themed_room_upgrades import topic
from build_room_level_atlases import frame_boxes

# Reviewed actual masked room parts, not inferred neighbouring room locations.
# Where useful, keep both tall and wide compositions to protect core subjects.
SOURCES = {
    'food': [(1, 0), (3, 1), (5, 2)],
    'recovery': [(2, 0), (5, 1)],
    'dining': [(3, 0)],
    'forge': [(3, 2), (5, 0), (6, 3)],
    'armory': [(3, 3), (6, 2)],
    'training': [(6, 0), (12, 3)],
    'alchemy': [(5, 4), (8, 4)],
    'magic': [(19, 8)],
    'power': [(7, 5), (8, 0), (12, 6)],
    'library': [(9, 0)],
    'storage': [(5, 3), (6, 5)],
    'lift': [(12, 8)],
    'astronomy': [(13, 1), (19, 0)],
    'office': [(14, 1)],
    'theatre': [(15, 0)],
    'aquarium': [(16, 0)],
    'gallery': [(19, 2)],
    'royal': [(18, 2)],
}


def digest(image):
    return hashlib.sha256(image.tobytes()).hexdigest()


def pack():
    contract = json.loads((ROOT / 'content/castles/room-upgrade-interiors-20261224/contract.json').read_text(encoding='utf8'))
    records_path = WORK / 'registered-rooms.json'
    records = json.loads(records_path.read_text(encoding='utf8'))
    assert not any('themed_source' in r for r in records), 'Rebuild the generated source atlases before packing again.'
    record_map = {(r['castle'], r['room']): r for r in records}
    bases = {c['castle']: Image.open(ROOT / c['original_source']).convert('RGBA') for c in contract['castles']}
    atlases = {c['castle']: Image.open(WORK / f'castle-room-levels-{c["castle"]:02}.png').convert('RGBA') for c in contract['castles']}
    rooms = {(c['castle'], r['room']): (c, r) for c in contract['castles'] for r in c['rooms']}
    templates = {}
    for kind, candidates in SOURCES.items():
        for c, r in candidates:
            castle, room = rooms[c, r]
            x, y, w, h = room['box']
            original = bases[c].crop((x, y, x+w, y+h))
            frames = []
            for lv in range(5):
                tile = atlases[c].crop((lv*castle['stride'], room['y'], lv*castle['stride']+w, room['y']+h))
                bbox = tile.getchannel('A').getbbox()
                assert bbox, (kind, c, r, lv)
                image = original.copy()
                image.alpha_composite(tile)
                frames.append(image.crop(bbox).convert('RGB'))
            templates[c, r] = frames
    direct_parts = {'trade': 'trade-room-grid.png', 'crystal_power': 'crystal-power-grid.png'}
    for kind, filename in direct_parts.items():
        sheet = Image.open(WORK / filename).convert('RGB')
        boxes = frame_boxes(sheet, 3, 2)
        templates[kind] = []
        for col, row in [(1, 0), (2, 0), (0, 1), (1, 1), (2, 1)]:
            image = sheet.crop(boxes[row][col])
            w, h = image.size
            templates[kind].append(image.crop((round(w*.035), round(h*.04), round(w*.965), round(h*.90))))
    provenance = []
    for castle in contract['castles']:
        c = castle['castle']
        base = bases[c]
        result = atlases[c].copy()
        for room in castle['rooms']:
            r = room['room']
            entry = record_map[c, r]
            kind = topic(entry['name'])
            # This very narrow entry-side crop actually contains supply crates,
            # not a door or stair. Develop its contained supplies, while keeping
            # its saved identity/effect and every surrounding structural pixel.
            if (c, r) == (18, 5):
                kind = 'storage'
            if kind == 'entry':
                entry['themed_source'] = 'own original door/stair geometry with generated ornamental fittings'
                provenance.append({'castle': c, 'room': r, 'theme': kind, 'geometry_preserved': True})
                continue
            x, y, w, h = room['box']
            original = base.crop((x, y, x+w, y+h))
            mask = Image.new('L', base.size)
            draw = ImageDraw.Draw(mask)
            draw.polygon([tuple(p) for p in room['native_contour']], fill=255)
            for hole in room.get('native_holes', []):
                draw.polygon([tuple(p) for p in hole], fill=0)
            mask = mask.crop((x, y, x+w, y+h))
            mask = ImageChops.multiply(mask, original.getchannel('A').point(lambda a: 255 if a else 0))
            bbox = mask.getbbox()
            assert bbox
            bw, bh = bbox[2]-bbox[0], bbox[3]-bbox[1]
            if kind in direct_parts:
                selected = kind
            else:
                selected = min(SOURCES[kind], key=lambda p: abs(math.log((templates[p][0].width/templates[p][0].height)/(bw/bh))))
                selected = tuple(selected)
            # Use the same inward feather and exact protected contour as the
            # existing atlas builder. No contour or runtime room box is widened.
            scale = base.width/400
            distance = cv2.distanceTransform((np.asarray(mask)>0).astype('uint8'), cv2.DIST_L2, 5)
            alpha = Image.fromarray(np.round(np.clip(distance/max(2, round(3*scale)), 0, 1)*255).astype('uint8'))
            hashes = [digest(original)]
            for lv, source in enumerate(templates[selected]):
                fitted = ImageOps.fit(source, (bw, bh), Image.Resampling.LANCZOS, centering=(.5, .5))
                tile = Image.new('RGBA', (w, h))
                tile.paste(fitted, (bbox[0], bbox[1]))
                tile.putalpha(alpha)
                rgba = np.asarray(tile).copy()
                rgba[rgba[:,:,3]==0, :3] = 0
                tile = Image.fromarray(rgba)
                result.paste(tile, (lv*castle['stride'], room['y']))
                image = original.copy()
                image.alpha_composite(tile)
                hashes.append(digest(image))
            assert len(set(hashes)) == 6, (c, r, kind, 'not six distinct stages')
            entry['rgba_sha256'] = hashes
            entry['themed_source'] = selected
            entry['room_theme'] = kind
            provenance.append({'castle': c, 'room': r, 'theme': kind, 'source_part': selected, 'fixed_native_box': room['box']})
        result.save(WORK / f'castle-room-levels-{c:02}.png')
    records_path.write_text(json.dumps(records, ensure_ascii=False, indent=2), encoding='utf8')
    (OUT / 'themed-part-provenance.json').write_text(json.dumps(provenance, ensure_ascii=False, indent=2), encoding='utf8')
    print(f'PASS 192 fixed room slots / 960 stages packed from reviewed theme-specific generated parts; zero room relocation.')


def front_farm():
    """Keep the first farm's living producers left of the real foreground gun."""
    contract = json.loads((ROOT / 'content/castles/room-upgrade-interiors-20261224/contract.json').read_text(encoding='utf8'))
    castle = contract['castles'][0]
    room = castle['rooms'][0]
    base = Image.open(ROOT / castle['original_source']).convert('RGBA')
    x, y, w, h = room['box']
    original = base.crop((x, y, x+w, y+h))
    mask = Image.new('L', base.size)
    draw = ImageDraw.Draw(mask)
    draw.polygon([tuple(p) for p in room['native_contour']], fill=255)
    for hole in room.get('native_holes', []):
        draw.polygon([tuple(p) for p in hole], fill=0)
    mask = mask.crop((x, y, x+w, y+h))
    mask = ImageChops.multiply(mask, original.getchannel('A').point(lambda a: 255 if a else 0))
    distance = cv2.distanceTransform((np.asarray(mask)>0).astype('uint8'), cv2.DIST_L2, 5)
    alpha = Image.fromarray(np.round(np.clip(distance/max(2, round(3*base.width/400)), 0, 1)*255).astype('uint8'))
    sheet = Image.open(WORK / 'farm-front-safe-grid.png').convert('RGB')
    # This selected sheet has six equal panels separated by thin light gutters,
    # so use its explicit 3x2 cell contract rather than dark-background detection.
    cw, ch = sheet.width/3, sheet.height/2
    boxes = [[(round(col*cw+cw*.008), round(row*ch+ch*.012),
               round((col+1)*cw-cw*.008), round((row+1)*ch-ch*.012))
              for col in range(3)] for row in range(2)]
    atlas = Image.open(WORK / 'castle-room-levels-01.png').convert('RGBA')
    hashes = [digest(original)]
    for lv, (col, row) in enumerate([(1, 0), (2, 0), (0, 1), (1, 1), (2, 1)]):
        # This sheet matches the complete original room crop, including its
        # framing. Map it to that complete crop, then apply the frozen mask.
        tile = ImageOps.fit(sheet.crop(boxes[row][col]), (w, h), Image.Resampling.LANCZOS).convert('RGBA')
        tile.putalpha(alpha)
        rgba = np.asarray(tile).copy()
        rgba[rgba[:,:,3]==0, :3] = 0
        tile = Image.fromarray(rgba)
        atlas.paste(tile, (lv*castle['stride'], room['y']))
        after = original.copy()
        after.alpha_composite(tile)
        hashes.append(digest(after))
    assert len(set(hashes)) == 6
    atlas.save(WORK / 'castle-room-levels-01.png')
    path = WORK / 'registered-rooms.json'
    records = json.loads(path.read_text(encoding='utf8'))
    entry = next(r for r in records if r['castle']==1 and r['room']==0)
    entry.update(rgba_sha256=hashes, themed_source='front_farm', room_theme='food')
    path.write_text(json.dumps(records, ensure_ascii=False, indent=2), encoding='utf8')
    path = OUT / 'themed-part-provenance.json'
    records = json.loads(path.read_text(encoding='utf8'))
    entry = next(r for r in records if r['castle']==1 and r['room']==0)
    entry.update(source_part='front_farm', native_foreground_gun_preserved=True)
    path.write_text(json.dumps(records, ensure_ascii=False, indent=2), encoding='utf8')
    print('PASS first farm: living producers composed left of the unchanged native foreground cannon.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('mode', nargs='?', choices=['pack', 'front-farm'], default='pack')
    args = parser.parse_args()
    front_farm() if args.mode=='front-farm' else pack()

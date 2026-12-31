"""Verify the frozen interior contours and the untouched castle structure."""
from pathlib import Path
import argparse,hashlib,json,re
from PIL import Image,ImageDraw,ImageChops

ROOT=Path(__file__).resolve().parents[2]
CONTRACT=ROOT/'content/castles/room-upgrade-interiors-20261224/contract.json'
OUT=ROOT/'output/castle-room-levels-20261224'

def same_outside(before,after,inverse):
    rgb=ImageChops.difference(before.convert('RGB'),after.convert('RGB'))
    alpha=ImageChops.difference(before.getchannel('A'),after.getchannel('A'))
    return not ImageChops.multiply(rgb,inverse.convert('RGB')).getbbox() and not ImageChops.multiply(alpha,inverse).getbbox()

def check(verify_only=False):
    contract=json.loads(CONTRACT.read_text(encoding='utf8'));results=[];strides=[];tops=[];offsets=[0]
    catalog=json.loads((ROOT/'content/runtime-assets.json').read_text(encoding='utf8'))
    approved={a['target']:a for a in catalog['assets']}
    expected={f'res/castle-room-levels-{c:02}.png' for c in range(1,20)}
    assert {n for n in approved if n.startswith('res/castle-room-levels-')}==expected,'Incomplete room level catalog'
    source=(ROOT/'Classes/Data/CastleInteriorParts.h').read_text(encoding='utf8')
    pattern=r'\{u8"(?:\\.|[^"\\])*",(\d+),(\d+),(\d+),(\d+),(\d+),(\d+),(true|false),(-?\d+),(-?\d+)\}'
    regions={(int(m[1])+1,int(m[2])):[int(m[i]) for i in range(3,7)] for m in re.finditer(pattern,source) if m[7]=='false'}
    assert len(regions)==192
    for castle in contract['castles']:
        c=castle['castle'];path=ROOT/castle['original_source']
        asset=approved[f'res/castle-room-levels-{c:02}.png']
        assert asset.get('original_source',asset['source'])==f'asset_library/production/castle-room-levels-{c:02}.png'
        assert hashlib.sha256(path.read_bytes()).hexdigest()==castle['original_sha256'],(c,'original castle changed')
        base=Image.open(path).convert('RGBA');atlas=Image.open(ROOT/f'asset_library/production/castle-room-levels-{c:02}.png').convert('RGBA')
        assert atlas.size==tuple(castle['atlas_size']) and max(atlas.size)<=2048
        stride=castle['stride'];strides.append(stride);whole=base.copy();union=Image.new('L',base.size)
        overlay=base.convert('RGB');draw=ImageDraw.Draw(overlay)
        for room in castle['rooms']:
            r=room['room'];x0,y0,w,h=room['box'];tops.append(room['y']);original=base.crop((x0,y0,x0+w,y0+h))
            assert regions[(c,r)]==room['box'],(c,r,'runtime room boundary is not the approved original interior')
            crop=Image.open(ROOT/f'asset_library/production/castle-interior-part-{c:02}-{r:02}.png').convert('RGBA')
            assert crop.size==original.size and crop.tobytes()==original.tobytes(),(c,r,'level-zero crop changed')
            points=[tuple(p) for p in room['native_contour']];mask=Image.new('L',base.size);ImageDraw.Draw(mask).polygon(points,fill=255)
            for hole in room.get('native_holes',[]):ImageDraw.Draw(mask).polygon([tuple(p) for p in hole],fill=0)
            inverse=ImageChops.invert(mask.crop((x0,y0,x0+w,y0+h)))
            draw.line(points+[points[0]],fill=(0,255,180),width=2);draw.text(points[0],str(r),fill='white')
            hashes=[hashlib.sha256(original.tobytes()).hexdigest()]
            for lv in range(1,6):
                tile=atlas.crop(((lv-1)*stride,room['y'],(lv-1)*stride+w,room['y']+h))
                assert not ImageChops.multiply(tile.getchannel('A'),inverse).getbbox(),(c,r,lv,'alpha outside contour')
                after=original.copy();after.alpha_composite(tile)
                assert same_outside(original,after,inverse),(c,r,lv,'protected RGBA pixel changed')
                hashes.append(hashlib.sha256(after.tobytes()).hexdigest())
                results.append({'castle':c,'room':r,'level':lv,'outside_contour_changed_pixels':0})
                if lv==5:whole.alpha_composite(tile,(x0,y0))
            assert hashes==room['rgba_sha256'] and len(set(hashes))==6,(c,r,'missing or wrong level frame')
            union=ImageChops.lighter(union,mask)
        offsets.append(len(tops))
        assert same_outside(base,whole,ImageChops.invert(union)),(c,'all-room exterior guard')
        if not verify_only:
            OUT.mkdir(parents=True,exist_ok=True);overlay.save(OUT/f'contours-c{c:02}.png');whole.save(OUT/f'guarded-interior-c{c:02}-max.png')
    assert len(results)==960
    header=(ROOT/'Classes/Data/CastleRoomLevelArt.h').read_text(encoding='utf8')
    for name,expected in [('Stride',strides),('Offset',offsets),('Top',tops)]:
        found=re.search(r'\b'+name+r'\[\d+\]=\{([^}]+)\}',header);assert found
        assert [int(x) for x in found[1].split(',')]==expected,(name,'runtime frame mapping differs from approved contract')
    if not verify_only:(OUT/'boundary-pixels.json').write_text(json.dumps({'cases':results,'all_960_protected_pixel_changes':0},indent=2))
    print('PASS 19 original castles / 192 original rooms / 960 level frames: unchanged protected RGBA, transparent contours, distinct art and exact runtime mapping')

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--verify-only',action='store_true');a=p.parse_args();check(a.verify_only)

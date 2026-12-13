"""Compose a review banner from native CMF parts; no generated illustration.

This is a staged promotional resource composition, not a gameplay screenshot.
"""
from pathlib import Path
import json
import sys
from PIL import Image, ImageOps
from playwright.sync_api import sync_playwright

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/swords'))
from build_sword_poses import array

OUT = ROOT / 'content/store/ko-KR/service-launch-v2'
ASSETS = OUT / 'crowd-inputs'
ASSETS.mkdir(parents=True, exist_ok=True)
blob = (ROOT / 'Classes/Data/CmfBlob.cpp').read_text(encoding='utf-8-sig')
mi, cnt, off, ms, cs, oslots = [array(blob, name) for name in (
    'cmfMotionImgBlob', 'cmfMotionImgCntBlob', 'cmfOffBlob',
    'cmfMotionImgSlot', 'cmfMotionImgCntSlot', 'cmfOffSlot')]


def sprite(slot):
    atlas = Image.open(ROOT / f'Resources/res/c{slot}.png').convert('RGBA')
    start, count = cnt[cs[slot]:cs[slot]+2]
    canvas = Image.new('RGBA', (1024, 1024))
    weapon = None
    for index in range(count):
        part, x, y, flags = mi[ms[slot]+(start+index)*4:ms[slot]+(start+index+1)*4]
        sx, sy, w, h = off[oslots[slot]+part*4:oslots[slot]+part*4+4]
        source = atlas
        if slot < 3:
            bounds = [(62,65,67,72,95,106,108,110),
                      (45,48,50,64,80,92,94,96),
                      (44,47,49,54,66,80,82,84)][slot]
            family = ('cc' if part < bounds[0] else
                      'a' if part < bounds[1] else
                      'p' if part < bounds[2] else
                      'c' if part < bounds[3] else
                      'l' if part < bounds[4] else
                      'd' if part < bounds[5] else
                      'h' if part < bounds[6] else 'w')
            if family == 'cc':
                source = Image.open(ROOT/'Resources/res/cc.png').convert('RGBA')
            elif family != 'c':
                if family == 'w':
                    # Current runtime weapon textures are shared GridItems.
                    source = Image.open(ROOT/f'Resources/res/grid_items-grid{slot*35+34}.png').convert('RGBA')
                    weapon = source
                    continue
                else:
                    source = Image.open(ROOT/f'Resources/res/{family}{slot}_8.png').convert('RGBA')
        art = source.crop((sx, sy, sx+w, sy+h))
        if flags & 1:
            art = ImageOps.mirror(art)
        angle = ((flags & 6) >> 1)*90*(-1 if flags & 1 else 1)
        art = art.rotate(-angle, expand=True, resample=Image.Resampling.NEAREST)
        scale = (flags >> 6)+1
        if scale > 1:
            art = art.resize((art.width*scale, art.height*scale), Image.Resampling.NEAREST)
        canvas.alpha_composite(art, (512+x, 512+y))
    if weapon is not None:
        # Preserve native body scale; weapon textures have independent source
        # dimensions and must not use the historical 410px attachment crop.
        box = canvas.getbbox()
        weapon = weapon.crop(weapon.getbbox())
        limit = [(30, 65), (24, 34), (38, 38)][slot]
        weapon.thumbnail(limit, Image.Resampling.NEAREST)
        canvas.alpha_composite(weapon, (box[0]-weapon.width//2,
                               box[3]-weapon.height-3))
    bounds = canvas.getbbox()
    if not bounds:
        raise ValueError(f'Empty native pose {slot}')
    canvas.crop(bounds).save(ASSETS / f'c{slot}.png')


allies = [65, 76, 77, 78, 79, 82, 83, 84, 87, 92, 94, 95, 96, 97, 98, 99]
monsters = list(range(3, 52)) + [109, 110]
for slot in allies + monsters + [0, 1, 2]:
    sprite(slot)


def crowd(slots, side):
    tags = []
    if side == 'left':
        # Feet land on authored interior floors, at about one room's scale.
        floors = [(270, 420, 635, 5), (500, 140, 440, 7),
                  (500, 570, 765, 4), (610, 65, 750, 15),
                  (725, 65, 750, 15), (840, 60, 755, 15),
                  (950, 65, 755, 15), (1080, 65, 755, 15)]
        for row, (floor, start, end, count) in enumerate(floors):
            for col in range(count):
                slot = slots[(row*5+col) % len(slots)]
                x = 175+(start+(end-start)*col/max(1,count-1))*.39
                bottom = 45+(1152-floor)*.39
                tags.append(f'<img class="unit" src="crowd-inputs/c{slot}.png" style="left:{x:.1f}px;bottom:{bottom:.1f}px;height:24px;z-index:10">')
    else:
        # All 51 distinct base enemy families, once each, no color variants.
        ordered = sorted(slots, key=lambda n: Image.open(ASSETS / f'c{n}.png').height)
        for index, slot in reversed(list(enumerate(ordered))):
            width, height = Image.open(ASSETS / f'c{slot}.png').size
            x = 622+index*5.3
            bottom = 27+(index%4)*9
            tags.append(f'<img class="unit enemy" src="crowd-inputs/c{slot}.png" style="left:{x:.1f}px;bottom:{bottom}px;width:{width/3:.1f}px;height:{height/3:.1f}px;z-index:{80-index}">')
    return ''.join(tags)


Image.open(ROOT / 'asset_library/production/portrait-castle-interior-19.png').convert('RGBA').save(ASSETS / 'castle-interior.png')
wheel_tags = ''.join(f'<img class="wheel" style="left:{194+i*74}px" src="../pixel-launch-v1/inputs/wheel.png">' for i in range(4))
hero_tags = ''
for slot in range(3):
    width, height = Image.open(ASSETS / f'c{slot}.png').size
    hero_tags += f'<img class="unit hero" src="crowd-inputs/c{slot}.png" style="left:{540+(2-slot)*25}px;bottom:{27+slot*2}px;width:{width/3:.1f}px;height:{height/3:.1f}px;z-index:{90-slot}">'
body = '''<!doctype html><meta charset="utf-8"><style>
@font-face{font-family:pixel;src:url('../pixel-launch-v1/inputs/font.ttf')}
*{box-sizing:border-box}body{margin:0;background:#0b1428;color:#fff;font-family:pixel}
main{width:1024px;height:500px;position:relative;overflow:hidden}
header{position:absolute;left:18px;top:90px;z-index:50;width:155px}
p{margin:0;color:#ffd277;font-size:17px}h1{font-size:25px;line-height:1.4;font-weight:normal;margin:22px 0 0}
header .sub{font-size:14px;line-height:1.6;color:#9db5c1;margin-top:24px}
.castle{position:absolute;width:337px;height:449px;left:175px;bottom:45px;image-rendering:pixelated;z-index:2}
.wheel{position:absolute;width:47px;height:47px;bottom:24px;image-rendering:pixelated;z-index:12}
.gun{position:absolute;width:125px;left:400px;bottom:65px;image-rendering:pixelated;z-index:13}
.unit{position:absolute;image-rendering:pixelated;width:auto;max-width:55px;object-fit:contain;object-position:bottom}
.enemy{max-width:none}
.hero{transform:scaleX(-1);max-width:none}
.ground{position:absolute;bottom:22px;left:0;right:0;height:5px;background:#60738c}
</style><main><header><p>캐슬 서바이버</p><h1>하나의 성.<br>수많은 동료.<br>끝까지 생존.</h1><p class="sub">움직이는 거대한 성에서<br>함께 버텨내는 밤</p></header>
<img class="castle" src="crowd-inputs/castle-interior.png"><div class="ground"></div>
''' + crowd(allies, 'left') + wheel_tags + '<img class="gun" src="../pixel-launch-v1/inputs/turret.png">' + hero_tags + crowd(monsters, 'right') + '</main>'
(OUT / 'crowd-feature-all-monsters-v5.html').write_text(body, encoding='utf-8')
(OUT / 'crowd-sources.json').write_text(json.dumps({
    'kind': 'staged native-resource promotional composition, not a gameplay capture',
    'allies_cmf_slots': allies, 'monster_cmf_slots': monsters,
    'pose': 0, 'generated_illustration': False,
    'castle': 'asset_library/production/portrait-castle-interior-19.png',
    'scale': '449px castle body, 24px characters stationed on authored interior floors',
    'monster_layout': 'all 51 base enemy families (CMF 3..51,109,110), once each; no recolor variants; left-facing common 1/3 scale; ascending height in staggered continuous procession',
    'heroes': 'three native CMF idle poses, six-family highest equipment artwork (8 armor tiers / weapon detail 34); staged weapon attachment for promotional composition, not native gameplay capture',
    'font': 'neodgm (bundled license in pixel-launch-v1/inputs/font-LICENSE.txt)',
}, indent=2), encoding='utf-8')
with sync_playwright() as p:
    browser = p.chromium.launch()
    page = browser.new_page(viewport={'width': 1024, 'height': 500})
    page.goto((OUT / 'crowd-feature-all-monsters-v5.html').as_uri())
    page.evaluate('document.fonts.ready')
    page.locator('img').evaluate_all('(els)=>Promise.all(els.map(i=>i.decode()))')
    page.screenshot(path=str(OUT / 'feature-crowd-all-monsters-v5-1024x500.png'))
    cards = ''.join(f'<figure><img src="crowd-inputs/c{n}.png" style="width:{Image.open(ASSETS/f"c{n}.png").width/3}px;height:{Image.open(ASSETS/f"c{n}.png").height/3}px"><figcaption>CMF {n}</figcaption></figure>' for n in sorted(monsters,key=lambda n:Image.open(ASSETS/f'c{n}.png').height))
    roster = '<!doctype html><meta charset="utf-8"><style>body{margin:0;background:#0b1428;color:white;font:14px sans-serif;display:grid;grid-template-columns:repeat(9,120px)}figure{height:135px;margin:0;display:flex;align-items:center;justify-content:end;flex-direction:column}img{image-rendering:pixelated}figcaption{padding:8px}</style>'+cards
    (OUT/'monster-roster-51.html').write_text(roster,encoding='utf-8')
    page.set_viewport_size({'width':1080,'height':810})
    page.goto((OUT/'monster-roster-51.html').as_uri())
    page.locator('img').evaluate_all('(els)=>Promise.all(els.map(i=>i.decode()))')
    page.screenshot(path=str(OUT/'monster-roster-51.png'),full_page=True)
    browser.close()
print(OUT / 'feature-crowd-all-monsters-v5-1024x500.png')

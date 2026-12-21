"""Read-only validation of the final published gun length correction."""
from pathlib import Path
import hashlib
import json
import re
import numpy as np
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/weapons/gun-visible-length-v1-20261221'
OUT=ROOT/'output/gun-visible-length-20261221'
manifest=json.loads((WORK/'manifest.json').read_text())
records=manifest['records'];assert [r['id'] for r in records]==list(range(11,16))
catalog=json.loads((ROOT/'content/runtime-assets.json').read_text())
active={r['target']:r for r in catalog['assets']}
old={r['target']:r for r in json.loads((WORK/'before/runtime-assets.json').read_text())['assets']}
selected={f'res/grid_items-grid{r["grid_id"]}.png' for r in records}|{'res/i8.png'}
assert set(active)==set(old)
assert all(active[t]==entry for t,entry in old.items() if t not in selected)

def pixels(path):return Image.open(path).convert('RGBA')
def painted(im):return int(np.count_nonzero(np.asarray(im.getchannel('A'))>32))
def bounds(im):return im.getchannel('A').point(lambda a:255 if a>32 else 0).getbbox()

grips=[tuple(map(int,v)) for v in re.findall(r'\{(\d+),(\d+),(\d+),(\d+)\}',(ROOT/'Classes/Data/DianaGunData.h').read_text())]
before=[tuple(map(int,v)) for v in re.findall(r'\{(\d+),(\d+),(\d+),(\d+)\}',(WORK/'before/DianaGunData.h').read_text())]
assert len(grips)==len(before)==35
assert all(a[:2]==b[:2] for a,b in zip(grips,before))
assert all(a==b for n,(a,b) in enumerate(zip(grips,before),1) if n not in range(11,16))
sizes=[]
for r in records:
    target=f'res/grid_items-grid{r["grid_id"]}.png'
    source=pixels(WORK/'runtime'/f'grid{r["grid_id"]}.png')
    for path in [ROOT/'Resources'/target,ROOT/active[target]['source']]:
        im=pixels(path);assert im.size==(148,444) and im.tobytes()==source.tobytes()
    box=bounds(source);height=(box[3]-box[1])*.433333333
    assert height>=128 and (box[2]-box[0])*.433333333<=56
    assert painted(source)<painted(pixels(ROOT/f'Resources/res/grid_items-grid{r["grid_id"]-35}.png'))
    lw,lh,gx,gy=grips[r['id']-1]
    assert source.getpixel((round(gx/lw*148),round(gy/lh*444)))[3]>160
    sizes.append(height)
assert all(a<b for a,b in zip(sizes,sizes[1:]))
all_guns=[pixels(ROOT/f'Resources/res/grid_items-grid{n}.png') for n in range(35,70)]
assert all(painted(a)<painted(b) for a,b in zip(all_guns,all_guns[1:]))
atlas=pixels(ROOT/'Resources/res/i8.png');baseline=pixels(WORK/'before/i8.png')
assert atlas.tobytes()==pixels(WORK/'runtime/i8.png').tobytes()
outside=np.ones((atlas.height,atlas.width),dtype=bool)
for r in records:
    x,y,w,h=r['icon_rect'];outside[y:y+h,x:x+w]=False
assert np.array_equal(np.asarray(atlas)[outside],np.asarray(baseline)[outside])
shapes=(ROOT/'Classes/Data/InventoryGunShapes.h').read_text()
for n in range(11,16):assert re.search(r'\{1,\s*3,\s*0x0\},\s*// w1_'+str(n)+r'\b',shapes)
report=dict(passed=True,ids=list(range(11,16)),visible_heights=sizes,visible_cells=[n/64 for n in sizes],all35_painted_areas_increase=True,same_id_sword_ceiling=True,all1x3_masks=True,common_zoom_unchanged=True,opaque_grips=True,legacy_alias_sizes_unchanged=True,other_runtime_entries_unchanged=len(active)-len(selected),other_atlas_pixels_unchanged=True)
(OUT/'verification.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
print('PASS published guns11..15: two-cell minimum, neighbor height/area order, sword ceilings, opaque grips, fixed masks/zoom, all other assets unchanged')
print('Visible heights:',', '.join(f'{n:.1f}px' for n in sizes))

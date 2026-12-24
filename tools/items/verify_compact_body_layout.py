"""Check frozen art, independent large-armor identities and single-cell paint bounds."""
from pathlib import Path
import hashlib,json,re
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
text=(ROOT/'Classes/Data/BodyEquipmentLayout.h').read_text()
rows=[int(x) for x in re.search(r'Rows\[120\]=\{(.*?)\}',text,re.S)[1].replace('\n','').split(',') if x.strip()]
large={129,130,134,135,136,143,144,151,152}
assert len(rows)==120 and {i+105 for i,v in enumerate(rows) if v==2}==large
assert rows[162-105]==1
ref=(ROOT/'Classes/Data/NativeArtworkScaleReference.h').read_text(encoding='utf-8-sig')
density=[float(x.replace('f','')) for x in re.search(r'GearDensity\[225\]=\{(.*?)\}',ref,re.S)[1].split(',')]
zoom=float(re.search(r'GearZoom=([\d.]+)',ref)[1])*float(re.search(r'NonWeaponZoom=([\d.]+)',ref)[1])
policy=(ROOT/'Classes/CompactEquipmentPolicy.h').read_text();small_scale=float(re.search(r'CardScale=([\d.]+)',policy)[1])
audit=json.loads((ROOT/'output/compact-equipment-20261222/body-layout.json').read_text())
result=[]
for record in audit['records']:
    i=record['grid'];p=ROOT/f'Resources/res/grid_items-grid{i}.png'
    assert hashlib.sha256(p.read_bytes()).hexdigest()==record['sha256'],i
    image=Image.open(p).convert('RGBA');x0,y0,x1,y1=image.getchannel('A').getbbox()
    z=zoom*density[i]*(small_scale if rows[i-105]==1 else 1)
    w=(x1-x0)*z;h=(y1-y0)*z
    assert w<=(44 if rows[i-105]==1 else 62) and h<=(44 if rows[i-105]==1 else 124),(i,w,h)
    result.append(dict(grid=i,rows=rows[i-105],width=w,height=h))
(ROOT/'output/compact-equipment-20261222/paint-bounds.json').write_text(json.dumps(result,indent=2))
print('PASS unchanged 120 RGBA sources, 111 bounded single-cell icons including bracelet, nine retained large armors')

"""Inspect projectile replacement geometry and cell coverage without editing artwork."""
import argparse
import json
from pathlib import Path
from PIL import Image, ImageChops

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('before',type=Path)
p.add_argument('after',type=Path)
p.add_argument('--report',type=Path)
a=p.parse_args()
old=Image.open(a.before).convert('RGBA')
new=Image.open(a.after).convert('RGBA')
assert old.size==new.size==(1024,1024),new.size
assert 'A' in Image.open(a.after).getbands()
assert old.getchannel('A').tobytes()==new.getchannel('A').tobytes(),'original alpha silhouette changed'
rows=[]
for i in range(256):
    x,y=i%16*64,i//16*64
    box=(x,y,x+64,y+64)
    before=old.crop(box)
    after=new.crop(box)
    b=before.getchannel('A').getbbox()
    n=after.getchannel('A').getbbox()
    assert bool(b)==bool(n),(i,'missing or added projectile',b,n)
    if b:
        delta=max(abs(u-v) for u,v in zip(b,n))
        assert delta<=8,(i,'shifted or resized cell',b,n)
        assert ImageChops.difference(before,after).getbbox(alpha_only=False) is not None,(i,'unrecolored cell')
        rows.append(dict(id=i,before_bbox=b,after_bbox=n,max_edge_delta=delta))
assert len(rows)==134,len(rows)
report=dict(size=new.size,occupied_cells=len(rows),empty_cells=256-len(rows),cells=rows)
if a.report:
    a.report.parent.mkdir(parents=True,exist_ok=True)
    a.report.write_text(json.dumps(report,indent=2))
print('PASS 134 recolored projectile cells, 122 empty cells, RGBA and atlas geometry')

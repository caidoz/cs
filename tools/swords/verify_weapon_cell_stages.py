"""Acceptance for seven authored cell stages, real holes, alpha bounds and saved IDs."""
from pathlib import Path
import json
import numpy as np
from PIL import Image
import weapon_cell_stages as stages

ROOT=Path(__file__).resolve().parents[2]

def verify(published=True):
    manifests=[(True,ROOT/'content/swords/grandeur-v3-20261219', 'w0_',0),
               (False,ROOT/'content/weapons/ranged-refine-v2-20261219/guns','w1_',35)]
    if (ROOT/'content/swords/approved-b-v10-20261220/runtime/manifest.json').exists():
        from verify_approved_sword_runtime import verify as approved
        approved(published)
        manifests=manifests[1:]
    if (ROOT/'output/diana-flat-v1-20261220/install.json').exists():
        import sys
        sys.path.insert(0,str(ROOT/'tools/items'))
        from verify_diana_flat import verify as diana
        diana()
        manifests=[v for v in manifests if v[3]!=35]
    for sword,work,prefix,offset in manifests:
        data=json.loads((work/'manifest.json').read_text())
        order=stages.SWORD_ORDER if sword else list(range(1,36))
        assert sorted(r['id'] for r in data)==list(range(1,36))
        counts=[data[n-1]['occupied_cells'] for n in order]
        assert counts==[c for c in range(2,9) for _ in range(5)],counts
        for r in data:
            n=r['id'];c,h,mask=stages.shape(n,sword)
            assert (r['cols'],r['rows'],r['cells'])==(c,h,mask)
            native=Image.open(work/'native'/f'{prefix}{n}.png').convert('RGBA')
            grid=Image.open(work/'grid'/f'grid{offset+n-1}.png').convert('RGBA')
            if sword and n==21:
                assert grid.tobytes()==Image.open(work/'preserved-tree-grid.png').convert('RGBA').tobytes()
                assert (r['pivotX'],r['pivotY'])==(47.5,88.5)
            else:
                assert grid.tobytes()==native.resize(grid.size,Image.Resampling.NEAREST).tobytes()
                yy,xx=np.where(np.array(native.getchannel('A'))>0)
                bits=((native.height-1-yy)//37)*4+xx//37
                assert np.all((mask>>bits)&1),(prefix,n,'opaque artwork outside occupied cells')
                assert abs(r['authored_aspect']/r['source_aspect']-1)<.07,(prefix,n)
            if published:
                actual=Image.open(ROOT/f'Resources/res/grid_items-grid{offset+n-1}.png').convert('RGBA')
                assert actual.size==grid.size and actual.tobytes()==grid.tobytes(),(prefix,n)
        print(f'PASS {prefix}35: seven cell stages, native aspect, real holes, shared pixels, original tree and published assets')

if __name__=='__main__':verify()

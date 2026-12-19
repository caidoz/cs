"""Sword-only acceptance: growth, visible bulk, card bounds, original tree and IDs."""
from pathlib import Path
import argparse,json,re,statistics,sys,time
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/swords/grandeur-v3-20261219'
OUT=ROOT/'output/sword-grandeur-20261219'


def verify(published=False):
    data=json.loads((WORK/'manifest.json').read_text());order=json.loads((WORK/'growth-order.json').read_text())
    assert sorted(order)==list(range(1,36))
    rows=[data[n-1] for n in order]
    counts=[r['occupied_cells'] for r in rows]
    assert counts==sorted(counts) and set(counts)=={2,4,5,6,8}
    tree=order.index(21)
    assert all(r['occupied_cells']<=4 for r in rows[:tree])
    assert all(r['occupied_cells']>=6 for r in rows[tree+1:])
    stages={n:[] for n in [2,4,5,6,8]}
    for r in rows:
        n=r['id'];native=Image.open(WORK/'native'/f'w0_{n}.png').convert('RGBA')
        grid=Image.open(WORK/'grid'/f'grid{n-1}.png').convert('RGBA')
        stages[r['occupied_cells']].append(r['opaque_area'])
        if n!=21:
            assert grid.tobytes()==native.resize(grid.size,Image.Resampling.NEAREST).tobytes(),n
            assert abs(r['source_aspect']-r['authored_aspect'])<.04,n
            assert native.getpixel((int(r['pivotX']),int(r['pivotY'])))[3]>96,n
        x0,y0,x1,y1=grid.getchannel('A').getbbox();w,h=grid.size;z=.433333333
        cw,ch=r['cols']*64,r['rows']*64
        assert cw/2+(x0-w/2)*z>=0 and cw/2+(x1-w/2)*z<=cw,n
        assert ch/2+(y0-h/2)*z>=0 and ch/2+(y1-h/2)*z<=ch,n
        if n in (18,26):assert (r['cols'],r['rows'])==(1,4)
        elif r['occupied_cells']==4:assert r['display_height_fraction']>=.85 and r['display_width_fraction']>.40,n
        if r['occupied_cells']==6:assert r['display_height_fraction']>.89 and r['display_width_fraction']>.62,n
        if r['occupied_cells']==8:assert r['display_height_fraction']>.93 and r['display_width_fraction']>.75,n
        if published:
            runtime=Image.open(ROOT/f'Resources/res/grid_items-grid{n-1}.png').convert('RGBA')
            assert runtime.size==grid.size and runtime.tobytes()==grid.tobytes(),n
    originals=json.loads((WORK/'preserved-tree.json').read_text())
    assert data[20]['cells']==0x722 and (data[20]['pivotX'],data[20]['pivotY'])==(47.5,88.5)
    assert Image.open(WORK/'grid/grid20.png').tobytes()==Image.open(WORK/'preserved-tree-grid.png').tobytes()
    means={c:statistics.mean(v) for c,v in stages.items()}
    assert list(means.values())==sorted(means.values()),means
    if published:
        catalog={a['target']:a for a in json.loads((ROOT/'content/runtime-assets.json').read_text())['assets']}
        assert catalog['res/grid_items-grid20.png']==originals['runtime_entry']
    report=dict(passed=True,published=published,occupied_cells_in_growth_order=counts,
                mean_opaque_area_by_stage=means,identity_order=order,only_swords=True)
    (OUT/('published-acceptance.json' if published else 'preview-acceptance.json')).write_text(json.dumps(report,indent=2))
    print('PASS35 swords: monotone cells, increasing stage bulk, large6/8-cell silhouettes, bounded art, stable IDs and exact original tree',flush=True)


def main():
    p=argparse.ArgumentParser();p.add_argument('--published',action='store_true');p.add_argument('--native',action='store_true');a=p.parse_args()
    verify(a.published)
    if a.native:
        sys.path.insert(0,str(ROOT/'tools/items'));import verify_runtime as runtime
        runtime.EXE=ROOT/'proj.win32/Debug.win32/cs.exe'
        folder='sword-grandeur-'+str(time.time_ns())
        account=ROOT/'output/item-series/runtime'/folder/'isolated-account';account.mkdir(parents=True)
        runtime.run(850,{'CS_SWORD_GROWTH_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE sword growth native review',18)
        (OUT/'native-review.json').write_text(json.dumps(dict(passed=True,folder=folder,captures=18,scope='Isolated native sword grid/idle/attack, not natural progression'),indent=2))


if __name__=='__main__':main()

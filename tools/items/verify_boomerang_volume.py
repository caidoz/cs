"""Verify exact star counts, holes under all rotations and published open art."""
import json,re,sys,hashlib
import numpy as np
from PIL import Image
from build_boomerang_volume import ROOT,WORK,OUT,COUNTS,sha
import body_volume_pass as body
def render_audit(r,im):
    cols,rows=r['cols'],r['rows'];mask=r['cells'];sparse=r['occupied_cells']<cols*rows
    allowed={(x,y) for y in range(rows) for x in range(cols) if not mask or mask&(1<<((rows-1-y)*4+x))}
    assert len(allowed)==COUNTS[r['native_star']]
    assert {x for x,y in allowed}==set(range(cols)) and {y for x,y in allowed}==set(range(rows))
    a=np.array(im.getchannel('A'));yy,xx=np.where(a>0);box=im.getbbox();z=.433333333
    sourceX=im.width/2 if sparse else (box[0]+box[2])/2;sourceY=im.height/2 if sparse else (box[1]+box[3])/2
    dx=(xx+.5-sourceX)*z;dy=(yy+.5-sourceY)*z
    for turn in range(4):
        w,h=(rows,cols) if turn%2 else (cols,rows)
        u,v=[(dx,dy),(-dy,dx),(-dx,-dy),(dy,-dx)][turn]
        inset=0 if sparse else max(0,min(21,(h*64-4)*.96-((box[2]-box[0]) if turn%2 else (box[3]-box[1]))*z))
        hit=set(zip(np.floor((u+w*32)/64).astype(int),np.floor((v+h*32-inset/2)/64).astype(int)))
        assert hit<=allowed,(r['id'],turn,'paint crosses hole',hit-allowed)
        allowed={(h-1-y,x) for x,y in allowed}
def verify(candidate=False):
    records=json.loads((WORK/'manifest.json').read_text());assert len(records)==35
    shapes=[tuple(int(v,0) for v in m) for m in re.findall(r'\{(\d+),\s*(\d+),\s*(0x[0-9A-Fa-f]+)\}',(WORK/'InventoryBoomerangShapes.h').read_text())]
    assert len(shapes)==35
    lastarea=0;lasth=0;lastshape=None
    for i,r in enumerate(records):
        assert r['id']==i+1 and r['occupied_cells']==COUNTS[r['native_star']]
        assert shapes[i]==(r['cols'],r['rows'],r['cells'])
        assert r['opaque_area']>lastarea
        if lastshape==(r['cols'],r['rows']):assert r['height']>lasth
        lastarea=r['opaque_area'];lasth=r['height'];lastshape=(r['cols'],r['rows'])
        im=Image.open(WORK/r['runtime']).convert('RGBA');assert im.size==(r['cols']*148,r['rows']*148)
        expected=Image.open(WORK/'grid'/f'w2_{i+1}.png').convert('RGBA').resize(im.size,Image.Resampling.NEAREST);assert expected.tobytes()==im.tobytes()
        render_audit(r,im)
        px,py=r['grip_pixel'];assert np.array(im.getchannel('A'))[py,px]>160
        assert abs((1-r['grip'][0])*im.width-(px+.5))<.0001 and abs((1-r['grip'][1])*im.height-(py+.5))<.0001
    old=(WORK/'before/Classes/Data/RangedWeaponGrowth.h').read_text(encoding='utf-8-sig');new=(WORK/'RangedWeaponGrowth.h').read_text()
    pattern=r'static const float BoomerangGrips\[35\]\[2\]=\{.*?\};'
    assert re.sub(pattern,'GRIPS',old,flags=re.S)==re.sub(pattern,'GRIPS',new,flags=re.S)
    oldicons=re.findall(r'\{\d+,\d+,\d+,\d+,(?:true|false)\}',(WORK/'before/Classes/ItemSeriesArt.h').read_text());newicons=re.findall(r'\{\d+,\d+,\d+,\d+,(?:true|false)\}',(WORK/'ItemSeriesArt.h').read_text())
    assert len(oldicons)==len(newicons)==608 and all(oldicons[i]==newicons[i] for i in range(608) if not 547<=i<=581)
    for aid in [8,9]:
        old=np.array(Image.open(WORK/'before'/f'i{aid}.png').convert('RGBA'));new=np.array(Image.open(WORK/'runtime'/f'i{aid}.png').convert('RGBA'));allowed=np.zeros(old.shape[:2],dtype=bool)
        for r in records:
            if r['atlas']!=f'res/i{aid}.png':continue
            x,y,w,h=r['icon_rect'];allowed[y:y+h,x:x+w]=True
        assert np.array_equal(old[~allowed],new[~allowed])
    if not candidate:
        sys.path.insert(0,str(ROOT/'tools/assets'));import runtime_assets
        active={e['target']:e for e in runtime_assets.load()['assets']};baseline={e['target']:e for e in json.loads((WORK/'before/content/runtime-assets.json').read_text())['assets']}
        install=json.loads((OUT/'install.json').read_text());targets=set(install['selected_targets']);assert len(targets)==37
        if body.targets():
            from verify_body_volume import verify as verify_body
            verify_body()
        assert set(active)==set(baseline) and all(active[t]==e for t,e in baseline.items() if t not in targets|body.targets())
        protected=json.loads((WORK/'before/protected.json').read_text());excluded={'content/runtime-assets.json','Classes/Data/InventoryBoomerangShapes.h','Classes/Data/RangedWeaponGrowth.h','Classes/Data/WeaponCardBounds.h','Classes/ItemSeriesArt.h'}
        assert all(sha(ROOT/p)==h for p,h in protected.items() if p not in excluded)
        for target in targets:
            name=target.removeprefix('res/').removeprefix('grid_items-');expected=body.expected(target,Image.open(WORK/'runtime'/name).convert('RGBA'));a=active[target]
            for p in [ROOT/a['source'],ROOT/'Resources'/target]:assert Image.open(p).convert('RGBA').tobytes()==expected.tobytes()
        for name in ['InventoryBoomerangShapes.h','RangedWeaponGrowth.h']:assert (ROOT/'Classes/Data'/name).read_bytes()==(WORK/name).read_bytes()
        assert (ROOT/'Classes/ItemSeriesArt.h').read_bytes()==(WORK/'ItemSeriesArt.h').read_bytes()
        pattern=r'\{(\d+),(\d+),(\d+),(\d+)\}'
        beforebounds=re.findall(pattern,(WORK/'before/Classes/Data/WeaponCardBounds.h').read_text());afterbounds=re.findall(pattern,(ROOT/'Classes/Data/WeaponCardBounds.h').read_text())
        assert len(beforebounds)==len(afterbounds)==225 and all(beforebounds[i]==afterbounds[i] for i in range(225) if not 70<=i<105)
    report=dict(passed=True,candidate=candidate,items=35,new_open_art=35,exact_star_counts=True,painted_area_increases_all_IDs=True,height_increases_within_envelope=True,holes_preserved_in140_rotations=True,opaque_grips=True,shared_scale_and_legacy_costume_scale_unchanged=True,unselected_gear_actors_stats_clocks_unchanged=True)
    (OUT/('candidate-checks.json' if candidate else 'verification.json')).write_text(json.dumps(report,indent=2));print('PASS35 open boomerangs;star2/2/3/4/6/8;140 real-alpha rotated-hole cases;opaque grips;other gear and clocks preserved',flush=True)
    return report
if __name__=='__main__':verify('--candidate' in sys.argv)

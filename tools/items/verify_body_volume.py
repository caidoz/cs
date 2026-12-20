"""Independent verification of current material colors and frozen body geometry."""
import json,hashlib,sys
from PIL import Image
import numpy as np
from build_body_volume import ROOT,WORK,OUT,density
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def verify(candidate=False):
    m=json.loads((WORK/'manifest.json').read_text());records=m['records'];targets={e['target'] for e in m['targets']}
    assert len(records)==120 and len(targets)==124 and {r['grid'] for r in records}==set(range(105,225))
    assert [sum((r['type']-3)%3==h for r in records) for h in range(3)]==[40]*3
    protected=json.loads((WORK/'before/protected.json').read_text());assert all(sha(ROOT/p)==h for p,h in protected.items())
    dens=density()
    coverage=[]
    for r in records:
        old=Image.open(WORK/'before'/f'grid{r["grid"]}.png').convert('RGBA');new=Image.open(ROOT/r['source']).convert('RGBA')
        assert old.size==new.size and old.getchannel('A').tobytes()==new.getchannel('A').tobytes()
        a=np.array(old);b=np.array(new);mask=a[:,:,3]>0;fraction=np.count_nonzero(np.any(a[:,:,:3]!=b[:,:,:3],axis=2)&mask)/np.count_nonzero(mask)
        assert fraction>.5 and abs(fraction-r['changed_fraction'])<1e-8;coverage.append(float(fraction))
        box=new.getbbox();w=(box[2]-box[0])*.433333333*.59*dens[r['grid']];h=(box[3]-box[1])*.433333333*.59*dens[r['grid']]
        assert w<=64 and h<=128,(r['grid'],w,h)
    for aid in [3,4,5,9]:
        old=np.array(Image.open(WORK/'before'/f'i{aid}.png').convert('RGBA'));new=np.array(Image.open(WORK/'runtime'/f'i{aid}.png').convert('RGBA'));allowed=np.zeros(old.shape[:2],dtype=bool)
        for r in records:
            if r['atlas']==f'res/i{aid}.png':
                x,y,w,h=r['icon_rect'];allowed[y:y+h,x:x+w]=True
        assert np.array_equal(old[:,:,3],new[:,:,3]) and np.array_equal(old[~allowed],new[~allowed])
    if not candidate:
        sys.path.insert(0,str(ROOT/'tools/assets'));import runtime_assets
        active={e['target']:e for e in runtime_assets.load()['assets']};baseline={e['target']:e for e in json.loads((WORK/'before/runtime-assets.json').read_text())['assets']}
        assert set(active)==set(baseline) and all(active[t]==v for t,v in baseline.items() if t not in targets)
        for e in m['targets']:
            expected=Image.open(ROOT/e['source']).convert('RGBA');a=active[e['target']]
            for p in [ROOT/a['source'],ROOT/'Resources'/e['target']]:
                im=Image.open(p).convert('RGBA');assert im.size==expected.size and im.tobytes()==expected.tobytes()
    report=dict(passed=True,candidate=candidate,items=120,per_hero=[40,40,40],targets=124,minimum_color_coverage=min(coverage),exact_alpha_dimensions_and_bounds=True,all105_weapons_and_unselected_atlas_pixels_preserved=True,all_protected_headers_renderer_model_clocks_unchanged=True)
    (OUT/('candidate-checks.json' if candidate else 'verification.json')).write_text(json.dumps(report,indent=2))
    print('PASS120 body materials;exact alpha/canvases;124 lossless targets;all105 weapons, atlas neighbors, geometry and clocks preserved',flush=True);return report
if __name__=='__main__':verify('--candidate' in sys.argv)

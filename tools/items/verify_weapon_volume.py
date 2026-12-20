"""Verify generated paint publication and exact preservation of weapon geometry."""
import json,sys,hashlib
import numpy as np
from PIL import Image
from build_weapon_volume import ROOT,WORK,OUT,sha
import boomerang_volume_pass as boomerang
import body_volume_pass as body
def verify():
    sys.path.insert(0,str(ROOT/'tools/assets'));import runtime_assets
    catalog=runtime_assets.load();active={e['target']:e for e in catalog['assets']}
    before={e['target']:e for e in json.loads((WORK/'before/runtime-assets.json').read_text())['assets']}
    m=json.loads((WORK/'manifest.json').read_text());targets={e['target'] for e in m['targets']}
    assert len(m['records'])==48 and len(targets)==51
    assert sum(r['type']==1 for r in m['records'])==25 and sum(r['type']==0 for r in m['records'])==23
    later=boomerang.targets()|body.targets()
    if later:
        from verify_boomerang_volume import verify as verify_boomerang
        verify_boomerang()
    assert set(active)==set(before) and all(active[t]==e for t,e in before.items() if t not in targets|later)
    protected=json.loads((WORK/'before/protected.json').read_text());assert all(sha(ROOT/p)==h for p,h in protected.items() if not(later and p=='Classes/Data/WeaponCardBounds.h'))
    for e in m['targets']:
        im=body.expected(e['target'],boomerang.expected(e['target'],Image.open(ROOT/e['source']).convert('RGBA')));a=active[e['target']]
        for p in [ROOT/a['source'],ROOT/'Resources'/e['target']]:
            actual=Image.open(p).convert('RGBA');assert actual.size==im.size and actual.tobytes()==im.tobytes()
    for r in m['records']:
        old=Image.open(WORK/r['before']).convert('RGBA');new=Image.open(ROOT/r['runtime']).convert('RGBA')
        assert old.size==new.size and old.getchannel('A').tobytes()==new.getchannel('A').tobytes()
        assert hashlib.sha256(new.getchannel('A').tobytes()).hexdigest()==r['alpha_sha256']
        assert r['opaque_color_changed']>np.count_nonzero(np.array(old.getchannel('A')))*.5
    for aid in [3,6,8]:
        old=np.array(Image.open(WORK/'before'/f'i{aid}.png').convert('RGBA'));new=np.array(Image.open(WORK/'runtime'/f'i{aid}.png').convert('RGBA'))
        allowed=np.zeros(old.shape[:2],dtype=bool)
        for r in m['records']:
            if r['atlas']!=f'res/i{aid}.png':continue
            x,y,w,h=r['icon_rect'];allowed[y:y+h,x:x+w]=True
        assert np.array_equal(old[~allowed],new[~allowed]) and np.array_equal(old[:,:,3],new[:,:,3])
    report=dict(passed=True,guns=25,swords=23,targets=51,exact_alpha_silhouettes_unchanged=True,dimensions_grips_shapes_stars_common_scale_unchanged=True,source_rgba_exact=True,unselected_catalog_entries_unchanged=len(before)-51,unselected_atlas_pixels_unchanged=True,all_other_gear_and_early10_guns_unchanged=True,geometry_model_and_clocks_unchanged=True)
    (OUT/'verification.json').write_text(json.dumps(report,indent=2));print('PASS25 gun/23 sword generated material passes;exact alpha/geometry/grips;51 lossless targets;all unselected gear and model unchanged',flush=True)
    return report
if __name__=='__main__':verify()

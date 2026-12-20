"""Verify published approved B35 assets/masks; optionally capture native routes."""
from pathlib import Path
import argparse,hashlib,json,re,sys,time
import numpy as np
from PIL import Image
from install_approved_sword_catalog import ROOT,WORK,EXPORT,OUT,COOLDOWN_ROWS

EXE=ROOT/'proj.win32/Debug.win32/cs-swords-approved-20261220.exe'

def verify(published=True):
    sys.path.insert(0,str(ROOT/'tools/items'))
    import weapon_material_pass as material
    material_targets=material.targets()
    if material_targets:
        from verify_weapon_volume import verify as verify_material
        verify_material()
    sys.path.insert(0,str(ROOT/'tools/assets'));import runtime_assets
    catalog=runtime_assets.load();lookup={e['target']:e for e in catalog['assets']}
    authored=json.loads((WORK/'manifest.json').read_text());records=json.loads((EXPORT/'manifest.json').read_text())
    assert len(authored)==len(records)==35
    header=(ROOT/'Classes/Data/SwordSprites.h').read_text()
    cooldown=re.search(r'swordLegacyCooldownRows\[35\]\s*=\s*\{([^}]+)',header).group(1)
    assert list(map(int,re.findall(r'\d+',cooldown)))==COOLDOWN_ROWS
    assert 'SaveVersion=35' in (ROOT/'Classes/MergeRouletteModel.h').read_text(encoding='utf-8-sig')
    for review,r in zip(authored,records):
        assert review['id']==r['id'] and (review['cols'],review['rows'],review['occupied_cells'])==(r['cols'],r['rows'],r['occupied_cells'])
        assert r['cells']==(0x722 if r['id']==21 else 0x33 if r['cols']==r['rows']==2 else 0)
        image=Image.open(EXPORT/'grid'/f'grid{r["id"]-1}.png').convert('RGBA')
        expected=Image.open(WORK/'grid'/f'w0_{r["id"]}.png').convert('RGBA').resize(image.size,Image.Resampling.NEAREST)
        assert expected.tobytes()==image.tobytes()
        a=np.array(image.getchannel('A'));px,py=r['runtime_grip_pixel'];assert a[py,px]>160
        assert abs(r['pivotX']*4-(px+.5))<.001 and abs(r['pivotY']*4-(py+.5))<.001
        allowed=np.zeros(a.shape,dtype=bool)
        for x,y in review['occupied']:allowed[y*148:(y+1)*148,x*148:(x+1)*148]=True
        for turns in range(4):assert np.all(np.rot90(allowed,turns)[np.rot90(a,turns)>0])
        # The existing zoom's subpixel export-density difference is entirely
        # inside the approved artwork padding, including T shape empty cells.
        yy,xx=np.where(a>0);factor=.433333333
        logical_x=(xx+.5)*factor+(review['cols']*64-image.width*factor)/2
        logical_y=(yy+.5)*factor+(review['rows']*64-image.height*factor)/2
        occupied={tuple(p) for p in review['occupied']}
        assert all((int(x//64),int(y//64)) in occupied for x,y in zip(logical_x,logical_y))
        if published:
            entry=lookup[f'res/grid_items-grid{r["id"]-1}.png']
            actual=Image.open(ROOT/'Resources'/entry['target']).convert('RGBA')
            published_expected=material.expected(entry['target'],image)
            assert actual.size==image.size and actual.tobytes()==published_expected.tobytes()
            assert Image.open(ROOT/entry['source']).convert('RGBA').tobytes()==published_expected.tobytes()
    baseline=json.loads((OUT/'before/other-catalog-entries.json').read_text())
    # The subsequent explicit body-gear repaint authorizes only its 120 grids
    # and four patched icon atlases. Verify that installation before excluding
    # those selected targets from the older sword-only baseline.
    body_manifest=ROOT/'content/equipment/approved-flat-body-20261220/manifest.json'
    body_targets=set()
    if body_manifest.exists() and (ROOT/'output/body-flat-20261220/encoding-proof.json').exists():
        sys.path.insert(0,str(ROOT/'tools/items'))
        from verify_body_tone import verify as verify_body
        verify_body()
        body_targets={e['target'] for e in json.loads(body_manifest.read_text())['targets']}
    gun_install=ROOT/'output/diana-flat-v1-20261220/install.json'
    gun_targets=set()
    if gun_install.exists():
        sys.path.insert(0,str(ROOT/'tools/items'))
        from verify_diana_flat import verify as verify_diana
        verify_diana()
        gun_targets=set(json.loads(gun_install.read_text())['selected_targets'])
    assert all(lookup[target]==entry for target,entry in baseline.items() if target not in body_targets|gun_targets|material_targets)
    before=json.loads((OUT/'before/manifest.json').read_text())
    protected=['Classes/Data/NativeArtworkScaleReference.h','Classes/MergeRouletteModel.h','Classes/EquipmentFootprint.h','Classes/Func_Battle.cpp']
    assert all(hashlib.sha256((ROOT/name).read_bytes()).hexdigest()==before[name] for name in protected)
    report=dict(passed=True,published=published,items=35,lossless_pixel_equality=True,all_35_approved_sources=True,
                exact_masks=True,opaque_grip_pivots=True,rotation_cases=140,existing_gear_scale_unchanged=True,
                other_catalog_entries_unchanged=len(baseline)-len(body_targets)-len(gun_targets),subsequently_authorized_body_targets=len(body_targets),subsequently_authorized_diana_targets=len(gun_targets),cooldown_and_save_format_unchanged=True)
    (OUT/'asset-checks.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
    print('PASS35 approved swords and140 alpha rotations; other catalog entries unchanged except independently verified authorized body repaints; gameplay/save clocks unchanged.',flush=True)
    return report

def main(native=False):
    report=verify()
    if native:
        sys.path.insert(0,str(ROOT/'tools/items'));import verify_runtime as runtime
        runtime.EXE=EXE;reviews=[]
        for flag,done,count in [('CS_SWORD_GROWTH_REVIEW','DONE sword growth native review',18),('CS_SHARED_SWORD_REVIEW','DONE shared sword review',7)]:
            folder='approved-b-'+flag.lower()+'-'+str(time.time_ns());dest=ROOT/'output/item-series/runtime'/folder
            account=dest/'isolated-account';account.mkdir(parents=True,exist_ok=True)
            runtime.run(850,{flag:'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,done,count)
            reviews.append(dict(flag=flag,folder=str(dest.relative_to(ROOT)),captures=count))
        report.update(native_passed=True,native_reviews=reviews,exe=str(EXE.relative_to(ROOT)),exe_sha256=hashlib.sha256(EXE.read_bytes()).hexdigest(),scope='isolated native account, no natural campaign access')
        (OUT/'native-review.json').write_text(json.dumps(report,indent=2),encoding='utf-8')

if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--native',action='store_true');main(parser.parse_args().native)

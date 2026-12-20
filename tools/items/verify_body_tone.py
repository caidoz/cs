"""Verify all120 installed repaints, unchanged geometry and untouched atlas cells."""
import json,re,sys,time
import numpy as np
from PIL import Image
from build_body_tone import ROOT,WORK,OUT,sha
import weapon_material_pass as material
import boomerang_volume_pass as boomerang
def verify():
    sys.path.insert(0,str(ROOT/'tools/assets'));import runtime_assets
    data=runtime_assets.load();lookup={e['target']:e for e in data['assets']}
    before={e['target']:e for e in json.loads((WORK/'before/runtime-assets.json').read_text())['assets']}
    manifest=json.loads((WORK/'manifest.json').read_text());entries=manifest['entries']
    changed={e['target'] for e in manifest['targets']}
    assert len(entries)==120 and len(changed)==124
    gun_targets=set()
    gun_install=ROOT/'output/diana-flat-v1-20261220/install.json'
    if gun_install.exists():
        from verify_diana_flat import verify as verify_diana
        verify_diana()
        gun_targets=set(json.loads(gun_install.read_text())['selected_targets'])
    assert set(lookup)==set(before)
    material_targets=material.targets()
    if material_targets:
        from verify_weapon_volume import verify as verify_material
        verify_material()
    assert all(lookup[t]==e for t,e in before.items() if t not in changed|gun_targets|material_targets)
    protected=json.loads((WORK/'before/protected.json').read_text())
    assert all(sha(ROOT/p)==h for p,h in protected.items() if not(boomerang.targets() and p=='Classes/ItemSeriesArt.h'))
    for r in manifest['targets']:
        a=lookup[r['target']];expected=material.expected(r['target'],Image.open(ROOT/r['source']).convert('RGBA'))
        for path in [ROOT/a['source'],ROOT/'Resources'/r['target']]:
            im=Image.open(path).convert('RGBA');assert im.size==expected.size and im.tobytes()==expected.tobytes(),path
    header=(ROOT/'Classes/Data/NativeArtworkScaleReference.h').read_text(encoding='utf-8-sig')
    density=[float(x.replace('f','')) for x in re.search(r'GearDensity\[225\]=\{(.*?)\}',header,re.S)[1].split(',')]
    zoom=float(re.search(r'GearZoom=([\d.]+)',header)[1])*float(re.search(r'NonWeaponZoom=([\d.]+)',header)[1])
    for e in entries:
        im=Image.open(ROOT/e['grid_source']).convert('RGBA');old=Image.open(ROOT/e['grid_before'])
        assert im.size==old.size
        a=np.array(im.getchannel('A'));yy,xx=np.where(a>0)
        sx=2*max(im.width/2-xx.min(),xx.max()+1-im.width/2)*density[e['grid']]*zoom
        sy=2*max(im.height/2-yy.min(),yy.max()+1-im.height/2)*density[e['grid']]*zoom
        assert sx<=62 and sy<=126,(e['grid'],sx,sy)
        # Check opaque extents about the fixed canvas centre in all four
        # orientations against the corresponding rotated 1x2 card interior.
        for turn in range(4):
            rotated=np.rot90(a,turn);ry,rx=np.where(rotated>0);hh,ww=rotated.shape
            bw=2*max(ww/2-rx.min(),rx.max()+1-ww/2)*density[e['grid']]*zoom
            bh=2*max(hh/2-ry.min(),ry.max()+1-hh/2)*density[e['grid']]*zoom
            assert bw<=(126 if turn%2 else 62) and bh<=(62 if turn%2 else 126),(e['grid'],turn,bw,bh)
        assert im.tobytes()!=old.convert('RGBA').tobytes()
    for aid in sorted({e['item']//64 for e in entries}):
        old=np.array(Image.open(WORK/'before'/f'i{aid}.png').convert('RGBA'))
        new=np.array(Image.open(ROOT/next(e['source'] for e in manifest['targets'] if e['target']==f'res/i{aid}.png')).convert('RGBA'))
        allowed=np.zeros(old.shape[:2],dtype=bool)
        for e in entries:
            if e['item']//64!=aid:continue
            x,y,w,h=e['atlas_rect'];allowed[y:y+h,x:x+w]=True
            assert np.array_equal(new[y:y+h,x:x+w],np.array(Image.open(ROOT/e['icon_source'])))
        assert np.array_equal(old[~allowed],new[~allowed]),aid
    report=dict(passed=True,body_designs=120,board_textures=120,menu_icons=120,patched_atlases=4,rotation_cases=480,source_rgba_exact=True,unrelated_atlas_pixels_unchanged=True,subsequently_authorized_diana_targets=len(gun_targets),all_other_catalog_entries_unchanged=len(before)-124-len(gun_targets),original_canvases_and_common_scales_unchanged=True,model_footprints_and_cooldowns_unchanged=True)
    (OUT/'verification.json').write_text(json.dumps(report,indent=2));print('PASS120 body repaints,480 rotations,124 exact resources; other catalog unchanged except independently verified authorized Diana update; model and common scales unchanged.',flush=True)
    return report
def main():
    report=verify()
    if '--native' in sys.argv:
        import verify_runtime as runtime
        runtime.EXE=ROOT/'proj.win32/Debug.win32/cs-body-flat-20261220.exe';reviews=[]
        for flag,done,count in [('CS_GRID_ITEM_REVIEW','DONE grid item review',8),('CS_ITEM_SERIES_REVIEW','DONE item series review',10)]:
            folder='body-flat-'+flag.lower()+'-'+str(time.time_ns())
            account=ROOT/'output/item-series/runtime'/folder/'isolated-account';account.mkdir(parents=True)
            runtime.run(850,{flag:'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,done,count)
            reviews.append(dict(flag=flag,folder=folder,captures=count))
        report['native_reviews']=reviews;report['exe_sha256']=sha(runtime.EXE)
        (OUT/'native-review.json').write_text(json.dumps(report,indent=2))
if __name__=='__main__':main()

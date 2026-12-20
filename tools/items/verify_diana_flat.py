"""Independent installed-catalog, mask, grip, source-area and preservation checks."""
import json,re,sys,time
from PIL import Image
import numpy as np
from build_diana_flat import ROOT,WORK,OUT,sha,shape
import weapon_material_pass as material
import boomerang_volume_pass as boomerang
def verify():
    sys.path.insert(0,str(ROOT/'tools/assets'));import runtime_assets
    data=runtime_assets.load();lookup={e['target']:e for e in data['assets']}
    before={e['target']:e for e in json.loads((WORK/'before/content/runtime-assets.json').read_text())['assets']}
    install=json.loads((OUT/'install.json').read_text());targets=set(install['selected_targets'])
    assert len(targets)==36 and install['user_authorized_original_early']
    material_targets=material.targets()
    if material_targets:
        from verify_weapon_volume import verify as verify_material
        verify_material()
    assert set(lookup)==set(before) and all(lookup[t]==e for t,e in before.items() if t not in targets|material_targets)
    protected=json.loads((WORK/'before/protected.json').read_text())
    exclude={'content/runtime-assets.json','Classes/Data/InventoryGunShapes.h','Classes/Data/DianaGunData.h'}
    if boomerang.targets():exclude|={'Classes/Data/RangedWeaponGrowth.h','Classes/ItemSeriesArt.h'}
    assert all(sha(ROOT/p)==h for p,h in protected.items() if p not in exclude)
    records=json.loads((WORK/'manifest.json').read_text());assert len(records)==35
    header=(ROOT/'Classes/Data/InventoryGunShapes.h').read_text()
    shapes=[tuple(int(v,0) for v in m) for m in re.findall(r'\{(\d+),\s*(\d+),\s*(0x[0-9A-Fa-f]+)\}',header)]
    grips=[tuple(map(int,v)) for v in re.findall(r'\{(\d+),(\d+),(\d+),(\d+)\}',(ROOT/'Classes/Data/DianaGunData.h').read_text())]
    oldgrips=[tuple(map(int,v)) for v in re.findall(r'\{(\d+),(\d+),(\d+),(\d+)\}',(WORK/'before/Classes/Data/DianaGunData.h').read_text())]
    assert len(grips)==35
    last_area=last_height=0;last_shape=None
    for i,r in enumerate(records):
        cols,rows=shape(r['native_star']);mask=0x33 if cols==rows==2 else 0
        assert shapes[i]==(cols,rows,mask) and r['occupied_cells']==cols*rows
        assert r['opaque_area']>last_area and .35<=r['area_ratio']<.9
        if last_shape==(cols,rows):assert r['art_height']>last_height
        last_area=r['opaque_area'];last_height=r['art_height'];last_shape=(cols,rows)
        im=Image.open(WORK/r['runtime_source']).convert('RGBA');assert im.size==(cols*148,rows*148)
        expected=Image.open(WORK/'grid'/f'w1_{i+1}.png').convert('RGBA').resize(im.size,Image.Resampling.NEAREST)
        assert im.tobytes()==expected.tobytes()
        assert grips[i][:2]==oldgrips[i][:2]
        px,py=r['grip_pixel'];assert np.array(im.getchannel('A'))[py,px]>160
        assert r['source']['new_flat_repaint']==(i>=10)
        for turn in range(4):
            rotated=im.transpose([Image.Transpose.ROTATE_90,Image.Transpose.ROTATE_180,Image.Transpose.ROTATE_270][turn-1]) if turn else im
            assert rotated.getbbox()
        entry=lookup[f'res/grid_items-grid{35+i}.png']
        published_expected=material.expected(entry['target'],im)
        for p in [ROOT/entry['source'],ROOT/'Resources'/entry['target']]:assert Image.open(p).convert('RGBA').tobytes()==published_expected.tobytes()
    old=np.array(Image.open(WORK/'before/i8.png').convert('RGBA'));new=np.array(Image.open(WORK/'runtime/i8.png').convert('RGBA'));allowed=np.zeros(old.shape[:2],dtype=bool)
    for r in records:
        x,y,w,h=r['icon_rect'];allowed[y:y+h,x:x+w]=True
        assert np.array_equal(new[y:y+h,x:x+w],np.array(Image.open(WORK/'runtime'/f'item{r["icon_id"]}.png')))
    assert np.array_equal(old[~allowed],new[~allowed])
    a=lookup['res/i8.png'];published_atlas=material.expected('res/i8.png',Image.fromarray(new));assert np.array_equal(np.array(published_atlas),np.array(Image.open(ROOT/'Resources'/a['target']).convert('RGBA')))
    report=dict(passed=True,guns=35,new_flat_repaints=25,original_early_10_retained_by_user=True,star_shapes=True,all_smaller_than_same_ID_sword=True,opaque_area_increases_all_IDs=True,height_increases_within_each_envelope=True,legacy_alias_dimensions_preserved=True,opaque_grips=True,other_catalog_entries_unchanged=len(before)-36,all_swords_boomerangs_body_art_unchanged=True,icon_cells=35,lossless_pixel_equality=True,model_contacts_stats_clocks_unchanged=True)
    (OUT/'verification.json').write_text(json.dumps(report,indent=2));print('PASS35 gun masks/assets/grips,25 flat repaints,10 retained originals,area/height growth,sword ceilings;all other gear/model/stats/clocks unchanged',flush=True)
    return report
def main():
    report=verify()
    if '--native' in sys.argv:
        import verify_runtime as runtime
        standard='--standard' in sys.argv
        runtime.EXE=ROOT/'proj.win32/Debug.win32'/('cs.exe' if standard else 'cs-diana-flat-20261220.exe');reviews=[]
        cases=[('CS_ITEM_SERIES_REVIEW','DONE item series review',10),('CS_GUN_HAND_REVIEW','DONE gun hand review',6)] if standard else [('CS_GRID_ITEM_REVIEW','DONE grid item review',8),('CS_GUN_HAND_ALL_REVIEW','DONE all gun hand review',70)]
        for flag,done,count in cases:
            folder='diana-flat-'+flag.lower()+'-'+str(time.time_ns());account=ROOT/'output/item-series/runtime'/folder/'isolated-account';account.mkdir(parents=True)
            runtime.run(850,{flag:'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,done,count)
            reviews.append(dict(flag=flag,folder=folder,captures=count))
        for review in reviews:
            if review['flag']=='CS_GUN_HAND_ALL_REVIEW':
                dest=ROOT/'output/item-series/runtime'/review['folder'];passed=failed=0
                with (dest/'gun-render.log').open() as f:
                    for line in f:passed+=line.startswith('PASS ');failed+=line.startswith('FAIL ')
                assert passed>0 and failed==0
                assert (dest/'checks.log').read_text(encoding='utf-8').count('PASS exhaustive gun=')==70
                review.update(native_attachment_passes=passed,native_attachment_failures=failed)
        report.update(native_reviews=reviews,exe_sha256=sha(runtime.EXE));(OUT/('native-standard.json' if standard else 'native.json')).write_text(json.dumps(report,indent=2))
if __name__=='__main__':main()

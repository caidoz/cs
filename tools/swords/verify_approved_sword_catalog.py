"""Verify all35 approved-style sprites, exact masks and unchanged runtime."""
from pathlib import Path
import csv,hashlib,json
import numpy as np
from PIL import Image
from build_approved_sword_catalog import ROOT,WORK,OUT
from prepare_fixed_sword_stages import shape
from review_natural_source_growth import extract

def main():
    rows=json.loads((WORK/'manifest.json').read_text())
    assert [r['id'] for r in rows]==list(range(1,36))
    records=json.loads((WORK/'source-provenance.json').read_text())
    assert [p['id'] for p in records]==list(range(1,36))
    assert sum(p.get('approved_style_reauthored',False) for p in records)==30
    assert sum(p.get('user_selected_original_B',False) for p in records)==5
    reference=ROOT/'content/swords/fixed-stages-v9-20261220/compact-five-broad-source.png'
    assert (WORK/'approved-five-source.png').read_bytes()==reference.read_bytes()
    with (ROOT/'content/item_star.tsv').open(encoding='utf-8-sig') as f:
        stars={int(r['id']):int(r['star'])//100 for r in csv.DictReader((line for line in f if not line.startswith('#')),delimiter='\t')}
    source_lookup={}
    for job in json.loads((WORK/'generation-prompts.json').read_text(encoding='utf-8'))['jobs']:
        tiles,_=extract(WORK/f'source-{job["name"]}.png',len(job['ids']),job['columns'])
        source_lookup.update(zip(job['ids'],tiles))
    source_lookup.update(zip([16,17,19,20,22],extract(WORK/'approved-five-source.png',5,5)[0]))
    for r in rows:
        n=r['id'];c,h,occupied=shape(n);assert (c,h,len(occupied))==(r['cols'],r['rows'],r['occupied_cells'])
        assert {tuple(v) for v in r['occupied']}==set(occupied) and r['native_star']==stars[n-1]
        extracted=Image.open(WORK/'extracted'/f'w0_{n}.png').convert('RGBA')
        assert extracted.tobytes()==source_lookup[n].tobytes()
        art=Image.open(WORK/'art'/f'w0_{n}.png').convert('RGBA');grid=Image.open(WORK/'grid'/f'w0_{n}.png').convert('RGBA')
        assert art.size==(r['width'],r['height']) and grid.size==(c*64,h*64)
        alpha=np.array(art.getchannel('A'));assert int(np.count_nonzero(alpha>160))==r['opaque_pixels']
        assert abs(float(alpha.sum(dtype=np.uint64)/255)-r['alpha_coverage_area'])<.001
        assert hashlib.sha256(art.tobytes()).hexdigest()==r['art_sha256']
        assert abs((art.width/art.height)/(extracted.width/extracted.height)-1)<.05
        assert grid.crop((r['left'],r['top'],r['left']+art.width,r['top']+art.height)).tobytes()==art.tobytes()
        allowed=np.zeros((h*64,c*64),dtype=np.uint8)
        for x,y in occupied:allowed[y*64:(y+1)*64,x*64:(x+1)*64]=1
        for turns in range(4):
            rotated_alpha=np.rot90(np.array(grid.getchannel('A')),turns)
            rotated_mask=np.rot90(allowed,turns)
            assert np.all(rotated_mask[rotated_alpha>0])
    for ids in [list(range(1,11)),list(range(11,16)),[16,17,19,20,22],[23,24,25,27,28,29],list(range(30,36))]:
        for a,b in zip(ids,ids[1:]):assert rows[b-1]['height']>rows[a-1]['height'] and rows[b-1]['opaque_pixels']>rows[a-1]['opaque_pixels']
    installed=(WORK/'runtime/manifest.json').exists()
    if installed:
        from verify_approved_sword_runtime import verify as published
        published()
    else:
        baseline=json.loads((ROOT/'output/equipment-stages-20261220/summary.json').read_text())['hashes']
        for path,expected in baseline.items():assert hashlib.sha256((ROOT/path).read_bytes()).hexdigest()==expected,path
    checks=json.loads((OUT/'checks.json').read_text())
    checks.update(independently_verified=True,approved_five_source_bytes_unchanged=True,
        all_30_other_sources_reauthored=True,all_35_exact_masks_and_native_stars=True,
        rotation_pixel_containment_cases=140,runtime_installed_and_verified=installed,runtime_baseline_hashes_unchanged=not installed)
    (OUT/'checks.json').write_text(json.dumps(checks,indent=2),encoding='utf-8')
    print('PASS: approved B5 + reauthored30;35 exact footprints and native stars;140 rotated alpha/mask checks; natural aspects and art bytes preserved; '+('approved runtime verified.' if installed else 'runtime baseline unchanged.'))

if __name__=='__main__':main()

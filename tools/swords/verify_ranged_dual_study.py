"""Independently measure final PNGs and exercise the local shared-scale viewer."""
from pathlib import Path
import hashlib,json
import numpy as np
from PIL import Image
from playwright.sync_api import sync_playwright

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/weapons/dual-growth-v3-20261220'
OUT=ROOT/'output/ranged-dual-growth-20261220'

def main():
    records=json.loads((WORK/'manifest.json').read_text());assert len(records)==70
    swords=json.loads((ROOT/'content/swords/guided-dual-growth-v8-20261220/manifest.json').read_text())
    for family,t in [('guns',1),('boomerangs',2)]:
        previous=None;rows=[r for r in records if r['family']==family]
        assert [r['id'] for r in rows]==list(range(1,36))
        for r in rows:
            art=Image.open(WORK/family/'art'/f'w{t}_{r["id"]}.png').convert('RGBA')
            alpha=np.array(art.getchannel('A'));opaque=int(np.count_nonzero(alpha>160));coverage=float(alpha.sum(dtype=np.uint64)/255)
            assert art.size==(r['width'],r['height']) and opaque==r['opaque_pixels'] and abs(coverage-r['alpha_coverage_area'])<.001
            if previous:assert r['height']>previous['height'] and opaque>previous['opaque_pixels'] and coverage>previous['alpha_coverage_area']
            if t==1:assert opaque<swords[r['id']-1]['opaque_pixels']
            grid=Image.open(WORK/family/'grid'/f'w{t}_{r["id"]}.png').convert('RGBA')
            assert grid.crop((r['left'],r['top'],r['left']+art.width,r['top']+art.height)).tobytes()==art.tobytes()
            assert hashlib.sha256(art.tobytes()).hexdigest()==r['art_sha256']
            ys,xs=np.where(np.array(grid.getchannel('A'))>0)
            occupied={tuple(p) for p in r['occupied']}
            assert {(int(x//64),int(y//64)) for x,y in zip(xs,ys)}==occupied
            if t==2 and r['shape']=='open-bend':assert len(occupied)<r['cols']*r['rows']
            previous=r
    baseline=json.loads((ROOT/'output/equipment-stages-20261220/summary.json').read_text())['hashes']
    for relative,expected in baseline.items():assert hashlib.sha256((ROOT/relative).read_bytes()).hexdigest()==expected,relative
    errors=[]
    with sync_playwright() as p:
        browser=p.chromium.launch(channel='msedge',headless=True)
        page=browser.new_page(viewport=dict(width=1440,height=1100),device_scale_factor=1)
        page.on('pageerror',lambda e:errors.append(str(e)))
        page.goto((OUT/'index.html').as_uri());page.wait_for_function('document.images.length>30 && [...document.images].every(i=>i.complete)')
        for mode in ['boomerangs','guns','swords','compare']:
            page.select_option('#family',mode)
            page.wait_for_function('[...document.images].every(i=>i.complete && i.naturalWidth>0)')
            assert page.locator('#catalog article').count()==(105 if mode=='compare' else 35)
        page.select_option('#family','boomerangs');page.check('#grid')
        page.eval_on_selector('#zoom',"e=>{e.value='1';e.dispatchEvent(new Event('input'))}")
        page.wait_for_function('[...document.images].every(i=>i.complete && i.naturalWidth>0)')
        dims=page.locator('#catalog .picture img').evaluate_all('items=>items.map(i=>({w:i.getBoundingClientRect().width,h:i.getBoundingClientRect().height,nw:i.naturalWidth,nh:i.naturalHeight}))')
        assert all(d['w']==d['nw'] and d['h']==d['nh'] for d in dims)
        assert page.locator('#catalog .empty').count()>0
        page.uncheck('#grid');page.eval_on_selector('#zoom',"e=>{e.value='0.5';e.dispatchEvent(new Event('input'))}")
        page.screenshot(path=str(OUT/'viewer-boomerangs.png'),full_page=False)
        page.select_option('#family','compare');page.check('#grid');page.screenshot(path=str(OUT/'viewer-three-weapons.png'),full_page=False)
        assert not errors,errors
        browser.close()
    checks=json.loads((OUT/'checks.json').read_text())
    checks.update(independently_verified=True,runtime_baseline_hashes_unchanged=True,
        viewer=dict(all_four_views_loaded=True,all_105_comparison_images_loaded=True,
                    exact_native_dimensions_at_100_percent=True,empty_cells_visible=True,javascript_errors=[]))
    (OUT/'checks.json').write_text(json.dumps(checks,indent=2),encoding='utf-8')
    print('PASS: 70 final images; 68 strict height/area transitions; all gun areas below swords; sparse cells preserve pixels; runtime hashes unchanged; local browser four modes + exact shared zoom.')

if __name__=='__main__':main()

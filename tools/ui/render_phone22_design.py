from pathlib import Path
from playwright.sync_api import sync_playwright
from PIL import Image
import json,sys
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/unified-game-mockup-20261227'
if '--dense' in sys.argv:OUT=OUT/'dense-v2'
if '--subjects' in sys.argv:OUT=OUT/'subject-v3'
with sync_playwright() as p:
    browser=p.chromium.launch(channel='msedge',headless=True)
    page=browser.new_page(viewport={'width':1410,'height':1680},device_scale_factor=1)
    page.goto((OUT/'phone22.html').as_uri())
    page.locator('img').evaluate_all('xs=>Promise.all(xs.map(x=>x.decode()))')
    page.evaluate('document.fonts.ready')
    checks={}
    for key in ['lobby','battle']:
        panel=page.locator('#'+key)
        box=panel.bounding_box()
        assert box['width']==640 and box['height']==1408,box
        rects=panel.locator('.interactive').evaluate_all('''els=>els.map(e=>{const p=e.closest('.phone').getBoundingClientRect(),r=e.getBoundingClientRect();return {className:e.className,top:r.top-p.top,bottom:r.bottom-p.top,left:r.left-p.left,right:r.right-p.left}})''')
        assert all(r['top']>=112 and r['bottom']<=1328 and r['left']>=0 and r['right']<=640 for r in rects),(key,rects)
        panel.screenshot(path=str(OUT/f'{key}-640x1408.png'))
        with Image.open(OUT/f'{key}-640x1408.png') as im:assert im.size==(640,1408)
        checks[key]=dict(width=640,height=1408,ratio=2.2,contentTop=112,contentBottom=1328,contentHeight=1216,interactiveRects=rects)
    cells=page.locator('.deck .cell').evaluate_all('''els=>els.map(e=>({column:+e.dataset.col,row:+e.dataset.row,width:e.clientWidth+2,height:e.clientHeight+2}))''')
    assert len(cells)==36 and len({c['column'] for c in cells})==9 and len({c['row'] for c in cells})==4
    assert all(c['width']==64 and c['height']==64 for c in cells),cells
    checks['deck']=dict(columns=9,rows=4,cellWidth=64,cellHeight=64,cells=36,width=576,height=256)
    if '--subjects' in sys.argv:
        assert page.locator('.world-art,.world-base,.scene-art').count()==0
        assert page.locator('.plain-base').count()==2
        assert page.locator('.subject-art').count()==2
        for name in ['lobby-subject.png','battle-subject.png']:
            with Image.open(OUT/name) as im:assert 'A' in im.getbands() and im.getchannel('A').getextrema()[0]==0
        checks['densityReview']=dict(background='flat #12232e',sceneryLayers=0,transparentSubjectLayers=2)
    page.locator('.gallery').screenshot(path=str(OUT/'lobby-battle-22-verified.png'))
    page.locator('input[type=checkbox]').check()
    page.locator('#battle').screenshot(path=str(OUT/'battle-safe-area-check.png'))
    (OUT/'verified-layout.json').write_text(json.dumps(dict(passed=True,checks=checks),ensure_ascii=False,indent=2),encoding='utf-8')
    browser.close()
print('PASS: two 640x1408 PNGs; 1216px content; controls within one safe area; exact 9x4 deck of 64px squares')

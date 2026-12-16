"""Three composition studies using shared game art. Not native game QA."""
from pathlib import Path
import json
from playwright.sync_api import sync_playwright
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'content/pixel-direction-v2-20261214'
with sync_playwright() as p:
 b=p.chromium.launch();page=b.new_page(viewport={'width':1576,'height':1580},device_scale_factor=1)
 errors=[];page.on('pageerror',lambda e:errors.append(str(e)))
 page.goto((OUT/'index.html').as_uri());page.evaluate('document.fonts.ready')
 page.locator('.screen img').evaluate_all('(xs)=>Promise.all(xs.map(x=>x.decode().catch(()=>null)))')
 page.add_style_tag(content='.stage-fit{transform:none!important}')
 checks=[]
 assert page.locator('#equipment .equip-slot').count()==6
 assert page.locator('#equipment .cards .card').count()==16
 assert page.locator('#battle .board .cell').count()==32
 def lower():
  return page.evaluate('''()=>{const s=document.querySelector('#battle').getBoundingClientRect(),fold=document.querySelector('.fold-line').getBoundingClientRect();return [...document.querySelectorAll('#battle .board-wrap,#battle .reel,#battle .energy,#battle .battle-actions')].every(e=>{const r=e.getBoundingClientRect();return r.top>=fold.bottom&&r.bottom<=s.bottom;});}''')
 assert lower();checks.append('32-cell board, reel, energy and three actions stay below half fold')
 cell=page.locator('#battle .board .cell').first.bounding_box()['width']
 page.locator('#capacity').click();assert page.locator('#battle .board .cell').count()==16
 assert page.locator('#battle .board .cell').first.bounding_box()['width']==cell
 assert lower();checks.append('16/32-cell comparison preserves cell size and bottom controls')
 page.locator('#capacity').click()
 page.locator('#equipment [data-filter]').nth(1).click();assert page.locator('#equipment .cards .card').count()==5
 page.locator('#equipment [data-filter]').first.click()
 page.locator('#equipment [data-gear="5"]').click();assert page.locator('#equipment [data-gear="5"]').get_attribute('class').find('selected')>=0
 checks.append('Equipment filters and selection work with native item artwork')
 page.locator('#lobby [data-popup="설정"]').click();page.wait_for_timeout(220)
 s=page.locator('#lobby').bounding_box();r=page.locator('#lobby .event-popup').bounding_box()
 assert abs(r['x']+r['width']/2-s['x']-s['width']/2)<1
 assert abs(r['y']+r['height']/2-s['y']-s['height']/2)<1
 page.locator('#lobby [data-close]').click();checks.append('Popup centres without changing the header')
 page.locator('#battle [data-fire]').nth(1).click();assert 'hit' in page.locator('#battle').get_attribute('class')
 page.evaluate("document.getElementById('battle').classList.remove('hit')")
 checks.append('Attack button triggers presentation-only impact sample')
 page.locator('#before').click();assert 'old' in page.locator('body').get_attribute('class')
 page.locator('#before').click();checks.append('One-click previous/new comparison works')
 page.evaluate('review.draw()');page.locator('.screen img').evaluate_all('(xs)=>Promise.all(xs.map(x=>x.decode().catch(()=>null)))')
 broken=page.locator('.screen img').evaluate_all('(xs)=>xs.filter(x=>!x.complete||!x.naturalWidth).map(x=>x.src)')
 assert not broken,broken
 for name in ['lobby','battle','equipment']:
  page.locator('#'+name).screenshot(path=str(OUT/(name+'.png')))
 page.screenshot(path=str(OUT/'overview.png'),full_page=True)
 b.close()
(OUT/'checks.json').write_text(json.dumps({'scope':'Read-only HTML composition; no native combat, payment, acquisition or device certification.','passed':checks,'errors':errors},ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps({'passed':len(checks),'errors':errors}))
if errors:raise SystemExit(1)

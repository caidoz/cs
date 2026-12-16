"""Exercise the read-only web prototype controls, independently of native-game QA."""
from pathlib import Path
import json
from playwright.sync_api import sync_playwright
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'content/pixel-ui-review-20261214'
checks=[]
with sync_playwright() as p:
 b=p.chromium.launch();page=b.new_page(viewport={'width':1650,'height':1100})
 errors=[];page.on('pageerror',lambda e:errors.append(str(e)))
 page.goto((OUT/'index.html').as_uri());page.evaluate('document.fonts.ready')
 page.select_option('#device','flip-half');page.evaluate("adaptiveMock.go('battle')")
 assert page.locator('.pixel-board .cell').count()==32
 before=page.locator('.pixel-console').bounding_box();hinge=page.locator('.hinge-band').bounding_box()
 assert before['y']>=hinge['y']+hinge['height']-1
 page.locator('[data-capacity]').click();assert page.locator('.pixel-board .cell').count()==16
 checks.append('Flip half controls below hinge; 32/16 cell comparison works')
 page.locator('[data-spin]').click();assert page.evaluate('adaptiveMock.state.energy')==4
 checks.append('Sample roulette updates presentation state only')
 page.evaluate("adaptiveMock.go('equipment')");page.wait_for_timeout(220)
 page.locator('[data-card="1"]').click();assert page.evaluate('adaptiveMock.state.selected')==1
 page.locator('[data-go="gear-detail"]').click();page.wait_for_timeout(220)
 page.locator('[data-confirm]').first.click();page.wait_for_timeout(220);assert page.locator('.modal-shade').count()==1
 r=page.locator('#app').bounding_box();d=page.locator('.dialog').bounding_box()
 assert abs(d['x']+d['width']/2-r['x']-r['width']/2)<2
 assert abs(d['y']+d['height']/2-r['y']-r['height']/2)<2
 page.locator('[data-dismiss]').click();assert page.locator('.modal-shade').count()==0
 checks.append('Card selection, details and centred confirmation/cancel work')
 page.evaluate("adaptiveMock.go('settings')");page.wait_for_timeout(220)
 page.locator('[data-toggle]').first.click();assert page.locator('[data-toggle]').first.inner_text()=='꺼짐'
 header=page.locator('.pixel-top').bounding_box()
 page.evaluate("adaptiveMock.go('lobby')");assert abs(page.locator('.pixel-top').bounding_box()['height']-header['height'])<1
 checks.append('Settings toggle and fixed header height between menus/lobby')
 page.locator('#hand').click();assert 'steel' in page.locator('#app').get_attribute('class')
 checks.append('Shared brass/steel palette switches across pages')
 page.select_option('#device','fold-book');page.evaluate("adaptiveMock.go('battle')")
 assert page.evaluate("getComputedStyle(document.querySelector('.pixel-board')).getPropertyValue('--cols').trim()")=='4'
 checks.append('Book Fold uses the four-column side control layout')
 page.select_option('#device','flip-flat');assert page.locator('#app.flip-flat').count()==1
 checks.append('Vertical Flip flat profile remains available independently of half-fold')
 b.close()
(OUT/'interaction-checks.json').write_text(json.dumps({'scope':'Read-only browser prototype; no real economic actions.','passed':checks,'scriptErrors':errors},ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps({'passed':len(checks),'errors':errors}))
if errors:raise SystemExit(1)

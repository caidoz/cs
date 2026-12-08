"""Check review artifact controls and workbook formulas, not native game play."""
from pathlib import Path
import json
from openpyxl import load_workbook
from playwright.sync_api import sync_playwright
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'content/onboarding/content-cadence-v2'
report=json.loads((OUT/'simulation.json').read_text(encoding='utf8'))
wb=load_workbook(OUT/'cadence-budget.xlsx',data_only=False)
assert wb['일지예산']['C8'].value=='=SUM(B$2:B8)'
assert wb['일지예산']['D8'].value==3000
assert wb['일지예산']['D22'].value==8000
assert wb['일지예산']['D57'].value==15000
assert wb['시나리오'].max_row==20
assert wb['달력민감도'].max_row==366
assert wb['재료_성장'].max_row==4
with sync_playwright() as p:
 browser=p.chromium.launch(headless=True)
 page=browser.new_page(viewport={'width':1280,'height':960})
 errors=[];page.on('pageerror',lambda error:errors.append(str(error)))
 page.goto((OUT/'index.html').as_uri())
 body=page.locator('body').inner_text()
 for minutes,first in ((15,None),(60,None),(30,240)):
  scenario=next(s for s in report['scenarios'] if s['proposed'] and s['minutes']==minutes and s['other_spend']==0 and s['first_session']==first)
  expected='/'.join(str(day)+'일' for day in scenario['hero_days'])
  assert expected in body,('Static pacing caption disagrees with current scenario',expected)
 assert '게임에 반영되지 않은 v2' in page.locator('.flag').inner_text()
 for proposed,minutes,spend in ((True,30,50),(False,30,0),(True,15,0),(True,60,100)):
  page.select_option('#version','proposed' if proposed else 'current');page.select_option('#minutes',str(minutes));page.select_option('#spend',str(spend))
  expected=next(s for s in report['scenarios'] if s['proposed']==proposed and s['minutes']==minutes and s['other_spend']==spend and s['first_session'] is None)
  actual=page.locator('#results').inner_text()
  for day in expected['grid_days']+expected['hero_days']:assert (str(day)+'일' if day else '180일 내 미달') in actual,(actual,expected)
  assert page.locator('#gemchart polyline').count()==2
 page.select_option('#version','proposed');page.select_option('#minutes','30');page.select_option('#spend','50')
 page.select_option('#horizon','180');page.locator('#day').fill('180')
 assert '180일 시점'==page.locator('#daylabel').inner_text()
 page.select_option('#horizon','56');page.locator('#day').fill('30')
 page.evaluate('window.scrollTo(0,0)');page.screenshot(path=str(OUT/'preview-overview.png'),full_page=False)
 page.screenshot(path=str(OUT/'preview-desktop.png'),full_page=True)
 page.set_viewport_size({'width':390,'height':844});page.screenshot(path=str(OUT/'preview-phone.png'),full_page=True)
 assert not errors,errors
 browser.close()
print('PASS artifact scenario selectors, two labeled chart series, timeline slider, desktop/phone render and workbook formulas. Not physical-device or game certification.')

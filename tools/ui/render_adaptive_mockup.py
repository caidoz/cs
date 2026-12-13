"""Render and inspect every authoring route; this is not native-game/device QA."""
from pathlib import Path
import json
from PIL import Image,ImageDraw,ImageFont
from playwright.sync_api import sync_playwright

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'content/adaptive-layout-v1'
PREVIEW=OUT/'previews'
PREVIEW.mkdir(exist_ok=True)
data=json.loads((OUT/'screens.json').read_text(encoding='utf-8'))
checks=[]
with sync_playwright() as p:
    browser=p.chromium.launch()
    page=browser.new_page(viewport=dict(width=1720,height=1640),device_scale_factor=1)
    errors=[]
    page.on('pageerror',lambda e:errors.append(str(e)))
    page.goto((OUT/'index.html').as_uri())
    page.wait_for_function('window.mockupReady===true')
    page.evaluate('document.fonts.ready')
    for item in data['pages']:
        page.evaluate('(id)=>window.adaptiveMock.go(id)',item['id'])
        page.locator('#app img').evaluate_all('(imgs)=>Promise.all(imgs.map(i=>i.decode()))')
        assert page.locator('.panel-head h2').inner_text()==item['title']
        measured=page.evaluate('''()=>{
          const panel=document.querySelector('.control'),head=document.querySelector('.panel-head'),body=document.querySelector('.panel-body'),nav=document.querySelector('.bottom-nav');
          return {overflow:body.scrollWidth-body.clientWidth,head:head.getBoundingClientRect().width<=panel.getBoundingClientRect().width+1,
                  scroll:body.scrollHeight>body.clientHeight,nav:nav.getBoundingClientRect().bottom<=document.querySelector('#app').getBoundingClientRect().bottom+1};}''')
        checks.append(dict(page=item['id'],profile='tablet-wide',**measured))
        assert measured['overflow']<=2,(item['id'],measured)
        assert measured['head'] and measured['nav'],(item['id'],measured)
        page.locator('#app').screenshot(path=str(PREVIEW/(item['id']+'.jpg')),type='jpeg',quality=88)
    # Every route must also fit the narrower Fold control pane and tablet portrait.
    for profile in ('fold-book','tablet-portrait','duo'):
        page.evaluate('(id)=>window.adaptiveMock.setProfile(id)',profile)
        for item in data['pages']:
            page.evaluate('(id)=>window.adaptiveMock.go(id)',item['id'])
            result=page.evaluate('''()=>{const body=document.querySelector('.panel-body'),nav=document.querySelector('.bottom-nav'),app=document.querySelector('#app');return {overflow:body.scrollWidth-body.clientWidth,nav:nav.getBoundingClientRect().bottom<=app.getBoundingClientRect().bottom+1};}''')
            assert result['overflow']<=2 and result['nav'],(profile,item['id'],result)
            if item['id'] in ('lobby','battle','equipment','castle','raid','shop','attendance','settings'):
                page.locator('#app img').evaluate_all('(imgs)=>Promise.all(imgs.map(i=>i.decode()))')
                page.locator('#app').screenshot(path=str(PREVIEW/(profile+'-'+item['id']+'.jpg')),type='jpeg',quality=88)
            checks.append(dict(profile=profile,page=item['id'],**result))
    page.evaluate("window.adaptiveMock.go('enhance');window.adaptiveMock.setProfile('fold-book')")
    page.locator('[data-confirm]').first.click()
    page.locator('#hand').click()
    assert page.locator('.dialog').count()==1,'modal lost on handedness change'
    bounds=page.evaluate('''()=>{const c=document.querySelector('.control').getBoundingClientRect(),d=document.querySelector('.dialog').getBoundingClientRect();return {within:d.left>=c.left&&d.right<=c.right,hand:document.querySelector('#app').classList.contains('left-controls')};}''')
    assert bounds['within'] and bounds['hand'],bounds
    page.locator('#app').screenshot(path=str(PREVIEW/'fold-left-dialog.jpg'),type='jpeg',quality=90)
    page.locator('[data-dismiss]').click()
    page.evaluate("window.adaptiveMock.go('equipment')")
    page.locator('[data-card="9"]').click()
    page.evaluate("document.querySelector('#panel-scroll').scrollTop=190")
    page.evaluate("window.adaptiveMock.setProfile('tablet-wide')")
    assert page.evaluate('window.adaptiveMock.state.selected')==9
    assert page.evaluate("document.querySelector('#panel-scroll').scrollTop")>0
    for profile in ('phone','flip','narrow'):
        page.evaluate('(id)=>window.adaptiveMock.setProfile(id)',profile)
        assert page.locator('#app').evaluate("e=>e.classList.contains('compact')")
        page.locator('#app').screenshot(path=str(PREVIEW/(profile+'-reference.jpg')),type='jpeg',quality=85)
    assert not errors,errors
    browser.close()

font=ImageFont.truetype(str(ROOT/'Resources/fonts/neodgm.ttf'),23)
for name,ids in [('overview',['lobby','battle','equipment','castle','shop','attendance','siege','raid','settings']),
                 ('all-pages',[p['id'] for p in data['pages']])]:
    cols=3 if name=='overview' else 4
    w=420 if name=='overview' else 320
    h=round(w*900/1280)+48
    count=(len(ids)+cols-1)//cols
    sheet=Image.new('RGB',(cols*(w+16)+16,count*(h+16)+16),'#101925')
    draw=ImageDraw.Draw(sheet)
    for i,id in enumerate(ids):
        im=Image.open(PREVIEW/(id+'.jpg'));im.thumbnail((w,h-48),Image.Resampling.LANCZOS)
        x=16+(i%cols)*(w+16);y=16+(i//cols)*(h+16)
        sheet.paste(im,(x,y))
        title=next(item['title'] for item in data['pages'] if item['id']==id)
        draw.text((x,y+h-40),title,font=font,fill='#e3e9ee')
    sheet.save(OUT/(name+'.jpg'),quality=92)
(OUT/'review-checks.json').write_text(json.dumps(dict(scope='HTML layout review only; not implemented gameplay or device certification',routes=len(data['pages']),checks=checks,modal_handedness=True,selection_scroll_preserved=True,compact_fallbacks=True,page_errors=errors),ensure_ascii=False,indent=2),encoding='utf-8')
print(f'PASS {len(data["pages"])} routes × 4 large profiles; left-hand modal; state/scroll; 3 compact profiles')

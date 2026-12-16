"""Render the full web design catalogue. Browser mockups, not native/device QA."""
from pathlib import Path
import json,html
from playwright.sync_api import sync_playwright
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'content/pixel-ui-review-20261214'
checks=[]
with sync_playwright() as p:
    browser=p.chromium.launch()
    page=browser.new_page(viewport={'width':2100,'height':1750},device_scale_factor=1)
    errors=[]
    page.on('pageerror',lambda e:errors.append(str(e)))
    page.goto((OUT/'index.html').as_uri())
    page.evaluate('document.fonts.ready')
    page.add_style_tag(content='#fit{transform:none!important}.pixel-menu{animation:none!important}')
    pages=page.evaluate('adaptiveMock.pages')
    profiles=page.evaluate('adaptiveMock.profiles')
    for profile in profiles:
        dest=OUT/'previews'/profile['id'];dest.mkdir(parents=True,exist_ok=True)
        page.evaluate('(id)=>adaptiveMock.setProfile(id)',profile['id'])
        for item in pages:
            page.evaluate('(id)=>adaptiveMock.go(id)',item['id'])
            page.locator('#app img').evaluate_all('(imgs)=>Promise.all(imgs.map(i=>i.decode().catch(()=>null)))')
            measure=page.evaluate('''()=>{
              const app=document.getElementById('app'),r=app.getBoundingClientRect(),body=document.getElementById('panel-scroll');
              const bad=[...app.querySelectorAll('img')].filter(i=>!i.complete||!i.naturalWidth).map(i=>i.src);
              const bounds=[...app.querySelectorAll('.pixel-menu,.pixel-console,.pixel-battleworld,.pixel-dock')].map(e=>{const b=e.getBoundingClientRect();return {class:e.className,inside:b.left>=r.left-1&&b.right<=r.right+1&&b.top>=r.top-1&&b.bottom<=r.bottom+1}});
              const hinge=app.querySelector('.hinge-band'),console=app.querySelector('.pixel-console');
              return {overflow:body?body.scrollWidth-body.clientWidth:0,scroll:body?body.scrollHeight>body.clientHeight:false,broken:bad,bounds,
              lowerControls:!hinge||getComputedStyle(hinge).display==='none'||console.getBoundingClientRect().top>=hinge.getBoundingClientRect().bottom-1};
            }''')
            checks.append({'profile':profile['id'],'page':item['id'],**measure})
            page.locator('#app').screenshot(path=str(dest/(item['id']+'.png')))
        print(profile['id']+' '+str(len(pages))+' screens rendered',flush=True)
    browser.close()
warnings=[c for c in checks if c['overflow']>2 or c['broken'] or not c['lowerControls'] or any(not b['inside'] for b in c['bounds'])]
(OUT/'review-checks.json').write_text(json.dumps({'scope':'Read-only HTML/CSS composition and browser geometry; no native game or physical-device certification.','screens':len(pages),'profiles':len(profiles),'captures':len(checks),'scriptErrors':errors,'warnings':warnings,'checks':checks},ensure_ascii=False,indent=2),encoding='utf-8')
(OUT/'screens.json').write_text(json.dumps({'pages':pages,'profiles':profiles},ensure_ascii=False,indent=2),encoding='utf-8')
cards=''.join(f'<article><a href="index.html?page={item["id"]}&device=flip-half"><img loading="lazy" data-id="{item["id"]}" src="previews/flip-half/{item["id"]}.png"><h3>{html.escape(item["title"])}</h3></a><p>{html.escape(item["groupLabel"])}</p></article>' for item in pages)
options=''.join(f'<option value="{d["id"]}" {"selected" if d["id"]=="flip-half" else ""}>{html.escape(d["name"])}</option>' for d in profiles)
doc='''<!doctype html><html lang="ko"><meta charset="utf-8"><title>픽셀 UI · 전체 페이지</title><style>body{margin:28px;background:#0c1521;color:#e4e9ef;font-family:system-ui}header{position:sticky;top:0;background:#132235;padding:16px;z-index:2}a{color:#ead199;text-decoration:none}select{padding:10px;background:#20344a;color:white;font:16px system-ui;border:1px solid #63788b}.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(220px,1fr));gap:24px;margin-top:24px}article{background:#142133;padding:12px}img{width:100%;height:400px;object-fit:contain;image-rendering:pixelated}h3{font-size:17px;margin:12px 0 6px}p{font-size:14px;color:#aebdcd;line-height:1.7}</style><h1>픽셀 UI · 전체 57개 화면</h1><p>기존 게임 리소스로 구성한 웹 시안입니다. 화면을 누르면 해당 페이지를 직접 조작할 수 있습니다. 물리 해상도 인증 및 게임 구현 결과가 아닙니다.</p><header><select id="profile">'''+options+'''</select> <a href="index.html?device=flip-half&page=battle">Flip 전투 열기</a></header><main class="grid">'''+cards+'''</main><script>document.getElementById('profile').onchange=e=>document.querySelectorAll('article').forEach(a=>{const img=a.querySelector('img');img.src='previews/'+e.target.value+'/'+img.dataset.id+'.png';a.querySelector('a').href='index.html?device='+e.target.value+'&page='+img.dataset.id;});</script></html>'''
(OUT/'all-pages.html').write_text(doc,encoding='utf-8')
print(json.dumps({'captures':len(checks),'warnings':len(warnings),'errors':errors}),flush=True)
if errors:raise SystemExit(1)
